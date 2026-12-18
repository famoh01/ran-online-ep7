# วิธีติดตั้ง/เปิดเซิร์ฟเวอร์ RAN ONLINE EP7 (Windows + MSSQL)

> ใช้คู่กับ: `02_BUILD_EXE_TH.md` (เอาไฟล์ .exe) และ `RAN-EP7-ServerDBTools.zip` (ฐานข้อมูล + เครื่องมือ)
> ค่าที่เป็นตัวอย่าง (ชื่อ DB, พอร์ต, path) เป็นค่ามาตรฐานของ EP7 — **ต้องเปิดไฟล์ config จริงของชุดที่คุณใช้ยืนยันอีกครั้ง**

---

## 1. สิ่งที่ต้องมี

| รายการ | เวอร์ชันที่แนะนำ | หมายเหตุ |
|---|---|---|
| Windows Server / Windows 10-11 | x64 | ตัวเซิร์ฟเวอร์เป็นโปรแกรม Win32 |
| SQL Server | 2014 / 2016 / 2019 (Express ได้) | ต้องเปิด **Mixed Mode Authentication** |
| SQL Server ODBC Driver | — | ตั้ง DSN แบบ **System DSN (32-bit)** เท่านั้น |
| VC++ Redistributable | 2005 / 2008 / 2010 / 2013 (x86) | รันตามที่ตัว exe ต้องการ |
| ไฟล์ .exe เซิร์ฟเวอร์ | จากข้อ 1 ของ `02_BUILD_EXE_TH.md` | หรือจาก `bin_release/` |

> สำคัญ: ODBC ต้องเป็น **32-bit** (`C:\Windows\SysWOW64\odbcad32.exe`) เพราะ exe เป็น Win32

---

## 2. ฐานข้อมูล (Database)

ชุด EP7 ใช้ 4 ฐานข้อมูล

| Database | เก็บอะไร |
|---|---|
| `RanUser` | บัญชีผู้ใช้, GM, ข้อมูลล็อกอิน |
| `RanGame1` | ตัวละคร, ไอเทม, เงิน, กิลด์ |
| `RanShop` | ร้านค้า/ไอเทมใน cash shop |
| `RanLog` | log การเล่น, log การเงิน |

ขั้นตอน:
1. เปิด SQL Server Management Studio (SSMS)
2. คลิกขวา `Databases` → **Restore Database** → เลือกไฟล์ `.bak` ทีละตัว (RanUser, RanGame1, RanShop, RanLog)
3. ถ้าได้มาเป็น `.sql` ให้ใช้ **New Query** → Execute
4. สร้าง SQL Login (เช่น `sa` หรือ user ใหม่) ที่มีสิทธิ์ `db_owner` ในทั้ง 4 DB
5. เปิด TCP/IP ใน SQL Server Configuration Manager (พอร์ต 1433) และเปิด Firewall

> ถ้าไม่มีไฟล์ `.bak` ในเครื่อง: อยู่ในรีลีส `RAN-EP7-ServerDBTools.zip` ของ repo
> หรือรีโป `matheomedrana/Ran-Online-EP7-Complete-Files` (โฟลเดอร์ `Ran Online Database/`)

---

## 3. ODBC Data Source (32-bit)

1. รัน `C:\Windows\SysWOW64\odbcad32.exe`
2. แท็บ **System DSN** → **Add** → `SQL Server` (หรือ SQL Server Native Client)
3. ตั้งชื่อ DSN ให้ตรงกับที่ config ของเซิร์ฟเวอร์เรียกใช้ (มักเป็น `RanUser`, `RanGame1`, `RanLog`, `RanShop`
   หรือ DSN เดียวชื่อ `RanOnline` — ตรวจจากไฟล์ `.cfg`/`.ini` ของชุดเซิร์ฟเวอร์)
4. เลือกฐานข้อมูลให้ตรงกัน → **Test Data Source** ต้องผ่าน

---

## 4. ไฟล์ config ของเซิร์ฟเวอร์ (ต้องเตรียมเอง)

