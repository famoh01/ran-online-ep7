# B22 — Character Viewer Report (slice 1–2)

สถานะ: **TESTED (บางส่วน) — รอผล CI รอบปิด (run ของ `cf8c478`)**

## COMPLETED

### Slice 1 (`9084000`)
- Boot path เข้า Viewer: intent `viewer=1` → ข้าม login → `RANMobileEngine::StartCharacterPreview()`
  โหลดตัวละครจริงจาก `viewer_manifest.txt` → .chf → ชิ้นส่วน/เมช/สเกลเลตัน/เท็กซ์เจอร์/อนิเมชัน
  ผ่าน resolver ที่ผู้เรียกให้มา → RegisterAsset + Spawn + เล่นคลิปแรก → state `CharacterPreview`
  (render path เดิมจาก B17/B19) — ถ้าไม่มีชุดไฟล์ fallback กลับ login แอปไม่พัง
- gradle: `assets.srcDirs` รวม `viewer-assets/` (repo root)

### Slice 2 (`cf8c478`)
- **verify tool (extract)**: `--bundle-plan` รับ "candidate list" (คั่นด้วย comma) โหลด "แต่ละตัว"
  ผ่าน **loader ตัวจริงของเอนจิน** เลือกตัวแรกที่ loaded + pieces>0 + ไม่มี dependency ที่จำเป็นหลุด;
  ถ้าไม่มีตัวสมบูรณ์ เก็บตัวที่ดีที่สุดไว้และพิมพ์ไฟล์ที่หายทุกชื่อพร้อมเครื่องหมาย `NOT FOUND IN SOURCE`
  เขียน `viewer_manifest.txt` ให้ slice 1 อ่าน + รายงาน `viewer-extract: bundle chf=... files=n/m bytes=... complete=0|1`
- **failure census**: bucket ทุกก้อนมีตัวอย่างชื่อไฟล์จริงสูงสุด 3 ชื่อ (`ex:` ใต้บรรทัดนับ) และ
  แยก step annotation เป็นของตัวเอง ("Failure buckets (B21)" / "Failure examples (B21)") —
  ปัญหา cap 10 รายการ/step ที่กลืน bucket ใน run ก่อนหมดไป
- **ARM64 job**: ดาวน์โหลดแพ็กต้นฉบับ → build tool → extract bundle → ใส่ `assets/ep7auth/` →
  gradle build → **APK artifact "ranmobile-android-packages"** (เฉพาะ artifact ห้ามแนบ release สาธารณะ)
- **Emulator job**: bundle ชุดเดียวกัน → ลบ selftest → เปิดแอปด้วย intent viewer →
  screenshot `viewer_emulator.png` + log บูต viewer → artifact "android-emulator-viewer"
- **Login screen (เฉพาะ debug build `#ifndef NDEBUG`)**: ปุ่ม **VIEWER** มุมซ้ายบน
  (touch target 110×48 หน่วย = ≥48dp, สีเขียวเข้าธีม) → กดแล้วเอนจินยิง boot hook ที่ bridge
  ลงทะเบียนไว้ (ใช้ AAssetManager อ่าน `assets/ep7auth/<name>` แล้ว fallback `assets/ep7/<name>`)
  → สำเร็จเข้า Viewer / ไม่สำเร็จอยู่หน้า login (log เตือน ไม่จอดำ)
- ไม่มีไฟล์ฝั่ง server/.cfg/ฐานข้อมูลเข้า APK (bundle เฉพาะ .chf/.cps/.x/.skt/.bin/.mtf/.dds
  ที่ loader ฝั่ง client ขอเท่านั้น)

## TESTED — ระดับหลักฐาน (ตารางจริง)

