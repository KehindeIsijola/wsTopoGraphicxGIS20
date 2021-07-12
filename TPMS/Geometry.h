#pragma once


#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif


class CMSFlexGrid;
class CPoint3d;

class CLASS_DECL_TPMS CGeometry
{
public:
	CGeometry(void);
	~CGeometry(void);
	// return bearing to next point give angle at current point and previous line bearing
	double AngleToBearing(double pbearing, double angle);
	// computes distance from coordinates double x1, double y1, double x2, double y2
	double DistanceFromXY(double x1, double y1, double x2, double y2);
	// computes bearing from coordinates (double x1, double y1, double x2, double y2)
	double BearingFromXY(double x1, double y1, double x2, double y2);
	// computes anticlockwise from coordinates (double x1, double y1, double x2, double y2)
	double AntiClockwiseAngleFromXY(double x1, double y1, double x2, double y2);
	// computes angle from coordinates (double x1, double y1, double x2, double y2, double x3, double y3)
	double AngleFromXY(double x1, double y1, double x2, double y2, double x3, double y3);
	// computes area from a CMSFlexGrid (grid) at long FroRow, long ToRow, long ycol, long xcol
	double Area(CMSFlexGrid* grid, long FroRow, long ToRow, long ycol, long xcol);
	// computes area from an array of CPoint3d with npoints number of points
	double Area(CPoint3d& point, int npoints);
	// computes area from a CMSFlexGrid (grid) given grid rows in an array of word
	double Area(CMSFlexGrid* grid, CWordArray& rowSel, long ycol, long xcol);
};
