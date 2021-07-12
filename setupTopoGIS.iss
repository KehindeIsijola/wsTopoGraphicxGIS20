;contribute: http://github.com/stfx/innodependencyinstaller
;original article: http://codeproject.com/Articles/20868/NET-Framework-1-1-2-0-3-5-Installer-for-InnoSetup

;comment out product defines to disable installing them
;#define use_iis
;#define use_kb835732

;#define use_msi20
;#define use_msi31
;#define use_msi45

;#define use_ie6

;#define use_dotnetfx11
;#define use_dotnetfx11lp

;#define use_dotnetfx20
;#define use_dotnetfx20lp

;#define use_dotnetfx35
;#define use_dotnetfx35lp

;#define use_dotnetfx40
;#define use_wic

;#define use_dotnetfx45
#define use_dotnetfx46
#define use_dotnetfx47

#define use_msiproduct
;#define use_vc2005
;#define use_vc2008
;#define use_vc2010
;#define use_vc2012
;#define use_vc2013
#define use_vc2015
;#define use_vc2017
;#define use_vc2019

;requires dxwebsetup.exe in src dir
;#define use_directxruntime

;#define use_mdac28
;#define use_jet4sp8

;#define use_sqlcompact35sp2

;#define use_sql2005express
;#define use_sql2008express

;TopoGraphicxGIS
#define MyAppName "TopoGraphicxGIS"
;#define MyDxfAppName "TopoGraphicxGIS"
#define MyAppVersion "2.1.0.0"
#define MyAppPublisher "Kehinde Isijola And Co"
#define MyAppURL "http://www.isurvey.com.ng/"
#define MyAppExeName "TopoGraphicxGIS.exe"
#define MydxfAppName "kicDxfWriter.exe"
#define MyProgramIcon "C:\TopoGraphicxGIS20\res\TopoGraphicxGISICON.ico"
#define MyOutDir "C:\Users\KEHINDE ISIJOLA\Dropbox\TopoGraphicxGIS\TopoGraphicxGIS3.0.0.0"
#define MyReadMeInfo "C:\TopoGraphicxGIS20\HelpFiles\ReadMeInfo.txt"
#define MyReadMeFile "C:\TopoGraphicxGIS20\HelpFiles\ReadMe.rtf"
#define MyLicenseFile "C:\TopoGraphicxGIS20\HelpFiles\Licensefile.rtf"
#define MyWizardImageFile "C:\TopoGraphicxGIS20\HelpFiles\images\t9smallBMP.bmp"
#define MySource "C:\TopoGraphicxGIS20\Release\"
#define MyHelpDir "C:\TopoGraphicxGIS20\HelpFiles\"
; MapWinGIS
#define MWGAppName "MapWinGIS"
#define MWGAppVersion "5.0.0.0"
#define MWGAppPublisher "MapWindow Open Source GIS Community"
#define MWGAppURL "http://www.mapwindow.org"
#define SetupLocation "C:\dev\MapWinGIS\src\InnoSetup"
#define BinLocation "C:\dev\MapWinGIS"

#ifdef x64BitVersion
  #define CPU "x64"
  #define vcredist "vcredist_x64_2015.exe"
  #define MWGSourceDir BinLocation + "\x64\"
  #define SystemFlag "64bit"
#else
  #define CPU "Win32"
  #define vcredist "vcredist_x86-2015.exe"
  #define MWGSourceDir BinLocation
  #define SystemFlag "32bit"
#endif

