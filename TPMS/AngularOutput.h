#include "afxwin.h"
#if !defined(AFX_ANGULAROUTPUT_H__5EB6EA1F_C6C1_4635_A2EF_7744E6D8CCFD__INCLUDED_)
#define AFX_ANGULAROUTPUT_H__5EB6EA1F_C6C1_4635_A2EF_7744E6D8CCFD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AngularOutput.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAngularOutput dialog

class CAngularOutput : public CDialog
{
// Construction
public:
	int m_nFormat;
	CAngularOutput(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CAngularOutput)
	enum { IDD = IDD_DIALOG_FORMAT };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAngularOutput)
	protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CAngularOutput)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnCbnSelchangeComboFormat();
	CComboBox CBFormatCtrl;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ANGULAROUTPUT_H__5EB6EA1F_C6C1_4635_A2EF_7744E6D8CCFD__INCLUDED_)
