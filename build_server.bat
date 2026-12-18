@echo off
REM ============================================================
REM  build_server.bat — คอมไพล์เซิร์ฟเวอร์ RAN EP7 (Win32 Release)
REM  วางไฟล์นี้ไว้ที่โฟลเดอร์รากเดียวกับ LoginServer\ , netserverLib\ , Smtm2022.sln
REM  ต้องมี Visual Studio 2022 + "x86 Native Tools Command Prompt"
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

echo === เตรียม ODBC header (sql.h) ===
if not exist sql\include mkdir sql\include
for /f "delims=" %%D in ('dir /b /ad /o-n "C:\Program Files (x86)\Windows Kits\10\Include" 2^>nul') do (
  if exist "C:\Program Files (x86)\Windows Kits\10\Include\%%D\um\sql.h" (
    copy /y "C:\Program Files (x86)\Windows Kits\10\Include\%%D\um\sql*.h" sql\include\ >nul
    copy /y "C:\Program Files (x86)\Windows Kits\10\Include\%%D\um\odbcinst.h" sql\include\ >nul
    goto :got_sdk
  )
)
:got_sdk

echo === Build servers (%CONFIG% ^| %PLAT%) ===
for %%P in (LoginServer SessionServer AgentServer FieldServer GameServer BoardServer ServerController ServerManager ServerMessanger ReportFiles MinWebLauncher AutoPatchMan PatchPrimeMan RanOnlienInstaller) do (
  if exist "%%P\%%P.vcxproj" (
    echo --- %%P ---
    msbuild "%%P\%%P.vcxproj" /m /v:m /p:Configuration=%CONFIG% /p:Platform=%PLAT% /flp:LogFile=build_%%P.log;Verbosity=normal
    if errorlevel 1 echo [FAIL] %%P  ^(ดู build_%%P.log^)
  )
)

echo.
echo === เสร็จแล้ว — หาไฟล์ .exe ใน _RBuildData / Release / _Bin ===
dir /s /b *.exe 2>nul | findstr /i "\\Release\\ _RBuildData _Bin" 
echo.
pause
endlocal
