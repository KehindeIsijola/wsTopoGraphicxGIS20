// listDoc.h : interface of the CListDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_LISTDOC_H__1EECEF51_3FD0_11D6_808A_8B2CF7338D77__INCLUDED_)
#define AFX_LISTDOC_H__1EECEF51_3FD0_11D6_808A_8B2CF7338D77__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "resource.h"
#include "..\TpSymbols.h"
#include "..\tpms\CellState.h"
#include <afxtempl.h>		// MFC templates
#include "..\tpms\propertydetailer.h"

#ifdef CLIST_IMPL
   #define CLASS_DECL_CLIST   __declspec(dllexport)
#else
	#define CLASS_DECL_CLIST   __declspec(dllimport)
#endif

class  CLASS_DECL_CLIST CListDataObj : public CObject
{
public:
	CListDataObj();
	CListDataObj(const CListDataObj* a);
	DECLARE_SERIAL(CListDataObj)

// Attributes
public:
	int TotalRows;
	int FixedRows;
	int nCommonPoints;// no of transformation parameters
	int PointCount;
	int NumberOfColumns;
	int HeaderRows;
	int PlotCount;
	int BlockCount;
	int nPoints;// number of traverse points
	long endRowOfTraverse;
	CString OPOne;
	CString OPTwo;
	CString CPOne;
	CString CPTwo;
	CString BlockString;
	double Ceasting1;
	double Cnorthing1;
	double Ceasting2;
	double Cnorthing2;

	LISTTYPES ListType;
	CString ListName;
	CString SurveyorName;
	CString SurveyOffice;
	CWordArray ColumnWidth;// display table columns
	CStringArray Parameters;// e, n,translations, rotation and scale
	CCellStateArray GridTexts;//CString GridText;

// Operations
public:

// Implementation
public:
	virtual ~CListDataObj();
	virtual void Serialize(CArchive& ar);
};

typedef CTypedPtrArray<CObArray,CListDataObj*> CListArray;

class  CListDoc : public COleDocument
{
protected: // create from serialization only
	CListDoc();
	DECLARE_SERIAL(CListDoc)

// Attributes


// Operations
public:
	UNITS	m_LinearUnit;
	int m_PrimaryGrid;
	double m_CombinedCurvatureFactor;
	int m_FirstPropertyIndex;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListDoc)
	public:
	//}}AFX_VIRTUAL

// Implementation
public:
//trav
	CString m_Ellipsoid;
	double	m_MajorAxis;
	double m_MinorAxis;
	double m_Flattening;
	double m_MeanRadius;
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
	CStringArray m_HFArray;// Headera and Footer object array

	DATAENTRYMODE m_demPredictive;
	//trav
	float m_HeightOfInstrument;
	float m_TheodoliteConstantC;
	float m_TheodoliteConstantK;
	NUMTYPES m_BlockNotation;
	NUMTYPES m_PlotNotation;
	//

	LOGFONT m_ListFont;// list entries font
	CListArray m_ListArray;
	// Transformations Portion
	// Implementation
public:
	double m_if2;
	double m_if1;
	double m_a2;
	double m_a1;

	virtual ~CListDoc();
	virtual void Serialize(CArchive& ar);
	virtual BOOL OnNewDocument();

#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif


// Generated message map functions
protected:
	//{{AFX_MSG(CListDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
//	int m_nColumns;
	void OnProjectDetails();
	// a CPropertyDetailer object
	CPropertyDetailer m_pd;
	// Generated message map functions
protected:
	//{{AFX_MSG(CTravDoc)
public:
	afx_msg void OnSettingsReferenceellipsoid();
	//}}AFX_MSG
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_listDOC_H__1EECEF51_3FD0_11D6_808A_8B2CF7338D77__INCLUDED_)
