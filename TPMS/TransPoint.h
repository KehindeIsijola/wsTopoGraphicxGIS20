// TransPoint.h: interface for the CPoint3d class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TRANSPOINT_H__CD01C302_1639_11D6_808A_EBB9388FCD76__INCLUDED_)
#define AFX_TRANSPOINT_H__CD01C302_1639_11D6_808A_EBB9388FCD76__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

class CLASS_DECL_TPMS CTransPoint  
{
public:
	CTransPoint();
	CString pointId;
	CString Location;
	CString NTMBelt;
    CString UTMZone;
	int index;
	int Order;
	double uzz;
	double uyy;
	double uxx;
	double nzz;
	double nyy;
	double nxx;
	double Lon;
	double Lat;
	virtual ~CTransPoint();

};


#endif // !defined(AFX_TRANSPOINT_H__CD01C302_1639_11D6_808A_EBB9388FCD76__INCLUDED_)
