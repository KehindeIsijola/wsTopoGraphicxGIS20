
#pragma once

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

// CAngleFormats dialog

class CLASS_DECL_TPMS CDataLog : public CDialog
{
	DECLARE_DYNCREATE(CDataLog)

public:
	CDataLog();
	virtual ~CDataLog();

// Dialog Data
	enum { IDD = IDD_DIALOG_DATALOG };
	CComboBox m_comboBox;
	CString del;
	CString xpref;
	CString ypref;
	CString zpref;
	CString ptpref;
	CEdit xprefCtrl;
	CEdit yprefCtrl;
	CEdit zprefCtrl;
	CEdit ptprefCtrl;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
public:
	afx_msg void OnEnChangeEditXpref();
public:
	afx_msg void OnEnChangeEditYpref();
public:
	afx_msg void OnEnChangeEditZpref();
public:
	afx_msg void OnEnChangeEditPtpref();
public:
	afx_msg void OnCbnSelchangeComboDel();
public:
	afx_msg void OnBnClickedButton1();
};
