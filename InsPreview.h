#pragma once
#include "afxwin.h"


// CInsPreview dialog

class CInsPreview : public CDialog
{
	DECLARE_DYNAMIC(CInsPreview)

public:
	CInsPreview(CWnd* pParent = NULL);   // standard constructor
	virtual ~CInsPreview();

// Dialog Data
	enum { IDD = IDD_INSERTION_PREVIEW_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	// Insertion Edit Control Variable
	CEdit m_InsertCrtl;
	// Insertion String
	CString m_Insert;
	int m_nInsert;
	// Insertion index
	afx_msg void OnEnChangeEditInsert();
	afx_msg void OnLbnSelchangeInsertionList();
	virtual BOOL OnInitDialog();
	// Insertion list control
	CListBox m_InsListCtrl;
public:
	afx_msg void OnBnClickedButton1();
};
