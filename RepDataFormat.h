#pragma once


// CRepDataFormat dialog

class CRepDataFormat : public CDialogEx
{
	DECLARE_DYNAMIC(CRepDataFormat)

public:
	CRepDataFormat(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CRepDataFormat();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_REPFORMAT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CButton m_chkAppenr;
	virtual BOOL OnInitDialog();
	int m_nFormat;
	afx_msg void OnBnClickedRadioComma();
	afx_msg void OnBnClickedRadioSpace();
	afx_msg void OnBnClickedRadioTab();
	afx_msg void OnBnClickedRadioNone();
	CButton m_RadComma;
	CButton m_RadSpace;
	CButton m_RadTab;
	CButton m_RadNone;
};
