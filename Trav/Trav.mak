# Microsoft Developer Studio Generated NMAKE File, Based on Trav.dsp
!IF "$(CFG)" == ""
CFG=Trav - Win32 Debug
!MESSAGE No configuration specified. Defaulting to Trav - Win32 Debug.
!ENDIF 

!IF "$(CFG)" != "Trav - Win32 Release" && "$(CFG)" != "Trav - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Trav.mak" CFG="Trav - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Trav - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "Trav - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 

!IF  "$(CFG)" == "Trav - Win32 Release"

OUTDIR=.\Release
INTDIR=.\Release
# Begin Custom Macros
OutDir=.\Release
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Trav.dll"

!ELSE 

ALL : "TPMS - Win32 Release" "OutFrame - Win32 Release" "$(OUTDIR)\Trav.dll"

!ENDIF 

!IF "$(RECURSE)" == "1" 
CLEAN :"OutFrame - Win32 ReleaseCLEAN" "TPMS - Win32 ReleaseCLEAN" 
!ELSE 
CLEAN :
!ENDIF 
	-@erase "$(INTDIR)\LoopProperty.obj"
	-@erase "$(INTDIR)\stdafx.obj"
	-@erase "$(INTDIR)\Trav.obj"
	-@erase "$(INTDIR)\Trav.res"
	-@erase "$(INTDIR)\TravDoc.obj"
	-@erase "$(INTDIR)\travobj.obj"
	-@erase "$(INTDIR)\TravView.obj"
	-@erase "$(INTDIR)\vc60.idb"
	-@erase "$(OUTDIR)\Trav.dll"
	-@erase "$(OUTDIR)\Trav.exp"
	-@erase "$(OUTDIR)\Trav.lib"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

CPP=cl.exe
CPP_PROJ=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /Fp"$(INTDIR)\Trav.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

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
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Trav.res" /d "NDEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Trav.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=/nologo /subsystem:windows /dll /incremental:no /pdb:"$(OUTDIR)\Trav.pdb" /machine:I386 /def:".\Trav.def" /out:"$(OUTDIR)\Trav.dll" /implib:"$(OUTDIR)\Trav.lib" 
DEF_FILE= \
	".\Trav.def"
LINK32_OBJS= \
	"$(INTDIR)\LoopProperty.obj" \
	"$(INTDIR)\stdafx.obj" \
	"$(INTDIR)\Trav.obj" \
	"$(INTDIR)\TravDoc.obj" \
	"$(INTDIR)\travobj.obj" \
	"$(INTDIR)\TravView.obj" \
	"$(INTDIR)\Trav.res" \
	"..\OutFrame\Release\OutFrame.lib" \
	"..\TPMS\Release\TPMS.lib"

"$(OUTDIR)\Trav.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Trav - Win32 Debug"

OUTDIR=c:\TopoPlanEx\Debug
INTDIR=.\Debug
# Begin Custom Macros
OutDir=c:\TopoPlanEx\Debug
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Trav.dll" ".\TopoPlan.bsc"

!ELSE 

ALL : "TPMS - Win32 Debug" "OutFrame - Win32 Debug" "$(OUTDIR)\Trav.dll" ".\TopoPlan.bsc"

!ENDIF 

!IF "$(RECURSE)" == "1" 
CLEAN :"OutFrame - Win32 DebugCLEAN" "TPMS - Win32 DebugCLEAN" 
!ELSE 
CLEAN :
!ENDIF 
	-@erase "$(INTDIR)\LoopProperty.obj"
	-@erase "$(INTDIR)\LoopProperty.sbr"
	-@erase "$(INTDIR)\stdafx.obj"
	-@erase "$(INTDIR)\stdafx.sbr"
	-@erase "$(INTDIR)\Trav.pch"
	-@erase "$(INTDIR)\TravDoc.obj"
	-@erase "$(INTDIR)\TravDoc.sbr"
	-@erase "$(INTDIR)\travobj.obj"
	-@erase "$(INTDIR)\travobj.sbr"
	-@erase "$(INTDIR)\TravView.obj"
	-@erase "$(INTDIR)\TravView.sbr"
	-@erase "$(INTDIR)\vc60.idb"
	-@erase "$(INTDIR)\vc60.pdb"
	-@erase "$(OUTDIR)\Trav.dll"
	-@erase "$(OUTDIR)\Trav.exp"
	-@erase "$(OUTDIR)\Trav.lib"
	-@erase ".\Debug\Trav.obj"
	-@erase ".\Debug\Trav.res"
	-@erase ".\Debug\Trav.sbr"
	-@erase ".\TopoPlan.bsc"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP=cl.exe
