#if !defined(AFX_UTMZONING_H__1D9538E2_2804_4396_916E_EFE91609D43D__INCLUDED_)
#define AFX_UTMZONING_H__1D9538E2_2804_4396_916E_EFE91609D43D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Utmzoning.h : header file
//
#include "tpms.h"
/////////////////////////////////////////////////////////////////////////////
// CUtmzoning dialog
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif

class CLASS_DECL_TPMS CUtmzoning : public CPropertyPage
{
	DECLARE_DYNCREATE(CUtmzoning)

// Construction
public:
	int GetZoneNumber();
	CDms GetCM();
	double GetFE();
	double GetFN();
	double GetSF();
	CString GetZone();

	void SetZone(int zone);

	CUtmzoning();
	~CUtmzoning();
	int m_zone;
private:
	CDms m_cm;
	double m_fe;
	double m_fn;
	double m_sf;

// Dialog Data
	//{{AFX_DATA(CUtmzoning)
	enum { IDD = IDD_PROPPAGE_UTMZONES };
	CStatic	m_StaticUtmZoneCtrl;
	CStatic	m_StaticSFCtrl;
	CStatic	m_StaticFNCtrl;
	CStatic	m_StaticFECtrl;
	CStatic	m_StaticCMCtrl;
	CEdit	m_utmzoneCtrl;
	CSpinButtonCtrl	m_UtmSpinCtrl;
	CString	m_StaticCM;
	CString	m_StaticFE;
	CString	m_StaticFN;
	CString	m_StaticSF;
	CString	m_StaticUtmzone;
	int		m_utmzone;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CUtmzoning)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL north;
	// Generated message map functions
	//{{AFX_MSG(CUtmzoning)
	afx_msg void OnRadioSouthern();
	afx_msg void OnRadioNorthern();
	virtual BOOL OnInitDialog();
	afx_msg void OnUpdateEditUtmzone();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	BOOL m_up;
	void Update();
public:
	afx_msg void OnBnClickedButtonHelp();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_UTMZONING_H__1D9538E2_2804_4396_916E_EFE91609D43D__INCLUDED_)
