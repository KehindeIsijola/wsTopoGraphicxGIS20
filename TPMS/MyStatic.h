#pragma once
#include <afxwin.h>
#include "Point3d.h"

#define PI											 3.1415926535897932384626433832795

class CMyStatic : public CStatic
{
public:
	enum GraphType { Triangle, Resection, Intersection, Points, Reduction };

	CMyStatic(GraphType eGraphType = CMyStatic::Triangle);
	virtual ~CMyStatic();

	DECLARE_MESSAGE_MAP()
	afx_msg void OnPaint();
private:
	void DrawGraph(CDC& dc);
	void DrawPoints(CDC& dc);
	void DrawTriangle(CDC& dc);
	void DrawResection(CDC& dc);
	void DrawReduction(CDC& dc);
	void DrawIntersection(CDC& dc);
	// Data.
public:
	void SetData(int index, CPoint3d &nValue);
	void SetAngle(double Angle);
private:
	CArray<CPoint3d, CPoint3d> m_Points;
	CPoint* m_points;
	double m_Angle;
	GraphType		m_eGraphType;
};

