#if !defined(AFX_LISTTYPES_H__1F4A60A8_8723_4C34_8999_232D96C8FBBC__INCLUDED_)
#define AFX_LISTTYPES_H__1F4A60A8_8723_4C34_8999_232D96C8FBBC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ListTypes.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CListTypes dialog

class CListTypes : public CDialog
{
// Construction
public:
	CListTypes(CWnd* pParent = NULL);   // standard constructor
	int m_selection;
// Dialog Data
	//{{AFX_DATA(CListTypes)
	enum { IDD = IDD_DLG_LTYPES };
	CComboBox	m_lTypeCtrl;
	CString	m_lTypes;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListTypes)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CListTypes)
	virtual BOOL OnInitDialog();
	afx_msg void OnEditchangeComboLtypes();
	afx_msg void OnSelchangeComboLtypes();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LISTTYPES_H__1F4A60A8_8723_4C34_8999_232D96C8FBBC__INCLUDED_)
