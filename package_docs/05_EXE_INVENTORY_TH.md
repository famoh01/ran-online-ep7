# EXE / DLL ที่มีอยู่จริงในชุดนี้ + วิธีได้ EXE ของเกม/เซิร์ฟเวอร์

อัปเดต: 2026-12-18

---

## 1. สรุปตรง ๆ

| ประเภท | มีในชุดนี้ไหม |
|---|---|
| `.exe` ของ **เครื่องมือ** (makecab, signcode, BugTrap ฯลฯ) | ✅ **มี 10 ไฟล์** (อยู่ใน `PART0` และ `PART7`) |
| `.dll` ที่ต้องใช้ตอนรัน (ggauth, zlib1, tbb, ntwdblib ฯลฯ) | ✅ **มี 15 ไฟล์** |
| `.exe` ของ **เซิร์ฟเวอร์** (Login/Session/Agent/Field/Game) | ⚠️ **ไม่มีในรีโป** — ต้องคอมไพล์/ดาวน์โหลดจาก CI |
| `.exe` ของ **ไคลเอนต์** (`Basic.exe`) | ⚠️ **ไม่มีในรีโป** — ต้องคอมไพล์/ดาวน์โหลดจาก CI |

เหตุผล: รีโป `famoh01/ran-online-ep7` เก็บ **เฉพาะซอร์สโค้ด** ไม่ได้ commit ไฟล์ไบนารีของเกม

---

## 2. เครื่องมือ `.exe` ที่แนบมาให้ (พร้อมใช้ทันที)

| ไฟล์ | ขนาด | ใช้ทำอะไร |
|---|---|---|
| `BugTrapServer/BugTrapSetup.exe` | 2.53 MB | ติดตั้ง/ตั้งค่า BugTrap |
| `=DLL/MAKECAB.EXE` | 152 KB | สร้าง `.cab` สำหรับแพตช์ |
| `=DLL/CABARC.EXE` | 114 KB | แตก/บีบ CAB |
| `=DLL/EXTRACT.EXE` | 101 KB | แตกไฟล์ CAB |
| `MinWebLauncher/CodeSign/signcode.exe` | 27 KB | เซ็นชื่อ exe (Authenticode) |
| `MinWebLauncher/CodeSign/Makecert.exe` | 34 KB | สร้าง certificate |
| `MinWebLauncher/CodeSign/cert2spc.exe` | 10 KB | cert → spc |
| `MinWebLauncher/CodeSign/chktrust.exe` | 12 KB | ตรวจ trust |
| `MinWebLauncher/CodeSign/setreg.exe` | 56 KB | ลงทะเบียน DLL |
| `MinWebLauncher/CodeSign/CABARC.EXE` | 114 KB | แตก/บีบ CAB |

DLL: `ggauth.dll`, `ggsrvdll.dll`, `zlib1.dll` (`=Library`), `zlib1.dll`, `DaumCrypt.DLL`, `ntwdblib.DLL`, `CABINET.DLL`, `EGameEncrypt.dll`, `MyRossoEncrypt.dll`, `signer.dll`, `tbb.dll`, `tbbmalloc.dll`, `tbb_debug.dll`, `tbbmalloc_debug.dll`, `boost_regex-*.dll`
รายการเต็มพร้อม SHA256: `05_EXE_DLL_INVENTORY.csv`

---

## 3. วิธีได้ EXE ของเกม/เซิร์ฟเวอร์

### ทางที่ 1 — คอมไพล์เองบน Windows (แนะนำ ควบคุมได้ 100%)

ทำตาม `02_BUILD_EXE_TH.md` → ใช้ `build_server.bat` / `build_client.bat`
ได้ `LoginServer.exe`, `SessionServer.exe`, `AgentServer.exe`, `FieldServer.exe`, `GameServer.exe`, `Basic.exe` ฯลฯ

### ทางที่ 2 — ให้ GitHub Actions คอมไพล์ให้

Workflow: **Build EP7 Win32 EXE (collect binaries)** (`.github/workflows/build-exe-win32.yml`)

**ผลการทดสอบจริง (2026-12-18, run `50223219270`):**
- คอมไพล์ Win32 Release **สำเร็จ** → ได้ artifact ชื่อ `ran-ep7-win32-binaries` ขนาด **23.19 MB**
- แต่ขั้นตอน "commit ไฟล์กลับเข้า branch" **ไม่สำเร็จ** เพราะ repo ตั้งสิทธิ์ Actions เป็น Read-only

**วิธีเอาไฟล์ออกมา (เลือก 1 ข้อ):**
1. เข้า GitHub → Actions → run ล่าสุด → เลื่อนลงล่างสุดที่ **Artifacts** → ดาวน์โหลด `ran-ep7-win32-binaries.zip`
2. เปิดสิทธิ์ให้ workflow commit เอง: **Settings → Actions → General → Workflow permissions → Read and write** → แล้ว Run workflow ใหม่ → ไฟล์จะไปอยู่ที่โฟลเดอร์ `bin_release/` ของ branch

### ทางที่ 3 — ใช้ artifact จาก run เก่าที่ build ผ่าน (2026-11-20)

Run `44677351546` (branch `main`) มี artifact `ran-ep7-binaries` ขนาด **24.24 MB**
เข้าไปดาวน์โหลดได้ที่หน้า Actions ของ run นั้น (ถ้ายังไม่หมดอายุ)

---

## 4. ไฟล์ที่ควรได้หลังได้ EXE มาแล้ว

```
server\
├── LoginServer.exe      SessionServer.exe     AgentServer.exe
├── FieldServer.exe      GameServer.exe        BoardServer.exe
├── ServerController.exe ServerManager.exe     ServerMessanger.exe
├── ggauth.dll  ggsrvdll.dll  zlib1.dll  tbb.dll  tbbmalloc.dll  ntwdblib.DLL  CABINET.DLL
client\
├── Basic.exe            (เปลี่ยนชื่อตามที่ launcher เรียก เช่น RanClient.exe)
├── MinWebLauncher.exe   AutoPatchMan.exe      PatchPrimeMan.exe
└── DLL ชุดเดียวกับฝั่ง server + DaumCrypt.DLL
```

> `.pdb` / `.ilk` ไม่ต้องคัดลอก (ไว้ debug เท่านั้น)
