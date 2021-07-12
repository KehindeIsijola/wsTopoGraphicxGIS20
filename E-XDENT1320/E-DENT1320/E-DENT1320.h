// E-DENT1320.h : main header file for the E-DENT1320 DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CEDENT1320App
// See E-DENT1320.cpp for the implementation of this class
//

class CEDENT1320App : public CWinApp
{
public:
	CEDENT1320App();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