| รายการ | ระดับ | Run ID + commit | ตัวเลขจริง |
|---|---|---|---|
| .chf 0x0103–0x0108 parse ครบ (B20) | **PARSED** | 46162179669 @ `e570c01` | 200/200 ที่ไม่ใช่ 0x0200 |
| .cps 0x0108–0x0116 (B21) | **PARSED — CLOSED** | **46215990168 @ `cf8c478`** | pack **9,776 parsed / 1,884 failed** (จาก 8,310/3,350); buckets ครบทุกก้อนพร้อมตัวอย่าง 3 ชื่อ (ด้านล่าง) |
| .cps เวอร์ชันเก่า 0x0101–0x0107 | PARSED | 46211972425 @ `c11be2c` | census เวอร์ชันเก่าว่างเป็นครั้งแรก |
| phase3j test suite | **9,350/0** (host, local) + CI job เดียวกันทุก run | 46212297339 @ `9084000` (job "Core C++17 tests") | ตัวเลข 9,350/0 มาจากเครื่อง host; CI รันชุดเดียวกัน (job success) |
| Emulator GPU selftest | **RENDERED (emulator)** | 46212297339 @ `9084000` (job "Android Emulator GPU verification" = success) | selftest PASS (14/14 มาจากรอบ B19, รอบล่าสุด PASS ผ่าน GPUSELFTEST_JSON) |
| Viewer บน emulator (screenshot + boot log) | รอ run ของ `cf8c478` | (ระบุตอนจบ) | รอ |
| APK ที่ฝัง asset จริง (ARM64) | รอ run ของ `cf8c478` | (ระบุตอนจบ) | artifact เท่านั้น |
| เครื่องจริง | **NOT VERIFIED ON DEVICE** | — | รอผู้ใช้ทดสอบ |

### B21 closure — failure buckets ครบ (run 46215990168 @ `cf8c478`, ไม่ถูก cap)
```
1213 x cps: truncated trace vertex influence   ex: BDN0046_M_fire.cps, BDN0046_W_fire.cps, BDN0047_1_M_fire.cps
 205 x cps: material texture name exceeds sanity limit  ex: GBN0604_w.cps, m_cos_halloween_hat01.cps, m_cos_ss2012_cap.cps
  43 x cps: truncated trace name               ex: CDN00210_m.cps, CDN00210_w.cps, CDN00220_m.cps
   9 x cps: truncated material texture name    ex: npc_teacher_mm.cps, w_cos_bird_body02.cps
   4 x cps: trace count exceeds sanity limit   ex: m_effect_gost_body.cps, m_effect_gost_body_m.cps
   2 x cps: material skip past end of buffer
   2 x cps: effect count exceeds sanity limit
  43 x chf: 0x0200 (blocked class)             ex: 20060707event.chf, market_npc_exchanger.chf, mob_bh_01.chf
 210 x skeleton (.abf DxAttBoneData — blocked)   9 x bin 0x00000200 (blocked)
 144 x .cps เวอร์ชัน 0x0200 (blocked class, cps-census)
```
สองก้อนใหญ่ (trace-influence 1,213 + material-string 205) เป็นโครงสร้าง trace/สตริงของ
writer รุ่นใหม่ที่ยังไม่มี byte ตัวอย่างเพียงพอ — ต้องมี 1 evidence round เพิ่มถึงจะ decode
ได้โดยไม่เดา (ตามกฎห้ามแต่ง layout); ที่เหลือคือกลุ่ม 0x0200 (blocked ตาม BLOCKERS.md)
และ 4 ไฟล์ trace >4,096 (sanity cap ตามออกแบบ)

### ขั้น 1 ของคำสั่ง: ตัวเลข B21 ที่ "เคยรายงาน" มาจากไหน
- **"emulator 14/14"**: มาจาก GPU selftest รอบ B19 (GPUSELFTEST_JSON verdict ผ่าน logcat บน
  emulator CI) — ไม่ใช่ตัวเลขของ B21/B22; รอบล่าสุด (46212297339 @ `9084000`) selftest ผ่าน
  (job conclusion success) แต่ไม่ใช่การรัน "14 เคส" ซ้ำในทุก run — ระบุให้ชัดว่าเป็นหลักฐาน
  คนละชั้นกับ PARSED
- **"9,350/0"**: phase3j suite รันบนเครื่อง host ที่คอมมิต `7bccc8e`→`cf8c478` (ไม่ใช่ตัวเลข CI);
  CI รัน suite เดียวกันใน job "Core C++17 tests (blocking)" ทุก push และ success ที่รอบล่าสุด