CPP_PROJ=/nologo /MDd /W3 /Gm /Gi /GX /ZI /Od /I "C:\Program Files\HTML Help Workshop\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "TRAV_IMPL" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\Trav.pch" /Yu"StdAfx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /GZ /c 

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
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Trav.res" /d "_DEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"TopoPlan.bsc" 
BSC32_SBRS= \
	"$(INTDIR)\LoopProperty.sbr" \
	"$(INTDIR)\stdafx.sbr" \
	".\Debug\Trav.sbr" \
	"$(INTDIR)\TravDoc.sbr" \
	"$(INTDIR)\travobj.sbr" \
	"$(INTDIR)\TravView.sbr"

".\TopoPlan.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
LINK32_FLAGS=Htmlhelp.lib /nologo /subsystem:windows /dll /profile /debug /machine:I386 /def:".\Trav.def" /out:"$(OUTDIR)\Trav.dll" /implib:"$(OUTDIR)\Trav.lib" /libpath:"C:\Program Files\HTML Help Workshop\Lib" 
LINK32_OBJS= \
	"$(INTDIR)\LoopProperty.obj" \
	"$(INTDIR)\stdafx.obj" \
	".\Debug\Trav.obj" \
	"$(INTDIR)\TravDoc.obj" \
	"$(INTDIR)\travobj.obj" \
	"$(INTDIR)\TravView.obj" \
	".\Debug\Trav.res" \
	"$(OUTDIR)\OutFrame.lib" \
	"$(OUTDIR)\TPMS.lib"

"$(OUTDIR)\Trav.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 


!IF "$(NO_EXTERNAL_DEPS)" != "1"
!IF EXISTS("Trav.dep")
!INCLUDE "Trav.dep"
!ELSE 
!MESSAGE Warning: cannot find "Trav.dep"
!ENDIF 
!ENDIF 


!IF "$(CFG)" == "Trav - Win32 Release" || "$(CFG)" == "Trav - Win32 Debug"
SOURCE=.\LoopProperty.cpp

!IF  "$(CFG)" == "Trav - Win32 Release"


"$(INTDIR)\LoopProperty.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trav.pch"


!ELSEIF  "$(CFG)" == "Trav - Win32 Debug"


"$(INTDIR)\LoopProperty.obj"	"$(INTDIR)\LoopProperty.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trav.pch"


!ENDIF 

SOURCE=.\stdafx.cpp

!IF  "$(CFG)" == "Trav - Win32 Release"

CPP_SWITCHES=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /Fp"$(INTDIR)\Trav.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\stdafx.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trav.pch"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ELSEIF  "$(CFG)" == "Trav - Win32 Debug"

CPP_SWITCHES=/nologo /MDd /W3 /Gm /Gi /GX /ZI /Od /I "C:\Program Files\HTML Help Workshop\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "TRAV_IMPL" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\Trav.pch" /Yc /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /GZ /c 

"$(INTDIR)\stdafx.obj"	"$(INTDIR)\stdafx.sbr"	"$(INTDIR)\Trav.pch" : $(SOURCE) "$(INTDIR)"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ENDIF 

SOURCE=.\Trav.cpp

!IF  "$(CFG)" == "Trav - Win32 Release"

CPP_SWITCHES=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /Fp"$(INTDIR)\Trav.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\Trav.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trav.pch"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ELSEIF  "$(CFG)" == "Trav - Win32 Debug"

CPP_SWITCHES=/nologo /MDd /W3 /Gm /Gi /GX /ZI /Od /I "C:\Program Files\HTML Help Workshop\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "TRAV_IMPL" /FR"Debug/" /Fp".\Debug/Trav.pch" /Yu"StdAfx.h" /Fo"Debug/" /Fd"Debug/" /FD /GZ /c 

".\Debug\Trav.obj"	".\Debug\Trav.sbr" : $(SOURCE) ".\Debug\Trav.pch"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ENDIF 

SOURCE=.\Trav.rc

!IF  "$(CFG)" == "Trav - Win32 Release"


"$(INTDIR)\Trav.res" : $(SOURCE) "$(INTDIR)"
	$(RSC) /l 0x409 /fo"$(INTDIR)\Trav.res" /d "NDEBUG" /d "_AFXDLL" $(SOURCE)


!ELSEIF  "$(CFG)" == "Trav - Win32 Debug"


