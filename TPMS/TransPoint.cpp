// Point3d.cpp: implementation of the CPoint3d class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "WinNT.h"
#include "TransPoint.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


// CPoint3d class implementation
///////////////////////////////////////////////////////////////////////
CTransPoint::CTransPoint()
{
	pointId = _T("");
	Location = _T("");
	NTMBelt = _T("");
	UTMZone = _T("");
	index = 0;
	Order = 3;
	uzz = 0;
	uyy = 0;
	uxx = 0;
	nzz = 0;
	nyy = 0;
	nxx = 0;
	Lon = 0;
	Lat = 0;
}

/*
CPoint3d::CPoint3d()
{
	xx = 0.0;
	yy = 0.0;
	zz = 0.0;
	pointId = _T("");
	extraData1 = _T("");
	extraData2 = _T("");
}
*/

CTransPoint::~CTransPoint()
{
}
