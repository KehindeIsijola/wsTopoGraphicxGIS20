#pragma once
#include "afxwin.h"


// CBingAPIKey dialog

class CBingAPIKey : public CDialogEx
{
	DECLARE_DYNAMIC(CBingAPIKey)

public:
	CBingAPIKey(CWnd* pParent = NULL);   // standard constructor
	virtual ~CBingAPIKey();

// Dialog Data
	enum { IDD = IDD_DIALOG_BINGAPI };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
 //   afx_msg void OnBnClickedBtnBingadd();
    afx_msg void OnEnChangeEditBingapi();
    CEdit m_editBingAPI;
	CString m_strBingKey;
	CString m_strBingAdd;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnLink();
};
