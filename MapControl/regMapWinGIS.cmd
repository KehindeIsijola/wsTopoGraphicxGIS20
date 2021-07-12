@setlocal enableextensions
@cd /d "%~dp0\..\ocx"
regsvr32 /u MapWinGIS.ocx
regsvr32 MapWinGIS.ocx

