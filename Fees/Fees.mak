# Microsoft Developer Studio Generated NMAKE File, Based on Fees.dsp
!IF "$(CFG)" == ""
CFG=Fees - Win32 Debug
!MESSAGE No configuration specified. Defaulting to Fees - Win32 Debug.
!ENDIF 

!IF "$(CFG)" != "Fees - Win32 Release" && "$(CFG)" != "Fees - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Fees.mak" CFG="Fees - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Fees - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "Fees - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 

!IF  "$(CFG)" == "Fees - Win32 Release"

OUTDIR=.\Release
INTDIR=.\Release
# Begin Custom Macros
OutDir=.\Release
# End Custom Macros

ALL : "$(OUTDIR)\Fees.dll"


CLEAN :
	-@erase "$(INTDIR)\AsbuiltDetails.obj"
	-@erase "$(INTDIR)\calendar.obj"
	-@erase "$(INTDIR)\ConsultancyComponents.obj"
	-@erase "$(INTDIR)\ControlProperty.obj"
	-@erase "$(INTDIR)\DetailProperty.obj"
	-@erase "$(INTDIR)\DFCComponents.obj"
	-@erase "$(INTDIR)\Fees.obj"
	-@erase "$(INTDIR)\Fees.pch"
	-@erase "$(INTDIR)\Fees.res"
	-@erase "$(INTDIR)\FeesDoc.obj"
	-@erase "$(INTDIR)\FeesTypes.obj"
	-@erase "$(INTDIR)\FeesView.obj"
	-@erase "$(INTDIR)\InflationAdjustment.obj"
	-@erase "$(INTDIR)\ProjectComponents.obj"
	-@erase "$(INTDIR)\ProjectPersonnels.obj"
	-@erase "$(INTDIR)\PropertyValue.obj"
	-@erase "$(INTDIR)\RegAdj.obj"
	-@erase "$(INTDIR)\SettingOutDetails.obj"
	-@erase "$(INTDIR)\StdAfx.obj"
	-@erase "$(INTDIR)\vc60.idb"
	-@erase "$(OUTDIR)\Fees.dll"
	-@erase "$(OUTDIR)\Fees.exp"
	-@erase "$(OUTDIR)\Fees.lib"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

CPP=cl.exe
CPP_PROJ=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /Fp"$(INTDIR)\Fees.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