".\Debug\Trav.res" : $(SOURCE)
	$(RSC) /l 0x409 /fo"Debug/Trav.res" /d "_DEBUG" /d "_AFXDLL" $(SOURCE)


!ENDIF 

SOURCE=.\TravDoc.cpp

!IF  "$(CFG)" == "Trav - Win32 Release"

CPP_SWITCHES=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /Fp"$(INTDIR)\Trav.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\TravDoc.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trav.pch"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ELSEIF  "$(CFG)" == "Trav - Win32 Debug"

CPP_SWITCHES=/nologo /MDd /W3 /Gm /Gi /GX /ZI /Od /I "C:\Program Files\HTML Help Workshop\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "TRAV_IMPL" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\Trav.pch" /Yu"StdAfx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /GZ /c 

"$(INTDIR)\TravDoc.obj"	"$(INTDIR)\TravDoc.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trav.pch"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ENDIF 

SOURCE=.\travobj.cpp

!IF  "$(CFG)" == "Trav - Win32 Release"


"$(INTDIR)\travobj.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trav.pch"


!ELSEIF  "$(CFG)" == "Trav - Win32 Debug"


"$(INTDIR)\travobj.obj"	"$(INTDIR)\travobj.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trav.pch"


!ENDIF 

SOURCE=.\TravView.cpp

!IF  "$(CFG)" == "Trav - Win32 Release"

CPP_SWITCHES=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /Fp"$(INTDIR)\Trav.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\TravView.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trav.pch"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ELSEIF  "$(CFG)" == "Trav - Win32 Debug"

CPP_SWITCHES=/nologo /MDd /W3 /Gm /Gi /GX /ZI /Od /I "C:\Program Files\HTML Help Workshop\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "TRAV_IMPL" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\Trav.pch" /Yu"StdAfx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /GZ /c 

"$(INTDIR)\TravView.obj"	"$(INTDIR)\TravView.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trav.pch"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ENDIF 

!IF  "$(CFG)" == "Trav - Win32 Release"

"OutFrame - Win32 Release" : 
   cd "\TopoPlanEx\OutFrame"
   $(MAKE) /$(MAKEFLAGS) /F .\OutFrame.mak CFG="OutFrame - Win32 Release" 
   cd "..\Trav"

"OutFrame - Win32 ReleaseCLEAN" : 
   cd "\TopoPlanEx\OutFrame"
   $(MAKE) /$(MAKEFLAGS) /F .\OutFrame.mak CFG="OutFrame - Win32 Release" RECURSE=1 CLEAN 
   cd "..\Trav"

!ELSEIF  "$(CFG)" == "Trav - Win32 Debug"

"OutFrame - Win32 Debug" : 
   cd "\TopoPlanEx\OutFrame"
   $(MAKE) /$(MAKEFLAGS) /F .\OutFrame.mak CFG="OutFrame - Win32 Debug" 
   cd "..\Trav"

"OutFrame - Win32 DebugCLEAN" : 
   cd "\TopoPlanEx\OutFrame"
   $(MAKE) /$(MAKEFLAGS) /F .\OutFrame.mak CFG="OutFrame - Win32 Debug" RECURSE=1 CLEAN 
   cd "..\Trav"

!ENDIF 

!IF  "$(CFG)" == "Trav - Win32 Release"

"TPMS - Win32 Release" : 
   cd "\TopoPlanEx\TPMS"
   $(MAKE) /$(MAKEFLAGS) /F .\TPMS.mak CFG="TPMS - Win32 Release" 
   cd "..\Trav"

"TPMS - Win32 ReleaseCLEAN" : 
   cd "\TopoPlanEx\TPMS"
   $(MAKE) /$(MAKEFLAGS) /F .\TPMS.mak CFG="TPMS - Win32 Release" RECURSE=1 CLEAN 
   cd "..\Trav"

!ELSEIF  "$(CFG)" == "Trav - Win32 Debug"

"TPMS - Win32 Debug" : 
   cd "\TopoPlanEx\TPMS"
   $(MAKE) /$(MAKEFLAGS) /F .\TPMS.mak CFG="TPMS - Win32 Debug" 
   cd "..\Trav"

"TPMS - Win32 DebugCLEAN" : 
   cd "\TopoPlanEx\TPMS"
   $(MAKE) /$(MAKEFLAGS) /F .\TPMS.mak CFG="TPMS - Win32 Debug" RECURSE=1 CLEAN 
   cd "..\Trav"

!ENDIF 


!ENDIF 

