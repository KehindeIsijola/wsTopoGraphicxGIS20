#pragma once
#include "afxwin.h"
#include "afxcoll.h"
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif


// CRecordSelector dialog

class CLASS_DECL_TPMS CRecordSelector : public CDialog
{
	DECLARE_DYNAMIC(CRecordSelector)

public:
	CRecordSelector(CWnd* pParent = NULL);   // standard constructor
	virtual ~CRecordSelector();

// Dialog Data
	enum { IDD = IDD_DIALOG_RECORD_SELECTOR };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	// manual listing of records
	CEdit m_RecListingCtrl;
	// Records to
	CEdit m_RecordsToCtrl;
	// Records from
	CEdit m_RecordsFromCtrl;
private:
	CString m_RecordsFrom;
	CString m_RecListing;
	CString m_RecordsTo;
public:
	afx_msg void OnEnChangeEditRecords();
	afx_msg void OnEnChangeEditFrorec();
	afx_msg void OnEnChangeEditTorec();
	afx_msg void OnBnClickedRadioAll();
	afx_msg void OnBnClickedRadioList();
	afx_msg void OnBnClickedRadioRange();
	// Sellect all records, record list or record range
	int m_nRecordType;
	// selection string
	CString m_Selection;
	virtual BOOL OnInitDialog();
	void GetRowNumbers(void);
	// Selected rows
	CWordArray m_RowSel;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedButtonHelp();
	afx_msg void OnBnClickedRadioSelected();
};
