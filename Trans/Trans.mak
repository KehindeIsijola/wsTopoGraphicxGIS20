# Microsoft Developer Studio Generated NMAKE File, Based on Trans.dsp
!IF "$(CFG)" == ""
CFG=Trans - Win32 Debug
!MESSAGE No configuration specified. Defaulting to Trans - Win32 Debug.
!ENDIF 

!IF "$(CFG)" != "Trans - Win32 Release" && "$(CFG)" != "Trans - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Trans.mak" CFG="Trans - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Trans - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "Trans - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 

!IF  "$(CFG)" == "Trans - Win32 Release"

OUTDIR=.\Release
INTDIR=.\Release
# Begin Custom Macros
OutDir=.\Release
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Trans.dll"

!ELSE 

ALL : "TPMS - Win32 Release" "OutFrame - Win32 Release" "$(OUTDIR)\Trans.dll"

!ENDIF 

!IF "$(RECURSE)" == "1" 
CLEAN :"OutFrame - Win32 ReleaseCLEAN" "TPMS - Win32 ReleaseCLEAN" 
!ELSE 
CLEAN :
!ENDIF 
	-@erase "$(INTDIR)\StdAfx.obj"
	-@erase "$(INTDIR)\Trans.obj"
	-@erase "$(INTDIR)\Trans.pch"
	-@erase "$(INTDIR)\Trans.res"
	-@erase "$(INTDIR)\TransDoc.obj"
	-@erase "$(INTDIR)\TransTypes.obj"
	-@erase "$(INTDIR)\TransView.obj"
	-@erase "$(INTDIR)\vc60.idb"
	-@erase "$(OUTDIR)\Trans.dll"
	-@erase "$(OUTDIR)\Trans.exp"
	-@erase "$(OUTDIR)\Trans.lib"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

CPP=cl.exe
CPP_PROJ=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /Fp"$(INTDIR)\Trans.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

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
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Trans.res" /d "NDEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Trans.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=/nologo /subsystem:windows /dll /incremental:no /pdb:"$(OUTDIR)\Trans.pdb" /machine:I386 /def:".\Trans.def" /out:"$(OUTDIR)\Trans.dll" /implib:"$(OUTDIR)\Trans.lib" 
DEF_FILE= \
	".\Trans.def"
LINK32_OBJS= \
	"$(INTDIR)\StdAfx.obj" \
	"$(INTDIR)\Trans.obj" \
	"$(INTDIR)\TransDoc.obj" \
	"$(INTDIR)\TransTypes.obj" \
	"$(INTDIR)\TransView.obj" \
	"$(INTDIR)\Trans.res" \
	"..\OutFrame\Release\OutFrame.lib" \
	"..\TPMS\Release\TPMS.lib"

"$(OUTDIR)\Trans.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Trans - Win32 Debug"

OUTDIR=c:\TopoGraphicxGIS\Debug
INTDIR=.\Debug
# Begin Custom Macros
OutDir=c:\TopoGraphicxGIS\Debug
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Trans.dll" ".\TopoGraphicxGIS.bsc"

!ELSE 

ALL : "TPMS - Win32 Debug" "OutFrame - Win32 Debug" "$(OUTDIR)\Trans.dll" ".\TopoGraphicxGIS.bsc"

!ENDIF 

