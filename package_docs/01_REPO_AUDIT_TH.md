# รายงานตรวจสอบความสมบูรณ์ของรีโป (REPO COMPLETENESS AUDIT)

- Repository: `famoh01/ran-online-ep7`
- Branch ที่ตรวจ: `arena/abf5563f-ran-online-ep7` (ต่อจาก `main` commit `47f3c6d`)
- วันที่ตรวจ: 2026-12-18
- วิธีตรวจ: `git ls-files`, `find`, นับไฟล์ตามชนิด, ตรวจ `.vcxproj`/`.sln`, ตรวจไฟล์ข้อมูลเกม/ฐานข้อมูล/ไบนารี

---

## 1. ภาพรวมตัวเลข

| รายการ | ค่า |
|---|---|
| ไฟล์ที่ track ใน Git | **9,983 ไฟล์** |
| ขนาดรวม (.git ไม่นับ) | **~223 MB** |
| Solution | `Smtm.sln` (31 โปรเจกต์), `Smtm2022.sln` (31 โปรเจกต์, ใช้กับ VS2022) |
| โปรเจกต์ `.vcxproj` | **40 โปรเจกต์** |
| ไฟล์ C/C++ | `.h` 3,813 / `.hpp` 3,551 (ส่วนใหญ่เป็น Boost) / `.cpp` 1,382 |
| ไลบรารี `.lib` | 243 |
| `.exe` | **10** (เป็นเครื่องมือ ไม่ใช่ตัวเกม/เซิร์ฟเวอร์) |
| `.dll` | **15** |
| Workflow CI | 6 (`build.yml`, `build-exe-win32.yml`, `build-ranmobile-android.yml`, `build-ep7-windows-server.yml`, `original-asset-import.yml`, `phase1-complete-files-audit.yml`) |

---

## 2. ซอร์สโค้ด — ครบหรือไม่

### 2.1 ฝั่ง SERVER (✅ ครบตามโครง EP7)

| โปรเจกต์ | ไฟล์ | ขนาด | หน้าที่ |
|---|---|---|---|
| `LoginServer` | 21 | 205 KB | ล็อกอิน/ตรวจบัญชี (Login_2 packet) |
| `SessionServer` | 15 | 172 KB | คุม session/ heartbeat |
| `AgentServer` | 21 | 197 KB | ตัวกลางระหว่าง Login/Session กับ Field (Agent) |
| `FieldServer` | 15 | 152 KB | ดูแลแมพ/ผู้เล่นในสนาม (ตัวหลักของเกม) |
| `GameServer` | 13 | 184 KB | รวมลอจิกเกมฝั่งเซิร์ฟเวอร์ |
| `BoardServer` | 12 | 148 KB | กระดานข่าว/ประกาศในเกม |
| `ServerController` | — | 65 KB | ตัวคุมการเปิด/ปิดเซิร์ฟเวอร์ |
| `ServerManager` | — | 925 KB | ตัวจัดการ/มอนิเตอร์เซิร์ฟเวอร์ |
| `ServerMessanger` | — | 164 KB | Messaging ระหว่างเซิร์ฟเวอร์ |
| `netserverLib` | 146 | 2.2 MB | ไลบรารี Network (IOCP) ของฝั่งเซิร์ฟเวอร์ |
| `minLib` | 15 | 88 KB | ไลบรารีพื้นฐาน (thread/socket/util) |
| `ReportFiles` | — | 65 KB | ตัวรายงาน/สถิติ |
| `BugTrapServer` + `BugTrap`/`XCrashReport`/`ErrorReport`/`CrashExplorer` | — | ~20 MB | ระบบเก็บ crash report |

**สรุป:** ครบ — มีทั้ง `.h/.cpp`, `.vcxproj`, `.rc`, `.ico` ครบทุกโปรเจกต์

### 2.2 ฝั่ง CLIENT (✅ ครบตามโครง EP7)

| โปรเจกต์ | ไฟล์ | ขนาด | หน้าที่ |
|---|---|---|---|
| `enginelib` | 731 | 9.8 MB | Render/Mesh/Sound/Input (DirectX 9) |
| `EngineUILib` | 95 | 708 KB | UI Engine |
| `EngineSoundLib` | — | 208 KB | เสียง (OGG/Vorbis) |
| `Vorbislib` | — | 2.6 MB | ตัวถอดรหัสเสียง OGG |
| `SoundSourceManager` | — | 216 KB | จัดการแหล่งเสียง |
| `netclientLib` | 39 | 712 KB | Network ฝั่งไคลเอนต์ (packet ตรงกับ netserverLib) |
| `RanClientLib` | 265 | 5.9 MB | ลอจิกเกมฝั่งไคลเอนต์ (ตัว/มอน/ไอเทม/สกิล/เควส) |
| `RanClientUILib` | 467 | 3.6 MB | หน้าจอ UI ในเกมทั้งหมด |
| `RanFileSystem` | — | 200 KB | ระบบไฟล์/แพ็กข้อมูล |
| `GLogicText` | — | 380 KB | ข้อความ/ฟอนต์ |
| `NpcAction`, `MMPC`, `Basic`, `MfcExLib` | — | ~1 MB | โมดูลเสริมของไคลเอนต์ |

