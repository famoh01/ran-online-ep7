# วิธีติดตั้งไคลเอนต์ RAN ONLINE EP7 (Windows)

> ไคลเอนต์ = ข้อมูลเกม (จาก `RAN-EP7-Client-TH.zip`) + ไฟล์ `.exe` ที่คอมไพล์เอง (`Basic.exe`) + launcher/แพตช์ + ThaiPack

---

## 1. เตรียมข้อมูลเกม (สำคัญที่สุด)

รีโปเก็บเฉพาะโค้ด ไม่มีข้อมูลเกม ให้โหลดจาก GitHub Release `ran-ep7-full-v1` ของ repo นี้:

| ไฟล์ | ขนาด |
|---|---|
| `RAN-EP7-Client-TH.zip.part00` | ~1.5 GB |
| `RAN-EP7-Client-TH.zip.part01` | ~0.94 GB |
| `RAN-EP7-ThaiPack-FamHawaii.zip` | ~1.3 MB |
| `RAN-EP7-ServerDBTools.zip` | ~47 MB (ฝั่งเซิร์ฟเวอร์) |

รวมไฟล์ (Windows CMD):

```bat
copy /b RAN-EP7-Client-TH.zip.part00 + RAN-EP7-Client-TH.zip.part01 RAN-EP7-Client-TH.zip
```

แล้วแตก `RAN-EP7-Client-TH.zip` ลง `D:\RAN-EP7-Client\`
จะได้โฟลเดอร์ข้อมูล เช่น `data\`, `maps\`, `skeleton\`, `textures\`, `effect\`, `sound\`, `gui\` ฯลฯ

> ตรวจว่ามี `mapslist.mst`, `crow.mnsf`, `item.isf`, `skill.ssf`, `.wld`, `.chf`, `.dds` — ถ้าไม่มีแปลว่าแตกไฟล์ไม่ครบ

---

## 2. วางไฟล์ .exe และ DLL

คัดลอกจากผลคอมไพล์ (`02_BUILD_EXE_TH.md`) ลงโฟลเดอร์เกม:

| ไฟล์ | ที่มา |
|---|---|
| `Basic.exe` → เปลี่ยนชื่อตามที่ launcher เรียก (เช่น `RanClient.exe`) | โปรเจกต์ `Basic` |
| `MinWebLauncher.exe` | โปรเจกต์ `MinWebLauncher` (ตัวเปิดเกม/เว็บลอนเชอร์) |
| `AutoPatchMan.exe` / `PatchPrimeMan.exe` | ตัวอัปเดตแพตช์ |
| `ggauth.dll`, `ggsrvdll.dll`, `zlib1.dll` | `=Library` |
| `tbb.dll`, `tbbmalloc.dll` | `=TbbLib\bin` |
| `DaumCrypt.DLL` | `LegacyInclude` |
| `CABINET.DLL`, `ntwdblib.DLL` | `=DLL` (ถ้า launcher/แพตช์ต้องใช้) |

---

## 3. ThaiPack (ภาษาไทย)

1. แตก `RAN-EP7-ThaiPack-FamHawaii.zip`
2. คัดลอกทับลงโฟลเดอร์เกม (โครงสร้างภายในตรงกับโฟลเดอร์ข้อมูล)
3. ถ้ามี `RAN-EP7-ItemText-Thai-Update.zip` ให้ทับต่อ (อัปเดตชื่อไอเทมภาษาไทย)
4. เปิดเกมทดสอบ — ชื่อไอเทม/UI ต้องเป็นภาษาไทย

---

## 4. ตั้งค่าให้ต่อเซิร์ฟเวอร์ตัวเอง

แก้ไฟล์ config ของไคลเอนต์ (ชื่อไฟล์ขึ้นกับชุดที่ใช้ — มักอยู่ในโฟลเดอร์เกมหรือ `data\`):

| ค่า | ต้องแก้เป็น |
|---|---|
| IP / Server IP | IP จริงของเครื่องเซิร์ฟเวอร์ (หรือ IP ภายนอก ถ้าเปิดให้คนนอก) |
| Port | พอร์ตเดียวกับ LoginServer |
| Server Name | ชื่อเซิร์ฟเวอร์ที่ต้องการโชว์ |

ถ้าไคลเอนต์มี `ServerList.ini` / `serverlist.txt` ให้แก้ทั้งไฟล์ฝั่งไคลเอนต์และฝั่งเว็บลอนเชอร์ให้ตรงกัน

---

## 5. ลองรันครั้งแรก

1. เปิดเซิร์ฟเวอร์ครบตามลำดับใน `03_SERVER_INSTALL_TH.md`
2. ดับเบิลคลิกตัวเกม (`Basic.exe` / `RanClient.exe`)
3. ล็อกอินด้วยบัญชีที่สร้างในฐานข้อมูล `RanUser`
4. สร้างตัวละคร → เข้าเกม

---

## 6. ปัญหาที่พบบ่อย

| อาการ | สาเหตุ/วิธีแก้ |
|---|---|
| เปิดเกมแล้วขึ้น error `d3dx9_43.dll` ไม่พบ | ลง DirectX End-User Runtime (June 2010) |
| ขึ้น `0xc000007b` | ขาด VC++ Redistributable x86 (2005/2008/2010) |
| เข้าเกมแล้วจอดำ/เด้ง | ข้อมูลเกมไม่ครบ หรือการ์ดจอไม่รองรับ DirectX 9 |
| เชื่อมต่อเซิร์ฟเวอร์ไม่ได้ | IP/พอร์ตผิด, firewall, หรือ LoginServer ไม่ทำงาน |
| ภาษาไทยเป็นสี่เหลี่ยม | ยังไม่ลง ThaiPack หรือเครื่องไม่มีการ์ด/ฟอนต์ภาษาไทย |
| แพตช์ไม่ทำงาน | `AutoPatchMan` ต้องมี `CABINET.DLL`, `MAKECAB/EXTRACT` และ path เว็บแพตช์ถูกต้อง |

---

## 7. มือถือ (Android) — แยกส่วน

ซอร์สอยู่ที่ `RANMobile/` (PART5) วิธี build อยู่ใน `RANMobile/BUILD_ANDROID.md`
ต้องมี Android SDK + NDK r25+ + Gradle หรือใช้ workflow `build-ranmobile-android.yml`
(ผลลัพธ์: `app-debug.apk`, `app-release-unsigned.apk`, `app-release.aab` — ยังไม่ได้เซ็นด้วย keystore จริง)
