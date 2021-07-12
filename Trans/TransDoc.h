#if !defined(AFX_TRANSDOC1_H__70D0AAC2_4CC5_11D6_808A_F654A5CDDE77__INCLUDED_)
#define AFX_TRANSDOC1_H__70D0AAC2_4CC5_11D6_808A_F654A5CDDE77__INCLUDED_
#include "resource.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TransDoc1.h : header file
//
#ifdef TRANS_IMPL
   #define CLASS_DECL_TRANS   __declspec(dllexport)
#else
   #define CLASS_DECL_TRANS   __declspec(dllimport)
#endif
#include "..\TpSymbols.h"
#include "..\tpms\tpms.h"
#include "..\tpms\propertydetailer.h"
/////////////////////////////////////////////////////////////////////////////
#include "..\tpms\CellState.h"

class CLASS_DECL_TRANS CTransObj : public CObject
{
public:
	CTransObj();
	DECLARE_SERIAL(CTransObj)

//Attributes
	TRANSTYPES TransType;
	CWordArray ColumnWidth;// display table columns
	CStringArray Parameters;// e, n,translations, rotation and scale
	CCellStateArray GridTexts;//CString GridText;

	int nPoints;// no of Points in table
	int nCommonPoints;// no of transformation parameters
//	CString GridText;

// Operations
public:
	void FormatTransObj(CString& str);
// Implementation
public:
	virtual ~CTransObj();
	virtual void Serialize(CArchive& ar);

};

/////////////////////////////////////////////////////////////////////////////
// CTransDoc document
typedef CTypedPtrArray <CObArray, CTransObj*> CTransObjectArray;

class CLASS_DECL_TRANS CTransDoc : public COleDocument
{
protected:
	CTransDoc();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CTransDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTransDoc)
	public:
	virtual void Serialize(CArchive& ar);   // overridden for document i/o
	protected:
	virtual BOOL OnNewDocument();
	//}}AFX_VIRTUAL

// Implementation
public:
	double m_if2;
	double m_if1;
	double m_a2;
	double m_a1;
	CString m_Ellipsoid;
	double	m_MajorAxis;
	double m_Flattening;
	CPropertyDetailer m_pd;
	int m_nCurrentTrans;
//	int m_UtmZone;
//	CString m_LtmName;
//	double m_LtmCentralMeridian;
//	double m_LtmFalseNorthing;
//	double m_LtmFalseEasting;
//	double m_LtmScaleFactor;
//	double m_UtmCentralMeridian;
//	double m_UtmFalseNorthing;
//	double m_UtmFalseEasting;
//	double m_UtmScaleFactor;
//	CString m_UtmName;
	int m_FirstPropertyIndex;
	int m_utmzone;

	DATAENTRYMODE m_demPredictive;
	BOOL m_ColsToPrint[12];// for printing columns
	int m_EditLock;
	int m_ViewLock;//m_DocOpenWithPassWord
	int m_PrintLock;
	CStringArray m_HFArray;// for header and footer object
//	CWordArray m_ColumnWidth;// for display table columns
	CTransObjectArray m_transArray;// main trans table object array
	virtual ~CTransDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CTransDoc)
	afx_msg void OnProjectDetails();
public:
	afx_msg void CTransDoc::OnSettingsReferenceellipsoid(); 
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TRANSDOC1_H__70D0AAC2_4CC5_11D6_808A_F654A5CDDE77__INCLUDED_)
