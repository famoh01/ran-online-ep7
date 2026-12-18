# RAN ONLINE EP7 — FAM HAWAII : อ่านก่อนติดตั้ง (START HERE)

ชุดไฟล์นี้คือ **Source Code RAN Online EP7 ครบชุด (Client + Server + Library + SDK + Mobile)**
ที่จัดหมวดใหม่ให้แยกฝั่งได้ชัดเจน พร้อมไฟล์ .exe/.dll ของเครื่องมือที่มีอยู่ในรีโป

- Repository: `https://github.com/famoh01/ran-online-ep7`
- Branch ที่จัดชุด: `arena/abf5563f-ran-online-ep7`
- วันที่จัดชุด: 2026-12-18
- จำนวนไฟล์ในรีโป: 9,983 ไฟล์ / ประมาณ 223 MB (ก่อนบีบอัด)
- จำนวน Project (`.vcxproj`): 40 โปรเจกต์

---

## 1. โครงสร้างชุดไฟล์ (6 PART)

| ไฟล์ ZIP | ใส่ Folder อะไร | ใช้ทำอะไร |
|---|---|---|
| `RAN-EP7-PART0_START-HERE.zip` | `00_START_HERE/` | เอกสารทั้งหมด: วิธีติดตั้ง, รายงานตรวจสอบ, manifest |
| `RAN-EP7-PART1_SERVER-SOURCE.zip` | Server: `LoginServer/ SessionServer/ AgentServer/ FieldServer/ GameServer/ BoardServer/ ServerController/ ServerManager/ ServerMessanger/ netserverLib/ minLib/ ReportFiles/ BugTrapServer/` + `=Library/ =DaumCrypt/ =ShimInclude/ =DLL/ res/` | ซอร์สฝั่งเซิร์ฟเวอร์ + ไลบรารีที่เซิร์ฟเวอร์ใช้ |
| `RAN-EP7-PART2_CLIENT-SOURCE.zip` | Client: `RanClientLib/ RanClientUILib/ enginelib/ EngineUILib/ EngineSoundLib/ Vorbislib/ netclientLib/ RanFileSystem/ GLogicText/ NpcAction/ MMPC/ Basic/ MfcExLib/ SoundSourceManager/ Emulator/` + Launcher/Patch tools | ซอร์สฝั่งไคลเอนต์ + ตัวแพตช์/ตัวติดตั้ง |
| `RAN-EP7-PART3_SDK-THIRD-PARTY.zip` | `=boost/ =MAX4.2SDK/ ... =MAX8.0SDK/ =DX_Lib/ =ZLIB/ =TbbLib/ LegacyInclude/ LegacyDX_Include/` | SDK/ไลบรารีภายนอกที่ต้องมีก่อนคอมไพล์ |
| `RAN-EP7-PART4_TOOLS-BUILD.zip` | `Smtm.sln Smtm2022.sln Directory.Build.props tools/ .github/ docs/ =documents/ BugTrap/ ErrorReport/ XCrashReport/ CrashExplorer/` | ไฟล์ Solution/สคริปต์ build/เครื่องมือ crash report |
| `RAN-EP7-PART5_MOBILE-ANDROID.zip` | `RANMobile/` | โปรเจกต์มือถือ (C++ + OpenGL ES 3.0 + Android) |
| `RAN-EP7-PART6_DOCS-REPORTS.zip` | รายงาน `.md` ทั้งหมด 50 ไฟล์ + `SOURCE_MANIFEST.csv` ฯลฯ | ประวัติการทำงาน/รายงานสถานะของโปรเจกต์ |
| `RAN-EP7-PART7_EXE-TOOLS-WIN32.zip` | `07_EXE_DLL_WIN32/` (โครงสร้าง path เดิม) | **ไฟล์ .exe/.dll ทั้งหมดที่มีในรีโป (25 ไฟล์)** + README + inventory |

> **สำคัญ:** ทุก PART ถูกแพ็กให้ "แตกไฟล์รวมกันในโฟลเดอร์เดียว" แล้วได้โครงสร้างเดิมของรีโป
> (paths ของ `#include` และ `.vcxproj` จะยังถูกต้อง) เช่น

