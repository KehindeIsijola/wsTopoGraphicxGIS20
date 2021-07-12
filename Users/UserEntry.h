#pragma once
#include "afxwin.h"


// CUserEntry dialog

class CUserEntry : public CDialog
{
	DECLARE_DYNAMIC(CUserEntry)

public:
	CUserEntry(CWnd* pParent = NULL);   // standard constructor
	virtual ~CUserEntry();

// Dialog Data
	enum { IDD = IDD_DIALOG1 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_UserNameCtrl;
	CString m_UserName;
	CEdit m_TelCtrl;
	CString m_Tel;
	CEdit m_EmailCtrl;
	CString m_Email;
	CEdit m_uAddCtrl;
	CString m_uAdd;
	CEdit m_AccessCodeCtrl;
	CString m_AccessCode;
	CEdit m_ProductKeyCtrl;
	CString m_ProductKey;
	CString m_newEntry;
 	CStringArray m_userRecords;
   afx_msg void OnEnChangeEdit1();
	afx_msg void OnEnChangeEdit2();
	afx_msg void OnEnChangeEdit3();
	afx_msg void OnEnChangeEdit4();
	afx_msg void OnEnChangeEdit5();
	afx_msg void OnEnChangeEdit6();
	CWnd* m_pParent;
	afx_msg void OnBnClickedBtnupdview();
	afx_msg void OnBnClickedBtnClearall();
protected:
	virtual void PostNcDestroy();
public:
	void AutoGen(void);
    bool SumDivisibleBy(CString str, int num);
	afx_msg void OnBnClickedButton1();
};