.c{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.c{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

MTL=midl.exe
MTL_PROJ=/nologo /D "NDEBUG" /mktyplib203 /win32 
RSC=rc.exe
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Fees.res" /d "NDEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Fees.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=/nologo /subsystem:windows /dll /incremental:no /pdb:"$(OUTDIR)\Fees.pdb" /machine:I386 /def:".\Fees.def" /out:"$(OUTDIR)\Fees.dll" /implib:"$(OUTDIR)\Fees.lib" 
DEF_FILE= \
	".\Fees.def"
LINK32_OBJS= \
	"$(INTDIR)\AsbuiltDetails.obj" \
	"$(INTDIR)\calendar.obj" \
	"$(INTDIR)\ConsultancyComponents.obj" \
	"$(INTDIR)\ControlProperty.obj" \
	"$(INTDIR)\DetailProperty.obj" \
	"$(INTDIR)\DFCComponents.obj" \
	"$(INTDIR)\Fees.obj" \
	"$(INTDIR)\FeesDoc.obj" \
	"$(INTDIR)\FeesTypes.obj" \
	"$(INTDIR)\FeesView.obj" \
	"$(INTDIR)\InflationAdjustment.obj" \
	"$(INTDIR)\ProjectComponents.obj" \
	"$(INTDIR)\ProjectPersonnels.obj" \
	"$(INTDIR)\PropertyValue.obj" \
	"$(INTDIR)\RegAdj.obj" \
	"$(INTDIR)\SettingOutDetails.obj" \
	"$(INTDIR)\StdAfx.obj" \
	"$(INTDIR)\Fees.res"

"$(OUTDIR)\Fees.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"

OUTDIR=c:\TopoPlanEx\Debug
INTDIR=.\Debug
# Begin Custom Macros
OutDir=c:\TopoPlanEx\Debug
# End Custom Macros

ALL : "$(OUTDIR)\Fees.dll" ".\TopoPlan.bsc"


CLEAN :
	-@erase "$(INTDIR)\AsbuiltDetails.obj"
	-@erase "$(INTDIR)\AsbuiltDetails.sbr"
	-@erase "$(INTDIR)\calendar.obj"
	-@erase "$(INTDIR)\calendar.sbr"
	-@erase "$(INTDIR)\ConsultancyComponents.obj"
	-@erase "$(INTDIR)\ConsultancyComponents.sbr"
	-@erase "$(INTDIR)\ControlProperty.obj"
	-@erase "$(INTDIR)\ControlProperty.sbr"
	-@erase "$(INTDIR)\DetailProperty.obj"
	-@erase "$(INTDIR)\DetailProperty.sbr"
	-@erase "$(INTDIR)\DFCComponents.obj"
	-@erase "$(INTDIR)\DFCComponents.sbr"
	-@erase "$(INTDIR)\Fees.obj"
	-@erase "$(INTDIR)\Fees.pch"
	-@erase "$(INTDIR)\Fees.res"
	-@erase "$(INTDIR)\Fees.sbr"
	-@erase "$(INTDIR)\FeesDoc.obj"
	-@erase "$(INTDIR)\FeesDoc.sbr"
	-@erase "$(INTDIR)\FeesTypes.obj"
	-@erase "$(INTDIR)\FeesTypes.sbr"
	-@erase "$(INTDIR)\FeesView.obj"
	-@erase "$(INTDIR)\FeesView.sbr"
	-@erase "$(INTDIR)\InflationAdjustment.obj"
	-@erase "$(INTDIR)\InflationAdjustment.sbr"
	-@erase "$(INTDIR)\ProjectComponents.obj"
	-@erase "$(INTDIR)\ProjectComponents.sbr"
	-@erase "$(INTDIR)\ProjectPersonnels.obj"
	-@erase "$(INTDIR)\ProjectPersonnels.sbr"
	-@erase "$(INTDIR)\PropertyValue.obj"
	-@erase "$(INTDIR)\PropertyValue.sbr"
	-@erase "$(INTDIR)\RegAdj.obj"
	-@erase "$(INTDIR)\RegAdj.sbr"
	-@erase "$(INTDIR)\SettingOutDetails.obj"
	-@erase "$(INTDIR)\SettingOutDetails.sbr"
	-@erase "$(INTDIR)\StdAfx.obj"
	-@erase "$(INTDIR)\StdAfx.sbr"
	-@erase "$(INTDIR)\vc60.idb"
	-@erase "$(INTDIR)\vc60.pdb"
	-@erase "$(OUTDIR)\Fees.dll"
	-@erase "$(OUTDIR)\Fees.exp"
	-@erase "$(OUTDIR)\Fees.lib"
	-@erase ".\TopoPlan.bsc"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP=cl.exe
CPP_PROJ=/nologo /MDd /W3 /Gm /GX /ZI /Od /I "C:\Program Files\HTML Help Workshop\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "FEES_IMPL" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\Fees.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /GZ /c 

.c{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.c{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

MTL=midl.exe
MTL_PROJ=/nologo /D "_DEBUG" /mktyplib203 /win32 
RSC=rc.exe
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Fees.res" /d "_DEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"TopoPlan.bsc" 
BSC32_SBRS= \
	"$(INTDIR)\AsbuiltDetails.sbr" \
	"$(INTDIR)\calendar.sbr" \
	"$(INTDIR)\ConsultancyComponents.sbr" \
	"$(INTDIR)\ControlProperty.sbr" \
	"$(INTDIR)\DetailProperty.sbr" \
	"$(INTDIR)\DFCComponents.sbr" \
	"$(INTDIR)\Fees.sbr" \
	"$(INTDIR)\FeesDoc.sbr" \
	"$(INTDIR)\FeesTypes.sbr" \
	"$(INTDIR)\FeesView.sbr" \
	"$(INTDIR)\InflationAdjustment.sbr" \
	"$(INTDIR)\ProjectComponents.sbr" \
	"$(INTDIR)\ProjectPersonnels.sbr" \
	"$(INTDIR)\PropertyValue.sbr" \
	"$(INTDIR)\RegAdj.sbr" \
	"$(INTDIR)\SettingOutDetails.sbr" \
	"$(INTDIR)\StdAfx.sbr"

".\TopoPlan.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
LINK32_FLAGS=Htmlhelp.lib /nologo /subsystem:windows /dll /profile /debug /machine:I386 /def:".\Fees.def" /out:"$(OUTDIR)\Fees.dll" /implib:"$(OUTDIR)\Fees.lib" /libpath:"C:\Program Files\HTML Help Workshop\Lib" 
LINK32_OBJS= \
	"$(INTDIR)\AsbuiltDetails.obj" \
	"$(INTDIR)\calendar.obj" \
	"$(INTDIR)\ConsultancyComponents.obj" \
	"$(INTDIR)\ControlProperty.obj" \
	"$(INTDIR)\DetailProperty.obj" \
	"$(INTDIR)\DFCComponents.obj" \
	"$(INTDIR)\Fees.obj" \
	"$(INTDIR)\FeesDoc.obj" \
	"$(INTDIR)\FeesTypes.obj" \
	"$(INTDIR)\FeesView.obj" \
	"$(INTDIR)\InflationAdjustment.obj" \
	"$(INTDIR)\ProjectComponents.obj" \
	"$(INTDIR)\ProjectPersonnels.obj" \
	"$(INTDIR)\PropertyValue.obj" \
	"$(INTDIR)\RegAdj.obj" \
	"$(INTDIR)\SettingOutDetails.obj" \
	"$(INTDIR)\StdAfx.obj" \
	"$(INTDIR)\Fees.res"

"$(OUTDIR)\Fees.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 


!IF "$(NO_EXTERNAL_DEPS)" != "1"
!IF EXISTS("Fees.dep")
!INCLUDE "Fees.dep"
!ELSE 
!MESSAGE Warning: cannot find "Fees.dep"
!ENDIF 
!ENDIF 


!IF "$(CFG)" == "Fees - Win32 Release" || "$(CFG)" == "Fees - Win32 Debug"
SOURCE=.\AsbuiltDetails.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\AsbuiltDetails.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\AsbuiltDetails.obj"	"$(INTDIR)\AsbuiltDetails.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\calendar.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\calendar.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\calendar.obj"	"$(INTDIR)\calendar.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\ConsultancyComponents.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\ConsultancyComponents.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\ConsultancyComponents.obj"	"$(INTDIR)\ConsultancyComponents.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\ControlProperty.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\ControlProperty.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\ControlProperty.obj"	"$(INTDIR)\ControlProperty.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\DetailProperty.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\DetailProperty.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\DetailProperty.obj"	"$(INTDIR)\DetailProperty.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\DFCComponents.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\DFCComponents.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\DFCComponents.obj"	"$(INTDIR)\DFCComponents.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\Fees.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\Fees.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\Fees.obj"	"$(INTDIR)\Fees.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\Fees.rc

"$(INTDIR)\Fees.res" : $(SOURCE) "$(INTDIR)"
	$(RSC) $(RSC_PROJ) $(SOURCE)


SOURCE=.\FeesDoc.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\FeesDoc.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\FeesDoc.obj"	"$(INTDIR)\FeesDoc.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\FeesTypes.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\FeesTypes.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\FeesTypes.obj"	"$(INTDIR)\FeesTypes.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\FeesView.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\FeesView.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\FeesView.obj"	"$(INTDIR)\FeesView.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\InflationAdjustment.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\InflationAdjustment.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\InflationAdjustment.obj"	"$(INTDIR)\InflationAdjustment.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\ProjectComponents.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\ProjectComponents.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\ProjectComponents.obj"	"$(INTDIR)\ProjectComponents.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\ProjectPersonnels.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\ProjectPersonnels.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\ProjectPersonnels.obj"	"$(INTDIR)\ProjectPersonnels.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\PropertyValue.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\PropertyValue.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\PropertyValue.obj"	"$(INTDIR)\PropertyValue.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\RegAdj.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\RegAdj.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\RegAdj.obj"	"$(INTDIR)\RegAdj.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\SettingOutDetails.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"


"$(INTDIR)\SettingOutDetails.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"


"$(INTDIR)\SettingOutDetails.obj"	"$(INTDIR)\SettingOutDetails.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Fees.pch"


!ENDIF 

SOURCE=.\StdAfx.cpp

!IF  "$(CFG)" == "Fees - Win32 Release"

CPP_SWITCHES=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /Fp"$(INTDIR)\Fees.pch" /Yc"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\StdAfx.obj"	"$(INTDIR)\Fees.pch" : $(SOURCE) "$(INTDIR)"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ELSEIF  "$(CFG)" == "Fees - Win32 Debug"

CPP_SWITCHES=/nologo /MDd /W3 /Gm /GX /ZI /Od /I "C:\Program Files\HTML Help Workshop\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "FEES_IMPL" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\Fees.pch" /Yc"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /GZ /c 

"$(INTDIR)\StdAfx.obj"	"$(INTDIR)\StdAfx.sbr"	"$(INTDIR)\Fees.pch" : $(SOURCE) "$(INTDIR)"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ENDIF 


!ENDIF 

