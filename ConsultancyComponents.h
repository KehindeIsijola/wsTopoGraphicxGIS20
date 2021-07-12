#if !defined(AFX_CONSULTANCYCOMPONENTS_H__36640C09_503B_4BD0_B1B7_4EE519A05A43__INCLUDED_)
#define AFX_CONSULTANCYCOMPONENTS_H__36640C09_503B_4BD0_B1B7_4EE519A05A43__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ConsultancyComponents.h : header file
//
#include "Resource.h"
#include "ProjectPersonnels.h"	// Added by ClassView
/////////////////////////////////////////////////////////////////////////////
// CConsultancyComponents dialog

class CConsultancyComponents : public CDialog
{
// Construction
public:
	double GetProjectValue();
	double GetReimbEx();
	void SetProjectValue(double value);
	double GetFee();
	CString GetComponent();
	CConsultancyComponents(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CConsultancyComponents)
	enum { IDD = IDD_DLG_CONSULTANCY };
	CStatic	m_StaticFeeCtrl;
	CStatic	m_StaticTableCtrl;
	CComboBox	m_CComponentCtrl;
	CString	m_strCComponent;
	CString	m_StaticTable;
	CString	m_StaticFee;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CConsultancyComponents)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CConsultancyComponents)
	virtual BOOL OnInitDialog();
	afx_msg void OnStaticTable();
	afx_msg void OnSelchangeComboConsultancy();
	afx_msg void OnButtonMmrates();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CProjectPersonnels m_pp;
	double m_ReimExpense;
	BOOL m_bNoCalc;
	void HorizControl();
	void VertControl();
	void Reimbusibles();
	void Arbitration();
	void Litigation();
	void Engineering();
	void GPS();
	void Doppler();
	void Triangulation();
	void Hydro();
	void Imagery();
	void RemoteSense();
	void MapFromPhoto();
	void AreaSurveys();
	void Detailing();
	int m_index;
	CString m_TableHead;
	double m_Fee;
	int m_nCount;
	void Mapping();
	void Developed();
	void Topo();
	void Layout();
	double m_ProjectValue;
	void Perimeter();
	double ccc();
	CArray<double, double> m_TableRates;
	CArray<double, double> m_TableValues;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONSULTANCYCOMPONENTS_H__36640C09_503B_4BD0_B1B7_4EE519A05A43__INCLUDED_)
