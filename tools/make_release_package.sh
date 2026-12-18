#!/usr/bin/env bash
# make_release_package.sh — แพ็ก repo RAN EP7 เป็นชุดไฟล์แยกฝั่ง Client / Server / SDK / Tools / Mobile / Docs
#
# วิธีใช้:  bash tools/make_release_package.sh [OUT_DIR]
# ผลลัพธ์: OUT_DIR (ค่าเริ่มต้น dist) ประกอบด้วย
#   RAN-EP7-PART0_START-HERE.zip ... PART6_DOCS-REPORTS.zip
#   SHA256SUMS.txt, PACKAGE_MANIFEST.csv
#
# หมายเหตุ: ทุก PART แตกไฟล์รวมกันในโฟลเดอร์เดียว = ได้โครงสร้างเดิมของ repo
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="$(realpath -m "${1:-$ROOT/dist}")"
STAMP="$(date +%Y-%m-%d)"
cd "$ROOT"

mkdir -p "$OUT"
rm -f "$OUT"/RAN-EP7-PART*.zip "$OUT"/SHA256SUMS.txt "$OUT"/PACKAGE_MANIFEST.csv

# ไฟล์ขยะของ Visual Studio / build ที่ไม่ต้องใส่ชุดแจก
EXCLUDES=(-x '*.aps' -x '*.user' -x '*.suo' -x '*.ncb' -x '*.sdf' -x '*.log' -x '*.obj' -x '*.pdb' -x '*.ilk' -x '*/.git/*' -x '*.DS_Store')

# --- นิยาม PART -------------------------------------------------------------
SERVERS=(LoginServer SessionServer AgentServer FieldServer GameServer BoardServer \
         ServerController ServerManager ServerMessanger ReportFiles netserverLib minLib BugTrapServer)
SERVER_SHARED=(=Library =DaumCrypt =ShimInclude =DLL res)

CLIENT_CORE=(enginelib EngineUILib EngineSoundLib Vorbislib SoundSourceManager netclientLib \
             RanFileSystem RanClientLib RanClientUILib GLogicText NpcAction MMPC Basic MfcExLib Emulator)
CLIENT_TOOLS=(AutoPatchMan PatchPrimeMan MinWebLauncher RanOnlienInstaller VersionManager VerMan TexEncrypt xskinexp superpad)

SDK=(=boost =MAX4.2SDK =MAX5.1SDK =MAX6.0SDK =MAX7.0SDK =MAX8.0SDK =DX_Lib =ZLIB =TbbLib \
     LegacyInclude LegacyDX_Include)

BUILD_TOOLS=(Smtm.sln Smtm2022.sln Smtm.vssscc Directory.Build.props tools .github docs =documents \
             BugTrap ErrorReport XCrashReport CrashExplorer build_server.bat build_client.bat)

DOCS=(ARCHITECTURE.md ARTIFACT_MANIFEST.md ASSET_MANIFEST.json BLOCKED_DEPENDENCY_REPORT.md BUILD_STATUS.md \
      BUILD_TEST_REPORT.md CONTINUOUS_DEV_REPORT.md DATA_FORMAT_MAP.md DATA_VALIDATION_REPORT.md \
      ENGINE_RUNTIME_REPORT.md EP7_SERVER_COMPATIBILITY_REPORT.md FINAL_PREPARATION_REPORT.md \
      FINAL_PROJECT_AUDIT.md FINAL_READINESS_REPORT.md FONT_RENDERING_REPORT.md \
      GAME_DATA_COMPATIBILITY_REPORT.md LIVE_SERVER_TEST_GUIDE.md LOGIN_IMPLEMENTATION_REPORT.md \
      MISSING_FILES.md MOBILE_HANDOFF_REPORT.md MOBILE_MOVEMENT_REPORT.md MOBILE_RELEASE_CHECKLIST.md \
      MOBILE_UI_REPORT.md NETWORK_LOGIN_REPORT.md ORIGINAL_DRIVE_IMPORT_REPORT.md ORIGINAL_RELEASE_MANIFEST.md \
      ORIGINAL_SOURCE_RECOVERY_REPORT.md PHASE2_REPORT.md PHASE_12_REPORT.md PHASE_12_TO_21_REPORT.md \
      PHASE_22_TO_31_REPORT.md PHASE_2_TO_11_REPORT.md PHASE_2_TO_11_REVALIDATION.md PHASE_32_TO_41_REPORT.md \
      PROJECT_STATE.md PROJECT_STATUS.md README.md RELEASE_BUILD_REPORT.md ROADMAP.md \
      RUNTIME_INTEGRATION_REPORT.md SERVER_BUILD_STATUS.md SERVER_MISSING_FILES.md SERVER_REQUIREMENTS.md \
      SERVER_SOURCE_MANIFEST.csv SOURCE_ASSET_INVENTORY.md SOURCE_MANIFEST.csv SOURCE_REPORT.md \
      STEP_PROGRESS.md TEST_REPORT.md ANDROID_DEVICE_TEST_GUIDE.md ANDROID_ENVIRONMENT_REPORT.md \
      ANDROID_INPUT_REPORT.md ANDROID_NATIVE_INTEGRATION_REPORT.md)