!IF "$(RECURSE)" == "1" 
CLEAN :"OutFrame - Win32 DebugCLEAN" "TPMS - Win32 DebugCLEAN" 
!ELSE 
CLEAN :
!ENDIF 
	-@erase "$(INTDIR)\StdAfx.obj"
	-@erase "$(INTDIR)\StdAfx.sbr"
	-@erase "$(INTDIR)\Trans.obj"
	-@erase "$(INTDIR)\Trans.pch"
	-@erase "$(INTDIR)\Trans.res"
	-@erase "$(INTDIR)\Trans.sbr"
	-@erase "$(INTDIR)\TransDoc.obj"
	-@erase "$(INTDIR)\TransDoc.sbr"
	-@erase "$(INTDIR)\TransTypes.obj"
	-@erase "$(INTDIR)\TransTypes.sbr"
	-@erase "$(INTDIR)\TransView.obj"
	-@erase "$(INTDIR)\TransView.sbr"
	-@erase "$(INTDIR)\vc60.idb"
	-@erase "$(INTDIR)\vc60.pdb"
	-@erase "$(OUTDIR)\Trans.dll"
	-@erase "$(OUTDIR)\Trans.exp"
	-@erase "$(OUTDIR)\Trans.lib"
	-@erase ".\TopoGraphicxGIS.bsc"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP=cl.exe
CPP_PROJ=/nologo /MDd /W3 /Gm /GX /ZI /Od /I "C:\Program Files\HTML Help Workshop\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "TRANS_IMPL" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\Trans.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /GZ /c 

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
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Trans.res" /d "_DEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"TopoGraphicxGIS.bsc" 
BSC32_SBRS= \
	"$(INTDIR)\StdAfx.sbr" \
	"$(INTDIR)\Trans.sbr" \
	"$(INTDIR)\TransDoc.sbr" \
	"$(INTDIR)\TransTypes.sbr" \
	"$(INTDIR)\TransView.sbr"

".\TopoGraphicxGIS.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
LINK32_FLAGS=Htmlhelp.lib /nologo /subsystem:windows /dll /profile /debug /machine:I386 /def:".\Trans.def" /out:"$(OUTDIR)\Trans.dll" /implib:"$(OUTDIR)\Trans.lib" /libpath:"C:\Program Files\HTML Help Workshop\Lib" 
LINK32_OBJS= \
	"$(INTDIR)\StdAfx.obj" \
	"$(INTDIR)\Trans.obj" \
	"$(INTDIR)\TransDoc.obj" \
	"$(INTDIR)\TransTypes.obj" \
	"$(INTDIR)\TransView.obj" \
	"$(INTDIR)\Trans.res" \
	"$(OUTDIR)\OutFrame.lib" \
	"$(OUTDIR)\TPMS.lib"

"$(OUTDIR)\Trans.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 


!IF "$(NO_EXTERNAL_DEPS)" != "1"
!IF EXISTS("Trans.dep")
!INCLUDE "Trans.dep"
!ELSE 
!MESSAGE Warning: cannot find "Trans.dep"
!ENDIF 
!ENDIF 


!IF "$(CFG)" == "Trans - Win32 Release" || "$(CFG)" == "Trans - Win32 Debug"
SOURCE=.\StdAfx.cpp

!IF  "$(CFG)" == "Trans - Win32 Release"

CPP_SWITCHES=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /Fp"$(INTDIR)\Trans.pch" /Yc"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\StdAfx.obj"	"$(INTDIR)\Trans.pch" : $(SOURCE) "$(INTDIR)"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ELSEIF  "$(CFG)" == "Trans - Win32 Debug"

CPP_SWITCHES=/nologo /MDd /W3 /Gm /GX /ZI /Od /I "C:\Program Files\HTML Help Workshop\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "TRANS_IMPL" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\Trans.pch" /Yc"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /GZ /c 

"$(INTDIR)\StdAfx.obj"	"$(INTDIR)\StdAfx.sbr"	"$(INTDIR)\Trans.pch" : $(SOURCE) "$(INTDIR)"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ENDIF 

SOURCE=.\Trans.cpp

!IF  "$(CFG)" == "Trans - Win32 Release"


"$(INTDIR)\Trans.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trans.pch"


!ELSEIF  "$(CFG)" == "Trans - Win32 Debug"


"$(INTDIR)\Trans.obj"	"$(INTDIR)\Trans.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trans.pch"


!ENDIF 

SOURCE=.\Trans.rc

