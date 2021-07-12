// Report.h : main header file for the TopoWriter DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "Repdoc.h"
#include "RepView.h"


// initialize the dll
extern "C" AFX_EXT_API void WINAPI InitReportDll();
