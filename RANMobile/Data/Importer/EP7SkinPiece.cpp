#include "EP7SkinPiece.h"

#include <cstring>

namespace RANMobile {
namespace {

// SVERTEXINFLU::VERSION — enginelib/Meshs/DxSkinMeshContainer9.cpp:36 and
// enginelib/Meshs/SMeshContainer.cpp:29, both of which define
//     const DWORD SVERTEXINFLU::VERSION = 0x0101;
// SVERTEXINFLU::SaveFile() writes that same constant as the record tag, and
// SVERTEXINFLU::LoadFile() compares the tag it reads against it.  This is the
// version every trace-point record in an authentic .cps carries; using any other
// value makes LoadFile take the `SetOffSet(GetfTell() + dwSize)` branch for every
// trace and desynchronises the stream.
constexpr uint32_t kVertexInfluenceVersion = 0x0101;

// SANITY LIMITS — not present in the original (which trusts the file). We impose upper
// bounds so a malformed asset cannot trigger multi-gigabyte allocations.
constexpr uint32_t kMaxPathString = 1024;        // MAX_PATH is 260 in Win32; be generous
constexpr uint32_t kMaxMaterials = 64;
constexpr uint32_t kMaxTraces = 4096;
constexpr uint32_t kMaxEffects = 4096;
// Stream-alignment bound only: the original consumes whatever length the file
// declares with no cap at all.  Real texture paths are < 260 chars; 1 MiB keeps
// a malformed length from forcing a giant allocation while never triggering on
// authentic files.
constexpr uint32_t kMaxHugeString = 1u << 20;

bool ReadPathString(ep7byte::Stream& s, std::string& out, const char* what) {
    uint32_t len = 0;
    if (!s.ReadU32(len)) return false;
    if (len == 0 || len > kMaxPathString) {
        s.Fail(std::string("invalid ") + what + " length");
        return false;
    }
    return s.ReadFixedString(len, out);
}

// 0x0108+ writer: string lengths INCLUDE the trailing NUL.  Both authentic
// samples carry complete references, but a 0 length is well-formed for an empty
// one, so the new layout accepts it (the legacy reader rejects length 0).
bool ReadLenientString(ep7byte::Stream& s, std::string& out, const char* what) {
    uint32_t len = 0;
    if (!s.ReadU32(len)) return false;
    if (len > kMaxPathString) {
        s.Fail(std::string("invalid ") + what + " length");
        return false;
    }
    if (len == 0) {
        out.clear();
        return true;
    }
    return s.ReadFixedString(len, out);
}

// SVERTEXINFLU::LoadFile (DxSkinMeshContainer9.cpp:94)
//   DWORD dwVer, DWORD dwSize;  if (dwVer == VERSION) { index, vector, normal, numBone,
//   bones[numBone], weights[numBone] } else SetOffSet(GetfTell() + dwSize).
bool ReadVertexInfluence(ep7byte::Stream& s, EP7VertexInfluence& out) {
    uint32_t version = 0;
    uint32_t blockSize = 0;
    if (!s.ReadU32(version) || !s.ReadU32(blockSize)) return false;

    if (version != kVertexInfluenceVersion) {
        // Original behaviour: skip the unknown block.
        out.valid = false;
        return s.Skip(blockSize);
    }

    if (!s.ReadU32(out.index)) return false;
    if (!s.ReadF32(out.position[0]) || !s.ReadF32(out.position[1]) || !s.ReadF32(out.position[2])) return false;
    if (!s.ReadF32(out.normal[0]) || !s.ReadF32(out.normal[1]) || !s.ReadF32(out.normal[2])) return false;

    uint32_t boneCount = 0;
    if (!s.ReadU32(boneCount)) return false;

    // SetBoneNum() asserts m_dwNumBone <= MAX_BONE; COL_ERR passes through.
    if (boneCount != EP7VertexInfluence::kColErr && boneCount > EP7VertexInfluence::kMaxBone) {
        s.Fail("SVERTEXINFLU bone count exceeds MAX_BONE (6)");
        return false;
    }
    out.boneCount = boneCount;

    if (boneCount > 0 && boneCount != EP7VertexInfluence::kColErr) {
        for (uint32_t i = 0; i < boneCount; ++i) {
            if (!s.ReadU32(out.bones[i])) return false;
        }
        for (uint32_t i = 0; i < boneCount; ++i) {
            if (!s.ReadF32(out.weights[i])) return false;
        }
    }
    out.valid = true;
    return true;
}

// 0x0108+ writer layout (EP7SkinPiece.h documents the schema and the two complete
// authentic samples it was verified against).  Differences from the legacy flow:
//   - no EMPIECECHAR piece type and no weaponWhereBack on disk,
//   - string references may be empty (length 0),
//   - SMATERIAL_PIECE VERSION 0x0101 stores three texture slots + one DWORD,
//   - effects are self-describing blocks (TypeID, version, size) that are skipped,
//   - an extra DWORD follows m_dwFlag.
EP7SkinPieceInfo ParseNewLayout(ep7byte::Stream& s, uint32_t /*version*/, EP7SkinPieceInfo info) {
    if (!s.ReadU32(info.refCount)) {
        info.error = "truncated .cps ref count";
        return info;
    }

    if (!ReadLenientString(s, info.xFileName, "mesh path")) {
        info.error = "invalid .cps mesh path";
        return info;
    }
    if (!ReadLenientString(s, info.skeletonFile, "skeleton path")) {
        info.error = "invalid .cps skeleton path";
        return info;
    }
    if (!ReadLenientString(s, info.meshName, "mesh name")) {
        info.error = "invalid .cps mesh name";
        return info;
    }
    info.hasPieceType = false;
    info.hasWeaponWhereBack = false;

    uint32_t materialCount = 0;
    if (!s.ReadU32(materialCount)) {
        info.error = "truncated .cps material count";
        return info;
    }
    if (materialCount > kMaxMaterials) {
        info.error = ".cps material count exceeds sanity limit";
        return info;
    }
    info.materials.reserve(materialCount);
    for (uint32_t i = 0; i < materialCount; ++i) {
        EP7MaterialPiece mat;
        uint32_t matVersion = 0;
        uint32_t matBlock = 0;
        if (!s.ReadU32(matVersion) || !s.ReadU32(matBlock)) {
            info.error = "truncated material block header";
            return info;
        }
        if (matVersion == EP7MaterialPiece::kVersion101) {
            // Three length-prefixed texture slots.  In both authentic samples the
            // slot lengths sum EXACTLY to dwBLOCK; enforce that so a malformed
            // block cannot desynchronise the stream.
            std::string* slots[3] = {&mat.texture, &mat.textureSlot2, &mat.textureSlot3};
            // The original reads the slots purely by structure and NEVER validates
            // them against dwBLOCK (that DWORD only backs the unknown-version skip
            // path); CI showed 214 authentic files violating the exact-sum
            // relation, so no such check here.
            for (int slot = 0; slot < 3; ++slot) {
                uint32_t len = 0;
                if (!s.ReadU32(len)) {
                    info.error = "truncated material texture length";
                    return info;
                }
                // Original behaviour: consume EXACTLY the declared length with no
                // validation (CI showed 214 authentic files declaring slot strings
                // longer than any real path).  Only an abuse bound is imposed.
                if (len > kMaxHugeString) {
                    info.error = "material texture name exceeds sanity limit";
                    return info;
                }
                std::string& slotStr = *slots[slot];
                if (len > 0 && !s.ReadFixedString(len, slotStr)) {
                    info.error = "truncated material texture name";
                    return info;
                }
                if (slotStr.size() > kMaxPathString) {
                    // Longer than any real path: keep the printable prefix for the
                    // engine surface; the stream stays aligned either way.
                    std::string trimmed;
                    for (char c : slotStr) {
                        const auto uc = static_cast<unsigned char>(c);
                        if (c == '\0' || uc < 0x20 || uc >= 0x7F) break;
                        if (trimmed.size() >= kMaxPathString) break;
                        trimmed.push_back(c);
                    }
                    slotStr.swap(trimmed);
                }
            }
            if (!s.ReadU32(mat.tailDword)) {
                info.error = "truncated material tail dword";
                return info;
            }
            mat.hasTailDword = true;
            // The engine consumes the first non-empty slot (the authentic sample
            // carries its diffuse texture in the third slot).
        } else if (matVersion == EP7MaterialPiece::kVersion) {
            uint32_t texLen = 0;
            if (!s.ReadU32(texLen)) {
                info.error = "truncated material texture length";
                return info;
            }
            if (texLen > kMaxPathString) {
                info.error = "material texture name exceeds sanity limit";
                return info;
            }
            if (texLen > 0 && !s.ReadFixedString(texLen, mat.texture)) {
                info.error = "truncated material texture name";
                return info;
            }
            if (!s.ReadU32(mat.flags) || !s.ReadU32(mat.zBias)) {
                info.error = "truncated material flags";
                return info;
            }
            mat.zBiasScaled = static_cast<float>(mat.zBias) * 0.00001f;
        } else {
            // Original behaviour: skip the unknown block by its declared size.
            if (!s.Skip(matBlock)) {
                info.error = "material skip past end of buffer";
                return info;
            }
        }
        // Engine-facing texture: first non-empty slot.
        if (mat.texture.empty()) {
            if (!mat.textureSlot2.empty()) {
                mat.texture = mat.textureSlot2;
            } else if (!mat.textureSlot3.empty()) {
                mat.texture = mat.textureSlot3;
            }
        }
        info.materials.push_back(std::move(mat));
    }

    uint32_t traceCount = 0;
    if (!s.ReadU32(traceCount)) {
        info.error = "truncated trace count";
        return info;
    }
    if (traceCount > kMaxTraces) {
        info.error = "trace count exceeds sanity limit";
        return info;
    }
    info.traces.reserve(traceCount);
    for (uint32_t i = 0; i < traceCount; ++i) {
        EP7TracePoint trace;
        if (!ReadLenientString(s, trace.name, "trace name")) {
            info.error = "truncated trace name";
            return info;
        }
        if (!ReadVertexInfluence(s, trace.influence)) {
            info.error = "truncated trace vertex influence";
            return info;
        }
        info.traces.push_back(std::move(trace));
    }

    if (!s.ReadU32(info.effectCount)) {
        info.error = "truncated effect count";
        return info;
    }
    if (info.effectCount > kMaxEffects) {
        info.error = "effect count exceeds sanity limit";
        return info;
    }
    info.effectsPresent = (info.effectCount != 0);
    for (uint32_t i = 0; i < info.effectCount; ++i) {
        // Self-describing effect block: TypeID, version, byte size, payload
        // (verified against the authentic 0x0108 sample).  Best-effort exactly
        // like the original: a failed effect is deleted and the loop continues;
        // the piece still loads with its metadata complete.  An overrun ends the
        // section (the writer for these versions is not in the source snapshot,
        // so the remainder is left unread rather than guessed).  Effects are
        // cosmetic DxEffChar attachments; mesh/materials/traces above are the
        // load-bearing data.
        uint32_t typeID = 0;
        uint32_t effVersion = 0;
        uint32_t effSize = 0;
        if (!s.ReadU32(typeID) || !s.ReadU32(effVersion) || !s.ReadU32(effSize)) {
            info.effectsIncomplete = true;
            break;
        }
        if (!s.Skip(effSize)) {
            info.effectsIncomplete = true;
            break;
        }
        ++info.effectsParsed;
    }

    // flag + trailing dword follow only when the effect section ran to
    // completion; otherwise they stay part of the unparsed remainder.
    if (!info.effectsIncomplete) {
        if (!s.ReadU32(info.flag)) {
            info.error = "truncated piece flag";
            return info;
        }
        if (!s.ReadU32(info.tailValue)) {
            info.error = "truncated piece tail dword";
            return info;
        }
        info.hasTailValue = true;
    }

    info.valid = true;
    return info;
}

}  // namespace

EP7SkinPieceInfo EP7SkinPieceReader::ParseFromBytes(const std::vector<uint8_t>& bytes, bool compByteEncoded) {
    ep7byte::Stream stream;
    stream.Attach(bytes, compByteEncoded);

    // GLOGIC::openfile_basestream -> CSerialFile/CSerialMemory::OpenFile ->
    // ReadFileType(): the 128-byte file-type block and the version DWORD are consumed
    // before any payload byte is read. Strip them here so the caller can pass raw bytes.
    if (bytes.size() >= ep7byte::Stream::kHeaderSize) {
        std::string fileType;
        uint32_t fileId = 0;
        stream.ReadFileType(fileType, fileId);
    }
    return Parse(stream);
}

EP7SkinPieceInfo EP7SkinPieceReader::Parse(ep7byte::Stream& s) {
    EP7SkinPieceInfo info;

    if (!s.IsAttached()) {
        info.error = "empty .cps buffer";
        return info;
    }

    uint32_t version = 0;
    if (!s.ReadU32(version)) {
        info.error = "truncated .cps version";
        return info;
    }
    info.fileVersion = version;

    // Every branch DxSkinPiece::LoadPiece implements in the available source snapshot
    // (0x0101..0x0107), plus the new-writer layouts observed in authentic EP7 packs
    // (0x0108/0x0109/0x0110/0x0116).  Anything else is rejected.
    const bool known = (version == EP7SkinPieceReader::kVersion107 ||
                        version == EP7SkinPieceReader::kVersion106 ||
                        version == EP7SkinPieceReader::kVersion105 ||
                        version == EP7SkinPieceReader::kVersion104 ||
                        version == EP7SkinPieceReader::kVersion103 ||
                        version == EP7SkinPieceReader::kVersion102 ||
                        version == EP7SkinPieceReader::kVersion101);
    const bool newLayout = (version == EP7SkinPieceReader::kVersion108 ||
                            version == EP7SkinPieceReader::kVersion109 ||
                            version == EP7SkinPieceReader::kVersion110 ||
                            version == EP7SkinPieceReader::kVersion116);
    if (!known && !newLayout) {
        info.error = "unsupported .cps version (expected 0x0101..0x0116)";
        return info;
    }

    if (newLayout) {
        return ParseNewLayout(s, version, std::move(info));
    }

    // Layout switches, each taken directly from the version's branch in LoadPiece.
    const bool hasMaterials = (version >= EP7SkinPieceReader::kVersion104);   // 0x0103 has none
    const bool hasTraceNames = (version >= EP7SkinPieceReader::kVersion103);  // 0x0101/0x0102 use fixed slots
    const bool hasTrailingFlag = (version >= EP7SkinPieceReader::kVersion105);  // 0x0104 ends after effects
    const uint32_t legacySlots = (version == EP7SkinPieceReader::kVersion102)
                                     ? EP7SkinPieceReader::kLegacyTraceSlots102
                                 : (version == EP7SkinPieceReader::kVersion101)
                                     ? EP7SkinPieceReader::kLegacyTraceSlots101
                                     : 0;

    if (!s.ReadU32(info.refCount)) {
        info.error = "truncated .cps ref count";
        return info;
    }

    if (!ReadPathString(s, info.xFileName, "mesh path")) {
        info.error = "invalid .cps mesh path";
        return info;
    }
    if (!ReadPathString(s, info.skeletonFile, "skeleton path")) {
        info.error = "invalid .cps skeleton path";
        return info;
    }

    // 0x0106/0x0107 write weaponWhereBack right after the piece type; older versions do not.
    const bool hasWeaponSlot = (version >= kVersion106);

    uint32_t rawType = 0;
    if (!s.ReadU32(rawType)) {
        info.error = "truncated .cps piece type";
        return info;
    }
    if (rawType >= static_cast<uint32_t>(EP7PieceType::Size)) {
        info.error = ".cps piece type out of range";
        return info;
    }
    info.pieceType = static_cast<EP7PieceType>(rawType);

    if (hasWeaponSlot) {
        uint32_t slot = 0;
        if (!s.ReadU32(slot)) {
            info.error = "truncated .cps weapon slot";
            return info;
        }
        // EMPEACE_WEAPON_SIZE == 3; the original casts without checking.
        if (slot >= 3) {
            info.error = ".cps weapon-back slot out of range";
            return info;
        }
        info.weaponWhereBack = static_cast<EP7WeaponBackSlot>(slot);
        info.hasWeaponWhereBack = true;
    }

    if (!ReadPathString(s, info.meshName, "mesh name")) {
        info.error = "invalid .cps mesh name";
        return info;
    }

    uint32_t materialCount = 0;
    if (hasMaterials) {
        if (!s.ReadU32(materialCount)) {
            info.error = "truncated .cps material count";
            return info;
        }
    }
    if (materialCount > kMaxMaterials) {
        info.error = ".cps material count exceeds sanity limit";
        return info;
    }
    info.materials.reserve(materialCount);
    for (uint32_t i = 0; i < materialCount; ++i) {
        EP7MaterialPiece mat;
        uint32_t matVersion = 0;
        uint32_t matBlock = 0;
        // SMATERIAL_PIECE::LoadFile reads both header DWORDs unconditionally:
        //     SFile >> dwVERSION;  SFile >> dwBLOCKSIZE;
        // dwBLOCKSIZE is the byte count of the record body that follows, back-patched by
        // CSerialFile::EndBlock() (SaveFile wraps the body in BeginBlock/EndBlock).
        if (!s.ReadU32(matVersion) || !s.ReadU32(matBlock)) {
            info.error = "truncated material block header";
            return info;
        }
        if (matVersion != EP7MaterialPiece::kVersion) {
            // Original: SFile.SetOffSet(SFile.GetfTell() + dwBLOCKSIZE).
            if (!s.Skip(matBlock)) {
                info.error = "material skip past end of buffer";
                return info;
            }
            continue;
        }
        uint32_t texLen = 0;
        if (!s.ReadU32(texLen)) {
            info.error = "truncated material texture length";
            return info;
        }
        if (texLen > kMaxPathString) {
            info.error = "material texture name exceeds sanity limit";
            return info;
        }
        if (texLen > 0) {
            if (!s.ReadFixedString(texLen, mat.texture)) {
                info.error = "truncated material texture name";
                return info;
            }
        }
        if (!s.ReadU32(mat.flags) || !s.ReadU32(mat.zBias)) {
            info.error = "truncated material flags";
            return info;
        }
        // SMATERIAL_PIECE::LoadFile: m_fZBias = (float)m_dwZBias * 0.00001f
        mat.zBiasScaled = static_cast<float>(mat.zBias) * 0.00001f;
        info.materials.push_back(std::move(mat));
    }

    if (hasTraceNames) {
        // 0x0103-0x0107: DWORD count, then `count` x (length-prefixed name, SVERTEXINFLU).
        uint32_t traceCount = 0;
        if (!s.ReadU32(traceCount)) {
            info.error = "truncated trace count";
            return info;
        }
        if (traceCount > kMaxTraces) {
            info.error = "trace count exceeds sanity limit";
            return info;
        }
        info.traces.reserve(traceCount);
        for (uint32_t i = 0; i < traceCount; ++i) {
            EP7TracePoint trace;
            if (!s.ReadString(trace.name, kMaxPathString)) {
                info.error = "truncated trace name";
                return info;
            }
            if (!ReadVertexInfluence(s, trace.influence)) {
                info.error = "truncated trace vertex influence";
                return info;
            }
            info.traces.push_back(std::move(trace));
        }
    } else {
        // 0x0101/0x0102: LoadPiece reads a FIXED array -- 8 slots for 0x0101, 10 for 0x0102
        // (DxSkinPieceContainer.cpp:891 / :815).  There is no count and no name on disk.
        // Only slots 0..3 are ever turned into trace points, named from the hard-coded
        // STRACE_IMAGE01/02/11/12 macros, and only when m_dwIndex != COL_ERR (:896-904).
        // The remaining slots are still read so the stream stays aligned.
        static const char* const kSlotNames[EP7SkinPieceReader::kLegacyTraceNames] = {
            "IMAGE01", "IMAGE02", "IMAGE11", "IMAGE12"};
        EP7VertexInfluence slots[EP7SkinPieceReader::kLegacyTraceSlots102];
        for (uint32_t i = 0; i < legacySlots; ++i) {
            if (!ReadVertexInfluence(s, slots[i])) {
                info.error = "truncated trace vertex influence";
                return info;
            }
        }
        for (uint32_t i = 0; i < EP7SkinPieceReader::kLegacyTraceNames; ++i) {
            if (i >= legacySlots) break;
            if (slots[i].index == EP7VertexInfluence::kColErr) continue;  // unset slot
            EP7TracePoint trace;
            trace.name = kSlotNames[i];
            trace.syntheticName = true;
            trace.influence = slots[i];
            info.traces.push_back(std::move(trace));
        }
    }

    // Effect list: the original constructs a DxEffChar per TypeID and lets the effect
    // read its own payload.  We cannot skip an unknown effect payload safely, so we
    // record the count and stop.  Data after this point (including m_dwFlag) is left
    // unparsed rather than guessed.
    uint32_t effectCount = 0;
    if (!s.ReadU32(effectCount)) {
        info.error = "truncated effect count";
        return info;
    }
    info.effectCount = effectCount;
    info.effectsPresent = (effectCount != 0);
    if (effectCount > kMaxEffects) {
        info.error = "effect count exceeds sanity limit";
        return info;
    }

    if (effectCount != 0) {
        // Stop here: payload not parsed. Piece metadata above is complete and verified.
        info.valid = true;
        return info;
    }

    // Only 0x0105 and newer store m_dwFlag.  0x0104 and every legacy version end right
    // after the effect list; their m_dwFlag stays at the constructor's 0 and is only ever
    // OR-ed with effect flags (DxSkinPieceContainer.cpp:703/774/850/925).
    if (hasTrailingFlag) {
        if (!s.ReadU32(info.flag)) {
            info.error = "truncated piece flag";
            return info;
        }
    }

    info.valid = true;
    return info;
}

}  // namespace RANMobile
