#if !defined(AFX_TRAVDOC_H__9616AF84_4259_11D6_808A_A427DE9ECE74__INCLUDED_)
#define AFX_TRAVDOC_H__9616AF84_4259_11D6_808A_A427DE9ECE74__INCLUDED_

#include "..\TpSymbols.h"
#include "..\tpms\propertydetailer.h"
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TravObj.h"
#ifdef TRAV_IMPL
   #define CLASS_DECL_TRAV   __declspec(dllexport)
#else
	#define CLASS_DECL_TRAV   __declspec(dllimport)
#endif

// TravDoc.h : header file
/////////////////////////////////////////////////////////////////////////////
// CTravDoc document
class CLASS_DECL_TRAV CTravDoc : public COleDocument
{
protected:
	CTravDoc();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CTravDoc)

// Attributes
public:

// Operations
public:
UNITS	m_LinearUnit;
int m_PrimaryGrid;
double m_CombinedCurvatureFactor;
int m_FirstPropertyIndex;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTravDoc)
	public:
	virtual void Serialize(CArchive& ar);   // overridden for document i/o
	protected:
	virtual BOOL OnNewDocument();
	//}}AFX_VIRTUAL

// Implementation
public:
	CString m_Ellipsoid;
	double	m_MajorAxis;
	double m_Flattening;
	CString m_LtmName;
	CString m_UtmName;
	int m_UtmZone;
	double m_UtmCentralMeridian;
	double m_UtmFalseNorthing;
	double m_UtmFalseEasting;
	double m_UtmScaleFactor;
	double m_LtmCentralMeridian;
	double m_LtmFalseNorthing;
	double m_LtmFalseEasting;
	double m_LtmScaleFactor;
	int m_nH1Items;// number of header1 items
	int m_nH2Items;// number of header2 items
	int m_nF1Items;// number of footer1 items
	int m_nF2Items;// number of footer2 items
	BOOL m_ColsToPrint[15];// printing columns
	int* m_pFooterOne;// pointer to footer items
	int* m_pFooterTwo;// pointer to footer items
	int* m_pHeaderOne;// pointer to header items
	int* m_pHeaderTwo;// pointer to header items
	LOGFONT m_AnnotFont;// table annotation font
	LOGFONT m_HeaderFont;// table header font
	LOGFONT m_TravFont;// trav entries font
	COLORREF m_bpValues;//background color for provisional values
	COLORREF m_fpValues;//forground color for provisional values
	COLORREF m_ffValues;//foreground color for final values
	COLORREF m_bfValues;//background color for final values
	COLORREF m_faValues;//foreground color for other values
	COLORREF m_baValues;//background color for other values
	double m_Cnorthing2;
	double m_Cnorthing1;
	double m_Ceasting2;
	double m_Ceasting1;
	CWordArray m_AzimuthPoints;
	// document control
	int m_EditLock;
	int m_ViewLock;//m_DocOpenWithPassWord
	int m_PrintLock;
	CStringArray m_CaptionArray;// display table culumn texts
	CTravObjectArray m_travArray;// main traverse table object array
	CStringArray m_HFArray;// Headera and Footer object array

	DATAENTRYMODE m_demPredictive;

	virtual ~CTravDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CTravDoc)
	afx_msg void OnProjectDetails();
public:
	afx_msg void CTravDoc::OnSettingsReferenceellipsoid(); 
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	// property detail object
	CPropertyDetailer m_pd;
};

#endif // !defined(AFX_TRAVDOC_H__9616AF84_4259_11D6_808A_A427DE9ECE74__INCLUDED_)
