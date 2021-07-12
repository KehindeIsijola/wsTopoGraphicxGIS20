#if !defined(AFX_LEVELTYPES_H__3ECBC6FD_E93F_4F75_83E6_E89FD09A628A__INCLUDED_)
#define AFX_LEVELTYPES_H__3ECBC6FD_E93F_4F75_83E6_E89FD09A628A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LevelTypes.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLevelTypes dialog

class CLevelTypes : public CDialog
{
// Construction
public:
	CLevelTypes(CWnd* pParent = NULL);   // standard constructor
	int m_selection;
// Dialog Data
	//{{AFX_DATA(CLevelTypes)
	enum { IDD = IDD_DLG_LEVELTYPES };
	CComboBox	m_lTypeCtrl;
	CString	m_lTypes;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLevelTypes)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLevelTypes)
	virtual BOOL OnInitDialog();
	afx_msg void OnEditchangeComboLtypes();
	afx_msg void OnSelchangeComboLtypes();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LEVELTYPES_H__3ECBC6FD_E93F_4F75_83E6_E89FD09A628A__INCLUDED_)
