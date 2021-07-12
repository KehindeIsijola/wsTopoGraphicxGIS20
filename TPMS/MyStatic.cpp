#include "StdAfx.h"
#include "MyStatic.h"
#include <math.h>

/////////////////////////////////////////////////////////////////////////////
// This macro can be called at the beginning and ending of every
// method.  It is identical to saying "ASSERT_VALID(); ASSERT_KINDOF();"
// but is written like this so that VALIDATE can be a macro.  It is useful
// as an "early warning" that something has gone wrong with "this" object.
#ifndef VALIDATE
#ifdef _DEBUG
#define VALIDATE		::AfxAssertValidObject(this, __FILE__ , __LINE__ ); \
									  _ASSERTE(IsKindOf(GetRuntimeClass()));
#else
#define VALIDATE
#endif
#endif

#define GAP_PIXELS								 6			// Better if an even value.
#define TITLE_DIVISOR							 5			// Scale font to graph width.
#define LEGEND_DIVISOR							 8			// Scale font to graph width.
#define X_AXIS_LABEL_DIVISOR					10			// Scale font to graph width.
#define Y_AXIS_LABEL_DIVISOR					 6			// Scale font to graph width.

// Constructor.
CMyStatic::CMyStatic(GraphType eGraphType )
	: m_eGraphType(eGraphType)
	, m_Angle(0.5 * PI)
{
}

// Destructor.
CMyStatic::~CMyStatic()
{
}

BEGIN_MESSAGE_MAP(CMyStatic, CStatic)
	ON_WM_PAINT()
END_MESSAGE_MAP()

void CMyStatic::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: Add your message handler code here
					   // Do not call CStatic::OnPaint() for painting messages
	DrawGraph(dc);
}

void CMyStatic::SetData(int index, CPoint3d &nValue)
{
	VALIDATE;
	_ASSERTE(0 <= index);

	m_Points.SetAtGrow(index, nValue);
}
void CMyStatic::SetAngle(double Angle)
{

}


