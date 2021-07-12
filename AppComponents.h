#pragma once
#include "afxcmn.h"


// AppCompenents dialog

class CAppComponents : public CDialogEx
{
	DECLARE_DYNAMIC(CAppComponents)

public:
	CAppComponents(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAppComponents();

// Dialog Data
	enum { IDD = IDD_DLG_APPCOMPONENTS };

protected:
	CImageList m_ImageList;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CListCtrl m_listbox;
	afx_msg void OnLvnOdstatechangedAppComponents(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnGetInfoTipAppComponents(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedOk();
};
