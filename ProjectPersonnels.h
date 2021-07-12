#if !defined(AFX_PROJECTPERSONNELS_H__E3DA7B18_51BF_4857_A0FF_6CB411FA97F1__INCLUDED_)
#define AFX_PROJECTPERSONNELS_H__E3DA7B18_51BF_4857_A0FF_6CB411FA97F1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ProjectPersonnels.h : header file
//
#include <afxtempl.h>

/////////////////////////////////////////////////////////////////////////////
// CProjectPersonnels dialog

class CProjectPersonnels : public CDialog
{
// Construction
public:
	int GetValue();
	void SetDays(int day);
	double GetFee();
	CString GetOfficer();
//	CButton	m_CummulaticeCtrl;
	BOOL	m_bCummulative;
	CProjectPersonnels(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CProjectPersonnels)
	enum { IDD = IDD_DLG_OFFICERS };
	CSpinButtonCtrl	m_spinDaysCtrl;
	CEdit	m_nDayCtrl;
	CStatic	m_StaticTableCtrl;
	CStatic	m_StaticFeeCtrl;
	CComboBox	m_ProjectOfficerCtrl;
	CString	m_ProjectOfficer;
	CString	m_StaticFee;
	CString	m_StaticTable;
	int		m_nDays;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProjectPersonnels)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CProjectPersonnels)
	afx_msg void OnSelchangeComboOfficer();
	afx_msg void OnStaticTable();
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeEditNdays();
	afx_msg void OnButtonFee();
	afx_msg void OnKillfocusEditNdays();
	afx_msg void OnButtonFcear();
	afx_msg void OnCheckCum();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	CArray<double, double> m_TableRates;
	CStringArray m_TableValues;
	int m_nCount;
	double m_Fee;
private:
	BOOL m_bRates;
	int m_index;
	CString m_TableHead;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROJECTPERSONNELS_H__E3DA7B18_51BF_4857_A0FF_6CB411FA97F1__INCLUDED_)
