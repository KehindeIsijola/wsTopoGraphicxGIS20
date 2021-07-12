#if !defined(AFX_PROJECTCOMPONENTS_H__F67C1748_733D_4782_A560_5090A16701D6__INCLUDED_)
#define AFX_PROJECTCOMPONENTS_H__F67C1748_733D_4782_A560_5090A16701D6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ProjectComponents.h : header file
//
#include <afxtempl.h>

/////////////////////////////////////////////////////////////////////////////
// CProjectComponents dialog

class CProjectComponents : public CDialog
{
// Construction
public:
	double GetRate();
	double GetProjectValue();
	CString GetComponent();
	double m_HetelCost;
	void SetHouseCost(double value);
	void SetHotelCost(double value);
	void SetProjectValue(double value);
	double GetFee();
	CProjectComponents(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CProjectComponents)
	enum { IDD = IDD_DLG_PROJCOMP };
	CStatic	m_StaticFeeCtrl;
	CStatic	m_staticTableCtrl;
	CComboBox	m_PComponentCtrl;
	CString	m_strPComponent;
	CString	m_StaticFee;
	CString	m_StaticTable;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProjectComponents)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CProjectComponents)
	afx_msg void OnStaticTable();
	afx_msg void OnSelchangeComboProjcomp();
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	double m_Rate;
	int m_index;
	CString m_TableHead;
	double m_ProjectValue;
	int m_nCount;
	double m_HotelCost;
	double m_HouseCost;
	CArray<double, double> m_TableRates;
	CStringArray m_TableValues;
	double m_Fee;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROJECTCOMPONENTS_H__F67C1748_733D_4782_A560_5090A16701D6__INCLUDED_)
