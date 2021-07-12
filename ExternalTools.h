#pragma once


// CExternalTools dialog

class CExternalTools : public CDialogEx
{
	DECLARE_DYNAMIC(CExternalTools)

public:
	CExternalTools(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CExternalTools();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_EXTTOOLS };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_editArgsCtrl;
	CString m_editArgs;
	CEdit m_editTitleCtrl;
	CString m_editTitle;
	CMFCEditBrowseCtrl m_editFileCtrl;//Command Control
	CString m_editFile;
	CMFCEditBrowseCtrl m_editFolderCtrl;// Folder Control
	CString m_editFolder;
	CVSListBox m_CVLMenuCtrl;// Menu Control
	CString m_CVLMenu;
	CString m_RegEntries;
	CString m_RegEntriesFolder;
	CStringArray m_RegFolder;
	CStringArray m_strTitles;
	CButton m_chkCloseCtrl;
	BOOL m_bchkClose;
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	afx_msg void OnClickedBtnAdd();
	afx_msg void OnClickedBtnDelete();
};