filter_existing() { local p; for p in "$@"; do [ -e "$p" ] && printf '%s\n' "$p"; done; }

zip_part() {
  local name="$1"; shift
  local -a items
  mapfile -t items < <(filter_existing "$@")
  if [ ${#items[@]} -eq 0 ]; then echo "skip $name (no files)"; return; fi
  echo "==> $name (${#items[@]} entries)"
  zip -r -q -9 "$OUT/$name.zip" "${items[@]}" "${EXCLUDES[@]}"
  printf '  %s\n' "$(du -h "$OUT/$name.zip" | cut -f1)"
}

# --- PART0: เอกสาร -----------------------------------------------------------------
echo "==> PART0 docs"
STAGE="$OUT/.stage/00_START_HERE"
rm -rf "$OUT/.stage"; mkdir -p "$STAGE"
cp package_docs/*.md "$STAGE"/
# manifest CSV + inventory ของ exe/dll (สร้างสดจากไฟล์จริง)
{
  echo "path,part,category,size_bytes"
  for d in "${SERVERS[@]}"; do find "$d" -type f 2>/dev/null | sed "s|^|$d|" >/dev/null; done
  while IFS= read -r f; do
    part="OTHER"; cat="อื่น ๆ"
    case "$f" in
      LoginServer/*|SessionServer/*|AgentServer/*|FieldServer/*|GameServer/*|BoardServer/*|ServerController/*|ServerManager/*|ServerMessanger/*|ReportFiles/*|netserverLib/*|minLib/*|BugTrapServer/*|=Library/*|=DaumCrypt/*|=ShimInclude/*|=DLL/*|res/*)
        part="PART1"; cat="SERVER" ;;
      enginelib/*|EngineUILib/*|EngineSoundLib/*|Vorbislib/*|SoundSourceManager/*|netclientLib/*|RanFileSystem/*|RanClientLib/*|RanClientUILib/*|GLogicText/*|NpcAction/*|MMPC/*|Basic/*|MfcExLib/*|Emulator/*|AutoPatchMan/*|PatchPrimeMan/*|MinWebLauncher/*|RanOnlienInstaller/*|VersionManager/*|VerMan/*|TexEncrypt/*|xskinexp/*|superpad/*)
        part="PART2"; cat="CLIENT" ;;
      =boost/*|=MAX*|=DX_Lib/*|=ZLIB/*|=TbbLib/*|LegacyInclude/*|LegacyDX_Include/*)
        part="PART3"; cat="SDK" ;;
      RANMobile/*)
        part="PART5"; cat="MOBILE" ;;
      *.md|*.csv|*.json)
        part="PART6"; cat="DOCS" ;;
      *)
        part="PART4"; cat="BUILD/TOOLS" ;;
    esac
    printf '%s,%s,%s,%s\n' "$f" "$part" "$cat" "$(stat -c %s "$f")"
  done < <(git ls-files)
} > "$STAGE/PACKAGE_MANIFEST.csv"

{
  echo "# EXE / DLL inventory — RAN EP7 ($STAMP)"
  echo "# type,size_bytes,sha256,path"
  while IFS= read -r f; do
    printf '%s,%s,%s,%s\n' "${f##*.}" "$(stat -c %s "$f")" "$(sha256sum "$f" | cut -d' ' -f1)" "$f"
  done < <(find . -not -path './.git/*' -not -path './dist/*' \( -iname '*.exe' -o -iname '*.dll' \) | sort)
} > "$STAGE/05_EXE_DLL_INVENTORY.csv"

# ไฟล์ EXE/DLL ที่มีอยู่จริง (แนบไปกับ PART0 เพื่อให้เห็นของจริง)
if [ -d "$ROOT/bin_release" ]; then
  mkdir -p "$STAGE/bin_release"
  cp -r "$ROOT/bin_release/." "$STAGE/bin_release/" 2>/dev/null || true
fi

( cd "$OUT/.stage" && zip -r -q -9 "$OUT/RAN-EP7-PART0_START-HERE.zip" 00_START_HERE )
echo "  $(du -h "$OUT/RAN-EP7-PART0_START-HERE.zip" | cut -f1)"

# --- PART1..PART6 -----------------------------------------------------------------
zip_part "RAN-EP7-PART1_SERVER-SOURCE"  "${SERVERS[@]}" "${SERVER_SHARED[@]}"
zip_part "RAN-EP7-PART2_CLIENT-SOURCE"  "${CLIENT_CORE[@]}" "${CLIENT_TOOLS[@]}"
zip_part "RAN-EP7-PART3_SDK-THIRD-PARTY" "${SDK[@]}"
zip_part "RAN-EP7-PART4_TOOLS-BUILD"    "${BUILD_TOOLS[@]}"
zip_part "RAN-EP7-PART5_MOBILE-ANDROID" RANMobile
zip_part "RAN-EP7-PART6_DOCS-REPORTS"   "${DOCS[@]}"

# --- PART7: EXE/DLL ที่มีอยู่ในรีโป --------------------------------------------------
echo "==> PART7 exe/dll"
rm -rf "$OUT/.p7"; mkdir -p "$OUT/.p7/07_EXE_DLL_WIN32"
while IFS= read -r f; do
  mkdir -p "$OUT/.p7/07_EXE_DLL_WIN32/$(dirname "$f")"
  cp "$f" "$OUT/.p7/07_EXE_DLL_WIN32/$f"
done < <(git ls-files | grep -iE '\.(exe|dll)$')
[ -f package_docs/05_EXE_INVENTORY_TH.md ] && cp package_docs/05_EXE_INVENTORY_TH.md "$OUT/.p7/07_EXE_DLL_WIN32/README_EXE_TH.md"
[ -f "$STAGE/05_EXE_DLL_INVENTORY.csv" ] && cp "$STAGE/05_EXE_DLL_INVENTORY.csv" "$OUT/.p7/07_EXE_DLL_WIN32/"
( cd "$OUT/.p7" && zip -r -q -9 "$OUT/RAN-EP7-PART7_EXE-TOOLS-WIN32.zip" 07_EXE_DLL_WIN32 )
echo "  $(du -h "$OUT/RAN-EP7-PART7_EXE-TOOLS-WIN32.zip" | cut -f1)"
rm -rf "$OUT/.p7"

# --- checksum ---------------------------------------------------------------------
( cd "$OUT" && sha256sum RAN-EP7-PART*.zip > SHA256SUMS.txt )
cp "$OUT/SHA256SUMS.txt" "$STAGE/SHA256SUMS.txt" 2>/dev/null || true
rm -rf "$OUT/.stage"

echo
echo "=== DONE ==="
ls -lh "$OUT"/RAN-EP7-PART*.zip "$OUT"/SHA256SUMS.txt
echo
echo "ขนาดรวม: $(du -sh "$OUT" | cut -f1)"
