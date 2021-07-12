// Corrections.h: interface for the CCorrections class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CORRECTIONS_H__70BBC641_162A_11D6_808A_8A6CC6CFC376__INCLUDED_)
#define AFX_CORRECTIONS_H__70BBC641_162A_11D6_808A_8A6CC6CFC376__INCLUDED_
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class _declspec(dllexport) CCorrections  
{
public:
	double scale(CPoint3d& start, CPoint3d& end);
	double convergence(double Lat, double Lon);
	double TtAzimuth(CPoint3d& start, CPoint3d& end);
	double zeroToangle(double zero);
	double TtAngle(CPoint3d& start,CPoint3d& end, CPoint3d& next);
	double combinedcurvature(double& distance);
	double zeroTodistance(double zero);
	double slope(double distance, double slope);
	double msl(CPoint3d& start, CPoint3d& end);
	CCorrections(double gg = 1.0 / 7.0);
	~CCorrections();

private:
	double KK;
	double Tmt(double sx, double sy, double ex, double ey);
};

#endif // !defined(AFX_CORRECTIONS_H__70BBC641_162A_11D6_808A_8A6CC6CFC376__INCLUDED_)
