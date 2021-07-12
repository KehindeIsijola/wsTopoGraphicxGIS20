#pragma once


// CDatabaseTable dialog

class CDatabaseTable : public CDialogEx
{
	DECLARE_DYNAMIC(CDatabaseTable)

public:
	CDatabaseTable(CDatabase *db, CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDatabaseTable();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_SRDATABASE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonAdd();
	afx_msg void OnBnClickedButtonUpdate();
	afx_msg void OnBnClickedButtonRefresh();
	afx_msg void OnBnClickedButtonDelete();
	afx_msg void OnBnClickedButtonClose();
//	CEdit m_EditFieldCtrl;
	CString m_EditFieldsValue;
	CEdit m_EditFieldsValueCtrl;
	CEdit m_EditFilterCtrl;
	CString m_EditFilter;
	CEdit m_EditQueryValueCtrl;
	CString m_EditQueryValue;
	CListBox m_LsbCommandsCtrl;
	CString m_LsbCommands;
	CListBox m_LsbFieldsCtrl;
	CString m_LsbFields;
	CListBox m_LsbTableCtrl;
	CString m_LsbTable;
	CString GetData(CColumnInfo* pColInfo);
	void RefreshData();
	CRegisterSet *m_pSet;
	CDatabase *m_db;
	CColumnInfo *m_pList;
	CString m_SQLQuery;
	virtual BOOL OnInitDialog();
	afx_msg void OnEnChangeEditQueryvalue();
	afx_msg void OnEnChangeEditFilter();
	afx_msg void OnEnChangeEditFieldsvalue();
	CListCtrl m_TableViewCtrl;
};