รีโป **ไม่มี** ไฟล์ config เหล่านี้ (ตรวจแล้ว) ต้องสร้าง/คัดลอกจากชุด `ServerDBTools` หรือจากเซิร์ฟเวอร์ที่เคยรันได้

| ไฟล์ (ชื่อแบบที่พบบ่อย) | ใช้กำหนด |
|---|---|
| `Server.cfg` / `LoginServer.cfg` | พอร์ต, IP, DSN ของฐานข้อมูล |
| `SessionServer.cfg`, `AgentServer.cfg`, `FieldServer.cfg` | IP/พอร์ตของเซิร์ฟเวอร์ตัวอื่น, จำนวนแมพ |
| `ServerList.ini` (ฝั่งไคลเอนต์) | รายการเซิร์ฟเวอร์ที่โชว์ในหน้าเลือกเซิร์ฟเวอร์ |
| `mapslist.ini` / `mapslist.mst` | รายชื่อแมพที่ FieldServer เปิด |

ค่่าที่ต้องแก้ให้ตรงกันทุกไฟล์: **IP ของเครื่องเซิร์ฟเวอร์, พอร์ต, ชื่อ DSN, ชื่อ DB, รหัสผ่าน SQL**

---

## 5. ลำดับการเปิดเซิร์ฟเวอร์ (สำคัญมาก)

เปิดตามลำดับนี้เสมอ:

```
1) SessionServer.exe     ← ตัวคุม session (เปิดก่อน)
2) LoginServer.exe       ← ตรวจบัญชี/ล็อกอิน
3) AgentServer.exe       ← ตัวกลาง (Agent)
4) FieldServer.exe       ← เปิดแมพ/รับผู้เล่น
5) GameServer.exe        ← ลอจิกเกม (ถ้า build แยก)
6) ServerController.exe / ServerManager.exe  ← ตัวจัดการ/มอนิเตอร์ (ถ้าใช้)
```

ปิดตามลำดับย้อนกลับ (Field → Agent → Login → Session)

---

## 6. ตรวจว่าเซิร์ฟเวอร์ทำงาน

| ตรวจ | วิธี |
|---|---|
| พอร์ตเปิด | `netstat -ano \| findstr :<พอร์ต>` |
| Log เซิร์ฟเวอร์ | ดูไฟล์ log ที่แต่ละโปรแกรมสร้างในโฟลเดอร์ตัวเอง |
| เชื่อม DB ได้ | ถ้า DSN ผิด เซิร์ฟเวอร์จะขึ้น error ตอนเปิด/ตอนล็อกอิน |
| ล็อกอินได้ | เปิดไคลเอนต์แล้วล็อกอินด้วยบัญชีที่สร้างใน `RanUser` |
| GM command | ดู `=documents/gm - console command.txt` (อยู่ใน PART4) |

---

## 7. ปัญหาที่พบบ่อย

| อาการ | สาเหตุ |
|---|---|
| เปิด LoginServer แล้วปิดทันที | DSN/ชื่อ DB/รหัสผ่านผิด หรือ ODBC เป็น 64-bit |
| ล็อกอินค้าง / ขึ้น "Server Maintenance" | SessionServer ไม่ทำงาน หรือ IP/พอร์ตใน config ไม่ตรง |
| เข้าเกมแล้วหลุดตอนเลือกตัวละคร | AgentServer/FieldServer ไม่ทำงาน หรือ DB `RanGame1` ไม่ครบ |
| เปิดแมพไม่ได้ | `mapslist` / ไฟล์ `.wld` ไม่ครบ (ข้อมูลเกมอยู่ใน Client-TH.zip) |
| ตัวเลข/ภาษาไทยเพี้ยน | ต้องลง ThaiPack และตั้ง locale ตาม `RAN-EP7-ThaiPack-FamHawaii.zip` |

---

## 8. ความปลอดภัยเบื้องต้น

- อย่าใช้ `sa` ใน production — สร้าง user เฉพาะและจำกัดสิทธิ์
- อย่าเปิดพอร์ต SQL (1433) ออกอินเทอร์เน็ต
- เปลี่ยนรหัสผ่าน GM/DB ก่อนเปิดให้คนอื่นเข้า
