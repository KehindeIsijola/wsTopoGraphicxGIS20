#include "stdafx.h"
#include "..\TpSymbols.h"
#include <cmath>
#include "msflexgrid.h"
#include "tpms.h"
#include "geometry.h"

CGeometry::CGeometry(void)
{
}

CGeometry::~CGeometry(void)
{
}

// return bearing to next point give angle at current point and previous line bearing
double CGeometry::AngleToBearing(double pbearing, double angle)
{
	// pbearing = previous line bearing
	double backbearing;
	if(pbearing >= PI)
		backbearing = pbearing - PI;
	else
		backbearing = pbearing + PI;

	backbearing += angle;// use same variable to store the bearing

	while(backbearing >= 2.0 * PI)
		backbearing -= 2.0 * PI;

	return backbearing;
}

// computes distance from coordinates double x1, double y1, double x2, double y2
double CGeometry::DistanceFromXY(double x1, double y1, double x2, double y2)
{
 return sqrt ( pow( x2 - x1, 2.0) + pow(y2 - y1, 2.0) );
}

// computes bearing from coordinates (double x1, double y1, double x2, double y2)
double CGeometry::BearingFromXY(double x1, double y1, double x2, double y2)
{
//compute bearing from x1, y1, x2, y2
	double dx, dy, rd;
	dx = x2 - x1;
	dy = y2 - y1;
	rd = 0.0;

	if(dy > 0.0) // convert to wcb, north
	{
		rd = atan(dx / dy);
		if (dx == 0.0 ) 
			return 0.0;
		else if (dx > 0.0 ) 
			return rd;
		else if (dx < 0.0) 
			return 2.0 * PI + rd;
	}
	else if(dy == 0.0)// along east-west
	{
		if (dx == 0.0 ) // at centre of e-w
			return 0.0;
		else if (dx > 0.0 ) // +ve easting
			return 0.5*PI;
		else if (dx < 0.0) // -ve easting
			return 1.5*PI;
	}
	else // if(dy < 0.0)// south
	{
		rd = atan(dx / dy);
		if (dx == 0.0 ) // centre of e-w
			return PI;
		else if (dx > 0.0 ) // +ve easting, -ve north
			return PI + rd;
		else if (dx < 0.0) // -ve easting, -ve northing
			return PI + rd;
	}
	return 0;
}
double CGeometry::AntiClockwiseAngleFromXY(double x1, double y1, double x2, double y2)
{
	//compute anticlockwise angle from x1, y1, x2, y2
	// x - azis zero, up is 90
	double dx, dy, rd;
	dx = x2 - x1;
	dy = y2 - y1;
	rd = 0.0;

	if(dy > 0.0) // convert to wcb
	{
		rd = atan(dy / dx);
		if (dx > 0.0 ) 
			return rd;
		else if (dx < 0.0) 
			return PI+rd;
	}
	else if(dy == 0.0)
	{
		if (dx >= 0.0 ) 
			return 0.0;
		else if (dx < 0.0) 
			return PI;
	}
	else // if(dy < 0.0)
	{
		rd = atan(dy / dx);
		if (dx > 0.0 ) 
			return rd;
		else if (dx < 0.0) 
			return  rd - PI;
	}
	return 0;
}

// computes angle from coordinates (double x1, double y1, double x2, double y2, double x3, double y3)
double CGeometry::AngleFromXY(double x1, double y1, double x2, double y2, double x3, double y3)
{
//comput angle from x1, y1, x2, y2
	double b1, b2;
	b1 = BearingFromXY(x1, y1, x2, y2);
	b2 = BearingFromXY(x2, y2, x3, y3);
	b2 -= b1;
	return (b2 < 0.0 ? b2 + 2.0 * PI : b2);
}

// computes area from a CMSFlexGrid (grid) at long FroRow, long ToRow, long ycol, long xcol
double CGeometry::Area(CMSFlexGrid* grid, long FroRow, long ToRow, long ycol, long xcol)
{
// computes area of tabular coordinates
// from FroRow to ToRow
// x-coordinate column xcol
// y-coordinate column ycol

	double area, a1, a2;
	a1 = s2d(grid->GetTextMatrix(ToRow, xcol)) * s2d(grid->GetTextMatrix(FroRow, ycol));
	a2 = s2d(grid->GetTextMatrix(ToRow, ycol)) * s2d(grid->GetTextMatrix(FroRow, xcol));
	area = (a1 - a2) / 2.0;
	for(long j = FroRow; j < ToRow; j++)
	{
	a1 = s2d(grid->GetTextMatrix(j, xcol)) * s2d(grid->GetTextMatrix(j + 1, ycol));
	a2 = s2d(grid->GetTextMatrix(j, ycol)) * s2d(grid->GetTextMatrix(j + 1, xcol));
    area += (a1 - a2) / 2.0;
	}
    return fabs(area);
}

// computes area from an array of CPoint3d with npoints number of points
double CGeometry::Area(CPoint3d& point, int npoints)
{
	return 0;
}

double CGeometry::Area(CMSFlexGrid* grid, CWordArray& rowSel, long ycol, long xcol)
{
	// computes area of tabular coordinates
	// x-coordinate column xcol
	// y-coordinate column ycol

	int ToRow = 0;
	int FroRow = rowSel.GetSize()-1;
	double area, a1, a2;
	a1 = s2d(grid->GetTextMatrix(rowSel[ToRow], xcol)) * s2d(grid->GetTextMatrix(rowSel[FroRow], ycol));
	a2 = s2d(grid->GetTextMatrix(rowSel[ToRow], ycol)) * s2d(grid->GetTextMatrix(rowSel[FroRow], xcol));
	area = (a1 - a2) / 2.0;

	for (long j = 0; j < FroRow; j++)
	{
		a1 = s2d(grid->GetTextMatrix(rowSel[j], xcol)) * s2d(grid->GetTextMatrix(rowSel[j + 1], ycol));
		a2 = s2d(grid->GetTextMatrix(rowSel[j], ycol)) * s2d(grid->GetTextMatrix(rowSel[j + 1], xcol));
		area += (a1 - a2) / 2.0;
	}
	return fabs(area);

}
