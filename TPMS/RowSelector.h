#pragma once
#include "afxwin.h"
#include "afxcoll.h"
#include "Resource.h"
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif


// CRowSelector dialog

class CLASS_DECL_TPMS CRowSelector : public CDialog
{
	DECLARE_DYNAMIC(CRowSelector)

public:
	CRowSelector(CWnd* pParent = NULL);   // standard constructor
	virtual ~CRowSelector();

// Dialog Data
	enum { IDD = IDD_DIALOG_ROWSEL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	// manual listing of records
	CEdit m_RowsIDCtrl;
	// Records to
	CEdit m_RowsNoCtrl;
private:
	CString m_RowsNo;
	CString m_RowsID;
public:
	afx_msg void OnEnChangeEditRowsNo();
	afx_msg void OnEnChangeEditRowsID();
	virtual BOOL OnInitDialog();
	void GetRowNumbers(void);
	void GetRowIds(void);
	// Selected rows
	CWordArray m_RowSel;
	CStringArray m_IdSel;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedButtonHelp();
	afx_msg void OnBnClickedRadioSelected();
};
