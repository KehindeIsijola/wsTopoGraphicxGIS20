#if !defined(AFX_DFCCOMPONENTS_H__5964C883_10B1_471C_9D2B_FBE5FDC268D9__INCLUDED_)
#define AFX_DFCCOMPONENTS_H__5964C883_10B1_471C_9D2B_FBE5FDC268D9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DFCComponents.h : header file
//
#include <afxtempl.h>
#include "ProjectPersonnels.h"	// Added by ClassView

/////////////////////////////////////////////////////////////////////////////
// CDFCComponents dialog
//#ifdef FEES_IMPL
//   #define CLASS_DECL_FEES   __declspec(dllexport)
//#else
//   #define CLASS_DECL_FEES   __declspec(dllimport)
//#endif


class CDFCComponents : public CDialog
{
// Construction
public:
	double GetProjectValue();
	double GetRate();
	double GetFee();
	void SetProjectValue(double value);
	CString GetComponent();
	CDFCComponents(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDFCComponents)
	enum { IDD = IDD_DLG_DFC };
	CStatic	m_QtyCtrl;
	CEdit	m_QtyValueCtrl;
	CStatic	m_StaticFeeCtrl;
	CStatic	m_StaticTableCtrl;
	CComboBox	m_DFCComponentCtrl;
	CString	m_strDFCComponent;
	CString	m_StaticTable;
	CString	m_StaticFee;
	CString	m_Qty;
	CString	m_QtyValue;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDFCComponents)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDFCComponents)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeComboDfc();
	afx_msg void OnStaticTable();
	afx_msg void OnCheckNis();
	afx_msg void OnCheckAlt();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnButtonMmrates();
	afx_msg void OnChangeEditQty();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	CArray<double, double> m_TableRates;
	CArray<double, double> m_TableValues;
private:
	CProjectPersonnels m_pp;
	int m_index;
	double m_Rate;
	int m_type;
	int m_order;
	BOOL m_bNoCalc;
	void CourtApp();
	void Barthymetric();
	void HydroOffshore();
	void GPS();
	void Compilation();
	void ReEstablishments();
	void Astro();
	void Construction();
	void CorridorMap();
	void PreliminarySurveys();
	CString m_TableHead;
	int m_nCount;
	BOOL m_nis;
	void SettingOut();
	void Detailing();
	void AsBuilt();
//	void SettingOut;
//	void Detailing;
	void Control();
	void Topo();
	void Layout();
	void Perimeter();
	double m_Fee;
	double m_ProjectValue;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DFCCOMPONENTS_H__5964C883_10B1_471C_9D2B_FBE5FDC268D9__INCLUDED_)