void CMyStatic::DrawGraph(CDC& dc)
{
	CPen  hp;
	hp.CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
	dc.SelectObject(&hp);
	dc.SetMapMode(MM_HIMETRIC);
	// Draw series data and labels.
	switch (m_eGraphType) {
	case CMyStatic::Triangle:  DrawTriangle(dc);  break;
	case CMyStatic::Resection: DrawResection(dc); break;
	case CMyStatic::Intersection:  DrawIntersection(dc);  break;
	case CMyStatic::Reduction:  DrawReduction(dc);  break;
	case CMyStatic::Points: DrawPoints(dc); break;
	default: _ASSERTE(!"Bad default case"); break;

	hp.DeleteObject();
	}


}
void CMyStatic::DrawPoints(CDC& dc)
{

}
void CMyStatic::DrawReduction(CDC& dc)
{
	CRect DriRect;
	GetClientRect(&DriRect);
	dc.DPtoLP(&DriRect);
	dc.SetBkColor(TRANSPARENT);
//	dc.SetViewportOrg(DriRect.Width() / 2, DriRect.Height() / 2);
	CBrush br;
	VERIFY(br.CreateSolidBrush(::GetSysColor(COLOR_WINDOW)));
	dc.FillRect(DriRect, &br);
	dc.SetTextColor(RGB(255, 100, 0));

	CPoint* points = new CPoint[3];

	DriRect.DeflateRect(300, -300);
	points[0].x = (DriRect.right - DriRect.left) / 2;
	points[0].y = DriRect.top;

	points[1].x = (DriRect.right - DriRect.left) / 2;
	points[1].y = DriRect.Height() / 2.0;

	points[2].x = points[1].x + DriRect.Width() * sin( m_Angle);
	points[2].y = points[1].x + DriRect.Width() * cos(m_Angle);


	dc.MoveTo(points[0]);
	dc.LineTo(points[1]);
	dc.MoveTo(points[1]);
	dc.LineTo(points[2]);
	dc.MoveTo(points[2]);

	// Create the y-axis label font and draw it.
	CFont fontText;


	VERIFY(fontText.CreatePointFont(110, _T("Arial"), &dc));
	CFont* pFontOld = static_cast<CFont*> (dc.SelectObject(&fontText));
	ASSERT_VALID(pFontOld);

	// Draw the title.
	dc.TextOut(points[0].x - 50, points[0].y - 300, _T("A"));
	dc.TextOut(points[1].x + 200, points[1].y + 200, _T("B"));
	dc.TextOut(points[2].x - 250, points[2].y + 200, _T("C"));

	dc.SelectObject(pFontOld);
	fontText.DeleteObject();
	delete[] points;

}
void CMyStatic::DrawTriangle(CDC& dc)
{
	CRect DriRect;
	GetClientRect(&DriRect);
	dc.DPtoLP(&DriRect);

	dc.SetBkColor(TRANSPARENT);
	CBrush br;
	VERIFY(br.CreateSolidBrush(::GetSysColor(COLOR_WINDOW)));
	dc.FillRect(DriRect, &br);
	dc.SetTextColor(RGB(255, 100, 0));
	
	CPoint* points = new CPoint[5];

	if (m_Points.GetSize() > 0)
	{
		double xmin = m_Points[0].xx;
		double ymin = m_Points[0].yy;
		double xmax = m_Points[0].xx;
		double ymax = m_Points[0].yy;
		for (int i = 0; i < 4; i++)
		{
			xmin = __min(xmin, m_Points[i].xx);
			ymin = __min(ymin, m_Points[i].yy);
			xmax = __min(xmax, m_Points[i].xx);
			ymax = __min(ymax, m_Points[i].xx);
		}
		xmax += 200;
		xmin -= 200;
		double Scale = DriRect.Width() / (xmax - xmin);

		for (int i = 0; i < 4; i++)
		{
			points[i].x = m_Points[i].xx * Scale;
			points[i].y = m_Points[i].yy * Scale;

		}
	}
	else
	{
		DriRect.DeflateRect(300, -300);
		points[0].x = (DriRect.right - DriRect.left) / 2;
		points[0].y = DriRect.top/* - 200*/;
		points[1].x = DriRect.left/* + 200*/;
		points[1].y = DriRect.bottom/* + 200*/;
		points[2].x = DriRect.right/* - 200*/;
		points[2].y = DriRect.bottom/* + 200*/;
		points[3].x = points[0].x;
		points[3].y = points[0].y;
		points[4].x = points[0].x;
		points[4].y = -points[0].y;

	}
	dc.Polyline(points, 4);
	if (points[4].x != 0 && points[4].y != 0)
	{
		dc.LineTo(points[1]);
		dc.MoveTo(points[4]);
		dc.LineTo(points[4]);
		dc.MoveTo(points[3]);

	}
	// Create the y-axis label font and draw it.
	CFont fontText;


	VERIFY(fontText.CreatePointFont(110, _T("Arial"), &dc));

/*
		96 * 2,                        // nHeight
		96 * 2,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		_T("Arial")));                 // lpszFacename 
		*/
	CFont* pFontOld = static_cast<CFont*> (dc.SelectObject(&fontText));
	ASSERT_VALID(pFontOld);

	// Draw the title.
	dc.TextOut(points[0].x - 50, points[0].y - 300, _T("A"));
	dc.TextOut(points[1].x + 200, points[1].y + 200, _T("B"));
	dc.TextOut(points[2].x - 250, points[2].y + 200, _T("C"));

	dc.TextOut(points[1].x + (points[1].x + points[2].x) / 2, points[1].y + 100, _T("a"));
	dc.TextOut((points[0].x + points[1].x) / 2, (points[1].y + points[0].y) / 2, _T("c"));
	dc.TextOut((points[2].x + points[0].x) / 2, (points[0].y + points[2].y) / 2, _T("b"));
	dc.SelectObject(pFontOld);
	fontText.DeleteObject();
	delete[] points;

}
void CMyStatic::DrawResection(CDC& dc)
{
	CRect DriRect;
	GetClientRect(&DriRect);
	dc.DPtoLP(&DriRect);

	dc.SetBkColor(TRANSPARENT);
	CBrush br;
	VERIFY(br.CreateSolidBrush(::GetSysColor(COLOR_WINDOW)));
	dc.FillRect(DriRect, &br);
	dc.SetTextColor(RGB(255, 100, 0));

	CPoint* points = new CPoint[5];

	if (m_Points.GetSize() > 0)
	{
		double xmin = m_Points[0].xx;
		double ymin = m_Points[0].yy;
		double xmax = m_Points[0].xx;
		double ymax = m_Points[0].yy;
		for (int i = 0; i < 5; i++)
		{
			xmin = __min(xmin, m_Points[i].xx);
			ymin = __min(ymin, m_Points[i].yy);
			xmax = __min(xmax, m_Points[i].xx);
			ymax = __min(ymax, m_Points[i].xx);
		}
		xmax += 200;
		xmin -= 200;
		double Scale = DriRect.Width() / (xmax - xmin);

		for (int i = 0; i < 5; i++)
		{
			points[i].x = m_Points[i].xx * Scale;
			points[i].y = m_Points[i].yy * Scale;

		}
	}
	else
	{
		DriRect.DeflateRect(300, -300);
		points[0].x = (DriRect.right - DriRect.left) / 2;
		points[0].y = DriRect.top/* - 200*/;

		points[1].x = DriRect.left/* + 200*/;
		points[1].y = DriRect.bottom - DriRect.Height()/3;//P

		points[2].x = (DriRect.left + DriRect.right) /2;//Q
		points[2].y = DriRect.bottom/* + 200*/;

		points[3].x = DriRect.right/* - 200*/;
		points[3].y = DriRect.bottom - DriRect.Height() / 3;//R

		points[4].x = points[0].x;
		points[4].y = points[0].y;

	}

	CPen  dashPen;
	dc.Polyline(points, 5);
	dc.MoveTo(points[1]);
	dc.LineTo(points[3]); // Baseline
	dc.MoveTo(points[1]);
	dc.LineTo(points[2]); // Baseline B1
	dc.MoveTo(points[2]);
	dc.LineTo(points[3]); // Baseline B2

	dashPen.CreatePen(PS_DASH, 2, RGB(255, 0, 0));
	dc.SelectObject(&dashPen);
	dc.MoveTo(points[1]);
	dc.LineTo(points[0]); // distance d1
	dc.MoveTo(points[2]);
	dc.LineTo(points[0]); // distance d2
	dc.MoveTo(points[3]);
	dc.LineTo(points[0]); // distance d3
	// Create the y-axis label font and draw it.
	CFont fontText;


	VERIFY(fontText.CreatePointFont(110, _T("Arial"), &dc));

	CFont* pFontOld = static_cast<CFont*> (dc.SelectObject(&fontText));
	ASSERT_VALID(pFontOld);

	// Draw the title.
	dc.TextOut(points[0].x + 250, points[0].y - 100, _T("U(x,y)"));
	dc.TextOut(points[1].x + 300, points[1].y + 300, _T("P(x,y)"));
	dc.TextOut(points[2].x + 200, points[2].y + 200, _T("Q(x,y)"));
	dc.TextOut(points[3].x - 500, points[3].y + 300, _T("R(x,y)"));

	dc.TextOut((points[1].x + points[0].x) / 2, (points[1].y + points[0].y) / 2, _T("d1"));
	dc.TextOut(points[2].x,  (points[2].y + points[0].y) / 2, _T("d2"));
	dc.TextOut((points[3].x + points[0].x) / 2,  (points[3].y + points[0].y) / 2, _T("d3"));
	dc.TextOut(points[1].x + (points[1].x + points[3].x) / 2, (points[3].y + points[1].y) / 2, _T("B"));
	dc.TextOut(points[1].x + (points[2].x + points[1].x) / 2, (points[2].y + points[1].y) / 2, _T("B1"));
	dc.TextOut(points[1].x + (points[2].x + points[3].x) / 2, (points[2].y + points[3].y) / 2, _T("B2"));

	dc.SelectObject(pFontOld);
	fontText.DeleteObject();
	dashPen.DeleteObject();
	delete[] points;

}
void CMyStatic::DrawIntersection(CDC& dc)
{
	CRect DriRect;
	GetClientRect(&DriRect);
	dc.DPtoLP(&DriRect);

	dc.SetBkColor(TRANSPARENT);
	CBrush br;
	VERIFY(br.CreateSolidBrush(::GetSysColor(COLOR_WINDOW)));
	dc.FillRect(DriRect, &br);
	dc.SetTextColor(RGB(255, 100, 0));

	CPoint* points = new CPoint[4];

	if (m_Points.GetSize() > 0)
	{
		double xmin = m_Points[0].xx;
		double ymin = m_Points[0].yy;
		double xmax = m_Points[0].xx;
		double ymax = m_Points[0].yy;
		for (int i = 0; i < 4; i++)
		{
			xmin = __min(xmin, m_Points[i].xx);
			ymin = __min(ymin, m_Points[i].yy);
			xmax = __min(xmax, m_Points[i].xx);
			ymax = __min(ymax, m_Points[i].xx);
		}
		xmax += 200;
		xmin -= 200;
		double Scale = DriRect.Width() / (xmax - xmin);

		for (int i = 0; i < 4; i++)
		{
			points[i].x = m_Points[i].xx * Scale;
			points[i].y = m_Points[i].yy * Scale;

		}
	}
	else
	{
		DriRect.DeflateRect(300, -300);
		points[0].x = (DriRect.right - DriRect.left) / 2;
		points[0].y = DriRect.top/* - 200*/;
		points[1].x = DriRect.left/* + 200*/;
		points[1].y = DriRect.bottom/* + 200*/;
		points[2].x = DriRect.right/* - 200*/;
		points[2].y = DriRect.bottom/* + 200*/;
		points[3].x = points[0].x;
		points[3].x = points[0].x;
		points[3].y = points[0].y;
		points[4].x = 0.0;
		points[4].y = 0.0;

	}
	dc.Polyline(points, 4);
	if (points[4].x != 0 && points[4].y != 0)
	{
		dc.LineTo(points[1]);
		dc.MoveTo(points[4]);
		dc.LineTo(points[4]);
		dc.MoveTo(points[3]);
		dc.TextOut(points[4].x + 200, points[4].y + 200, _T("U'(x,y)"));
		dc.TextOut((points[0].x + points[4].x) / 2, (points[1].y + points[4].y) / 2, _T("d1'"));
		dc.TextOut((points[4].x + points[3].x) / 2, (points[4].y + points[3].y) / 2, _T("d2'"));

	}

	dc.MoveTo(points[1]);
	dc.LineTo(points[1].x, DriRect.top/* - 200*/);//first N
	dc.MoveTo(points[2]);
	dc.LineTo(points[2].x, DriRect.top/* - 200*/);//second N
	// Create the y-axis label font and draw it.
	CFont fontText;


	VERIFY(fontText.CreatePointFont(110, _T("Arial"), &dc));

	CFont* pFontOld = static_cast<CFont*> (dc.SelectObject(&fontText));
	ASSERT_VALID(pFontOld);

	// Draw the title.
	dc.TextOut(points[0].x + 200, points[0].y - 200, _T("U(x,y)"));
	dc.TextOut(points[1].x + 200, points[1].y + 300, _T("P(x,y)"));
	dc.TextOut(points[2].x - 500, points[2].y + 300, _T("Q(x,y)"));

	dc.TextOut(points[1].x, DriRect.top - 500, _T("N"));
	dc.TextOut(points[2].x, DriRect.top - 500, _T("N"));

	dc.TextOut(points[1].x + (points[1].x + points[2].x) / 2, points[1].y + 100, _T("B"));
	dc.TextOut((points[0].x + points[1].x) / 2, (points[1].y + points[0].y) / 2, _T("d1"));
	dc.TextOut((points[2].x + points[0].x) / 2, (points[0].y + points[2].y) / 2, _T("d2"));
	dc.SelectObject(pFontOld);
	fontText.DeleteObject();
	delete[] points;

}
