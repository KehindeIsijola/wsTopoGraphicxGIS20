// travobj.cpp: implementation of the CTravObj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "travobj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CTravObj, CObject, 0)

CTravObj::CTravObj()
{
	endRowOfTraverse = -1;
}

CTravObj::~CTravObj()
{
}

void CTravObj::Serialize(CArchive& ar)
{
	WORD w;
	if (ar.IsStoring())
	{
		w = (WORD)nPoints;
		ar << w;
		ar << OPOne;
		ar << OPTwo;
		ar << CPOne;
		ar << CPTwo;
		ar << BlockString;
		ar << Ceasting1;
		ar << Cnorthing1;
		ar << Ceasting2;
		ar << Cnorthing2;
	//	ar << ObjEditLock;
	//	ar << endRowOfTraverse;
	}
	else
	{
		ar >> w;
		nPoints = w;
		ar >> OPOne;
		ar >> OPTwo;
		ar >> CPOne;
		ar >> CPTwo;
		ar >> BlockString;
		ar >> Ceasting1;
		ar >> Cnorthing1;
		ar >> Ceasting2;
		ar >> Cnorthing2;
//		ar >> ObjEditLock;
//		ar >> endRowOfTraverse;
	}
	ColumnWidth.Serialize(ar);
	GridTexts.Serialize(ar);
}
