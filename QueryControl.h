#pragma once


// CQueryControl dialog

class CQueryControl : public CDialogEx
{
	DECLARE_DYNAMIC(CQueryControl)

public:
	CQueryControl(CWnd* pParent = NULL);   // standard constructor
	virtual ~CQueryControl();

// Dialog Data
	enum { IDD = IDD_DLG_SQLQUERYCTRL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	void ComposeQuery();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnEquals();
	afx_msg void OnBnClickedBtnNotequal();
	afx_msg void OnBnClickedBtnGreaterthan();
	afx_msg void OnBnClickedBtnLessthan();
	afx_msg void OnBnClickedBtnLessthanorequal();
	afx_msg void OnBnClickedBtnGreaterthanorequal();
	afx_msg void OnBnClickedBtnIsnotnull();
	afx_msg void OnBnClickedBtnIsnull();
	afx_msg void OnBnClickedBtnAsterix();
	afx_msg void OnBnClickedBtnParenthesis();
	afx_msg void OnBnClickedBtnLike();
	afx_msg void OnBnClickedBtnAnd();
	afx_msg void OnBnClickedBtnOr();
	afx_msg void OnBnClickedBtnNot();
	afx_msg void OnBnClickedBtnGetuniquevalues();
	CListBox m_FieldListCtrl;
	CListBox m_ValuesListCtrl;
	CEdit m_minEditCtrl;
	CEdit m_maxEditCtrl;
	CString m_minValue;
	CString m_maxValue;
	CString m_FielterText;
	CString m_Attributes;
	CString m_WHERE;
	CRichEditCtrl m_FielterTextCtrl;
	afx_msg void OnEnChangeRtxFiltertext();
	afx_msg void OnEnChangeEdit1();
	afx_msg void OnEnChangeEdit2();
	virtual BOOL OnInitDialog();
};
