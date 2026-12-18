# วิธีคอมไพล์ไฟล์ .exe (Windows / Visual Studio 2022)

> เป้าหมาย: ได้ไฟล์ `LoginServer.exe`, `SessionServer.exe`, `AgentServer.exe`, `FieldServer.exe`, `GameServer.exe`, `Basic.exe` (ไคลเอนต์), `MinWebLauncher.exe`, `AutoPatchMan.exe` ฯลฯ

---

## 1. สิ่งที่ต้องติดตั้งในเครื่อง

| โปรแกรม | เวอร์ชัน | หมายเหตุ |
|---|---|---|
| Windows | 10/11 x64 | คอมไพล์เป็น **Win32 (x86)** |
| Visual Studio 2022 (Community ใช้ได้) | 17.x | ต้องเลือก workload **"Desktop development with C++"** + **MFC/ATL** |
| Windows 10 SDK | 10.0.x | ให้ `sql.h`, `odbc32.lib` |
| DirectX SDK (June 2010) | — | ให้ `d3dx9.h`, `d3dx9.lib` (ถ้าโปรเจกต์ฟ้องหา `d3dx9.h`) |
| 7-Zip | — | แตกไฟล์ชุดนี้ |

ติดตั้ง MFC: Visual Studio Installer → Modify → *Individual components* → **C++ MFC for latest v143 build tools**

---

## 2. เตรียมโฟลเดอร์

