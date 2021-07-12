#pragma once
#include "afxwin.h"


// CAngConvert dialog

class CAngConvert : public CDialogEx
{
	DECLARE_DYNAMIC(CAngConvert)

public:
	CAngConvert(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAngConvert();

// Dialog Data
	enum { IDD = IDD_DLG_ANGLES };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnEnChangeEditDms();
	afx_msg void OnEnChangeEditDd();
	afx_msg void OnEnChangeEditRad();
	afx_msg void OnEnChangeEditGrad();
	CEdit m_Editdms;
	CEdit m_Editdd;
	CEdit m_Editrad;
	CEdit m_Editgrad;
	CString m_strDms;
	CString m_strDd;
	CString m_strRad;
	CString m_strGrad;
	afx_msg void OnBnClickedButton1();
	afx_msg void OnEnChangeEditAnglea();
	afx_msg void OnEnChangeEditMeasured();
};
