#include "afx.h"
#include "stdafx.h"
#include "DataObject.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

//IMPLEMENT_SERIAL(CPointDataObj, CObject, 0)

CPointDataObj::CPointDataObj()
{
	PointId = _T("");
	Northing = _T("");
	Easting = _T("");
	Height = _T("");
	Location = _T("");
	Notes = _T("");
	Data = 0;
	ListNo = 0;
}

CPointDataObj::~CPointDataObj()
{
}
/*
void CPointDataObj::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar << Northing;
		ar << Easting;
		ar << Height;
		ar << Location;
		ar << Notes;
		ar << Data;
	}
	else
	{
		ar >> Northing;
		ar >> Easting;
		ar >> Height;
		ar >> Location;
		ar >> Notes;
		ar >> Data;
	}
}
*/
