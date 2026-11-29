# PROJECT STATE — ระดับหลักฐาน (อัปเดต: หลัง slice 2 @ `cf8c478`)

หลักการ: ทุกข้อระบุระดับหลักฐาน 4 ชั้น — **PARSED** (อ่านถูกต้องบน CI) →
**RENDERED (emulator)** → **VERIFIED ON DEVICE** — พร้อม Run ID + commit

## ตารางระดับหลักฐาน

| ระบบ | ระดับปัจจุบัน | Run ID @ commit | หมายเหตุ |
|---|---|---|---|
| .chf 0x0103–0x0108 (ตัวละคร) | PARSED (100% ของที่ไม่ใช่ 0x0200) | 46162179669 @ `e570c01` | B20 closure |
| .cps 0x0101–0x0107 (ชิ้นส่วน) | PARSED | 46211972425 @ `c11be2c` | ไม่เปลี่ยนจาก B19 |
| .cps 0x0108–0x0116 (ชิ้นส่วนรุ่นใหม่) | **PARSED — CLOSED** | 46215990168 @ `cf8c478` | pack 9,776/1,884; buckets+examples ครบ |
| .bin 1.x (อนิเมชัน) | PARSED | 46211972425 @ `c11be2c` | 6,219 parsed |
| .x mesh/skeleton (ตัวละคร) | PARSED | 46211972425 @ `c11be2c` | เฉพาะที่ไม่ใช่ .abf |
| phase3j suite | host 9,350/0 + CI job success | 46212297339 @ `9084000` | ชุดเดียวกันทุก run |
| GPU skinning/texture pipeline | RENDERED (emulator) | 46212297339 @ `9084000` | selftest PASS (14/14 จาก B19) |
| Character Viewer (boot จาก intent) | รอ run ถัดไป — extract ยังไม่เจอ candidate สมบูรณ์ (trace-bucket 1,213 ทำให้ piece ขาด); ได้ extract diagnostics แล้ว | 46215990168 @ `cf8c478` (bundle = ไม่สำเร็จ, มี warnings) | ระดับเป้าหมาย: RENDERED (emulator) |
| Character Viewer (ปุ่ม debug บน login) | รอ run `cf8c478` | ระบุเมื่อจบ | เฉพาะ debug build |
| APK ฝัง asset จริง (artifact) | รอ run `cf8c478` | ระบุเมื่อจบ | artifact เท่านั้น ห้าม release |
| อุปกรณ์จริง | **NOT VERIFIED ON DEVICE** | — | รอผู้ใช้ |

## Blocked ที่เปิดใหม่ไม่ได้ถ้าไม่มีซอร์สใหม่ (BLOCKERS.md)
- .abf (210) — writer `DxAttBoneDataSaveLoad.cpp` ไม่มี byte จริงจากทุกแหล่ง
- .bin 0x00000200 (9) — loader ไม่มีในซอร์สต้นฉบับ
- 0x0200 encrypted container (43 .chf + 153 .cps) — ไม่มี parser ในซอร์สที่มี

## เป้าถัดไป
1. รอบ CI `cf8c478`: ปิด B21 (buckets+examples ครบ) + ยืนยัน viewer บน emulator
2. Slice 3: หน้าเลือกตัวละคร + gesture (rotate/pinch/double-tap) + polish UI ไทย
3. ทดสอบจริงบนเครื่องผู้ใช้ (ผู้ใช้ติดตั้ง artifact + ถ่าย screenshot กลับ)
