#if !defined(AFX_TRANSTYPES_H__23691290_C25D_4093_A98C_F9522EC0C93E__INCLUDED_)
#define AFX_TRANSTYPES_H__23691290_C25D_4093_A98C_F9522EC0C93E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TransTypes.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTransTypes dialog

class CTransTypes : public CDialog
{
// Construction
public:
	CTransTypes(CWnd* pParent = NULL);   // standard constructor
	
	int m_selection;
// Dialog Data
	//{{AFX_DATA(CTransTypes)
	enum { IDD = IDD_DIALOG_TRANSTYPE };
	CComboBox	m_TransTypeCtrl;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTransTypes)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTransTypes)
	afx_msg void OnEditchangeComboTranstypes();
	afx_msg void OnEditupdateComboTranstypes();
	afx_msg void OnSelchangeComboTranstypes();
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TRANSTYPES_H__23691290_C25D_4093_A98C_F9522EC0C93E__INCLUDED_)
