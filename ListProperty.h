#if !defined(AFX_LISTPROPERTY_H__5F919291_92EB_429E_A695_03C6C87B1407__INCLUDED_)
#define AFX_LISTPROPERTY_H__5F919291_92EB_429E_A695_03C6C87B1407__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ListProperty.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CListProperty dialog

class CListProperty : public CDialog
{
// Construction
public:
	void UpdateProperty();
	CListProperty(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CListProperty)
	enum { IDD = IDD_DLG_LISTINFO };
	CStatic	m_nPointsCtrl;
	CStatic	m_nListCtrl;
	CStatic	m_CoyNameCtrl;
	CStatic	m_CurrentListCtrl;
	CStatic	m_CoyAddressCtrl;
	CEdit	m_ListBlockCtrl;
	CString	m_ListBlock;
	CString	m_Address;
	CString	m_CurrentList;
	CString	m_CoyName;
	CString	m_nList;
	CString	m_nPoints;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListProperty)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CListProperty)
	afx_msg void OnChangeEditBlockstring();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	CToolTipCtrl m_ToolTips;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LISTPROPERTY_H__5F919291_92EB_429E_A695_03C6C87B1407__INCLUDED_)
