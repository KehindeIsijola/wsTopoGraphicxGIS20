#pragma once
#include "afxwin.h"


// CProductValidation dialog

class CProductValidation : public CDialog
{
	DECLARE_DYNAMIC(CProductValidation)

public:
	CProductValidation(CWnd* pParent = NULL);   // standard constructor
	virtual ~CProductValidation();

// Dialog Data
	enum { IDD = IDD_DLG_PRODVALIDATION };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnEnChangeEditUsername();
	afx_msg void OnEnChangeEditAccesscode();
	CEdit m_UserNameCtrl;
	CEdit m_AccessCodeCtrl;
	CString m_UserName;
	CString m_AccessCode;
	CEdit m_OrganisationCtrl;
	CString m_Organisation;
	afx_msg void OnEnChangeEditCoyname();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedWebadd();
	CButton m_WebAdd;
	CString m_strWebAdd;
};