### 2.3 โปรเจกต์ที่สร้างไฟล์ `.exe` ฝั่งไคลเอนต์

โปรเจกต์ที่ build เป็นตัวเกมหลักคือ **`Basic`** (`Basic.vcxproj`, configuration `Release|Win32`)
โดยมีการ include `RanClientLib`, `enginelib`, `EngineUILib`, `netclientLib`, `MfcExLib` ครบ
ผลลัพธ์คือ `Basic.exe` → เอาไปเปลี่ยนชื่อเป็นชื่อที่ตัวแพตช์/launcher เรียกใช้ (เช่น `RanClient.exe`) ได้

> หมายเหตุ: ในซอร์สที่แชร์กันของ EP7 ตัวไคลเอนต์จะชื่อโปรเจกต์ว่า `Basic` ไม่ใช่ `RanClient`
> ถ้าดูจากชื่อโฟลเดอร์อย่างเดียวจะเข้าใจว่าขาดโปรเจกต์ไคลเอนต์ — ที่จริงมีอยู่

### 2.4 LAUNCHER / PATCH / INSTALLER (✅ ครบ)

`AutoPatchMan`, `PatchPrimeMan`, `MinWebLauncher`, `RanOnlienInstaller`, `VersionManager`, `VerMan`, `TexEncrypt`, `xskinexp`, `superpad`, `Emulator`

### 2.5 MOBILE (✅ มีซอร์สครบโครง)

`RANMobile/` — Engine (Renderer GLES3, Touch, Camera, Network/EP7Protocol), Client (Login, Character, Combat, Inventory, Quest, Map, Chat), UI (Login, HUD, Joystick, Skill), Data (Importer/Converter/Loader/Validator), Android (Gradle + CMake + native_bridge), Tests
→ APK ต้อง build บน Android NDK (workflow `build-ranmobile-android.yml` มี artifact `ranmobile-android-packages`)

---

## 3. SDK / ไลบรารีภายนอก (✅ ครบ)

| โฟลเดอร์ | ขนาด | ใช้กับ |
|---|---|---|
| `=boost` | 61 MB | โปรเจกต์ที่ใช้ boost (regex/serialization) |
| `=MAX4.2SDK` … `=MAX8.0SDK` | 7.9–12 MB ต่อชุด | SDK ระบบต่าง ๆ ของ EP7 (CShell/ไฟล์ MAX) |
| `=DX_Lib` (`x86`, `x64`) | 14 MB | DirectX 9 `.lib` |
| `=Library` | 1.9 MB | `ggauth.dll`, `ggsrvdll.dll`, `zlib1.dll`, `FCI/FDI`, `lzo2`, `vorbisfile` ฯลฯ |
| `=ZLIB` | 544 KB | zlib/unzip |
| `=TbbLib` | 1.7 MB | Intel TBB (`tbb.dll`, `tbbmalloc.dll`) |
| `LegacyInclude` / `LegacyDX_Include` / `=ShimInclude` | ~3.8 MB | header เก่า (`strsafe.h`, `hash_map` shim) ให้คอมไพล์บน VS2022 ได้ |
| `=DaumCrypt` | 16 KB | ตัวเข้ารหัสบัญชี (Daum) |
| `=DLL` | 700 KB | `MAKECAB.EXE`, `EXTRACT.EXE`, `CABINET.DLL`, `ntwdblib.DLL` (SQL Server client เก่า) |

---

## 4. ของที่ "มีซอร์สแต่ไม่มีไฟล์ข้อมูล" (❌ ต้องโหลดเพิ่ม)

รีโปนี้เก็บ **เฉพาะโค้ด** ไม่ได้เก็บข้อมูลเกมจำนวนมาก ตรวจแล้วไม่พบไฟล์เหล่านี้เลย:

| ประเภทข้อมูล | นามสกุล | พบในรีโป |
|---|---|---|
| แมพ | `.wld`, `.lev`, `mapslist.mst` | ❌ 0 ไฟล์ |
| โมเดล/ตัวละคร | `.chf`, `.cps`, `.x`, `.mxf`, `.skt` | ❌ 0 ไฟล์ |
| เท็กซ์เจอร์ | `.dds`, `.tga`, `.mtf` | ❌ 0 ไฟล์ |
| มอนสเตอร์/NPC | `crow.mnsf`, `.ntk`, `.crowsale` | ❌ 0 ไฟล์ |
| ไอเทม/สกิล/เควส | `item.isf`, `skill.ssf`, `.qst`, `quest.lst` | ❌ 0 ไฟล์ |
| เอฟเฟกต์ | `.egp` | ❌ 0 ไฟล์ |
| เสียง | `.wav`, `.ogg` | ❌ 0 ไฟล์ |
| ฐานข้อมูล | `.bak`, `.mdf`, `.sql` | ❌ 0 ไฟล์ |
| Config เซิร์ฟเวอร์ | `.cfg`, `.ini` (ของ Login/Agent/Field/Session) | ❌ มีแต่ของเครื่องมือ (BugTrap/CrashExplorer) |

**ที่มาแทน:** GitHub Release `ran-ep7-full-v1` ของรีโปนี้

| Asset | ขนาด |
|---|---|
| `RAN-EP7-Client-TH.zip.part00` | 1,572,864,000 bytes (~1.5 GB) |
| `RAN-EP7-Client-TH.zip.part01` | 1,010,562,339 bytes (~0.94 GB) |
| `RAN-EP7-ServerDBTools.zip` | 49,791,515 bytes (~47 MB) |
| `RAN-EP7-ThaiPack-FamHawaii.zip` | 1,359,185 bytes (~1.3 MB) |

วิธีรวมไฟล์ client: `copy /b RAN-EP7-Client-TH.zip.part00 + RAN-EP7-Client-TH.zip.part01 RAN-EP7-Client-TH.zip`
แล้วแตกไฟล์ จะได้ข้อมูลเกมครบ (แผนที่/โมเดล/ไอเทม/เควส/เสียง)

---

## 5. ไฟล์ `.exe` ที่มีในรีโป (10 ไฟล์ — เป็นเครื่องมือทั้งหมด)

| ไฟล์ | ขนาด | ใช้ทำอะไร |
|---|---|---|
| `BugTrapServer/BugTrapSetup.exe` | 2.53 MB | ติดตั้ง/ตั้งค่า BugTrap (เก็บ crash report) |
| `=DLL/MAKECAB.EXE` | 152 KB | สร้างไฟล์ `.cab` สำหรับตัวแพตช์ |
| `=DLL/CABARC.EXE` | 114 KB | แตก/บีบ CAB |
| `=DLL/EXTRACT.EXE` | 101 KB | แตกไฟล์ CAB |
| `MinWebLauncher/CodeSign/signcode.exe` | 27 KB | เซ็นชื่อไฟล์ exe (Authenticode) |
| `MinWebLauncher/CodeSign/Makecert.exe` | 34 KB | สร้าง certificate |
| `MinWebLauncher/CodeSign/cert2spc.exe` | 10 KB | แปลง cert → spc |
| `MinWebLauncher/CodeSign/chktrust.exe` | 12 KB | ตรวจ trust |
| `MinWebLauncher/CodeSign/setreg.exe` | 56 KB | ลงทะเบียน DLL |
| `MinWebLauncher/CodeSign/CABARC.EXE` | 114 KB | แตก/บีบ CAB (ชุด CodeSign) |

> **ยังไม่มี** `LoginServer.exe`, `SessionServer.exe`, `AgentServer.exe`, `FieldServer.exe`, `GameServer.exe`, `RanClient.exe` ฯลฯ
> เพราะไม่มีไฟล์ไบนารีเหล่านี้ในรีโป (มีแต่ซอร์ส) → คอมไพล์ได้ตาม `02_BUILD_EXE_TH.md` หรือรับจาก workflow `Build EP7 Win32 EXE (collect binaries)` ที่จะ commit ผลลัพธ์ลง `bin_release/`

---

## 6. สรุปผลตรวจ (Verdict)

| คำถาม | คำตอบ |
|---|---|
| ซอร์สโค้ดครบไหม | **ครบ** ทั้ง Client/Server/Library/Launcher/Mobile (40 โปรเจกต์) |
| คอมไพล์ได้ทันทีไหม | **ได้** บน Windows + Visual Studio 2022 (Platform `Win32`) แต่ต้องมี DirectX SDK (June 2010) และ MFC |
| เล่นได้ทันทีไหม | **ไม่** ต้องมีข้อมูลเกม (Client-TH.zip) + ฐานข้อมูล MSSQL (ServerDBTools) + config เซิร์ฟเวอร์ |
| ไฟล์ .exe ตัวเกมมีไหม | **ไม่มี** — มีแต่ exe เครื่องมือ 10 ไฟล์ (สร้างเองได้ด้วย workflow ที่ให้มา) |
| ข้อมูลเกมหายไหม | **ไม่หาย** — อยู่ใน GitHub Release `ran-ep7-full-v1` (big files ไม่เก็บใน Git) |