แตก ZIP PART1–PART5 ลงโฟลเดอร์เดียว เช่น `D:\RAN-EP7\` จะได้

```
D:\RAN-EP7\Smtm2022.sln
D:\RAN-EP7\LoginServer\  ...  D:\RAN-EP7\RanClientLib\
D:\RAN-EP7\=Library\  D:\RAN-EP7\=DX_Lib\  D:\RAN-EP7\=boost\  ...
```

> ห้ามเปลี่ยนชื่อ/ย้ายโฟลเดอร์ที่ขึ้นต้นด้วย `=` เพราะ `.vcxproj` อ้าง path ตรงตัว

---

## 3. เตรียม ODBC header (ถ้า build ไม่ผ่านเพราะหา `sql.h` ไม่เจอ)

สร้างโฟลเดอร์ `D:\RAN-EP7\sql\include\` แล้ว copy ไฟล์จาก
`C:\Program Files (x86)\Windows Kits\10\Include\<เวอร์ชัน>\um\`
ได้แก่ `sql.h`, `sqlext.h`, `sqltypes.h`, `sqlucode.h`, `odbcinst.h`

---

## 4. คอมไพล์

### 4.1 ทางที่ 1 — คอมไพล์ทั้ง Solution

1. เปิด `Smtm2022.sln` ด้วย Visual Studio 2022
2. เลือก Configuration = **Release**, Platform = **Win32**
3. คลิกขวาที่ Solution → **Build Solution** (`Ctrl+Shift+B`)
4. ไฟล์ผลลัพธ์จะอยู่ที่ `_RBuildData\` (หรือ `Release\` ของแต่ละโปรเจกต์)

### 4.2 ทางที่ 2 — คอมไพล์ทีละโปรเจกต์ (แนะนำ ถ้า build ทั้ง solution error)

```bat
:: เปิด "x86 Native Tools Command Prompt for VS 2022" ที่ D:\RAN-EP7
msbuild LoginServer\LoginServer.vcxproj  /p:Configuration=Release /p:Platform=Win32 /m
msbuild SessionServer\SessionServer.vcxproj /p:Configuration=Release /p:Platform=Win32 /m
msbuild AgentServer\AgentServer.vcxproj  /p:Configuration=Release /p:Platform=Win32 /m
msbuild FieldServer\FieldServer.vcxproj  /p:Configuration=Release /p:Platform=Win32 /m
msbuild GameServer\GameServer.vcxproj    /p:Configuration=Release /p:Platform=Win32 /m
msbuild Basic\Basic.vcxproj              /p:Configuration=Release /p:Platform=Win32 /m
msbuild MinWebLauncher\MinWebLauncher.vcxproj /p:Configuration=Release /p:Platform=Win32 /m
msbuild AutoPatchMan\AutoPatchMan.vcxproj /p:Configuration=Release /p:Platform=Win32 /m
```

สคริปต์พร้อมใช้: `01_SERVER_SOURCE\build_server.bat` และ `02_CLIENT_SOURCE\build_client.bat`
(แตกจาก PART1/PART2 — ดับเบิลคลิกได้ถ้าอยู่ในโฟลเดอร์รากชุดไฟล์)

### 4.3 Configuration ที่มีให้เลือก

`Release`, `ReleaseD`, `Debug`, `Release_Thailand`, `Release_Global`
(ถ้าต้องการภาษาไทย/ค่าคนละตลาด ให้เลือก `Release_Thailand`)

---

## 5. คอมไพล์ผ่าน GitHub Actions (ไม่ต้องมีเครื่อง Windows)

มี workflow ให้แล้ว 2 ตัวใน `.github/workflows/`:

| Workflow | ทำอะไร |
|---|---|
| `build.yml` | build ทั้ง solution + อัปโหลด artifact `ran-ep7-binaries` (exe/dll) |
| `build-exe-win32.yml` | build ทั้ง solution + **commit ไฟล์ที่ได้ลงโฟลเดอร์ `bin_release/`** ของ branch |

วิธีสั่งรัน:
1. เข้า GitHub → repo `famoh01/ran-online-ep7` → แท็บ **Actions**
2. เลือก **Build EP7 Win32 EXE (collect binaries)** → **Run workflow**
3. เลือก configuration `Release` → Run
4. รอประมาณ 30–50 นาที แล้วดาวน์โหลด artifact **`ran-ep7-win32-binaries`** จากหน้า run

**ผลทดสอบจริง 2026-12-18 (run `50223219270`):**
- คอมไพล์ Win32 Release ผ่าน → artifact `ran-ep7-win32-binaries` = **23.19 MB** (มี .exe จริง)
- ขั้น commit กลับเข้า `bin_release/` ไม่ผ่าน เพราะ repo ตั้ง Actions เป็น **Read-only**
  → แก้ที่ **Settings → Actions → General → Workflow permissions → Read and write** แล้วรันใหม่

---

## 6. ไฟล์ที่ควรได้หลังคอมไพล์

| ฝั่ง | ไฟล์ | ที่มาจากโปรเจกต์ |
|---|---|---|
| Server | `LoginServer.exe` | `LoginServer` |
| Server | `SessionServer.exe` | `SessionServer` |
| Server | `AgentServer.exe` | `AgentServer` |
| Server | `FieldServer.exe` | `FieldServer` |
| Server | `GameServer.exe` | `GameServer` |
| Server | `ServerController.exe`, `ServerManager.exe`, `ServerMessanger.exe`, `BoardServer.exe`, `ReportFiles.exe` | โปรเจกต์ชื่อเดียวกัน |
| Client | `Basic.exe` (ตัวเกม) | `Basic` |
| Client | `MinWebLauncher.exe` | `MinWebLauncher` |
| Client | `AutoPatchMan.exe`, `PatchPrimeMan.exe`, `RanOnlienInstaller.exe`, `VersionManager.exe`, `VerMan.exe` | โปรเจกต์ชื่อเดียวกัน |
| Tools | `TexEncrypt.exe`, `xskinexp.exe`, `superpad.exe`, `Emulator.exe`, `NpcAction.exe`, `MMPC.exe`, `GLogicText.exe` | โปรเจกต์ชื่อเดียวกัน |

**DLL ที่ต้องวางข้าง .exe:**
`ggauth.dll`, `ggsrvdll.dll`, `zlib1.dll` (จาก `=Library`), `tbb.dll`, `tbbmalloc.dll` (จาก `=TbbLib\bin`), `ntwdblib.DLL`, `CABINET.DLL` (จาก `=DLL`), `DaumCrypt.DLL` (จาก `LegacyInclude`)

---

## 7. แก้ปัญหาที่พบบ่อย

| อาการ | สาเหตุ/วิธีแก้ |
|---|---|
| `Cannot open include file: 'd3dx9.h'` | ยังไม่ติดตั้ง DirectX SDK (June 2010) หรือยังไม่ตั้ง `AdditionalIncludeDirectories` |
| `Cannot open include file: 'sql.h'` | ทำข้อ 3 (copy ODBC header) |
| `LNK1104: cannot open file 'xxx.lib'` | ยังไม่ได้แตก PART3 (SDK) ลงโฟลเดอร์เดียวกับ solution |
| `MSB8020 / v143 toolset not found` | ยังไม่ติดตั้ง MFC/ATL หรือ C++ x86 build tools |
| Build ผ่านแต่ไม่มี .exe | ดู Output Directory ของโปรเจกต์ (`_RBuildData`, `_DBuildData`, `Release`) |
| Error เรื่อง `hash_map` / `strsafe.h` | ต้องมี `=ShimInclude` และ `LegacyInclude` (อยู่ใน PART1/PART3 — ตรวจว่าแตกครบ) |