"$(INTDIR)\Trans.res" : $(SOURCE) "$(INTDIR)"
	$(RSC) $(RSC_PROJ) $(SOURCE)


SOURCE=.\TransDoc.cpp

!IF  "$(CFG)" == "Trans - Win32 Release"


"$(INTDIR)\TransDoc.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trans.pch"


!ELSEIF  "$(CFG)" == "Trans - Win32 Debug"


"$(INTDIR)\TransDoc.obj"	"$(INTDIR)\TransDoc.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trans.pch"


!ENDIF 

SOURCE=.\TransTypes.cpp

!IF  "$(CFG)" == "Trans - Win32 Release"


"$(INTDIR)\TransTypes.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trans.pch"


!ELSEIF  "$(CFG)" == "Trans - Win32 Debug"


"$(INTDIR)\TransTypes.obj"	"$(INTDIR)\TransTypes.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trans.pch"


!ENDIF 

SOURCE=.\TransView.cpp

!IF  "$(CFG)" == "Trans - Win32 Release"


"$(INTDIR)\TransView.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trans.pch"


!ELSEIF  "$(CFG)" == "Trans - Win32 Debug"


"$(INTDIR)\TransView.obj"	"$(INTDIR)\TransView.sbr" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Trans.pch"


!ENDIF 

!IF  "$(CFG)" == "Trans - Win32 Release"

"OutFrame - Win32 Release" : 
   cd "\TopoGraphicxGIS\OutFrame"
   $(MAKE) /$(MAKEFLAGS) /F .\OutFrame.mak CFG="OutFrame - Win32 Release" 
   cd "..\Trans"

"OutFrame - Win32 ReleaseCLEAN" : 
   cd "\TopoGraphicxGIS\OutFrame"
   $(MAKE) /$(MAKEFLAGS) /F .\OutFrame.mak CFG="OutFrame - Win32 Release" RECURSE=1 CLEAN 
   cd "..\Trans"

!ELSEIF  "$(CFG)" == "Trans - Win32 Debug"

"OutFrame - Win32 Debug" : 
   cd "\TopoGraphicxGIS\OutFrame"
   $(MAKE) /$(MAKEFLAGS) /F .\OutFrame.mak CFG="OutFrame - Win32 Debug" 
   cd "..\Trans"

"OutFrame - Win32 DebugCLEAN" : 
   cd "\TopoGraphicxGIS\OutFrame"
   $(MAKE) /$(MAKEFLAGS) /F .\OutFrame.mak CFG="OutFrame - Win32 Debug" RECURSE=1 CLEAN 
   cd "..\Trans"

!ENDIF 

!IF  "$(CFG)" == "Trans - Win32 Release"

"TPMS - Win32 Release" : 
   cd "\TopoGraphicxGIS\TPMS"
   $(MAKE) /$(MAKEFLAGS) /F .\TPMS.mak CFG="TPMS - Win32 Release" 
   cd "..\Trans"

"TPMS - Win32 ReleaseCLEAN" : 
   cd "\TopoGraphicxGIS\TPMS"
   $(MAKE) /$(MAKEFLAGS) /F .\TPMS.mak CFG="TPMS - Win32 Release" RECURSE=1 CLEAN 
   cd "..\Trans"

!ELSEIF  "$(CFG)" == "Trans - Win32 Debug"

"TPMS - Win32 Debug" : 
   cd "\Topo2013C\TPMS"
   $(MAKE) /$(MAKEFLAGS) /F .\TPMS.mak CFG="TPMS - Win32 Debug" 
   cd "..\Trans"

"TPMS - Win32 DebugCLEAN" : 
   cd "\Topo2013C\TPMS"
   $(MAKE) /$(MAKEFLAGS) /F .\TPMS.mak CFG="TPMS - Win32 Debug" RECURSE=1 CLEAN 
   cd "..\Trans"

!ENDIF 


!ENDIF 

