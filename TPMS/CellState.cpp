#include "stdafx.h"
#include "CellState.h"

// cellstate: implementation of the CCellState.
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CCellState, CObject, 0)

CCellState::CCellState()
{
}

CCellState::CCellState(const CCellState& a)
{
    CellRow = a.CellRow;
  	CellCol = a.CellCol;
	CellBackCol = a.CellBackCol;
	CellForeCol = a.CellForeCol;
//  	FontBold = a.FontBold;
//  	FontItalic = a.FontItalic;
//	FontUnderline = a.FontUnderline;
//	FontStrikeThrough = a.FontStrikeThrough;
//	FontWidth = a.FontWidth;
//	FontSize = a.FontSize;
	CellText = a.CellText;

}

CCellState::~CCellState()
{
}

void CCellState::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar << CellRow;
		ar << CellCol;
		ar << CellForeCol;
		ar << CellBackCol;
//		ar << FontBold;
 //		ar << FontItalic;
//		ar << FontUnderline;
//		ar << FontStrikeThrough;
//		ar << FontWidth;
//		ar << FontSize;
		ar << CellText;

	}
	else
	{
		ar >> CellRow;
		ar >> CellCol;
		ar >> CellForeCol;
		ar >> CellBackCol;
 //		ar >> FontBold;
//		ar >> FontItalic;
//		ar >> FontUnderline;
//		ar >> FontStrikeThrough;
//		ar >> FontWidth;
//		ar >> FontSize;
		ar >> CellText;
	}
}

CCellState& CCellState::operator=( CCellState& a )
{
    CellRow = a.CellRow;
  	CellForeCol = a.CellForeCol;
  	CellBackCol = a.CellForeCol;
//  	FontBold = a.FontBold;
//  	FontItalic = a.FontItalic;
//	FontUnderline = a.FontUnderline;
//	FontStrikeThrough = a.FontStrikeThrough;
//	FontWidth = a.FontWidth;
//	FontSize = a.FontSize;
	CellText = a.CellText;

    return *this;// Assignment operator returns left side.
}
