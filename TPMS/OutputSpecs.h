#if !defined(AFX_OUTPUTSPECS_H__DC0B4181_849F_11D6_808A_A7ABAF9B9667__INCLUDED_)
#define AFX_OUTPUTSPECS_H__DC0B4181_849F_11D6_808A_A7ABAF9B9667__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OutputSpecs.h : header file
//
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif
#include "..\TpSymbols.h"
#include "resource.h"


/////////////////////////////////////////////////////////////////////////////
// COutputSpecs dialog

class  CLASS_DECL_TPMS COutputSpecs : public CPropertyPage
{
	DECLARE_DYNCREATE(COutputSpecs)

// Construction
public:
	COutputSpecs();
	~COutputSpecs();
	UNITS m_LinearUnit;
	int m_CoordinatesOrder;
	static CString DSTFormat;// distance format
	static CString XYZFormat;//xyz format
	static CString ANGFormat;//angular format
	static CString GEOFormat;//lonlat format

	static CString m_distanceFormat;// distance
	static CString m_coordinateFormat;//northing
	static CString m_dFormat;// angular, degree
	static CString m_dmsFormat;// angular, dms
	static CString m_hmsFormat;// time, hms
	static CString m_gradFormat;// angular, grad
	static CString m_radianFormat;// angular, radian
	static CString m_ddFormat;// angular,dd
	static CString m_hmFormat;// time,hm
	static CString m_hFormat;// time,h
	static CString m_dmFormat;// angular,dm
	static CString m_msFormat;// angular,ms
	static CString m_mFormat;// angular,m
	static CString m_sFormat;// angular,s
	CString DFORMAT(int dp, UNITS Unit) {
			CString s;
			s.Format(_T("%s%d%s%d%s%s"), _T("%"), 12+ dp, _T("."), dp, _T("fm"), Unit == METRIC? _T("m"):_T("ft"));
			s.Trim();
			return s;
			};
	CString CFORMAT(int dp, UNITS Unit) {
			CString s;
			s.Format(_T("%s%d%s%d%s%s"), _T("%"), 12+ dp, _T("."), dp, _T("f"), Unit == METRIC? _T("m"):_T("ft"));
			s.Trim();
			return s;
			};

// Dialog Data
	//{{AFX_DATA(COutputSpecs)
	enum { IDD = IDD_PROPPAGE_OUTPUT };
	CEdit	m_DistanceDecimalPlacesEdit;
	CEdit	m_CoordinatesDecimalPlacesEdit;
	CEdit	m_AngularDecimalPlacesEdit;
	int		m_AngularDecimalPlaces;
	int		m_CoordinatesDecimalPlaces;
	int		m_DistanceDecimalPlaces;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(COutputSpecs)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(COutputSpecs)
	afx_msg void OnChangeOutputDpCoords();
	afx_msg void OnChangeOutputDpDist();
	afx_msg void OnRadioEn();
	afx_msg void OnRadioFoot();
	afx_msg void OnRadioMetre();
	afx_msg void OnRadioNe();
//	afx_msg void OnButtonAngular();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	CString m_c, m_d;
	static void linearformat(int dp = 3, int cd = 4);

public:
	afx_msg void OnBnClickedButtonHelp();
};
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OUTPUTSPECS_H__DC0B4181_849F_11D6_808A_A7ABAF9B9667__INCLUDED_)
