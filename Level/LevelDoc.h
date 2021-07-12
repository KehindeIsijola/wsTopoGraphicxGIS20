// LevelDoc.h : interface of the CLevelDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_LEVELDOC_H__6382CD82_455D_11D6_808A_C710DA0A4D74__INCLUDED_)
#define AFX_LEVELDOC_H__6382CD82_455D_11D6_808A_C710DA0A4D74__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "resource.h"
#include "..\TpSymbols.h"
#include "..\tpms\tpms.h"
#include "..\tpms\propertydetailer.h"
#include <afxtempl.h>
#include "..\tpms\CellState.h"


class CLevelsObj : public CObject
{
public:
	CLevelsObj();
	DECLARE_SERIAL(CLevelsObj)

//Attributes
	LEVELTYPES LevelType;// type of levels
	int PointCount;
	CWordArray ColumnWidth;// display table columns
	CCellStateArray GridTexts;//CString GridText;

// Operations
public:
	void FormatLevelsObj(CString& str);
// Implementation
public:
	virtual ~CLevelsObj();
	virtual void Serialize(CArchive& ar);

};

/////////////////////////////////////////////////////////////////////////////
// CFeesDoc document
typedef CTypedPtrArray <CObArray, CLevelsObj*> CLevelObjectArray;

#ifdef LEVEL_IMPL
   #define CLASS_DECL_LEVEL   __declspec(dllexport)
#else
	#define CLASS_DECL_LEVEL   __declspec(dllimport)
#endif

class CLASS_DECL_LEVEL CLevelDoc : public CDocument
{
protected: // create from serialization only
	CLevelDoc();
	DECLARE_DYNCREATE(CLevelDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLevelDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	int m_FirstPropertyIndex;
	int m_CurrentLevel;
	int m_EditLock;
	int m_ViewLock;//m_DocOpenWithPassWord
	int m_PrintLock;
	CStringArray m_HFArray;
	CWordArray m_ColsToPrint;// printing columns
	CLevelObjectArray m_levelArray;
	DATAENTRYMODE m_demPredictive;
	virtual ~CLevelDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CLevelDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
	afx_msg void OnProjectDetails();
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CPropertyDetailer m_pd;
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LEVELDOC_H__6382CD82_455D_11D6_808A_C710DA0A4D74__INCLUDED_)
