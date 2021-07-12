#if !defined(AFX_THEODOLITE_H__C6716F09_4025_4719_BF49_B6D60E123233__INCLUDED_)
#define AFX_THEODOLITE_H__C6716F09_4025_4719_BF49_B6D60E123233__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Theodolite.h : header file
//
#include "Resource.h"
/////////////////////////////////////////////////////////////////////////////
// CTheodolite dialog
//#ifdef CLIST_IMPL
//   #define CLASS_DECL_CLIST   __declspec(dllexport)
//#else
//   #define CLASS_DECL_CLIST   __declspec(dllimport)
//#endif

class /*CLASS_DECL_CLIST*/ CTheodolite : public CPropertyPage
{
	DECLARE_DYNCREATE(CTheodolite)

// Construction
public:
	CTheodolite();
	~CTheodolite();

// Dialog Data
	//{{AFX_DATA(CTheodolite)
	enum { IDD = IDD_THEODOLITE_PAGE };
	CEdit	m_HofTCtrl;
	CStatic	m_HtCtrl;
	CEdit	m_TckCtrl;
	CEdit	m_TccCtrl;
	CString	m_Tcc;
	CString	m_Tck;
	CString	m_Ht;
	CString	m_HofT;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CTheodolite)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CTheodolite)
	afx_msg void OnChangeEditTcc();
	afx_msg void OnChangeEditTck();
	afx_msg void OnChangeEDITHofT();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_THEODOLITE_H__C6716F09_4025_4719_BF49_B6D60E123233__INCLUDED_)