- **ตัวเลข verify ทั้งหมด** มาจาก job "Authentic EP7 asset verification" (annotations เท่านั้น —
  log/artifact ของ job นี้อ่านต่อไม่ได้จาก sandbox ซึ่งเป็นเหตุที่ census ต้องพิมพ์ย่อใน annotation)

### การเอา cap สตริงออกแบบคง bounds check (ขั้น 1 ข้อ 3)
- ต้นฉบับ consume ความยาวที่ไฟล์ประกาศโดยไม่ตรวจอะไรเลย; reader เลียนแบบโดย
  (1) bound ต่อการจอง: `len > 1 MiB` → reject (กัน allocation ยักษ์บนมือถือ),
  (2) **bounds เทียบขนาดไฟล์ที่เหลือ**: `ReadFixedString` เรียก `Ensure(len)` → เกินไฟล์จริง =
  fail ทันที (กันอ่านเลย EOF / จองเกิน),
  (3) สตริงที่ยาวกว่า path จริง (>1024) เก็บเฉพาะ prefix ที่พิมพ์ได้ ไว้ให้ชั้นเอนจินใช้ —
  stream เดินครบตามที่ประกาศเสมอ ทั้งหมดเป็นชั้นป้องกัน ไม่แตะฟอร์แมต

## FILES CREATED
- `RANMobile/Tests/ep7_authentic_cps_samples.h` (fixture ไฟล์จริง 2 ไฟล์ — B21)
- `B22_VIEWER_REPORT.md` (ไฟล์นี้), `PROJECT_STATE.md`
- `viewer-assets/ep7/README.txt`

## FILES MODIFIED (slice 1–2)
- `RANMobile/Engine/Core/RANMobileEngine.{h,cpp}` — StartCharacterPreview + viewer boot hook
- `RANMobile/Android/native_bridge.cpp` — intent viewer + AAssetManager resolver + boot hook
- `RANMobile/Android/app/build.gradle` — assets.srcDirs
- `RANMobile/UI/Login/LoginScreen.{h,cpp}` — debug VIEWER button
- `RANMobile/Tools/verify_ep7_character_assets.cpp` — candidate extract + per-bucket examples
- `.github/workflows/build-ranmobile-android.yml` — buckets/examples steps, ARM64 bundle,
  emulator viewer screenshot + artifacts

## BLOCKED (คงเดิม — BLOCKERS.md)
- `.abf` 210 ไฟล์: ไม่มี byte จริงของ `DxAttBoneDataSaveLoad.cpp` จากทุกแหล่ง → ไม่ implement
- `.bin` 0x00000200: ซอร์สต้นฉบับจริงไม่มี loader เวอร์ชันนี้
- กลุ่มเข้ารหัส 0x0200 (43 .chf + 153 .cps): ไม่มี parser ในซอร์สที่มี

## REMAINING (slice 3 — ยังไม่เริ่ม)
- หน้าเลือกตัวละคร (จาก manifest จริง) + ลากหมุน inertia / pinch zoom clamp / ดับเบิลแท็ปรีเซ็ต
- feedback/transition 200–300ms, safe area, loading/error ภาษาไทย, ปุ่มกลับ login

## ขั้นตอนบนมือถือ (สำหรับผู้ใช้)
1. เข้า GitHub → tab **Actions** → run ล่าสุดของ branch นี้ (commit `cf8c478` ขึ้นไป)
2. เลือก job **"Android ARM64 build (lib + APK/AAB)"** → download artifact
   **ranmobile-android-packages** → ติดตั้ง `app-debug.apk` (อนุญาต "ติดตั้งจากแหล่งไม่รู้จัก")
3. เปิดแอป "RAN ONLINE EP7 - FAM HAWAII" → กดปุ่มเขียว **VIEWER** มุมซ้ายบน
   (ถ้ามีชุดไฟล์ใน APK จะเข้าจอ Viewer ตัวละครจริงทันที; ถ้าไม่มีจะอยู่หน้า login เดิม)
4. ถ่าย screenshot ส่งกลับมา 2 ภาพ: (1) หน้า login เห็นปุ่ม VIEWER (2) จอ Viewer
   (หรือถ้าจอค้าง/ดำ ส่งภาพสิ่งที่เห็น + บอกรุ่นเครื่อง) — ใช้เป็นหลักฐานชั้น VERIFIED ON DEVICE
