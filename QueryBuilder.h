#pragma once


// CQueryBuilder dialog

class CQueryBuilder : public CDialogEx
{
	DECLARE_DYNAMIC(CQueryBuilder)

public:
	CQueryBuilder(CDatabase* pDb, CWnd* pParent = nullptr);   // standard constructor
	virtual ~CQueryBuilder();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_QUERYBUILDER };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	void ComposeQuery();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnLessthan();
	afx_msg void OnBnClickedBtnLessthanequalto();
	afx_msg void OnBnClickedBtnGreaterthanequalto();
	afx_msg void OnBnClickedBtnGreaterthan();
	afx_msg void OnBnClickedBtnEqual();
	afx_msg void OnBnClickedBtnLessequal();
	afx_msg void OnBnClickedBtnAnd();
	afx_msg void OnBnClickedBtnOr();
	afx_msg void OnBnClickedBtnNot();
	afx_msg void OnBnClickedBtnOpenbrac();
	afx_msg void OnBnClickedBtnClosebrac();
	afx_msg void OnBnClickedChkShowvalues();
	afx_msg void OnBnClickedChkUpdatevalues();
	afx_msg void OnBnClickedBtnSelect();
	afx_msg void OnBnClickedBtnClear();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	virtual BOOL OnInitDialog();
	// Connection String Edit Control
	CEdit m_SQLStringCtrl;
	CRecordset *m_pRSet;
	// Connection String Values
	CString m_SQLString;
	CString m_Attributes;
	CString m_WHERE;
	CListBox m_FieldsListCtrl;
	CListBox m_ValuesListCtrl;
	afx_msg void OnEnChangeEditQuery();
	afx_msg void OnLbnSelchangeListFields();
	afx_msg void OnLbnSelchangeListValues();
	CEdit m_SampleSQL;
};
