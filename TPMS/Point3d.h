// Point3d.h: interface for the CPoint3d class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_POINT3D_H__CD01C302_1639_11D6_808A_EBB9388FCD76__INCLUDED_)
#define AFX_POINT3D_H__CD01C302_1639_11D6_808A_EBB9388FCD76__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

class CLASS_DECL_TPMS CPoint3d  
{
public:
//	CPoint3d();
	CPoint3d(LPSTR pId = nullptr, double xnew = 0.0, double ynew = 0.0, double znew = 0.0, LPSTR ed1 = nullptr, LPSTR ed2 = nullptr);
	CString pointId;
	CString extraData1;
	CString extraData2;
    CString CombineData();
	int data;
	int index;
	int row;
	double zz;
	double yy;
	double xx;
	virtual ~CPoint3d();
	CPoint3d &CPoint3d::operator=( CPoint3d &pt );
	CPoint3d &CPoint3d::operator+( CPoint3d &pt );
	CPoint3d &CPoint3d::operator-( CPoint3d &pt );
	CPoint3d &CPoint3d::operator+=( CPoint3d &pt );
	CPoint3d &CPoint3d::operator-=( CPoint3d &pt );

};


#endif // !defined(AFX_POINT3D_H__CD01C302_1639_11D6_808A_EBB9388FCD76__INCLUDED_)