```
D:\RAN-EP7\
├── LoginServer\
├── RanClientLib\
├── enginelib\
├── =Library\
├── =DX_Lib\
├── Smtm2022.sln
└── ...
```

แตก ZIP ทั้ง 6 PART (ยกเว้น PART0 ที่เป็นเอกสาร) ลงใน `D:\RAN-EP7\` โฟลเดอร์เดียวกัน

---

## 2. สถานะความสมบูรณ์ (สรุปสั้น)

| หมวด | สถานะ | หมายเหตุ |
|---|---|---|
| ซอร์สโค้ด Client + Server + Lib | ✅ **ครบ** | 40 โปรเจกต์, ครบตาม EP7 ที่แชร์ต้นทาง |
| SDK / ไลบรารีภายนอก | ✅ **ครบ** | Boost, MAX SDK 4.2–8.0, DirectX Lib, ZLib, TBB |
| ไฟล์ `.exe` ของ **เครื่องมือ** | ✅ มี 10 ไฟล์ | makecab, signcode, BugTrapSetup ฯลฯ (ดู PART 0) |
| ไฟล์ `.exe` ของ **เกม/เซิร์ฟเวอร์** | ⚠️ **ไม่มีในรีโป** | ต้องคอมไพล์เอง หรือดึงจาก CI Artifact (มี Workflow ให้แล้ว) |
| ข้อมูลเกม (Map/Model/Texture/Item) | ❌ **ไม่มีในรีโป** | อยู่ในรีลีส `ran-ep7-full-v1` (Client-TH.zip.part00/01 ~2.5 GB) |
| ฐานข้อมูล MSSQL (`.bak`) | ❌ **ไม่มีในรีโป** | อยู่ในรีลีส `RAN-EP7-ServerDBTools.zip` / รีโป Complete-Files |
| ไฟล์ config เซิร์ฟเวอร์ (`.cfg/.ini`) | ❌ **ไม่มีในรีโป** | ต้องตั้งค่าเองตามเอกสาร PART 0 ข้อ 4 |

รายละเอียดทั้งหมด: `00_START_HERE/01_REPO_AUDIT_TH.md` และ `06_MISSING_TH.md`

---

## 3. ลำดับการใช้งานที่แนะนำ

1. **อ่าน** `01_REPO_AUDIT_TH.md` — รู้ว่ามีอะไร/ขาดอะไร
2. **แตกไฟล์** PART1–PART5 ลงโฟลเดอร์เดียว
3. **คอมไพล์ .exe** ตาม `02_BUILD_EXE_TH.md` (Visual Studio 2022 + DirectX SDK)
   - หรือใช้ GitHub Actions workflow `Build EP7 Win32 EXE (collect binaries)` แล้วดึงไฟล์จากโฟลเดอร์ `bin_release/`
4. **ตั้งเซิร์ฟเวอร์** ตาม `03_SERVER_INSTALL_TH.md` (MSSQL + ODBC + ลำดับเปิดเซิร์ฟเวอร์)
5. **ตั้งไคลเอนต์** ตาม `04_CLIENT_INSTALL_TH.md` (ข้อมูลเกม + launcher + ThaiPack)

---

## 4. ข้อควรระวัง

- ซอร์สนี้เป็นของ **Min Communications** (แชร์ต่อโดย Jollin88) ใช้เพื่อการศึกษาเท่านั้น
- ตัวเกมเป็น **Win32 (x86) + DirectX 9** — ต้องใช้ Platform `Win32` เสมอ (ไม่ใช่ x64)
- ห้ามย้ายโฟลเดอร์ที่ขึ้นต้นด้วย `=` (`=Library`, `=DX_Lib`, `=boost`, `=MAX*SDK`) เพราะ `.vcxproj` อ้าง path ตรงตัว
- ถ้าแตก ZIP บน Windows แล้วชื่อไฟล์ยาว ให้ใช้ 7-Zip (แตกไฟล์ได้เร็วกว่าและรองรับ path ยาว)
