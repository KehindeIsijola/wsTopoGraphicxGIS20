// AxGridSample.h : main header file for the AXGRIDSAMPLE application
//

#if !defined(AFX_AXGRIDSAMPLE_H__2CC6C845_1D69_11D4_8CE6_ACFA9C000000__INCLUDED_)
#define AFX_AXGRIDSAMPLE_H__2CC6C845_1D69_11D4_8CE6_ACFA9C000000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CAxGridSampleApp:
// See AxGridSample.cpp for the implementation of this class
//

class CAxGridSampleApp : public CWinApp
{
public:
	CAxGridSampleApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAxGridSampleApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CAxGridSampleApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_AXGRIDSAMPLE_H__2CC6C845_1D69_11D4_8CE6_ACFA9C000000__INCLUDED_)
