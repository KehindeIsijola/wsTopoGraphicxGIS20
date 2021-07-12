#if !defined(AFX_LISTTABS_H__4E0B40B9_C773_471D_9D2C_80832E794461__INCLUDED_)
#define AFX_LISTTABS_H__4E0B40B9_C773_471D_9D2C_80832E794461__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ListTabs.h : header file
//
#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CListTabs dialog
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS CListTabs : public CDialog
{
// Construction
public:
	void SetTitle(CWordArray& wArray, UINT sID, UINT newID);
	CListTabs(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CListTabs)
	enum { IDD = IDD_DIALOG_LIST };
	CTabCtrl	m_tabCtrl;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListTabs)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CListTabs)
	afx_msg void OnClickTab1(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CWnd* m_pParent;
	int m_index;
public:
	afx_msg void OnBnClickedButtonHelp();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LISTTABS_H__4E0B40B9_C773_471D_9D2C_80832E794461__INCLUDED_)
