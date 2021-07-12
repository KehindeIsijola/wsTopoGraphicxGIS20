// Point3d.cpp: implementation of the CPoint3d class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "WinNT.h"
#include "point3d.h"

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
CPoint3d::CPoint3d(LPSTR pId, double xnew, double ynew, double znew, LPSTR ed1, LPSTR ed2)
{
	xx = xnew;
	yy = ynew;
	zz = znew;
	CString bf(pId);
	pointId = bf;
	extraData1 = ed1;
	extraData2 = ed2;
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

// Define assignment operator.
CPoint3d &CPoint3d::operator=( CPoint3d &pt )
{
    xx = pt.xx;
    yy = pt.yy;
	zz = pt.zz;
	pointId = pt.pointId;
	extraData1 = pt.extraData1;
	extraData2 = pt.extraData2;

    return *this;  // Assignment operator returns left side.
}

// Define += operator.
CPoint3d &CPoint3d::operator+=( CPoint3d &pt )
{
    xx += pt.xx;
    yy += pt.yy;
	zz += pt.zz;
	pointId += pt.pointId;
	extraData1 += pt.extraData1;
	extraData2 += pt.extraData2;

    return *this;  // operator returns left side.
}

CPoint3d &CPoint3d::operator+( CPoint3d &pt )
{
    xx = xx + pt.xx;
    yy = yy + pt.yy;
	zz = zz + pt.zz;
	pointId = pointId+pt.pointId;
	extraData1 = extraData1+pt.extraData1;
	extraData2 = extraData2+pt.extraData2;

    return *this;  // operator returns left side.
}

CPoint3d &CPoint3d::operator-=( CPoint3d &pt )
{
    xx -= pt.xx;
    yy -= pt.yy;
	zz -= pt.zz;
	pointId = _T("");
	extraData1 = _T("");
	extraData2 = _T("");

    return *this;  // operator returns left side.
}
CPoint3d &CPoint3d::operator-( CPoint3d &pt )
{
    xx = xx - pt.xx;
    yy = yy - pt.yy;
	zz = zz - pt.zz;
	pointId = _T("");
	extraData1 = _T("");
	extraData2 = _T("");

    return *this;  // operator returns left side.
}
CString CPoint3d::CombineData()
    {
       CString str;
 //      CDms dms(str);
       if(zz != 0.0)
           str.Format(_T("Lat: %f Lon: %f H: %f"), xx, yy, zz);
       else
           str.Format(_T("Lat: %f Lon: %f"), xx, yy);
       return str;
    }
CPoint3d::~CPoint3d()
{
}