[Setup]
; TopoGraphicxGIS
; NOTE: The value of AppId uniquely identifies this application.
; Do not use the same AppId value in installers for other applications.
; (To generate a new GUID, click Tools | Generate GUID inside the IDE.)
AppId={{6827D25B-014F-4191-8BD2-F95566AE9B71}}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppVerName={#MyAppName} {#MyAppVersion}
AppCopyright=Copyright © 2000-2019 {#MyAppPublisher}
AppComments=This package will install {#MyAppName} {#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppUpdatesURL=http://...
#ifdef x64BitVersion
VersionInfoTextVersion={#MyAppVersion} 64Bit
VersionInfoProductTextVersion={#MyAppVersion} 64Bit
#else
VersionInfoTextVersion={#MyAppVersion}
VersionInfoProductTextVersion={#MyAppVersion}
#endif
VersionInfoVersion={#MyAppVersion}
VersionInfoCompany={#MyAppPublisher}
VersionInfoProductName={#MyAppName}
VersionInfoProductVersion={#MyAppVersion}
;VersionInfoDescription=MapWindow Open Source GIS [www.mapwindow.org]
DefaultGroupName={#MyAppName}
DefaultDirName={commonpf}\{#MyAppName}
UninstallDisplayIcon={app}\{#MyAppExeName}
SourceDir=.
AllowNoIcons=yes
SolidCompression=yes
LicenseFile={#MyLicenseFile}
;C:\TopoGraphicxGIS20\HelpFiles\Licensefile.rtf
InfoBeforeFile={#MyReadMeFile}
;C:\TopoGraphicxGIS20\HelpFiles\ReadMe.rtf
InfoAfterFile={#MyReadMeInfo}
;C:\TopoGraphicxGIS20\HelpFiles\ReadMeInfo.txt
OutputDir={#MyOutDir}
;C:\Users\KEHINDE ISIJOLA\Dropbox\TopoGraphicxGIS\TopoGraphicxGIS3.0.0.0
OutputBaseFilename=setupTopoGIS
OutputManifestFile=TopoSetup-Manifest.txt
;SetupIconFile={#MyProgramIcon}
SetupIconFile="C:\TopoGraphicxGIS20\HelpFiles\Images\TopoGraphicxGIS.ico"
AppMutex=_TopoGraphicxGISMutex
AppSupportPhone=+2348033027256
UserInfoPage=yes
DefaultUserInfoName ={sysuserinfoname}
DefaultUserInfoOrg = {sysuserinfoorg} 
DefaultUserInfoSerial = xxxx-xxxx-xxxx-xxxx
UninstallLogMode=append
DisableWelcomePage = no
;MinVersion default value: "0,5.0 (Windows 2000+) if Unicode Inno Setup, else 4.0,4.0 (Windows 95+)"
;MinVersion=0,5.0
PrivilegesRequired=admin
WizardImageFile={#MyWizardImageFile}
;WizardSmallImageFile=
;C:\TopoGraphicxGIS20\HelpFiles\images\t9smallBMP.bmp
; downloading and installing dependencies will only work if the memo/ready page is enabled (default and current behaviour)
DisableReadyPage=no
DisableReadyMemo=no
WindowVisible=yes

; supported languages
#include "scripts\lang\english.iss"
#include "scripts\lang\german.iss"
#include "scripts\lang\french.iss"
#include "scripts\lang\italian.iss"
#include "scripts\lang\dutch.iss"
;#include  "scripts\lang\Afrikaans.isl"
;#include  "scripts\lang\Albanian.isl"
;#include  "scripts\lang\Arabic.isl"
;#include  "scripts\lang\Basque.isl"
;#include  "scripts\lang\Belarusian.isl"
;#include  "scripts\lang\Bosnian.isl"
;#include  "scripts\lang\BrazilianPortuguese.isl"
;#include  "scripts\lang\Bulgarian.isl"
;#include  "scripts\lang\Catalan.isl"
;#include  "scripts\lang\ChineseSimplified.isl"
;#include  "scripts\lang\ChineseTraditional.isl"
;#include  "scripts\lang\Corsican.isl"
;#include  "scripts\lang\Czech.isl"
;#include  "scripts\lang\Danish.isl"
;#include  "scripts\lang\Dutch.isl"
;#include  "scripts\lang\Estonian.isl"
;#include  "scripts\lang\Finnish.isl"
;#include  "scripts\lang\French.isl"
;#include  "scripts\lang\Galician.isl"
;#include  "scripts\lang\German.isl"
;#include  "scripts\lang\Greek.isl"
;#include  "scripts\lang\Hebrew.isl"
;#include  "scripts\lang\Hungarian.isl"
;#include  "scripts\lang\Icelandic.isl"
;#include  "scripts\lang\Indonesian.isl"
;#include  "scripts\lang\Italian.isl"
;#include  "scripts\lang\Korean.isl"
;#include  "scripts\lang\Lithuanian.isl"
;#include  "scripts\lang\Luxemburgish.isl"
;#include  "scripts\lang\Macedonian.isl"
;#include  "scripts\lang\Malaysian.isl"
;"nepali"#include  "scripts\lang\Nepali.islu"
;#include  "scripts\lang\Norwegian.isl"
;#include  "scripts\lang\Portuguese.isl"
;#include  "scripts\lang\Romanian.isl"
;#include  "scripts\lang\SerbianCyrillic.isl"
;#include  "scripts\lang\SerbianLatin.isl"
;#include  "scripts\lang\Slovak.isl"
;#include  "scripts\lang\Slovenian.isl"
;#include  "scripts\lang\Spanish.isl"
;#include  "scripts\lang\Swedish.isl"
;#include  "scripts\lang\Tatar.isl"
;#include  "scripts\lang\Turkish.isl"
;#include  "scripts\lang\Ukrainian.isl"

#ifdef UNICODE
#include "scripts\lang\polish.iss"
#include "scripts\lang\russian.iss"
#include "scripts\lang\japanese.iss"
#endif

[Messages]
BeveledLabel=TopoGraphicxGIS Survey Package with MapWinGIS Open Source

[Components]
Name: "TopoGIS"; Description: "Core files for TopoGraphicxGIS"; Types: full custom compact; Flags: fixed
Name: "MapWinGIS_Core"; Description: "Core files for MapWinGIS"; Types: full custom compact; Flags: fixed
Name: "DxfWriter"; Description: "Add DxfWriter support"; Types: full custom
Name: "RtkLib"; Description: "Add Rtklib Components"; Types: full custom
Name: "Common_Stuff"; Description: "Add common files"; Types: full custom
Name: "Help_Files"; Description: "Add  Help Files"; Types: full custom
Name: "Sample_Files"; Description: "Add Sample Files"; Types: full custom

;Name: "HDF5"; Description: "Add Hierarchical Data Format Release 5 support"; Types: full custom
;Name: "MapWinGIS_Delphi"; Description: "Delphi Unit Source file (MapWinGIS_TLB.pas). If you don't know what it is you probably won't need it."; Types: full custom

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"
Name: "quicklaunchicon"; Description: "{cm:CreateQuickLaunchIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
Source: "{#MySource}TopoGraphicxGIS.exe"; DestDir: "{app}"; Flags: ignoreversion; Components: TopoGIS 
Source: "{#MySource}kicDxfWriter.exe"; DestDir: "{app}"; Flags: ignoreversion; Components: DxfWriter
Source: "{#MySource}myProjectionViewer.dll"; DestDir: "{app}"; Flags: ignoreversion; Components: TopoGIS
Source: "{#MySource}GeoReference.dll"; DestDir: "{app}"; Flags: ignoreversion; Components: TopoGIS;
Source: "{#MySource}kicDxfDoc.dll"; DestDir: "{app}"; Flags: ignoreversion; Components: Common_Stuff
Source: "C:\MSHFLXGD\MSFLXGRD.OCX"; DestDir: "{sys}"; Flags: restartreplace sharedfile regserver; Components: TopoGIS
Source: "{#MySource}netDxf.dll"; DestDir: "{app}"; Flags: ignoreversion; Components: Common_Stuff  
Source: "{#MySource}PropertyGridEx.dll"; DestDir: "{app}"; Flags: ignoreversion; Components: DxfWriter
Source: "{#MySource}STAR.DAT"; DestDir: "{app}"; Flags: ignoreversion; Components: TopoGIS
Source: "{#MySource}TPMS.dll"; DestDir: "{app}"; Flags: ignoreversion; Components: TopoGIS
Source: "{#MyHelpDir}KicDxfCreator.chm"; DestDir: "{app}\HelpFiles\"; Flags: ignoreversion; Components: Help_Files
Source: "{#MyHelpDir}Licensefile.rtf"; DestDir: "{app}\HelpFiles\"; Flags: ignoreversion; Components: TopoGIS
Source: "{#MyHelpDir}TopoGraphicxGIS.chm"; DestDir: "{app}\HelpFiles\"; Flags: ignoreversion; Components: Help_Files
Source: "{#MyHelpDir}Tptips.txt"; DestDir: "{app}\HelpFiles\"; Flags: ignoreversion; Components: TopoGIS
Source: "{#MySource}TopoSample\*.*"; DestDir: "{app}\TopoSample\"; Flags: ignoreversion; Components: Sample_Files 
; NOTE: Don't use "Flags: ignoreversion" on any shared system files
Source: "{#MySource}Projections\*.*"; DestDir: "{app}\Projections\"; Flags: ignoreversion; Components: TopoGIS
Source: "{#MySource}icons\*.*"; DestDir: "{app}\icons\"; Flags: ignoreversion; Components: TopoGIS
Source: "{#MWGSourceDir}\*.dll"; DestDir: "{app}"; Flags: ignoreversion {#SystemFlag}; Components: MapWinGIS_Core; Excludes: "libecwj2.dll"
Source: "{#MWGSourceDir}\MapWinGIS.ocx"; DestDir: "{app}"; Flags: ignoreversion {#SystemFlag}; Components: MapWinGIS_Core
Source: "{#MySource}MW5.Api.dll"; DestDir: "{app}"; Flags: ignoreversion; Components: MapWinGIS_Core
Source: "{#MWGSourceDir}\AxInterop.MapWinGIS.XML"; DestDir: "{app}"; Flags: ignoreversion; Components: MapWinGIS_Core
Source: "{#MWGSourceDir}\Interop.MapWinGIS.XML"; DestDir: "{app}"; Flags: ignoreversion; Components: MapWinGIS_Core
; Delphi TAB file
Source: "{#BinLocation}\Licenses\GDALLicense.rtf"; DestDir: "{app}\Licenses\"; Flags: ignoreversion; Components: MapWinGIS_Core
Source: "{#BinLocation}\Licenses\GISInternalsLicense.rtf"; DestDir: "{app}\Licenses\"; Flags: ignoreversion; Components: MapWinGIS_Core
Source: "{#BinLocation}\Licenses\MapWinGISLicense.rtf"; DestDir: "{app}\Licenses\"; Flags: ignoreversion; Components: MapWinGIS_Core
; RTKLIB files
Source: "{#MySource}rtklib\*.*"; DestDir: "{app}\rtklib\"; Flags: ignoreversion; Components: Rtklib 
;;Source: "{#MWGSourceDir}\gdalplugins\gdal_ECW_JP2ECW.dll"; DestDir: "{app}\gdalplugins\"; Flags: ignoreversion recursesubdirs createallsubdirs {#SystemFlag}; Components: ECW
;Source: "{#BinLocation}\Licenses\ECW5License.rtf"; DestDir: "{app}\Licenses\"; Flags: ignoreversion recursesubdirs createallsubdirs; Components: ECW
;Source: "{#MWGSourceDir}\gdalplugins\gdal_MrSID.dll"; DestDir: "{app}\gdalplugins\"; Flags: ignoreversion {#SystemFlag}; Components: MrSID
;Source: "{#BinLocation}\Licenses\MRSIDLicense.rtf"; DestDir: "{app}\Licenses\"; Flags: ignoreversion; Components: MrSID
;Source: "{#MWGSourceDir}\gdalplugins\gdal_netCDF.dll"; DestDir: "{app}\gdalplugins\"; Flags: ignoreversion {#SystemFlag}; Components: NetCDF
;Source: "{#BinLocation}\Licenses\NetCDFLicense.rtf"; DestDir: "{app}\Licenses\"; Flags: ignoreversion; Components: NetCDF
;Source: "{#MWGSourceDir}\gdalplugins\gdal_HDF5.dll"; DestDir: "{app}\gdalplugins\"; Flags: ignoreversion {#SystemFlag}; Components: HDF5
;Source: "{#MWGSourceDir}\gdalplugins\gdal_HDF5Image.dll"; DestDir: "{app}\gdalplugins\"; Flags: ignoreversion {#SystemFlag}; Components: HDF5
;Source: "{#BinLocation}\Licenses\HDF5License.rtf"; DestDir: "{app}\Licenses\"; Flags: ignoreversion; Components: HDF5

;; GDAL data
Source: "{#MWGSourceDir}\gdal-data\*"; DestDir: "{app}\gdal-data"; Flags: ignoreversion recursesubdirs createallsubdirs; Components: MapWinGIS_Core
Source: "{#BinLocation}\PROJ_NAD\*"; DestDir: "{app}\PROJ_NAD"; Flags: ignoreversion recursesubdirs createallsubdirs; Components: MapWinGIS_Core

;; To register the ocx:
Source: "{#SetupLocation}\regMapWinGIS.cmd"; DestDir: "{app}"; Flags: ignoreversion; Components: MapWinGIS_Core
Source: "{#SetupLocation}\unregMapWinGIS.cmd"; DestDir: "{app}"; Flags: ignoreversion; Components: MapWinGIS_Core
Source: "{#SetupLocation}\SetEnv.exe"; DestDir: "{app}"; Flags: ignoreversion; Components: MapWinGIS_Core
;; VC++ files
Source: "{#SetupLocation}\{#vcredist}"; DestDir: "{tmp}"; Flags: deleteafterinstall ignoreversion {#SystemFlag};
; NOTE: Don't use "Flags: ignoreversion" on any shared system files
Source: "{#MySource}JSONConfig.dll"; Flags: dontcopy

[Icons]
Name: "{commonprograms}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"
Name: "{commondesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon
Name: "{commondesktop}\{#MyDxfAppName}"; Filename: "{app}\{#MydxfAppName}"; Tasks: desktopicon
;Name: "{userappdata}\Microsoft\Internet Explorer\Quick Launch\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: quicklaunchicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; Flags: nowait postinstall skipifsilent
; Install VC++ 2017 if needed:
#ifdef x64BitVersion
Filename: "{tmp}\{#vcredist}"; Parameters: "/quiet"; Flags: waituntilterminated; Check: VCRedistNeedsInstall_x64()
#else
Filename: "{tmp}\{#vcredist}"; Parameters: "/quiet"; Flags: waituntilterminated; Check: VCRedistNeedsInstall_x86()
#endif
;Run some command files:
Filename: "{app}\regMapWinGIS.cmd"; WorkingDir: "{app}"; Flags: runhidden
;Filename: "https://www.mapwindow.org/documentation/mapwingis4.9/getting_started.html?utm_source=MWv50&utm_medium=cpc&utm_campaign=MWGvInstaller-v{#MyAppVersion}"; Flags: shellexec runasoriginaluser postinstall nowait skipifsilent; Description: "Go to the online documentation"
;Filename: "https://www.mapwindow.org/documentation/mapwingis4.9/MapWindow49.html?utm_source=MWv50&utm_medium=cpc&utm_campaign=MWGInstaller-v{#MyAppVersion}"; Flags: shellexec runasoriginaluser postinstall nowait skipifsilent; Description: "Read about the future of MapWinGIS/MapWindow v5"
;Filename: "https://www.mapwindow.org/documentation/mapwingis4.9/version_history.html?utm_source=MWv50&utm_medium=cpc&utm_campaign=MWGInstaller-v{#MyAppVersion}"; Flags: shellexec runasoriginaluser postinstall nowait skipifsilent; Description: "Read about the changes in this version"

[UninstallRun]
Filename: "{app}\unregMapWinGIS.cmd"; WorkingDir: "{app}"; Flags: runhidden

[INI]
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Flags: uninsdeletesection
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Key: "InstallPath"; String: {app}
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Key: "InstalledDate"; String: TouchDate
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "IstallSettings";  Key: "Organisation"; String: {userinfoorg}
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Key: "ProductCode"; String: {userinfoserial}
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Key: "RegisteredOwner"; String: {userinfoname}
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Key: "ProductVersion"; String: AppVersion                        


[Registry]
;; Add location of MapWinGIS to path, needed for netcdf.dll
;; Root: "HKLM"; Subkey: "SYSTEM\CurrentControlSet\Control\Session Manager\Environment"; ValueType: "expandsz"; ValueName: "Path"; ValueData: "{olddata};{app}"; Check: NeedsAddPath(ExpandConstant('{app}'))
Root: HKLM; Subkey: "Software\{#MyAppPublisher}\{#MyAppName}\Settings"; ValueType: string; ValueName: "InstallPath"; ValueData: {app} 
Root: HKLM; Subkey: "Software\{#MyAppPublisher}\{#MyAppName}\Settings"; ValueType: string; ValueName: "InstalledDate"; ValueData: TouchDate 
Root: HKLM; Subkey: "Software\{#MyAppPublisher}\{#MyAppName}\Settings"; ValueType: string; ValueName: "Organisation"; ValueData: {userinfoorg} 
Root: HKLM; Subkey: "Software\{#MyAppPublisher}\{#MyAppName}\Settings"; ValueType: string; ValueName: "ProductCode"; ValueData: {userinfoserial} 
Root: HKLM; Subkey: "Software\{#MyAppPublisher}\{#MyAppName}\Settings"; ValueType: string; ValueName: "RegisteredOwner"; ValueData: {userinfoname} 
Root: HKLM; Subkey: "Software\{#MyAppPublisher}\{#MyAppName}\Settings"; ValueType: string; ValueName: "ProductVersion"; ValueData: AppVersion 

[InstallDelete]
;; Old ECW driver, conflicts with new driver:
;Type: files; Name: "{app}\libecwj2.dll"; Components: MapWinGIS_Core

[CustomMessages]
DependenciesDir=MyProgramDependencies
WindowsServicePack=Windows %1 Service Pack %2
CreateDesktopIcon=Create a &desktop icon

; shared code for installing the products
#include "scripts\products.iss"

; helper functions
#include "scripts\products\stringversion.iss"
#include "scripts\products\winversion.iss"
#include "scripts\products\fileversion.iss"
#include "scripts\products\dotnetfxversion.iss"

; actual products
#ifdef use_iis
#include "scripts\products\iis.iss"
#endif

#ifdef use_kb835732
#include "scripts\products\kb835732.iss"
#endif

#ifdef use_msi20
#include "scripts\products\msi20.iss"
#endif
#ifdef use_msi31
#include "scripts\products\msi31.iss"
#endif
#ifdef use_msi45
#include "scripts\products\msi45.iss"
#endif

#ifdef use_ie6
#include "scripts\products\ie6.iss"
#endif

#ifdef use_dotnetfx11
#include "scripts\products\dotnetfx11.iss"
#include "scripts\products\dotnetfx11sp1.iss"
#ifdef use_dotnetfx11lp
#include "scripts\products\dotnetfx11lp.iss"
#endif
#endif

#ifdef use_dotnetfx20
#include "scripts\products\dotnetfx20.iss"
#include "scripts\products\dotnetfx20sp1.iss"
#include "scripts\products\dotnetfx20sp2.iss"
#ifdef use_dotnetfx20lp
#include "scripts\products\dotnetfx20lp.iss"
#include "scripts\products\dotnetfx20sp1lp.iss"
#include "scripts\products\dotnetfx20sp2lp.iss"
#endif
#endif

#ifdef use_dotnetfx35
#include "scripts\products\dotnetfx35.iss"
#include "scripts\products\dotnetfx35sp1.iss"

#ifdef use_dotnetfx35lp
#include "scripts\products\dotnetfx35lp.iss"
#include "scripts\products\dotnetfx35sp1lp.iss"
#endif
#endif

#ifdef use_dotnetfx40
#include "scripts\products\dotnetfx40client.iss"
#include "scripts\products\dotnetfx40full.iss"
#endif

#ifdef use_dotnetfx45
#include "scripts\products\dotnetfx45.iss"
#endif

#ifdef use_dotnetfx46
#include "scripts\products\dotnetfx46.iss"
#endif

#ifdef use_dotnetfx47
#include "scripts\products\dotnetfx47.iss"
#endif

#ifdef use_wic
#include "scripts\products\wic.iss"
#endif

#ifdef use_msiproduct
#include "scripts\products\msiproduct.iss"
#endif
#ifdef use_vc2005
#include "scripts\products\vcredist2005.iss"
#endif
#ifdef use_vc2008
#include "scripts\products\vcredist2008.iss"
#endif
#ifdef use_vc2010
#include "scripts\products\vcredist2010.iss"
#endif
#ifdef use_vc2012
#include "scripts\products\vcredist2012.iss"
#endif
#ifdef use_vc2013
#include "scripts\products\vcredist2013.iss"
#endif
#ifdef use_vc2015
#include "scripts\products\vcredist2015.iss"
#endif
#ifdef use_vc2017
#include "scripts\products\vcredist2015.iss"
#endif
#ifdef use_vc2019
#include "scripts\products\vcredist2015.iss"
#endif

#ifdef use_directxruntime
#include "scripts\products\directxruntime.iss"
#endif

#ifdef use_mdac28
#include "scripts\products\mdac28.iss"
#endif
#ifdef use_jet4sp8
#include "scripts\products\jet4sp8.iss"
#endif

#ifdef use_sqlcompact35sp2
#include "scripts\products\sqlcompact35sp2.iss"
#endif

#ifdef use_sql2005express
#include "scripts\products\sql2005express.iss"
#endif
#ifdef use_sql2008express
#include "scripts\products\sql2008express.iss"
#endif

 [INI]
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Flags: uninsdeletesection
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Key: "InstallPath"; String: {app}
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Key: "InstalledDate"; String: TouchDate
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "IstallSettings";  Key: "Organisation"; String: {userinfoorg}
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Key: "ProductCode"; String: {userinfoserial}
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Key: "RegisteredOwner"; String: {userinfoname}
Filename: "{app}\TopoGraphicxGIS3.ini"; Section: "InstallSettings"; Key: "ProductVersion"; String: AppVersion                        

[Code]
#include "JsonParser.pas";
function JSONQueryString(FileName, Section, Key, Default: WideString; var Value: WideString; var ValueLength: Integer): Boolean;
external 'JSONQueryString@files:jsonconfig.dll stdcall';

#IFDEF UNICODE
  #DEFINE AW "W"
#ELSE
  #DEFINE AW "A"
#ENDIF

 const
  VC_2008_REDIST_X86 = '{FF66E9F6-83E7-3A3E-AF14-8DE9A809A6A4}';
  VC_2008_REDIST_X64 = '{350AA351-21FA-3270-8B7A-835434E766AD}';
  VC_2008_REDIST_IA64 = '{2B547B43-DB50-3139-9EBE-37D419E0F5FA}';
  VC_2008_SP1_REDIST_X86 = '{9A25302D-30C0-39D9-BD6F-21E6EC160475}';
  VC_2008_SP1_REDIST_X64 = '{8220EEFE-38CD-377E-8595-13398D740ACE}';
  VC_2008_SP1_REDIST_IA64 = '{5827ECE1-AEB0-328E-B813-6FC68622C1F9}';
  VC_2008_SP1_ATL_SEC_UPD_REDIST_X86 = '{1F1C2DFC-2D24-3E06-BCB8-725134ADF989}';
  VC_2008_SP1_ATL_SEC_UPD_REDIST_X64 = '{4B6C7001-C7D6-3710-913E-5BC23FCE91E6}';
  VC_2008_SP1_ATL_SEC_UPD_REDIST_IA64 = '{977AD349-C2A8-39DD-9273-285C08987C7B}';
  VC_2008_SP1_MFC_SEC_UPD_REDIST_X86 = '{9BE518E6-ECC6-35A9-88E4-87755C07200F}';
  VC_2008_SP1_MFC_SEC_UPD_REDIST_X64 = '{5FCE6D76-F5DC-37AB-B2B8-22AB8CEDB1D4}';
  VC_2008_SP1_MFC_SEC_UPD_REDIST_IA64 = '{515643D1-4E9E-342F-A75A-D1F16448DC04}';

  VC_2010_REDIST_X86 = '{196BB40D-1578-3D01-B289-BEFC77A11A1E}';
  VC_2010_REDIST_X64 = '{DA5E371C-6333-3D8A-93A4-6FD5B20BCC6E}';
  VC_2010_REDIST_IA64 = '{C1A35166-4301-38E9-BA67-02823AD72A1B}';
  VC_2010_SP1_REDIST_X86 = '{F0C3E5D1-1ADE-321E-8167-68EF0DE699A5}';
  VC_2010_SP1_REDIST_X64 = '{1D8E6291-B0D5-35EC-8441-6616F567A0F7}';
  VC_2010_SP1_REDIST_IA64 = '{88C73C1C-2DE5-3B01-AFB8-B46EF4AB41CD}';

  // http://stackoverflow.com/questions/27582762/inno-setup-for-visual-c-redistributable-package-for-visual-studio-2013
  VC_2013_REDIST_X86 = '{13A4EE12-23EA-3371-91EE-EFB36DDFFF3E}'; //Microsoft.VS.VC_RuntimeMinimumVSU_x86,v12
  VC_2013_REDIST_X64 = '{A749D8E6-B613-3BE3-8F5F-045C84EBA29B}'; //Microsoft.VS.VC_RuntimeMinimumVSU_amd64,v12

  VC_2015_REDIST_X86 = '{8F271F6C-6E7B-3D0A-951B-6E7B694D78BD}'; //Microsoft.VS.VC_RuntimeMinimumVSU_x86,v14
  VC_2015_REDIST_X64 = '{221D6DB4-46E2-333C-B09B-5F49351D0980}'; //Microsoft.VS.VC_RuntimeMinimumVSU_amd64,v14


function VCVersionInstalled(const ProductID: string): Boolean;
begin
  Result := MsiQueryProductState(ProductID) = INSTALLSTATE_DEFAULT;
end;

function VCRedistNeedsInstall_x86(): Boolean;
begin
  // here the Result must be True when you need to install your VCRedist
  // or False when you don't need to, so now it's upon you how you build
  // this statement, the following won't install your VC redist only when
  // the Visual C++ 2008 Redist (x86) and Visual C++ 2008 SP1 Redist(x86)
  // are installed for the current user
  Result := not (VCVersionInstalled(VC_2015_REDIST_X86));
end;

function VCRedistNeedsInstall_x64(): Boolean;
begin
  // here the Result must be True when you need to install your VCRedist
  // or False when you don't need to, so now it's upon you how you build
  // this statement, the following won't install your VC redist only when
  // the Visual C++ 2008 Redist (x86) and Visual C++ 2008 SP1 Redist(x86)
  // are installed for the current user
  Result := not (VCVersionInstalled(VC_2015_REDIST_X64));
end;

function NeedsAddPath(Param: string): boolean;
var
  OrigPath: string;
begin
  if not RegQueryStringValue(HKEY_LOCAL_MACHINE,
    'SYSTEM\CurrentControlSet\Control\Session Manager\Environment',
    'Path', OrigPath)
  then begin
    Result := True;
    exit;
  end;
  // look for the path with leading and trailing semicolon
  // Pos() returns 0 if not found
  Result := Pos(';' + Param + ';', ';' + OrigPath + ';') = 0;
end;

{TopoGraphicXGIS }
function SetFocus(hWnd: HWND): HWND;
  external 'SetFocus@user32.dll stdcall';
function OpenClipboard(hWndNewOwner: HWND): BOOL;
  external 'OpenClipboard@user32.dll stdcall';
function GetClipboardData(uFormat: UINT): THandle;
  external 'GetClipboardData@user32.dll stdcall';
function CloseClipboard: BOOL;
  external 'CloseClipboard@user32.dll stdcall';
function GlobalLock(hMem: THandle): PAnsiChar;
external 'GlobalLock@kernel32.dll stdcall';
function GlobalUnlock(hMem: THandle): BOOL;
external 'GlobalUnlock@kernel32.dll stdcall';

var
  SerialPage: TWizardPage;
  SerialEdits: array of TEdit;
  
  SerialString: String;
  RegisteredUser: String;
  myFileContent: String;
  FileContent: String;

const
  CF_TEXT = 1;
  VK_BACK = 8;
  SC_EDITCOUNT = 4;
  SC_CHARCOUNT = 4;
  SC_DELIMITER = '-';

 #IFNDEF Unicode
  #DEFINE CharSize 1
#ELSE
  #DEFINE CharSize 2
#ENDIF

type
  TSeekOrigin = (
    soBeginning,
    soCurrent,
    soEnd
  );

 function GetJsonRoot(Output: TJsonParserOutput): TJsonObject;
begin
  Result := Output.Objects[0];
end;

function FindJsonValue(
  Output: TJsonParserOutput; Parent: TJsonObject; Key: TJsonString;
  var Value: TJsonValue): Boolean;
var
  I: Integer;
begin
  for I := 0 to Length(Parent) - 1 do
  begin
    if Parent[I].Key = Key then
    begin
      Value := Parent[I].Value;
      Result := True;
      Exit;
    end;
  end;

  Result := False;
end;

function FindJsonObject(
  Output: TJsonParserOutput; Parent: TJsonObject; Key: TJsonString;
  var Object: TJsonObject): Boolean;
var
  JsonValue: TJsonValue;
begin
  Result :=
    FindJsonValue(Output, Parent, Key, JsonValue) and
    (JsonValue.Kind = JVKObject);

  if Result then
  begin
    Object := Output.Objects[JsonValue.Index];
  end;
end;

function FindJsonNumber(
  Output: TJsonParserOutput; Parent: TJsonObject; Key: TJsonString;
  var Number: TJsonNumber): Boolean;
var
  JsonValue: TJsonValue;
begin
  Result :=
    FindJsonValue(Output, Parent, Key, JsonValue) and
    (JsonValue.Kind = JVKNumber);

  if Result then
  begin
    Number := Output.Numbers[JsonValue.Index];
  end;
end;

function FindJsonString(
  Output: TJsonParserOutput; Parent: TJsonObject; Key: TJsonString;
  var Str: TJsonString): Boolean;
var
  JsonValue: TJsonValue;
begin
  Result :=
    FindJsonValue(Output, Parent, Key, JsonValue) and
    (JsonValue.Kind = JVKString);
  if Result then
  begin
    Str := Output.Strings[JsonValue.Index];
  end;
end;

function ParseJsonAndLogErrors(
  var JsonParser: TJsonParser; const Source: WideString): Boolean;
var
  I: Integer;
begin
  ParseJson(JsonParser, Source);

  Result := (Length(JsonParser.Output.Errors) = 0);
  if not Result then
  begin
    Log('Error parsing JSON');
    for I := 0 to Length(JsonParser.Output.Errors) - 1 do
    begin
      Log(JsonParser.Output.Errors[I]);
    end;
  end;
end;

//procedure ParseJsonString;
//var
//  Json: string;
//  JsonParser: TJsonParser;
  //I: Integer;
//  JsonRoot, InfoObject: TJsonObject;
//  UserNumber: TJsonNumber; { = Double }
//  UserString: TJsonString; { = WideString = string }
//begin
//  Json := '{"Info":{"User":2,"String":"abc"}}';
//
//  if ParseJsonAndLogErrors(JsonParser, Json) then
//  begin
//    JsonRoot := GetJsonRoot(JsonParser.Output);
//    if FindJsonObject(JsonParser.Output, JsonRoot, 'Info', InfoObject) and
//       FindJsonNumber(JsonParser.Output, InfoObject, 'User', UserNumber) and
//       FindJsonString(JsonParser.Output, InfoObject, 'String', UserString) then
//    begin
//      Log(Format('Info:User:%d', [Round(UserNumber)]));
//      Log(Format('Info:String:%s', [UserString]));
//    end;
//   end;
//
//  ClearJsonParser(JsonParser);
//end;



function readstream(fnam: string; pos : Integer): string;
var
  Stream: TFileStream;
  Count: longint;
  Buffer: string;
  Index: Integer;
begin
  Stream := TFileStream.Create(fnam, fmOpenRead or fmShareDenyWrite); 

try
    
    Count := Stream.Size
    SetLength(Buffer, 1);
    SetLength(Result, Count - pos);
    for Index := 1 to Count - pos do
    begin
      Stream.ReadBuffer(Buffer, 1);
      Result[Index] := Chr(Ord(Buffer[1]))  ;
    end;
  finally
    Stream.Free;
    end;
  end;

//Write a string txt to the file fnam.
procedure writestream(fnam: string; txt: string; pos: integer);
var
  strm: TFileStream;
  n: longint;
begin
  strm := TFileStream.Create(fnam, fmCreate);
  n := Length(txt);
  try
    strm.Position := pos;
    if pos < 0 then
    strm.Seek(Ord(pos), soFromEnd)
    else
    strm.Seek(Ord(pos), soFromBeginning);

    strm.Write(txt[1], n);
  finally
    strm.Free;
  end;
end;

function IsValidInput: Boolean;
var
  I: Integer;
begin
  Result := True;
  for I := 0 to GetArrayLength(SerialEdits) - 1 do
    if Length(SerialEdits[I].Text) < SC_CHARCOUNT then
    begin
      Result := False;
      Break;
    end;
end;

function myParseJsonString(FileName, strSerial :String; var StrValue :TJsonString): Boolean;
  Var
  Source : TStringList;

  //J : TJsonArray;
  JsonParser :TJsonParser;
  JsonRoot, UserObject: TJsonObject;

  
  begin
    Source := TStringList.Create;
    Source.LoadFromFile(FileName);
    ClearJsonParser(JsonParser);
    ParseJson(JsonParser, Source.Text);
    Source.Free;
  Result:= False;

 begin
    JsonRoot := GetJsonRoot(JsonParser.Output);
    if FindJsonObject(JsonParser.Output, JsonRoot, 'User', UserObject) and
       FindJsonString(JsonParser.Output, UserObject, 'InstalledKey', StrValue) and
       SameStr( StrValue , strSerial) then
       Result:= True;
 end;

  ClearJsonParser(JsonParser); 
end; 

function CheckSerialUnique(const ASerialNumber: WideString): Boolean;
var
  //FileName: String;
  MasterFileName: WideString;
  MasterFileContent: String;
  Default: WideString;
  StrValue: WideString;
  StrLength: Integer;
  bFileExists: Boolean;
  CRLF: String;


begin
  CRLF:= #10#13;
  MasterFileName:= '{#MySource}kicMasterReg.JSon';
    // allocate string buffer to enought length
  SetLength(StrValue, 16);
  // set the buffer length value
  StrLength := Length(StrValue);
  Default := ASerialNumber; 
      
    bFileExists := False;     
    if FileOrDirExists(MasterFileName) then 
    begin
    bFileExists := True;

  // query string value

        if myParseJsonString(MasterFileName, ASerialNumber, StrValue) then 
        begin
        MsgBox( 'Insataller Key :' +  StrValue + ' has been used' + CRLF + ' and not valid for this installation ' + CRLF + ', get new Installation Key', mbCriticalError, MB_OK);
        Result := False;
        Exit; 
        end;
    MasterFileContent := readstream(MasterFileName, 4);
    MasterFileContent := MasterFileContent + myFileContent;
    end
    else
    begin
        MasterFileContent := FileContent;
    end;
            
    SaveStringToFile(MasterFileName, MasterFileContent, false);

 end;

function WriteJSon: Boolean;
var
  FileName: String;
    
  InstallDate: String;
  Organisation : String;
  ProductCode: String;
  ComputerName: String;
  CRLF: String;
  TAB: String;
begin


  CRLF:= #10#13;
  TAB:= #9;

InstallDate:= GetDateTimeString('dd/mm/yyyy hh:nn:ss', '-', ':');
RegisteredUser:= GetUserNameString;
ProductCode:= SerialString;
Organisation:= GetIniString('IstallSettings', 'Organisation', 'Kehinde Isijola And Co', '{app}\TopoGraphicxGIS3.ini');//{userinfoorg};
ComputerName:= GetComputerNameString;
 
FileName := '{#MySource}kicUserData.JSon';

    // content of the file...
  FileContent := '{' + CRLF + '"User":' + '[' + CRLF + 
                 TAB + '{' + CRLF +
                 TAB + '  "' + 'ComputerName' +  '"' + ': ' + '"' + ComputerName      + '",' + CRLF + 
                 TAB + '  "' + 'UserOrg' +  '"' + ': ' + '"' + Organisation      + '",'  + CRLF +
                 TAB + '  "' + 'SourceURL' +  '"' + ': ' + '"' + '{#MyAppURL}'     + '",'  + CRLF +
                 TAB + '  "' + 'Package' +  '"' + ': ' + '"' + '{#MyAppName}'    + '",' + CRLF + 
                 TAB + '  "' + 'Version' + '"'  + ': ' + '"' + '{#MyAppVersion}' + '",'  + CRLF +
                 TAB + '  "' + 'DateInstalled' +  '"' + ': ' + '"' + InstallDate       + '",' + CRLF + 
                 TAB + '  "' + 'RegUser' +  '"' + ': ' + '"' + RegisteredUser    + '",' + CRLF +
                 TAB + '  "' + 'InstalledKey' +  '"' + ': ' + '"' + ProductCode       + '"' + CRLF +   
                 TAB + '}' + ']' + CRLF + '}';
 
 myFileContent := ',' + CRLF + TAB +  
                 '{' + CRLF +
                 TAB + '  "' + 'ComputerName' +  '"' + ': ' + '"' + ComputerName      + '",' + CRLF + 
                 TAB + '  "' + 'UserOrg' +  '"' + ': ' + '"' + Organisation      + '",'  + CRLF +
                 TAB + '  "' + 'SourceURL' +  '"' + ': ' + '"' + '{#MyAppURL}'     + '",'  + CRLF +
                 TAB + '  "' + 'Package' +  '"' + ': ' + '"' + '{#MyAppName}'    + '",' + CRLF + 
                 TAB + '  "' + 'Version' + '"'  + ': ' + '"' + '{#MyAppVersion}' + '",'  + CRLF +
                 TAB + '  "' + 'DateInstalled' +  '"' + ': ' + '"' + InstallDate       + '",' + CRLF + 
                 TAB + '  "' + 'RegUser' +  '"' + ': ' + '"' + RegisteredUser    + '",' + CRLF +
                 TAB + '  "' + 'InstalledKey' +  '"' + ': ' + '"' + ProductCode       + '"' + CRLF +   
                 TAB + '}' + ']' + CRLF + '}';
      
  Result := CheckSerialUnique( SerialString);
  SaveStringToFile(FileName, FileContent, false); 
  Result := True;
 
 end;

function GetClipboardText: string;
var
  Data: THandle;
begin
  Result := '';
  if OpenClipboard(0) then
  try
    Data := GetClipboardData(CF_TEXT);
    if Data <> 0 then
      Result := String(GlobalLock(Data));
  finally
    if Data <> 0 then
      GlobalUnlock(Data);
    CloseClipboard;
  end;
end;

function GetSerialNumber(ADelimiter: Char): string;
var
  I: Integer;
begin
  Result := '';
  for I := 0 to GetArrayLength(SerialEdits) - 1 do
    Result := Result + SerialEdits[I].Text + ADelimiter;
  Delete(Result, Length(Result), 1); 
end;

function TrySetSerialNumber(const ASerialNumber: string; ADelimiter: Char): Boolean;
var
  I: Integer;
  J: Integer;
begin
  Result := False;

  if Length(ASerialNumber) = ((SC_EDITCOUNT * SC_CHARCOUNT) + (SC_EDITCOUNT - 1)) then
  begin
    for I := 1 to SC_EDITCOUNT - 1 do
      if ASerialNumber[(I * SC_CHARCOUNT) + I] <> ADelimiter then
        Exit;

    for I := 0 to GetArrayLength(SerialEdits) - 1 do
    begin
      J := (I * SC_CHARCOUNT) + I + 1;
      SerialEdits[I].Text := Copy(ASerialNumber, J, SC_CHARCOUNT);
    end;

    Result := True;
  end;
end;

function TryPasteSerialNumber: Boolean;
begin
  Result := TrySetSerialNumber(GetClipboardText, SC_DELIMITER);
end;

function myCheckSerial: Boolean;
var
  I, N5, N2, N7, N4: Integer;
  sResult: String;
  begin
  Result := true;
 
  I := 0;
  N5 := 0;
  N2 := 0;
  N7:= 0;
  N4:= 0;

  sResult := '';
  SerialString := '';
  for I := 0 to GetArrayLength(SerialEdits) - 1 do
  sResult := sResult + SerialEdits[I].Text;

  SerialString:= sResult;
  I := 1;
  for I := 1 to Length(sResult)  do
  begin
        if I <= 4 then
         N5 := N5 + StrToInt(sResult[I])
        else
        if ( (I >= 5) and (I <= 8) ) then
         N2 := N2 + StrToInt(sResult[I])
        else 
        if ( (I >= 9) and (I <= 12) ) then
         N7 := N7 + StrToInt(sResult[I])
        else 
        if ( (I >= 13) and (I <= 16) ) then 
         N4 := N4 + StrToInt(sResult[I]);
          
         
  end;
  
         if (N5 mod 5) = 0 then
         Result := true
         else
         Result :=false;

         if (N2 mod 2) = 0 then
         Result := true
         else
         Result :=false;
         
         if (N7 mod 7) = 0 then
         Result := true
         else
         Result := false;
 
         if (N4 mod 4) = 0 then
         Result := true
         else
         Result := false;

  end;

procedure CurStepChanged(CurStep: TSetupStep);
begin
  Log('CurStepChanged(' + IntToStr(Ord(CurStep)) + ') called');
  if CurStep = ssInstall then
    WriteJSon;
end;

procedure OnSerialEditChange(Sender: TObject);
begin
  WizardForm.NextButton.Enabled := IsValidInput;
end;

procedure OnSerialEditKeyDown(Sender: TObject; var Key: Word;
  Shift: TShiftState);
var
  Edit: TEdit;
  EditIndex: Integer;
begin
  Edit := TEdit(Sender);
  EditIndex := Edit.TabOrder - SerialEdits[0].TabOrder;
  if (EditIndex = 0) and (Key = Ord('V')) and (Shift = [ssCtrl]) then
  begin
    if TryPasteSerialNumber then
      Key := 0;
  end
  else
  if (Key >= 32) and (Key <= 255) then
  begin
    if Length(Edit.Text) = SC_CHARCOUNT - 1 then
    begin
      if EditIndex < GetArrayLength(SerialEdits) - 1 then
        SetFocus(SerialEdits[EditIndex + 1].Handle)
      else
        SetFocus(WizardForm.NextButton.Handle);
    end;
  end
  else
  if Key = VK_BACK then
    if (EditIndex > 0) and (Edit.Text = '') and (Edit.SelStart = 0) then
      SetFocus(SerialEdits[EditIndex - 1].Handle);
end;

function NextButtonOnClick(Sender: TWizardPage): Boolean;
begin
      if myCheckSerial = false then
      Begin
      MsgBox('You must enter a valid registration key to continue installation. (Hint: XXXX-XXXX-XXXX-XXXX.)', mbError, MB_OK);
      WizardForm.CancelButton.Enabled := true;
      SetFocus(WizardForm.CancelButton.Handle);
      end;
      Result := true;
end;

procedure CreateSerialNumberPage;
var
  I: Integer;
  Edit: TEdit;
  DescLabel: TLabel;
  EditWidth: Integer;
begin
  SerialPage := CreateCustomPage(wpWelcome, 'Serial number validation',
    'Enter the valid serial number');
  SerialPage.OnNextButtonClick := @NextButtonOnClick;

  DescLabel := TLabel.Create(SerialPage);
  DescLabel.Top := 16;
  DescLabel.Left := 0;
  DescLabel.Parent := SerialPage.Surface;
  DescLabel.Caption := 'Enter valid serial number and continue the installation...';
  DescLabel.Font.Style := [fsBold];

  SetArrayLength(SerialEdits, SC_EDITCOUNT);
  EditWidth := (SerialPage.SurfaceWidth - ((SC_EDITCOUNT - 1) * 8)) div SC_EDITCOUNT;

  for I := 0 to SC_EDITCOUNT - 1 do
  begin
    Edit := TEdit.Create(SerialPage);
    Edit.Top := 40;
    Edit.Left := I * (EditWidth + 8);
    Edit.Width := EditWidth;
    Edit.CharCase := ecUpperCase;
    Edit.MaxLength := SC_CHARCOUNT;
    Edit.Parent := SerialPage.Surface;
    Edit.OnChange := @OnSerialEditChange;
    Edit.OnKeyDown := @OnSerialEditKeyDown;
    SerialEdits[I] := Edit;
  end;
end;

procedure CurPageChanged(CurPageID: Integer);
begin
    if CurPageID = SerialPage.ID then
    Begin
    WizardForm.NextButton.Enabled := IsValidInput;
    end;   
end;

procedure AboutButtonOnClick(Sender: TObject);
begin
  MsgBox('Installer For TopoGraphicxGIS Package, including kicDxfWriter and MapWinGIS.', mbInformation, mb_Ok);
end;

procedure URLLabelOnClick(Sender: TObject);
var
  ErrorCode: Integer;
begin
  ShellExecAsOriginalUser('open', 'http://www.isurvey.com.ng/', '', '', SW_SHOWNORMAL, ewNoWait, ErrorCode);
end;

procedure CreateAboutButtonAndURLLabel(ParentForm: TSetupForm; CancelButton: TNewButton);
var
  AboutButton: TNewButton;
  URLLabel: TNewStaticText;
begin
  AboutButton := TNewButton.Create(ParentForm);
  AboutButton.Left := ParentForm.ClientWidth - CancelButton.Left - CancelButton.Width;
  AboutButton.Top := CancelButton.Top;
  AboutButton.Width := CancelButton.Width;
  AboutButton.Height := CancelButton.Height;
  AboutButton.Caption := '&About...';
  AboutButton.OnClick := @AboutButtonOnClick;
  AboutButton.Parent := ParentForm;

  URLLabel := TNewStaticText.Create(ParentForm);
  URLLabel.Caption := 'www.isurvey.com.ng';
  URLLabel.Cursor := crHand;
  URLLabel.OnClick := @URLLabelOnClick;
  URLLabel.Parent := ParentForm;
  { Alter Font *after* setting Parent so the correct defaults are inherited first }
  URLLabel.Font.Style := URLLabel.Font.Style + [fsUnderline];
  if GetWindowsVersion >= $040A0000 then   { Windows 98 or later? }
    URLLabel.Font.Color := clHotLight
  else
    URLLabel.Font.Color := clBlue;
  URLLabel.Top := AboutButton.Top + AboutButton.Height - URLLabel.Height - 2;
  URLLabel.Left := AboutButton.Left + AboutButton.Width + ScaleX(20);
end;

procedure InitializeWizard;
var
  BackgroundBitmapImage: TBitmapImage;
  BackgroundBitmapText: TNewStaticText;
 
begin
  { Custom wizard pages }

  CreateSerialNumberPage;
  
  { Custom controls }

  CreateAboutButtonAndURLLabel(WizardForm, WizardForm.CancelButton);

  BackgroundBitmapImage := TBitmapImage.Create(MainForm);
  BackgroundBitmapImage.Left := 50;
  BackgroundBitmapImage.Top := 90;
  BackgroundBitmapImage.AutoSize := True;
  BackgroundBitmapImage.Bitmap := WizardForm.WizardBitmapImage.Bitmap;
  BackgroundBitmapImage.Parent := MainForm;
  
  BackgroundBitmapText := TNewStaticText.Create(MainForm);
  BackgroundBitmapText.Left := BackgroundBitmapImage.Left;
  BackgroundBitmapText.Top := BackgroundBitmapImage.Top + BackgroundBitmapImage.Height + ScaleY(8);
  BackgroundBitmapText.Caption := 'TopoGraphicxGIS BitmapImage';
  BackgroundBitmapText.Font.Color := clWhite;
  BackgroundBitmapText.Parent := MainForm;

  { Custom beveled label }

  WizardForm.BeveledLabel.Caption := ' BeveledLabel ';
end;


function InitializeSetup(): boolean;
begin
	// initialize windows version
	initwinversion();

#ifdef use_iis
	if (not iis()) then exit;
#endif

#ifdef use_msi20
	msi20('2.0'); // min allowed version is 2.0
#endif

#ifdef use_msi31
	msi31('3.1'); // min allowed version is 3.1
#endif

#ifdef use_msi45
	msi45('4.5'); // min allowed version is 4.5
#endif

#ifdef use_ie6
	ie6('5.0.2919'); // min allowed version is 5.0.2919
#endif

#ifdef use_dotnetfx11
	dotnetfx11();
#ifdef use_dotnetfx11lp
	dotnetfx11lp();
#endif
	dotnetfx11sp1();
#endif

	// install .netfx 2.0 sp2 if possible; if not sp1 if possible; if not .netfx 2.0
#ifdef use_dotnetfx20
	// check if .netfx 2.0 can be installed on this OS
	if not minwinspversion(5, 0, 3) then begin
		MsgBox(FmtMessage(CustomMessage('depinstall_missing'), [FmtMessage(CustomMessage('WindowsServicePack'), ['2000', '3'])]), mbError, MB_OK);
		exit;
	end;
	if not minwinspversion(5, 1, 2) then begin
		MsgBox(FmtMessage(CustomMessage('depinstall_missing'), [FmtMessage(CustomMessage('WindowsServicePack'), ['XP', '2'])]), mbError, MB_OK);
		exit;
	end;

	if minwinversion(5, 1) then begin
		dotnetfx20sp2();
#ifdef use_dotnetfx20lp
		dotnetfx20sp2lp();
#endif
	end else begin
		if minwinversion(5, 0) and minwinspversion(5, 0, 4) then begin
#ifdef use_kb835732
			kb835732();
#endif
			dotnetfx20sp1();
#ifdef use_dotnetfx20lp
			dotnetfx20sp1lp();
#endif
		end else begin
			dotnetfx20();
#ifdef use_dotnetfx20lp
			dotnetfx20lp();
#endif
		end;
	end;
#endif

#ifdef use_dotnetfx35
	//dotnetfx35();
	dotnetfx35sp1();
#ifdef use_dotnetfx35lp
	//dotnetfx35lp();
	dotnetfx35sp1lp();
#endif
#endif

#ifdef use_wic
	wic();
#endif

	// if no .netfx 4.0 is found, install the client (smallest)
#ifdef use_dotnetfx40
	if (not netfxinstalled(NetFx40Client, '') and not netfxinstalled(NetFx40Full, '')) then
		dotnetfx40client();
#endif

#ifdef use_dotnetfx45
	dotnetfx45(50); // min allowed version is 4.5.0
#endif

#ifdef use_dotnetfx46
	dotnetfx46(50); // min allowed version is 4.5.0
#endif

#ifdef use_dotnetfx47
	dotnetfx47(50); // min allowed version is 4.5.0
#endif

#ifdef use_vc2005
	vcredist2005('6'); // min allowed version is 6.0
#endif

#ifdef use_vc2008
	vcredist2008('9'); // min allowed version is 9.0
#endif

#ifdef use_vc2010
	vcredist2010('10'); // min allowed version is 10.0
#endif

#ifdef use_vc2012
	vcredist2012('11'); // min allowed version is 11.0
#endif

#ifdef use_vc2013
	//SetForceX86(true); // force 32-bit install of next products
	vcredist2013('12'); // min allowed version is 12.0
	//SetForceX86(false); // disable forced 32-bit install again
#endif

#ifdef use_vc2015
	vcredist2015('14'); // min allowed version is 14.0
#endif

#ifdef use_vc2017
	vcredist2017('14'); // min allowed version is 14.0
#endif

#ifdef use_directxruntime
	// extracts included setup file to temp folder so that we don't need to download it
	// and always runs directxruntime installer as we don't know how to check if it is required
	directxruntime();
#endif

#ifdef use_mdac28
	mdac28('2.7'); // min allowed version is 2.7
#endif

#ifdef use_jet4sp8
	jet4sp8('4.0.8015'); // min allowed version is 4.0.8015
#endif

#ifdef use_sqlcompact35sp2
	sqlcompact35sp2();
#endif

#ifdef use_sql2005express
	sql2005express();
#endif

#ifdef use_sql2008express
	sql2008express();
#endif

	Result := true;
end;
