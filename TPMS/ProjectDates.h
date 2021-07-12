#if !defined(AFX_PROJECTDATES_H__C85CB804_DA44_4D33_A6C0_20ED1E830519__INCLUDED_)
#define AFX_PROJECTDATES_H__C85CB804_DA44_4D33_A6C0_20ED1E830519__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ProjectDates.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CProjectDates dialog

class CProjectDates : public CPropertyPage
{
	DECLARE_DYNCREATE(CProjectDates)
	LPCSTR pDateFormat;

// Construction
public:
	CProjectDates();
	~CProjectDates();

// Dialog Data
	//{{AFX_DATA(CProjectDates)
	enum { IDD = IDD_DIALOG_DATES };
	CComboBox	m_CMBDatesCtrl;
	CDateTimeCtrl	m_DTPSelectCtrl;
	CEdit	m_YearCtrl;
	CString	m_dateCommencement;
	CString	m_dateCommissioning;
	CString	m_dateCompletion;
	CString	m_dateComputation;
	CString	m_dateDelivery;
	CString	m_staGoYear;
	void DateStrings();
	int		m_Year;
	CTime	m_DTPSelect;
	CString	m_CMBDates;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CProjectDates)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CProjectDates)
	afx_msg void OnChangeEditYear();
	virtual BOOL OnInitDialog();
	afx_msg void OnUpdateEditYear();
	afx_msg void OnSelchangeComboDates();
	afx_msg void OnEditchangeComboDates();
	afx_msg void OnDatetimechangeDtpSelect(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	int m_CurrentDateItem;
public:
	afx_msg void OnDtnDropdownDtpSelect(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDtnWmkeydownDtpSelect(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedOk();
	afx_msg void OnDtnCloseupDtpSelect(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedButtonHelp();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROJECTDATES_H__C85CB804_DA44_4D33_A6C0_20ED1E830519__INCLUDED_)
