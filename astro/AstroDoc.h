// AstroDoc.h : interface of the CAstroDoc class
//
#pragma once

#include "..\tpms\CellState.h"

#ifdef ASTRO_IMPL
   #define CLASS_DECL_ASTRO   __declspec(dllexport)
#else
	#define CLASS_DECL_ASTRO   __declspec(dllimport)
#endif

class CLASS_DECL_ASTRO CAstroObj : public CObject
{
public:
	CAstroObj();
	DECLARE_SERIAL(CAstroObj)

//Attributes
	ASTROTYPES AstroType;// type of astro
	CString AstroTitle;
	CWordArray ColumnWidth;// display table columns
	CCellStateArray GridTexts;//CString GridText;
//	CString GridText;
public:
	CStringArray UTArray;
	CStringArray AltArray;
	CArray<int, int> ObjDirection;
	CArray<float, float> readingFace;
	CArray<float, float> SDtoHor;
	CArray<float, float> SDtoAlt;
	CArray<BOOL , BOOL> ObjQuad;
	int nCols;
	int nRows;
	int nFCols;
	int nFRows;
	long ldateRow; 

// Operations
public:
	void FormatAstroObj(CString& str);
// Implementation
public:
	virtual ~CAstroObj();
	virtual void Serialize(CArchive& ar);

};

/////////////////////////////////////////////////////////////////////////////
// CAstroDoc document
typedef CTypedPtrArray <CObArray, CAstroObj*> CAstroObjectArray;


class CAstroDoc : public COleDocument
{
protected: // create from serialization only
	CAstroDoc();
	DECLARE_DYNCREATE(CAstroDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAstroDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	int m_CurrentAstro;
	int m_AstroCount;
	int nRows;
	int nCols;
	int m_EditLock;
	int m_ViewLock;//m_DocOpenWithPassWord
	int m_PrintLock;
	CStringArray m_HFArray;
	CWordArray m_ColsToPrint;// printing columns
	CAstroObjectArray m_astroArray;
	DATAENTRYMODE m_demPredictive;
	virtual ~CAstroDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CAstroDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
private:
	DECLARE_MESSAGE_MAP()
};

