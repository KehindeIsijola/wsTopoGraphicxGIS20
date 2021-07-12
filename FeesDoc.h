// feesDoc.h : interface of the CFeesDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_FEESDOC_H__6382CD82_455D_11D6_808A_C710DA0A4D74__INCLUDED_)
#define AFX_FEESDOC_H__6382CD82_455D_11D6_808A_C710DA0A4D74__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "TpSymbols.h"
#include "tpms\CellState.h"

// CTravObj header

class CFeesObj : public CObject
{
public:
	CFeesObj();
	DECLARE_SERIAL(CFeesObj)

//Attributes
	FEESTYPES FeesType;// type of fees
	int nPoints;// no of Points in each fee table
	long nRows; // no of rows in each fee table
	long nCols;// no of cols in each fee table
	double FeesTotal;
	CString FeesItem;
	CWordArray ColumnWidth;
	CCellStateArray GridTexts;//CString GridText;

// Operations
public:
	void FormatFeesObj(CString& str);
// Implementation
public:
	virtual ~CFeesObj();
	virtual void Serialize(CArchive& ar);

};

/////////////////////////////////////////////////////////////////////////////
// CFeesDoc document
typedef CTypedPtrArray <CObArray, CFeesObj*> CFeesDataObj;

class CFeesDoc : public COleDocument
{
protected: // create from serialization only
	CFeesDoc();
	DECLARE_DYNCREATE(CFeesDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFeesDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	int m_CurrentFees;
	int m_FeesCount;
	int m_EditLock;
	int m_ViewLock;//m_DocOpenWithPassWord
	int m_PrintLock;
	CStringArray m_HFArray;
	CWordArray m_ColsToPrint;// printing columns
	CFeesDataObj m_feesArray;
	DATAENTRYMODE m_demPredictive;
	virtual ~CFeesDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CFeesDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_feesDoc_H__6382CD82_455D_11D6_808A_C710DA0A4D74__INCLUDED_)
