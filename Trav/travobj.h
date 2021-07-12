// TravObj.h: interface for the CTravObj class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TRAVOBJ_H__356AD001_65CA_11D6_808A_A61EFD949275__INCLUDED_)
#define AFX_TRAVOBJ_H__356AD001_65CA_11D6_808A_A61EFD949275__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "..\tpms\CellState.h"

#include <afxtempl.h>		// MFC templates

class CTravObj : public CObject
{
public:
	CTravObj();
	DECLARE_SERIAL(CTravObj)

//Attributes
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
//	bool ObjEditLock;// lock this obj from edit
	CWordArray ColumnWidth;// display table columns
	CCellStateArray GridTexts;//CString GridText;

// Operations
public:
// Implementation
public:
	virtual ~CTravObj();
	virtual void Serialize(CArchive& ar);

};

typedef CTypedPtrArray <CObArray, CTravObj*> CTravObjectArray;

#endif // !defined(AFX_TRAVOBJ_H__356AD001_65CA_11D6_808A_A61EFD949275__INCLUDED_)
