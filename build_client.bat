@echo off
REM ============================================================
REM  build_client.bat — คอมไพล์ไคลเอนต์ RAN EP7 (Win32 Release)
REM  โปรเจกต์ตัวเกมคือ Basic\Basic.vcxproj (ผลลัพธ์ Basic.exe)
REM  ต้องมี Visual Studio 2022 + MFC + DirectX SDK (June 2010)
REM ============================================================
setlocal
set CONFIG=%1
if "%CONFIG%"=="" set CONFIG=Release
set PLAT=Win32

where msbuild >nul 2>nul
if errorlevel 1 (
  echo [ERROR] ไม่พบ msbuild — ให้เปิดจาก "x86 Native Tools Command Prompt for VS 2022"
  pause & exit /b 1
)

echo === คอมไพล์ไลบรารีก่อน (ถ้าจำเป็น) ===
for %%P in (enginelib EngineUILib EngineSoundLib Vorbislib SoundSourceManager netclientLib RanFileSystem RanClientLib RanClientUILib GLogicText MfcExLib Basic) do (
  if exist "%%P\%%P.vcxproj" (
    echo --- %%P ---
    msbuild "%%P\%%P.vcxproj" /m /v:m /p:Configuration=%CONFIG% /p:Platform=%PLat% /flp:LogFile=build_%%P.log;Verbosity=normal
    if errorlevel 1 echo [FAIL] %%P  ^(ดู build_%%P.log^)
  )
)

set PLat=%PLat%
echo === คอมไพล์เครื่องมือแพตช์/ลอนเชอร์ ===
for %%P in (AutoPatchMan PatchPrimeMan MinWebLauncher RanOnlienInstaller VersionManager VerMan TexEncrypt xskinexp superpad) do (
  if exist "%%P\%%P.vcxproj" (
    echo --- %%P ---
    msbuild "%%P\%%P.vcxproj" /m /v:m /p:Configuration=%CONFIG% /p:Platform=%PLat% /flp:LogFile=build_%%P.log;Verbosity=normal
    if errorlevel 1 echo [FAIL] %%P  ^(ดู build_%%P.log^)
  )
)

echo.
echo === เสร็จแล้ว — ตัวเกม: Basic.exe  ^(คัดลอกเป็นชื่อที่ launcher เรียก เช่น RanClient.exe^) ===
dir /s /b Basic.exe 2>nul
echo.
pause
endlocal
