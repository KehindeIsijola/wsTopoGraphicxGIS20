#if !defined(AFX_TOOLBARS_H__B9B36E35_E820_473F_8CC3_D080F97FAEB6__INCLUDED_)
#define AFX_TOOLBARS_H__B9B36E35_E820_473F_8CC3_D080F97FAEB6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Toolbars.h : header file
//
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

#include "Resource.h"
#include "Toolbarinfo.h"


/////////////////////////////////////////////////////////////////////////////
// CToolbars dialog
class CLASS_DECL_TPMS CToolbars : public CPropertyPage
{
	DECLARE_DYNCREATE(CToolbars)

public:

// Construction
public:
	CToolbars();
//	CToolbars(tiArray& ti);// : CPropertyPage(CToolbars::IDD)
	~CToolbars();

// Dialog Data
	//{{AFX_DATA(CToolbars)
	enum { IDD = IDD_PROPPAGE_TOOLBARS };
	CCheckListBox	m_toolspageCtrl;
	BOOL	m_showsToolTips;
	BOOL	m_useLargeButtons;
	//}}AFX_DATA

	static tiArray m_toolsinfo;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CToolbars)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CToolbars)
	afx_msg void OnSelchangeListToolbars();
	virtual BOOL OnInitDialog();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
	afx_msg void OnSelcancelListToolbars();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int m_CurSel;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TOOLBARS_H__B9B36E35_E820_473F_8CC3_D080F97FAEB6__INCLUDED_)
