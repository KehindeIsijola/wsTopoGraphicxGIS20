#pragma once
#include "afxwin.h"
#include "afxcoll.h"


// CADDlg dialog

class CADDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CADDlg)

public:
	CADDlg(CStringArray& sa, CWnd* pParent = NULL);   // standard constructor
	virtual ~CADDlg();

// Dialog Data
	enum { IDD = IDD_ADDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CListBox m_adListCtrl;
	void SetData(CStringArray& sa);
	CEdit m_AttDataCtrl;
	CString m_AttData;
	long m_iAttData;
	afx_msg void OnLbnSelchangeList1();
	afx_msg void OnEnChangeEdit1();
	virtual BOOL OnInitDialog();
private:
	CString m_WindowTitle;
public:
	CStringArray m_sa;
};
