# รายการที่ยังขาด + วิธีหาให้ครบ

สถานะ ณ วันที่จัดชุด: 2026-12-18

---

## 1. สรุปสั้น

| ลำดับ | สิ่งที่ขาด | ระดับความสำคัญ | หาได้จากไหน |
|---|---|---|---|
| 1 | ไฟล์ `.exe` ของเซิร์ฟเวอร์/ไคลเอนต์ | 🔴 สูง (ขาดแล้วรันไม่ได้) | **CI คอมไพล์ให้แล้ว** (artifact `ran-ep7-win32-binaries` 23.19 MB, run `50223219270`) → โหลดจาก Actions หรือคอมไพล์เอง |
| 2 | ข้อมูลเกม (map/model/texture/item/quest) | 🔴 สูง | `RAN-EP7-Client-TH.zip.part00+part01` (GitHub Release) |
| 3 | ฐานข้อมูล MSSQL (`.bak` 4 ตัว) | 🔴 สูง | `RAN-EP7-ServerDBTools.zip` หรือรีโป Complete-Files |
| 4 | Config เซิร์ฟเวอร์ (`.cfg` / `.ini`) | 🟠 กลาง | ในชุด `ServerDBTools` หรือเขียนเองตาม `03_SERVER_INSTALL_TH.md` |
| 5 | ThaiPack / ItemText ภาษาไทย | 🟢 ต่ำ | `RAN-EP7-ThaiPack-FamHawaii.zip`, `RAN-EP7-ItemText-Thai-Update.zip` |
| 6 | Release Keystore (`.jks`) สำหรับ APK | 🟢 ต่ำ | ต้องสร้างเอง (ใช้ debug APK ทดสอบไปก่อน) |
| 7 | Texture บางไฟล์ที่อ้างใน `login.wld` | 🟢 ต่ำ | `Test_Day.ddslog.dds`, `Aeff02.tga`, `e.tga`, `?Rain.dds`, `testbody.tga`, `estbody_s.tga` (ไม่กระทบการเข้าเกม) |

---

## 2. รายละเอียด

### 2.1 ไฟล์ .exe (ตัวเกม/เซิร์ฟเวอร์)

รีโปมีแต่ซอร์ส ไม่มีไบนารีของเกม (มีแค่ exe เครื่องมือ 10 ไฟล์)

**วิธีที่ 1 — คอมไพล์เอง (แนะนำ):** ตาม `02_BUILD_EXE_TH.md`
ต้องมี Visual Studio 2022 + MFC + DirectX SDK (June 2010)

**วิธีที่ 2 — ใช้ GitHub Actions (ยืนยันแล้วว่าได้ผล):**
Actions → *Build EP7 Win32 EXE (collect binaries)* → Run workflow

ผลการรันจริง 2026-12-18 (run `50223219270`): คอมไพล์สำเร็จ ได้ artifact **`ran-ep7-win32-binaries` 23.19 MB**
ขั้น commit กลับเข้า `bin_release/` ล้มเหลวเพราะสิทธิ์ Actions เป็น Read-only
→ โหลด artifact จากหน้า run หรือเปิด **Settings → Actions → General → Workflow permissions = Read and write** แล้วรันใหม่

หมายเหตุ: การดาวน์โหลด artifact จากสภาพแวดล้อมของ Agent ถูกบล็อก (โดเมน `*.blob.core.windows.net` ไม่อยู่ใน allowlist)
จึงแนบไฟล์ที่คอมไพล์ได้ไว้ในชุดนี้ไม่ได้ — ต้องกดดาวน์โหลดเองจาก GitHub 1 ครั้ง

### 2.2 ข้อมูลเกม

```
RAN-EP7-Client-TH.zip.part00  (1.5 GB)
RAN-EP7-Client-TH.zip.part01  (0.94 GB)
```
อยู่ที่ GitHub Release: `https://github.com/famoh01/ran-online-ep7/releases/tag/ran-ep7-full-v1`

รวมไฟล์: `copy /b part00 + part01 RAN-EP7-Client-TH.zip` → แตก → ได้ `maps/ data/ textures/ ...`

### 2.3 ฐานข้อมูล

`RAN-EP7-ServerDBTools.zip` (~47 MB) ในรีลีสเดียวกัน
หรือรีโป `https://github.com/matheomedrana/Ran-Online-EP7-Complete-Files` → โฟลเดอร์ `Ran Online Database/`
(`RanGame1.bak/.sql`, `RanLog.bak/.sql`, `RanShop.bak/.sql`, `RanUser.bak/.sql`)

### 2.4 Config เซิร์ฟเวอร์

ไม่มีในรีโปเลย (ตรวจ 9,983 ไฟล์แล้ว พบแต่ `.cfg` ของ BugTrap/CrashExplorer ซึ่งไม่เกี่ยว)
ถ้าไม่ได้มาจากชุด ServerDBTools ให้เขียนเอง โดยค่าที่ต้องตั้งคือ IP, พอร์ต, DSN, ชื่อ DB, รหัสผ่าน SQL

### 2.5 ThaiPack

ดาวน์โหลดได้จาก GitHub Release หรือคัดลอกจาก Google Drive (โฟลเดอร์ชุดนี้มีสำเนาให้ใน `07_CLIENT_ADDON/`)

### 2.6 Keystore (Android)

ยังไม่มี `.jks` / รหัสผ่านในรีโป → APK ที่ build ได้จึงเป็น `app-debug.apk` (debug signed)
ถ้าจะปล่อยจริงให้สร้าง keystore เองแล้วใส่เป็น GitHub Secrets

---

## 3. สิ่งที่ "ไม่ขาด" (ยืนยันแล้วว่าไม่ต้องหาเพิ่ม)

- ซอร์สโค้ด 40 โปรเจกต์ (Client/Server/Library/Launcher/Tools/Mobile) ✅
- SDK: Boost, MAX SDK 4.2–8.0, DirectX Lib, ZLib, TBB ✅
- Header shim สำหรับคอมไพล์บน VS2022 (`=ShimInclude`, `LegacyInclude`, `LegacyDX_Include`) ✅
- Solution + workflow CI สำหรับ build ✅
- เอกสาร/รายงานสถานะโปรเจกต์ 50 ไฟล์ ✅
