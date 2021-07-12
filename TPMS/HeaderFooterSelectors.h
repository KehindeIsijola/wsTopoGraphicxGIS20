#if !defined(AFX_HEADERFOOTERSELECTORS_H__DB89DA43_5208_4876_8209_E270A16B1BBD__INCLUDED_)
#define AFX_HEADERFOOTERSELECTORS_H__DB89DA43_5208_4876_8209_E270A16B1BBD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HeaderFooterSelectors.h : header file
//
#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// CHeaderFooterSelectors dialog

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

class CLASS_DECL_TPMS CHeaderFooterSelectors : public CDialog
{
// Construction
public:
	CHeaderFooterSelectors(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CHeaderFooterSelectors)
	enum { IDD = IDD_HF_DLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHeaderFooterSelectors)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
int m_nHFItem;
	int m_nfooter1;
	int m_nsels ;
	int m_footer1;
	int m_pHFsels;
	int m_nfooter2;
	int m_nheader1;
	int m_nheader2;
protected:

	// Generated message map functions
	//{{AFX_MSG(CHeaderFooterSelectors)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	afx_msg void OnButtonClicked( UINT nID );
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HEADERFOOTERSELECTORS_H__DB89DA43_5208_4876_8209_E270A16B1BBD__INCLUDED_)
