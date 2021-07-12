#if !defined(AFX_CELLSTATE_H__INCLUDED_)
#define AFX_CELLSTATE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// cellstate.h : header file
//
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

#include <afxtempl.h>		// MFC templates
/////////////////////////////////////////////////////////////////////////////
class CLASS_DECL_TPMS CCellState : public CObject
{
public:
	CCellState();
	CCellState(const CCellState& a);
	DECLARE_SERIAL(CCellState)
//Attributes
	long CellRow;
	long CellCol;
	unsigned long CellBackCol;
	unsigned long CellForeCol;
//	BOOL FontBold;// cell text fontbold
//	BOOL FontItalic;// cell text fontitalic
//	BOOL FontUnderline;// cell text fontunderline
//	BOOL FontStrikeThrough;// cell text font
//	int FontWidth;// cell text fontwidth
//	int FontSize;// cell text font strike through
	CString CellText;
	CCellState& operator=(CCellState& a);

// Operations
// Implementation
public:
	virtual ~CCellState();
	virtual void Serialize(CArchive& ar);

};

typedef CTypedPtrArray <CObArray, CCellState*> CCellStateArray;

#endif // !defined(AFX_CELLSTATE_H__INCLUDED_)
