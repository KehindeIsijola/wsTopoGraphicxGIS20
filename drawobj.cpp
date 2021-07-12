// This MFC Samples source code demonstrates using MFC Microsoft Office Fluent User Interface 
// (the "Fluent UI") and is provided only as referential material to supplement the 
// Microsoft Foundation Classes Reference and related electronic documentation 
// included with the MFC C++ library software.  
// License terms to copy, use or distribute the Fluent UI are available separately.  
// To learn more about our Fluent UI licensing program, please visit 
// http://msdn.microsoft.com/officeui.
//
// Copyright (C) Microsoft Corporation
// All rights reserved.

#include "stdafx.h"

#ifndef SHARED_HANDLERS
#include "TopoGraphicxGIS.h"
#endif
#include "tpms/tpms.h"

#include "drawdoc.h"

#ifndef SHARED_HANDLERS
#include "drawview.h"
#endif

#include "drawobj.h"
#include "cntritem.h"

#ifndef SHARED_HANDLERS
#include "rectdlg.h"
#endif
#pragma warning(disable : 4244) /* conversion from 'float' to 'int', possible loss of data */

#pragma region DrawObj Implemetation

IMPLEMENT_SERIAL(CDrawObj, CObject, 0)

CDrawObj::CDrawObj()
{
}

CDrawObj::~CDrawObj()
{
}

CDrawObj::CDrawObj(const CRect& position)
{
	m_position = position;
	m_pDocument = NULL;

	m_bPen = TRUE;
	m_logpen.lopnStyle = PS_INSIDEFRAME;
	m_logpen.lopnWidth.x = 1;
	m_logpen.lopnWidth.y = 1;
	m_logpen.lopnColor = RGB(0, 0, 0);

	m_bBrush = TRUE;
	m_logbrush.lbStyle = BS_SOLID;
	m_logbrush.lbColor = RGB(192, 192, 192);
	m_logbrush.lbHatch = HS_HORIZONTAL;
}

void CDrawObj::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << m_position;
		ar <<(WORD)m_bPen;
		ar.Write(&m_logpen, sizeof(LOGPEN));
		ar <<(WORD)m_bBrush;
		ar.Write(&m_logbrush, sizeof(LOGBRUSH));
	}
	else
	{
		// get the document back pointer from the archive
		m_pDocument = (CDrawDoc*)ar.m_pDocument;
		ASSERT_VALID(m_pDocument);
		ASSERT_KINDOF(CDrawDoc, m_pDocument);

		WORD wTemp;
		ar >> m_position;
		ar >> wTemp; m_bPen = (BOOL)wTemp;
		ar.Read(&m_logpen,sizeof(LOGPEN));
		ar >> wTemp; m_bBrush = (BOOL)wTemp;
		ar.Read(&m_logbrush, sizeof(LOGBRUSH));
	}
}

void CDrawObj::Remove()
{
	delete this;
}

void CDrawObj::Draw(CDC*)
{
}

void CDrawObj::MoveTo(const CPoint& position)
{
	m_position.OffsetRect (position);
}

void CDrawObj::DrawTracker(CDC* pDC, TrackerState state)
{
	ASSERT_VALID(this);

	switch (state)
	{
	case normal:
		break;

	case selected:
	case active:
		{
			int nHandleCount = GetHandleCount();
			for (int nHandle = 1; nHandle <= nHandleCount; nHandle += 1)
			{
				CPoint handle = GetHandle(nHandle);
				pDC->PatBlt(handle.x - 3, handle.y - 3, 7, 7, DSTINVERT);
			}
		}
		break;
	}
}

// position is in logical
void CDrawObj::MoveTo(const CRect& position, CDrawView* pView)
{
	ASSERT_VALID(this);

	if (position == m_position)
		return;

	if (pView == NULL)
	{
		Invalidate();
		m_position = position;
		Invalidate();
	}
	else
	{
#ifndef SHARED_HANDLERS
		pView->InvalObj(this);
		m_position = position;
		pView->InvalObj(this);
#endif
	}
	m_pDocument->SetModifiedFlag();
}

// Note: if bSelected, hit-codes start at one for the top-left
// and increment clockwise, 0 means no hit.
// If !bSelected, 0 = no hit, 1 = hit(anywhere)

// point is in logical coordinates
int CDrawObj::HitTest(CPoint point, CDrawView* pView, BOOL bSelected)
{
	ASSERT_VALID(this);
	ASSERT(pView != NULL);

#ifndef SHARED_HANDLERS
	if (bSelected)
	{
		int nHandleCount = GetHandleCount();
		for (int nHandle = 1; nHandle <= nHandleCount; nHandle += 1)
		{
			// GetHandleRect returns in logical coords
			CRect rc = GetHandleRect(nHandle,pView);
			if (point.x >= rc.left && point.x < rc.right && point.y <= rc.top && point.y > rc.bottom)
				return nHandle;
		}
	}
	else
	{
		if (point.x >= m_position.left && point.x < m_position.right && point.y <= m_position.top && point.y > m_position.bottom)
			return 1;
	}
#endif

	return 0;
}

// rect must be in logical coordinates
BOOL CDrawObj::Intersects(const CRect& rect)
{
	ASSERT_VALID(this);

	CRect fixed = m_position;
	fixed.NormalizeRect();
	CRect rectT = rect;
	rectT.NormalizeRect();
	return !(rectT & fixed).IsRectEmpty();
}

int CDrawObj::GetHandleCount()
{
	ASSERT_VALID(this);
	return 8;
}

// returns logical coords of center of handle
CPoint CDrawObj::GetHandle(int nHandle)
{
	ASSERT_VALID(this);
	int x, y, xCenter, yCenter;

	// this gets the center regardless of left/right and top/bottom ordering
	xCenter = m_position.left + m_position.Width() / 2;
	yCenter = m_position.top + m_position.Height() / 2;

	switch (nHandle)
	{
	default:
		ASSERT(FALSE);

	case 1:
		x = m_position.left;
		y = m_position.top;
		break;

	case 2:
		x = xCenter;
		y = m_position.top;
		break;

	case 3:
		x = m_position.right;
		y = m_position.top;
		break;

	case 4:
		x = m_position.right;
		y = yCenter;
		break;

	case 5:
		x = m_position.right;
		y = m_position.bottom;
		break;

	case 6:
		x = xCenter;
		y = m_position.bottom;
		break;

	case 7:
		x = m_position.left;
		y = m_position.bottom;
		break;

	case 8:
		x = m_position.left;
		y = yCenter;
		break;
	}

	return CPoint(x, y);
}

// return rectange of handle in logical coords
CRect CDrawObj::GetHandleRect(int nHandleID, CDrawView* pView)
{
	ASSERT_VALID(this);
	ENSURE(pView != NULL);
	CRect rect;

#ifndef SHARED_HANDLERS
	// get the center of the handle in logical coords
	CPoint point = GetHandle(nHandleID);
	// convert to client/device coords
	pView->DocToClient(point);
	// return CRect of handle in device coords
	rect.SetRect(point.x-3, point.y-3, point.x+3, point.y+3);
	pView->ClientToDoc(rect);
#endif

	return rect;
}

HCURSOR CDrawObj::GetHandleCursor(int nHandle)
{
	ASSERT_VALID(this);

	LPCTSTR id;
	switch (nHandle)
	{
	default:
		ASSERT(FALSE);

	case 1:
	case 5:
		id = IDC_SIZENWSE;
		break;

	case 2:
	case 6:
		id = IDC_SIZENS;
		break;

	case 3:
	case 7:
		id = IDC_SIZENESW;
		break;

	case 4:
	case 8:
		id = IDC_SIZEWE;
		break;
	}

	return AfxGetApp()->LoadStandardCursor(id);
}

// point must be in logical
void CDrawObj::MoveHandleTo(int nHandle, CPoint point, CDrawView* pView)
{
	ASSERT_VALID(this);

	CRect position = m_position;
	switch (nHandle)
	{
	default:
		ASSERT(FALSE);

	case 1:
		position.left = point.x;
		position.top = point.y;
		break;

	case 2:
		position.top = point.y;
		break;

	case 3:
		position.right = point.x;
		position.top = point.y;
		break;

	case 4:
		position.right = point.x;
		break;

	case 5:
		position.right = point.x;
		position.bottom = point.y;
		break;

	case 6:
		position.bottom = point.y;
		break;

	case 7:
		position.left = point.x;
		position.bottom = point.y;
		break;

	case 8:
		position.left = point.x;
		break;
	}

	MoveTo(position, pView);
}

void CDrawObj::Invalidate()
{
	ASSERT_VALID(this);
#ifndef SHARED_HANDLERS
	if (m_pDocument)
	{
		m_pDocument->UpdateAllViews(NULL, HINT_UPDATE_DRAWOBJ, this);
	}
#endif
}

CDrawObj* CDrawObj::Clone(CDrawDoc* pDoc)
{
	ASSERT_VALID(this);

	CDrawObj* pClone = new CDrawObj(m_position);
	pClone->m_bPen         = m_bPen;
	pClone->m_logpen       = m_logpen;
	pClone->m_bBrush       = m_bBrush;
	pClone->m_logbrush     = m_logbrush;
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		pDoc->Add(pClone);

	return pClone;
}

void CDrawObj::OnEditProperties()
{
	ASSERT_VALID(this);

#ifndef SHARED_HANDLERS
	CPropertySheet sheet( _T("Shape Properties") );
	CRectDlg dlg;
	dlg.m_bNoFill = !m_bBrush;
	dlg.m_penSize = m_bPen ? m_logpen.lopnWidth.x : 0;
	sheet.AddPage( &dlg );

	if (sheet.DoModal() != IDOK)
		return;

	m_bBrush = !dlg.m_bNoFill;
	m_bPen = dlg.m_penSize > 0;
	if (m_bPen)
	{
		m_logpen.lopnWidth.x = dlg.m_penSize;
		m_logpen.lopnWidth.y = dlg.m_penSize;
	}

	Invalidate();
	m_pDocument->SetModifiedFlag();
#endif
}

void CDrawObj::OnOpen(CDrawView* /*pView*/ )
{
	OnEditProperties();
}

void CDrawObj::SetLineColor(COLORREF color, BOOL bPreview)
{
	ASSERT_VALID(this);

	m_logpen.lopnColor = color;

	Invalidate();

	if (!bPreview)
	{
		m_pDocument->SetModifiedFlag();
	}
}

void CDrawObj::SetFillColor(COLORREF color, BOOL bPreview)
{
	ASSERT_VALID(this);

	m_logbrush.lbColor = color;

	Invalidate();

	if (!bPreview)
	{
		m_pDocument->SetModifiedFlag();
	}
}

void CDrawObj::SetLineWeight(int nWidth, BOOL bPreview)
{
	ASSERT_VALID(this);

	if (m_bPen)
	{
		m_bPen = nWidth > 0;
	}

	if (m_bPen)
	{
		m_logpen.lopnWidth.x = nWidth;
		m_logpen.lopnWidth.y = nWidth;
	}

	Invalidate();

	if (!bPreview)
	{
		m_pDocument->SetModifiedFlag();
	}
}

void CDrawObj::EnableFill(BOOL bEnable, BOOL bPreview/* = FALSE*/)
{
	m_bBrush = bEnable;
	if (!bPreview)
	{
		m_pDocument->SetModifiedFlag();
	}
}

void CDrawObj::EnableLine(BOOL bEnable, BOOL bPreview/* = FALSE*/)
{
	m_bPen = bEnable;
	if (!bPreview)
	{
		m_pDocument->SetModifiedFlag();
	}
}

#ifdef _DEBUG
void CDrawObj::AssertValid()
{
	ASSERT(m_position.left <= m_position.right);
	ASSERT(m_position.bottom <= m_position.top);
}
#endif
#pragma endregion

#pragma region DrawRect Implemetation

////////////////////////////////////////////////////////////////////////////
// CDrawRect

IMPLEMENT_SERIAL(CDrawRect, CDrawObj, 0)

CDrawRect::CDrawRect()
{
}

CDrawRect::CDrawRect(const CRect& position)
: CDrawObj(position)
{
	ASSERT_VALID(this);

	m_nShape = rectangle;
	m_roundness.x = 16;
	m_roundness.y = 16;
}

void CDrawRect::Serialize(CArchive& ar)
{
	ASSERT_VALID(this);

	CDrawObj::Serialize(ar);
	if (ar.IsStoring())
	{
		ar <<(WORD) m_nShape;
		ar << m_roundness;
	}
	else
	{
		WORD wTemp;
		ar >> wTemp; m_nShape = (Shape)wTemp;
		ar >> m_roundness;
	}
}

void CDrawRect::Draw(CDC* pDC, CDrawView* pView)
{
	ASSERT_VALID(this);

	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_bPen)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);

	CRect rect = m_position;
	switch (m_nShape)
	{
	case map:
	{
		pDC->Rectangle(rect);
		long width = rect.right - rect.left - 2;
		pView->m_pDoc->m_loutMap->SnapShotToDC(pDC->m_hDC, m_pDocument->m_SelExtents, width);
		break;

	}
	case rectangle:
		pDC->Rectangle(rect);
		break;

	case roundRectangle:
		pDC->RoundRect(rect, m_roundness);
		break;

	case ellipse:
		pDC->Ellipse(rect);
		break;

	case line:
		if (rect.top > rect.bottom)
		{
			rect.top -= m_logpen.lopnWidth.y / 2;
			rect.bottom += (m_logpen.lopnWidth.y + 1) / 2;
		}
		else
		{
			rect.top += (m_logpen.lopnWidth.y + 1) / 2;
			rect.bottom -= m_logpen.lopnWidth.y / 2;
		}

		if (rect.left > rect.right)
		{
			rect.left -= m_logpen.lopnWidth.x / 2;
			rect.right += (m_logpen.lopnWidth.x + 1) / 2;
		}
		else
		{
			rect.left += (m_logpen.lopnWidth.x + 1) / 2;
			rect.right -= m_logpen.lopnWidth.x / 2;
		}

		pDC->MoveTo(rect.TopLeft());
		pDC->LineTo(rect.BottomRight());
		break;
	}

	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
}

int CDrawRect::GetHandleCount()
{
	ASSERT_VALID(this);

	return m_nShape == line ? 2 : CDrawObj::GetHandleCount() +(m_nShape == roundRectangle);
}

// returns center of handle in logical coordinates
CPoint CDrawRect::GetHandle(int nHandle)
{
	ASSERT_VALID(this);

	if (m_nShape == line && nHandle == 2)
		nHandle = 5;
	else if (m_nShape == roundRectangle && nHandle == 9)
	{
		CRect rect = m_position;
		rect.NormalizeRect();
		CPoint point = rect.BottomRight();
		point.x -= m_roundness.x / 2;
		point.y -= m_roundness.y / 2;
		return point;
	}

	return CDrawObj::GetHandle(nHandle);
}

HCURSOR CDrawRect::GetHandleCursor(int nHandle)
{
	ASSERT_VALID(this);

	if (m_nShape == line && nHandle == 2)
		nHandle = 5;
	else if (m_nShape == roundRectangle && nHandle == 9)
		return AfxGetApp()->LoadStandardCursor(IDC_SIZEALL);
	return CDrawObj::GetHandleCursor(nHandle);
}

// point is in logical coordinates
void CDrawRect::MoveHandleTo(int nHandle, CPoint point, CDrawView* pView)
{
	ASSERT_VALID(this);

#ifndef SHARED_HANDLERS
	if (m_nShape == line && nHandle == 2)
		nHandle = 5;
	else if (m_nShape == roundRectangle && nHandle == 9)
	{
		CRect rect = m_position;
		rect.NormalizeRect();
		if (point.x > rect.right - 1)
			point.x = rect.right - 1;
		else if (point.x < rect.left + rect.Width() / 2)
			point.x = rect.left + rect.Width() / 2;
		if (point.y > rect.bottom - 1)
			point.y = rect.bottom - 1;
		else if (point.y < rect.top + rect.Height() / 2)
			point.y = rect.top + rect.Height() / 2;
		m_roundness.x = 2 *(rect.right - point.x);
		m_roundness.y = 2 *(rect.bottom - point.y);
		m_pDocument->SetModifiedFlag();
		if (pView == NULL)
			Invalidate();
		else
			pView->InvalObj(this);
		return;
	}
#endif
	CDrawObj::MoveHandleTo(nHandle, point, pView);
}

// rect must be in logical coordinates
BOOL CDrawRect::Intersects(const CRect& rect)
{
	ASSERT_VALID(this);

	CRect rectT = rect;
	rectT.NormalizeRect();

	CRect fixed = m_position;
	fixed.NormalizeRect();
	if ((rectT & fixed).IsRectEmpty())
		return FALSE;

	CRgn rgn;
	switch (m_nShape)
	{
	case rectangle:
		return TRUE;

	case roundRectangle:
		rgn.CreateRoundRectRgn(fixed.left, fixed.top, fixed.right, fixed.bottom, m_roundness.x, m_roundness.y);
		break;

	case ellipse:
		rgn.CreateEllipticRgnIndirect(fixed);
		break;

	case line:
		{
			int x = (m_logpen.lopnWidth.x + 5) / 2;
			int y = (m_logpen.lopnWidth.y + 5) / 2;
			POINT points[4];
			points[0].x = fixed.left;
			points[0].y = fixed.top;
			points[1].x = fixed.left;
			points[1].y = fixed.top;
			points[2].x = fixed.right;
			points[2].y = fixed.bottom;
			points[3].x = fixed.right;
			points[3].y = fixed.bottom;

			if (fixed.left < fixed.right)
			{
				points[0].x -= x;
				points[1].x += x;
				points[2].x += x;
				points[3].x -= x;
			}
			else
			{
				points[0].x += x;
				points[1].x -= x;
				points[2].x -= x;
				points[3].x += x;
			}

			if (fixed.top < fixed.bottom)
			{
				points[0].y -= y;
				points[1].y += y;
				points[2].y += y;
				points[3].y -= y;
			}
			else
			{
				points[0].y += y;
				points[1].y -= y;
				points[2].y -= y;
				points[3].y += y;
			}
			rgn.CreatePolygonRgn(points, 4, ALTERNATE);
		}
		break;
	}
	return rgn.RectInRegion(fixed);
}

CDrawObj* CDrawRect::Clone(CDrawDoc* pDoc)
{
	ASSERT_VALID(this);

	CDrawRect* pClone = new CDrawRect(m_position);
	pClone->m_bPen = m_bPen;
	pClone->m_logpen = m_logpen;
	pClone->m_bBrush = m_bBrush;
	pClone->m_logbrush = m_logbrush;
	pClone->m_nShape = m_nShape;
	pClone->m_roundness = m_roundness;
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		pDoc->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}
#pragma endregion

#pragma region DrawPoly Implemetation

////////////////////////////////////////////////////////////////////////////
// CDrawPoly

IMPLEMENT_SERIAL(CDrawPoly, CDrawObj, 0)

CDrawPoly::CDrawPoly()
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;
}

CDrawPoly::CDrawPoly(const CRect& position)
: CDrawObj(position)
{
	m_points       = NULL;
	m_nPoints      = 0;
	m_nAllocPoints = 0;

	m_bPen         = TRUE;
	m_bBrush       = FALSE;
}

CDrawPoly::~CDrawPoly()
{
	if (m_points != NULL)
		delete[] m_points;
}

void CDrawPoly::Serialize( CArchive& ar )
{
	int i;
	CDrawObj::Serialize( ar );
	if ( ar.IsStoring() )
	{
		ar <<(WORD) m_nPoints;
		ar <<(WORD) m_nAllocPoints;
		for (i = 0;i< m_nPoints; i++)
			ar << m_points[i];
	}
	else
	{
		WORD wTemp;
		ar >> wTemp; m_nPoints = wTemp;
		ar >> wTemp; m_nAllocPoints = wTemp;
		m_points = new CPoint[m_nAllocPoints];
		for (i = 0;i < m_nPoints; i++)
			ar >> m_points[i];
	}
}

void CDrawPoly::Draw(CDC* pDC)
{
	ASSERT_VALID(this);

	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_bPen)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);

	pDC->Polygon(m_points, m_nPoints);

	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
}

// position must be in logical coordinates
void CDrawPoly::MoveTo(const CRect& position, CDrawView* pView)
{
	ASSERT_VALID(this);
	if (position == m_position)
		return;

#ifndef SHARED_HANDLERS
	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.left - m_position.left;
		m_points[i].y += position.top - m_position.top;
	}

	m_position = position;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif
	m_pDocument->SetModifiedFlag();
}
void CDrawPoly::MoveTo (const CPoint& position)
{
	CDrawObj::MoveTo (position);
	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.x;
		m_points[i].y += position.y;
	}
}
int CDrawPoly::GetHandleCount()
{
	return m_nPoints;
}

CPoint CDrawPoly::GetHandle(int nHandle)
{
	ASSERT_VALID(this);

	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	return m_points[nHandle - 1];
}

HCURSOR CDrawPoly::GetHandleCursor(int )
{
	return AfxGetApp()->LoadStandardCursor(IDC_ARROW);
}

// point is in logical coordinates
void CDrawPoly::MoveHandleTo(int nHandle, CPoint point, CDrawView* pView)
{
	ASSERT_VALID(this);
	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	if (m_points[nHandle - 1] == point)
		return;

#ifndef SHARED_HANDLERS
	m_points[nHandle - 1] = point;
	RecalcBounds(pView);

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
	m_pDocument->SetModifiedFlag();
#endif
}

// rect must be in logical coordinates
BOOL CDrawPoly::Intersects(const CRect& rect)
{
	ASSERT_VALID(this);
	CRgn rgn;
	rgn.CreatePolygonRgn(m_points, m_nPoints, ALTERNATE);
	return rgn.RectInRegion(rect);
}

CDrawObj* CDrawPoly::Clone(CDrawDoc* pDoc)
{
	ASSERT_VALID(this);

#pragma warning(suppress:6211)
	CDrawPoly* pClone = new CDrawPoly(m_position);
	pClone->m_bPen = m_bPen;
	pClone->m_logpen = m_logpen;
	pClone->m_bBrush = m_bBrush;
	pClone->m_logbrush = m_logbrush;
	pClone->m_points = new CPoint[m_nAllocPoints];

	memcpy_s(pClone->m_points, sizeof(CPoint) * m_nAllocPoints, m_points, sizeof(CPoint) * m_nPoints);

	pClone->m_nAllocPoints = m_nAllocPoints;
	pClone->m_nPoints = m_nPoints;
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		pDoc->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}

// point is in logical coordinates
void CDrawPoly::AddPoint(const CPoint& point, CDrawView* pView)
{
	ASSERT_VALID(this);

#ifndef SHARED_HANDLERS
	if (m_nPoints == m_nAllocPoints)
	{
		CPoint* newPoints = new CPoint[m_nAllocPoints + 10];
		if (m_points != NULL)
		{
			memcpy_s(newPoints, sizeof(CPoint) *(m_nAllocPoints + 10), m_points, sizeof(CPoint) * m_nAllocPoints);
			delete[] m_points;
		}
		m_points = newPoints;
		m_nAllocPoints += 10;
	}

	if (m_nPoints == 0 || m_points[m_nPoints - 1] != point)
	{
		m_points[m_nPoints++] = point;
		if (!RecalcBounds(pView))
		{
			if (pView == NULL)
				Invalidate();
			else
				pView->InvalObj(this);
		}
		m_pDocument->SetModifiedFlag();
	}
#endif
}

BOOL CDrawPoly::RecalcBounds(CDrawView* pView)
{
	ASSERT_VALID(this);

	if (m_nPoints == 0)
		return FALSE;

#ifndef SHARED_HANDLERS
	CRect bounds(m_points[0], CSize(0, 0));
	for (int i = 1; i < m_nPoints; ++i)
	{
		if (m_points[i].x < bounds.left)
			bounds.left = m_points[i].x;
		if (m_points[i].x > bounds.right)
			bounds.right = m_points[i].x;
		if (m_points[i].y < bounds.top)
			bounds.top = m_points[i].y;
		if (m_points[i].y > bounds.bottom)
			bounds.bottom = m_points[i].y;
	}

	if (bounds == m_position)
		return FALSE;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	m_position = bounds;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif

	return TRUE;
}
#pragma endregion

////////////////////////////////////////////////////////////////////////////
#pragma region DrawOleObj Implemetation

IMPLEMENT_SERIAL(CDrawOleObj, CDrawObj, 0)

BOOL CDrawOleObj::c_bShowItems = TRUE;

CDrawOleObj::CDrawOleObj() : m_extent(0,0)
{
	m_pClientItem = NULL;
}

CDrawOleObj::CDrawOleObj(const CRect& position)
: CDrawObj(position), m_extent(0, 0)
{
	m_pClientItem = NULL;
}

CDrawOleObj::~CDrawOleObj()
{
	if (m_pClientItem != NULL)
	{
		m_pClientItem->Release();
		m_pClientItem = NULL;
	}
}

void CDrawOleObj::Remove()
{
	if (m_pClientItem != NULL)
	{
		m_pClientItem->Delete();
		m_pClientItem = NULL;
	}
	CDrawObj::Remove();
}

void CDrawOleObj::Serialize( CArchive& ar )
{
	ASSERT_VALID(this);

	CDrawObj::Serialize(ar);

	if (ar.IsStoring())
	{
		ar << m_extent;
		ar << m_pClientItem;
	}
	else
	{
		ar >> m_extent;
		ar >> m_pClientItem;
		m_pClientItem->m_pDrawObj = this;
	}
}

CDrawObj* CDrawOleObj::Clone(CDrawDoc* pDoc)
{
	ASSERT_VALID(this);

	AfxGetApp()->BeginWaitCursor();

	CDrawOleObj* pClone = NULL;
	CDrawItem* pItem = NULL;
	TRY
	{
		// perform a "deep copy" -- need to copy CDrawOleObj and the CDrawItem
		//  that it points to.
		pClone = new CDrawOleObj(m_position);
#pragma warning(suppress:6014)
		pItem = new CDrawItem(m_pDocument, pClone);
		if (!pItem->CreateCloneFrom(m_pClientItem))
		{
			AfxThrowMemoryException();
		}

		pClone->m_pClientItem = pItem;
		pClone->m_bPen = m_bPen;
		pClone->m_logpen = m_logpen;
		pClone->m_bBrush = m_bBrush;
		pClone->m_logbrush = m_logbrush;
		ASSERT_VALID(pClone);

		if (pDoc != NULL)
			pDoc->Add(pClone);
	}
	CATCH_ALL(e)
	{
		if (pItem)
			pItem->Delete();

		if (pClone)
		{
			pClone->m_pClientItem = NULL;
			pClone->Remove();
		}
		AfxGetApp()->EndWaitCursor();

		THROW_LAST();
	}
	END_CATCH_ALL

		AfxGetApp()->EndWaitCursor();
	return pClone;
}

void CDrawOleObj::Draw(CDC* pDC)
{
	ASSERT_VALID(this);

	CDrawItem* pItem = m_pClientItem;
	if (pItem != NULL)
	{
		// draw the OLE item itself
		pItem->Draw(pDC, m_position);

		// don't draw tracker in print preview or on printer
		if (!pDC->IsPrinting())
		{
			// use a CRectTracker to draw the standard effects
			CRectTracker tracker;
			tracker.m_rect = m_position;
			pDC->LPtoDP(tracker.m_rect);

			if (c_bShowItems)
			{
				// put correct border depending on item type
				if (pItem->GetType() == OT_LINK)
					tracker.m_nStyle |= CRectTracker::dottedLine;
				else
					tracker.m_nStyle |= CRectTracker::solidLine;
			}

			// put hatching over the item if it is currently open
			if (pItem->GetItemState() == COleClientItem::openState || pItem->GetItemState() == COleClientItem::activeUIState)
			{
				tracker.m_nStyle |= CRectTracker::hatchInside;
			}
			tracker.Draw(pDC);
		}
	}
}

void CDrawOleObj::OnOpen(CDrawView* pView)
{
	AfxGetApp()->BeginWaitCursor();
	m_pClientItem->DoVerb(GetKeyState(VK_CONTROL) < 0 ? OLEIVERB_OPEN : OLEIVERB_PRIMARY, pView);
	AfxGetApp()->EndWaitCursor();
}

void CDrawOleObj::OnEditProperties()
{
#ifndef SHARED_HANDLERS
	// using COlePropertiesDialog directly means no scaling
	COlePropertiesDialog dlg(m_pClientItem, 100, 100, NULL);

	dlg.DoModal();
#endif
}

// position is in logical
void CDrawOleObj::MoveTo(const CRect& position, CDrawView* pView)
{
	ASSERT_VALID(this);

	if (position == m_position)
		return;

	// call base class to update position
	CDrawObj::MoveTo(position, pView);

	// update position of in-place editing session on position change
	if (m_pClientItem->IsInPlaceActive())
		m_pClientItem->SetItemRects();
}
#pragma endregion

/*
#pragma region DrawMap Implemetation

IMPLEMENT_SERIAL(CDrawMap, CDrawObj, 0)

CDrawMap::CDrawMap()
{
	m_mapSelection = nullptr;// extent of map selection in screen coordinates
	LONG m_width = 0;

	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;
}

CDrawMap::CDrawMap(const CRect position)
	: CDrawObj(position)
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;

	m_bPen = TRUE;
	m_bBrush = FALSE;
}

CDrawMap::~CDrawMap()
{
	if (m_points != NULL)
		delete[] m_points;
}

void CDrawMap::Serialize(CArchive& ar)
{
	int i;
	CDrawObj::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << (WORD)m_nPoints;
		ar << (WORD)m_nAllocPoints;
		for (i = 0; i < m_nPoints; i++)
			ar << m_points[i];
	}
	else
	{
		WORD wTemp;
		ar >> wTemp; m_nPoints = wTemp;
		ar >> wTemp; m_nAllocPoints = wTemp;
		m_points = new CPoint[m_nAllocPoints];
		for (i = 0; i < m_nPoints; i++)
			ar >> m_points[i];
	}
}
//https://www.mapwindow.org/documentation/mapwingis4.9
void CDrawMap::Draw(CDC* pDC, CDrawView* pView)
{
	ASSERT_VALID(this);

	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_bPen)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);
	
	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_bPen)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);

	CRect rect = m_position;
	pDC->Rectangle(rect);

	long width = m_position.right - m_position.left - 2;
	pView->m_pDoc->m_loutMap->SnapShotToDC(pDC->m_hDC, m_pDocument->m_SelExtents, width);

	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);

	
	switch (m_DrawingSelection)
	{
	default:// no redraw
		break;
	case 0:// entire map
	//	map->SnapShotToDC(pDC->m_hDC, m_extents, m_width);
		break;
	case 1:// selection
			{
				float OffsetX = 0;
				float OffsetY = 0;
				float ClipX = 0;
				float ClipY = 0;
				float ClipWidth = 0;
				float ClipHeight = 0;
				//map->SnapShotToDC2(pDC->m_hDC, m_extents, m_width, OffsetX, OffsetY, ClipX, ClipY, ClipWidth, ClipHeight);

			}
	break;
	}
	
//	pDC->Polygon(m_points, m_nPoints);
//
//	pDC->SelectObject(pOldBrush);
//	pDC->SelectObject(pOldPen);
}

// position must be in logical coordinates
void CDrawMap::MoveTo(const CRect& position, CDrawView* pView)
{
	ASSERT_VALID(this);
	if (position == m_position)
		return;

#ifndef SHARED_HANDLERS
	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.left - m_position.left;
		m_points[i].y += position.top - m_position.top;
	}

	m_position = position;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif
	m_pDocument->SetModifiedFlag();
}
void CDrawMap::MoveTo(const CPoint& position)
{
	CDrawObj::MoveTo(position);
	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.x;
		m_points[i].y += position.y;
	}
}
int CDrawMap::GetHandleCount()
{
	return m_nPoints;
}

CPoint CDrawMap::GetHandle(int nHandle)
{
	ASSERT_VALID(this);

	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	return m_points[nHandle - 1];
}

HCURSOR CDrawMap::GetHandleCursor(int)
{
	return AfxGetApp()->LoadStandardCursor(IDC_ARROW);
}

// point is in logical coordinates
void CDrawMap::MoveHandleTo(int nHandle, CPoint point, CDrawView* pView)
{
	ASSERT_VALID(this);
	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	if (m_points[nHandle - 1] == point)
		return;

#ifndef SHARED_HANDLERS
	m_points[nHandle - 1] = point;
	RecalcBounds(pView);

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
	m_pDocument->SetModifiedFlag();
#endif
}

// rect must be in logical coordinates
BOOL CDrawMap::Intersects(const CRect& rect)
{
	ASSERT_VALID(this);
	CRgn rgn;
	rgn.CreatePolygonRgn(m_points, m_nPoints, ALTERNATE);
	return rgn.RectInRegion(rect);
}

CDrawObj* CDrawMap::Clone(CDrawDoc* pDoc)
{
	ASSERT_VALID(this);

#pragma warning(suppress:6211)
	CDrawMap* pClone = new CDrawMap(m_position);
	pClone->m_bPen = m_bPen;
	pClone->m_logpen = m_logpen;
	pClone->m_bBrush = m_bBrush;
	pClone->m_logbrush = m_logbrush;
	pClone->m_points = new CPoint[m_nAllocPoints];

	memcpy_s(pClone->m_points, sizeof(CPoint) * m_nAllocPoints, m_points, sizeof(CPoint) * m_nPoints);

	pClone->m_nAllocPoints = m_nAllocPoints;
	pClone->m_nPoints = m_nPoints;
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		pDoc->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}

// point is in logical coordinates
void CDrawMap::AddPoint(const CPoint& point, CDrawView* pView)
{
	ASSERT_VALID(this);

#ifndef SHARED_HANDLERS
	if (m_nPoints == m_nAllocPoints)
	{
		CPoint* newPoints = new CPoint[m_nAllocPoints + 10];
		if (m_points != NULL)
		{
			memcpy_s(newPoints, sizeof(CPoint) *(m_nAllocPoints + 10), m_points, sizeof(CPoint) * m_nAllocPoints);
			delete[] m_points;
		}
		m_points = newPoints;
		m_nAllocPoints += 10;
	}

	if (m_nPoints == 0 || m_points[m_nPoints - 1] != point)
	{
		m_points[m_nPoints++] = point;
		if (!RecalcBounds(pView))
		{
			if (pView == NULL)
				Invalidate();
			else
				pView->InvalObj(this);
		}
		m_pDocument->SetModifiedFlag();
	}
#endif
}

BOOL CDrawMap::RecalcBounds(CDrawView* pView)
{
	ASSERT_VALID(this);

	if (m_nPoints == 0)
		return FALSE;

#ifndef SHARED_HANDLERS
	CRect bounds(m_points[0], CSize(0, 0));
	for (int i = 1; i < m_nPoints; ++i)
	{
		if (m_points[i].x < bounds.left)
			bounds.left = m_points[i].x;
		if (m_points[i].x > bounds.right)
			bounds.right = m_points[i].x;
		if (m_points[i].y < bounds.top)
			bounds.top = m_points[i].y;
		if (m_points[i].y > bounds.bottom)
			bounds.bottom = m_points[i].y;
	}

	if (bounds == m_position)
		return FALSE;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	m_position = bounds;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif

	return TRUE;
}
#pragma endregion
*/

#pragma region DrawScale Implemetation

IMPLEMENT_SERIAL(CDrawScale, CDrawObj, 0)

CDrawScale::CDrawScale()
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;
	Name = "Scale Bar";
	CFont _font;
	System::Drawing::Color _color = System::Drawing::Color::Black;
	_unit = safe_cast<ScaleBarUnits>(0);
	_unitText = "km";
	_numBreaks = 4;
	_breakBeforeZero = false;
}

CDrawScale::CDrawScale(const CRect& position)
	: CDrawObj(position)
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;

	m_bPen = TRUE;
	m_bBrush = FALSE;
	Name = "Scale Bar";
	// Initializes a CFont object with the specified characteristics. 
	VERIFY(_font->CreateFont(
		10,                        // nHeight
		0,                         // nWidth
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

	System::Drawing::Color _color = System::Drawing::Color::Black;
	_unit = ScaleBarUnits::Kilometers;
	_unitText = "km";
	_numBreaks = 4;
}

CDrawScale::~CDrawScale()
{
	if (m_points != NULL)
		delete[] m_points;
}

void CDrawScale::Serialize(CArchive& ar)
{
	int i;
	CDrawObj::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << (WORD)m_nPoints;
		ar << (WORD)m_nAllocPoints;
		for (i = 0; i < m_nPoints; i++)
			ar << m_points[i];
	}
	else
	{
		WORD wTemp;
		ar >> wTemp; m_nPoints = wTemp;
		ar >> wTemp; m_nAllocPoints = wTemp;
		m_points = new CPoint[m_nAllocPoints];
		for (i = 0; i < m_nPoints; i++)
			ar >> m_points[i];
	}
}

void CDrawScale::Draw(CDC* pDC)
{
	ASSERT_VALID(this);

	CFont* oldfont = pDC->SelectObject(_font);
	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;


	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_bPen)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);

//	pDC->Polygon(m_points, m_nPoints);
	//Calculates the width of one break in greographic units
	float unitLegnth = pDC->GetTextExtent(_unitText).cx * 2;
	float widthNoUnit = (GetSize().Width - unitLegnth);
	int geoBreakWidth = int((widthNoUnit / 100 * MapScale) / GetConversionFactor(i2s((int)_unit)) / (_numBreaks));

	//If the geobreakWidth is less than 1 we return and don't draw anything
	if (geoBreakWidth < 1)
	{
		return;
	}

	//Save the old transform
//	System::Drawing::Drawing2D::Matrix ^oldTransform = g->Transform;
//	g->TranslateTransform(Location->X, Location->Y);
//	TextRenderingHint oldHint = g->TextRenderingHint;
//	g->TextRenderingHint = _textHint;

	double n = ::pow(10, geoBreakWidth.ToString()->Length - 1);
	geoBreakWidth = (int)(::floor(geoBreakWidth / n) * n);
	int breakWidth = (int)((1 * geoBreakWidth / MapScale) * GetConversionFactor(i2s((int)_unit)) * 100);
	float fontHeight = pDC->GetTextExtent(i2s(geoBreakWidth)).cy;
	float leftStart = pDC->GetTextExtent(i2s(::abs(geoBreakWidth))).cx / 2.0F;

	//Decides if a break should be drawn before the zero
	int startBreak = 0;
	if (_breakBeforeZero)
	{
		startBreak = -1;
	}

	pDC->MoveTo(leftStart, fontHeight * 1.6f);
	pDC->LineTo(int(leftStart + (breakWidth * _numBreaks)), int(fontHeight * 1.6f));

//	g->DrawLine(scalePen, leftStart, fontHeight * 1.6f, leftStart + (breakWidth * _numBreaks), fontHeight * 1.6f);

	CString str("1 : "); str.Append(i2s(MapScale));
 //   pDC->DrawText(()
	int wx = int(leftStart) - pDC->GetTextExtent(i2s(::abs(geoBreakWidth * startBreak))).cx / 2.0F;;
	int wy = int(fontHeight * 2.5F);
	pDC->TextOut(wx, wy, str);

	for (int i = startBreak; i <= _numBreaks + startBreak; i++)
	{
		pDC->MoveTo(int(leftStart), int(fontHeight * 1.1f));
		pDC->LineTo(int(leftStart), int(fontHeight + (fontHeight * 1.1f)));
	//	g->DrawLine(scalePen, leftStart, fontHeight * 1.1f, leftStart, fontHeight + (fontHeight * 1.1f));
		pDC->TextOut(int(leftStart - (pDC->GetTextExtent(i2s(::abs(geoBreakWidth * i))).cx / 2.0f)), 0, i2s(::abs(geoBreakWidth * i)));
//		g->DrawString(Math::Abs(geoBreakWidth * i).ToString(), _font, scaleBrush, leftStart - (g->MeasureString(Math::Abs(geoBreakWidth * i).ToString(), _font)->Width / 2), 0);
		leftStart = leftStart + breakWidth;
	}
	pDC->TextOut(int(leftStart - breakWidth + (fontHeight / 2)), int(fontHeight * 1.1f), _unitText);
//	g->DrawString(_unitText, _font, scaleBrush, leftStart - breakWidth + (fontHeight / 2), fontHeight * 1.1f);

	//Restore the old transform
//	g->Transform = oldTransform;
//	g->TextRenderingHint = oldHint;

	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(oldfont);

}

SizeF CDrawScale::GetSize()
{
	return _size;
}
void CDrawScale::SetSize(SizeF value)
{
	if (value.Width < 20)
	{
		value.Width = 20;
	}
	if (value.Height < 20)
	{
		value.Height = 20;
	}
	_size = value;

}

// position must be in logical coordinates
void CDrawScale::MoveTo(const CRect& position, CDrawView* pView)
{
	ASSERT_VALID(this);
	if (position == m_position)
		return;

#ifndef SHARED_HANDLERS
	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.left - m_position.left;
		m_points[i].y += position.top - m_position.top;
	}

	m_position = position;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif
	m_pDocument->SetModifiedFlag();
}
void CDrawScale::MoveTo(const CPoint& position)
{
	CDrawObj::MoveTo(position);
	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.x;
		m_points[i].y += position.y;
	}
}
int CDrawScale::GetHandleCount()
{
	return m_nPoints;
}

CPoint CDrawScale::GetHandle(int nHandle)
{
	ASSERT_VALID(this);

	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	return m_points[nHandle - 1];
}

HCURSOR CDrawScale::GetHandleCursor(int)
{
	return AfxGetApp()->LoadStandardCursor(IDC_ARROW);
}

// point is in logical coordinates
void CDrawScale::MoveHandleTo(int nHandle, CPoint point, CDrawView* pView)
{
	ASSERT_VALID(this);
	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	if (m_points[nHandle - 1] == point)
		return;

#ifndef SHARED_HANDLERS
	m_points[nHandle - 1] = point;
	RecalcBounds(pView);

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
	m_pDocument->SetModifiedFlag();
#endif
}

// rect must be in logical coordinates
BOOL CDrawScale::Intersects(const CRect& rect)
{
	ASSERT_VALID(this);
	CRgn rgn;
	rgn.CreatePolygonRgn(m_points, m_nPoints, ALTERNATE);
	return rgn.RectInRegion(rect);
}

CDrawObj* CDrawScale::Clone(CDrawDoc* pDoc)
{
	ASSERT_VALID(this);

#pragma warning(suppress:6211)
	CDrawScale* pClone = new CDrawScale(m_position);
	pClone->m_bPen = m_bPen;
	pClone->m_logpen = m_logpen;
	pClone->m_bBrush = m_bBrush;
	pClone->m_logbrush = m_logbrush;
	pClone->m_points = new CPoint[m_nAllocPoints];

	memcpy_s(pClone->m_points, sizeof(CPoint) * m_nAllocPoints, m_points, sizeof(CPoint) * m_nPoints);

	pClone->m_nAllocPoints = m_nAllocPoints;
	pClone->m_nPoints = m_nPoints;
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		pDoc->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}

// point is in logical coordinates
void CDrawScale::AddPoint(const CPoint& point, CDrawView* pView)
{
	ASSERT_VALID(this);

#ifndef SHARED_HANDLERS
	if (m_nPoints == m_nAllocPoints)
	{
		CPoint* newPoints = new CPoint[m_nAllocPoints + 10];
		if (m_points != NULL)
		{
			memcpy_s(newPoints, sizeof(CPoint) *(m_nAllocPoints + 10), m_points, sizeof(CPoint) * m_nAllocPoints);
			delete[] m_points;
		}
		m_points = newPoints;
		m_nAllocPoints += 10;
	}

	if (m_nPoints == 0 || m_points[m_nPoints - 1] != point)
	{
		m_points[m_nPoints++] = point;
		if (!RecalcBounds(pView))
		{
			if (pView == NULL)
				Invalidate();
			else
				pView->InvalObj(this);
		}
		m_pDocument->SetModifiedFlag();
	}
#endif
}

BOOL CDrawScale::RecalcBounds(CDrawView* pView)
{
	ASSERT_VALID(this);

	if (m_nPoints == 0)
		return FALSE;

#ifndef SHARED_HANDLERS
	CRect bounds(m_points[0], CSize(0, 0));
	for (int i = 1; i < m_nPoints; ++i)
	{
		if (m_points[i].x < bounds.left)
			bounds.left = m_points[i].x;
		if (m_points[i].x > bounds.right)
			bounds.right = m_points[i].x;
		if (m_points[i].y < bounds.top)
			bounds.top = m_points[i].y;
		if (m_points[i].y > bounds.bottom)
			bounds.bottom = m_points[i].y;
	}

	if (bounds == m_position)
		return FALSE;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	m_position = bounds;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif

	return TRUE;
}

double CDrawScale::GetConversionFactor(CString mapWinUnits)
{
	//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
	//				switch (mapWinUnits.ToLower())
	//ORIGINAL LINE: case "lat/long":
	if (mapWinUnits.MakeLower() == "lat/long")
	{
		return (4366141.73);
	}
	//ORIGINAL LINE: case "meters":
	else if (mapWinUnits.MakeLower() == "meters")
	{
		return (39.3700787);
	}
	//ORIGINAL LINE: case "centimeters":
	else if (mapWinUnits.MakeLower() == "centimeters")
	{
		return (0.393700787);
	}
	//ORIGINAL LINE: case "feet":
	else if (mapWinUnits.MakeLower() == "feet")
	{
		return (12);
	}
	//ORIGINAL LINE: case "inches":
	else if (mapWinUnits.MakeLower() == "inches")
	{
		return (1);
	}
	//ORIGINAL LINE: case "kilometers":
	else if (mapWinUnits.MakeLower() == "kilometers")
	{
		return (39370.0787);
	}
	//ORIGINAL LINE: case "miles":
	else if (mapWinUnits.MakeLower() == "miles")
	{
		return (63360);
	}
	//ORIGINAL LINE: case "millimeters":
	else if (mapWinUnits.MakeLower() == "millimeters")
	{
		return (0.0393700787);
	}
	//ORIGINAL LINE: case "yards":
	else if (mapWinUnits.MakeLower() == "yards")
	{
		return (36);
	}
	else
	{
		return (0);
	}
}
#pragma endregion

#pragma region DrawNorthArrow implementation

IMPLEMENT_SERIAL(CDrawNArrow, CDrawObj, 0)

CDrawNArrow::CDrawNArrow()
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;
}

CDrawNArrow::CDrawNArrow(const CRect& position)
	: CDrawObj(position)
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;

	m_bPen = TRUE;
	m_bBrush = FALSE;
}

CDrawNArrow::~CDrawNArrow()
{
	if (m_points != NULL)
		delete[] m_points;
}

void CDrawNArrow::Serialize(CArchive& ar)
{
	int i;
	CDrawObj::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << (WORD)m_nPoints;
		ar << (WORD)m_nAllocPoints;
		for (i = 0; i < m_nPoints; i++)
			ar << m_points[i];
	}
	else
	{
		WORD wTemp;
		ar >> wTemp; m_nPoints = wTemp;
		ar >> wTemp; m_nAllocPoints = wTemp;
		m_points = new CPoint[m_nAllocPoints];
		for (i = 0; i < m_nPoints; i++)
			ar >> m_points[i];
	}
}

void CDrawNArrow::Draw(CDC* pDC)
{
	ASSERT_VALID(this);

	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_bPen)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);

//	pDC->Polygon(m_points, m_nPoints);

	
//			void LayoutNorthArrow::Draw(Graphics ^g, bool printing)
			{

			//	GraphicsPath ^gp = gcnew GraphicsPath();
			//	CArray<CPoint> pts;
			//	Matrix ^m = gcnew Matrix(Size.Width / 100.0F, 0.0F, 0.0F, Size.Height / 100.0F, Location->X, Location->Y);
			//	m->RotateAt(_rotation, PointF(50.0F, 50.0F), MatrixOrder::Prepend);

			//	SolidBrush ^fillBrush = gcnew SolidBrush(_color);
			//	pen.LineJoin = LineJoin::Round;
			//	mypen->StartCap = LineCap::Round;
			//	mypen->EndCap = LineCap::Round;
				//All north arrows are defined as a graphics path in 100x100 size which is then scaled to fit the rectangle of the element
				switch (m_northarrowstyle)
				{
					case (NorthArrowStyle::BlackArrow):
						// use a path to record how the text was drawn

						pDC->MoveTo(50, 5);
						pDC->LineTo(5, 50);
						pDC->LineTo(30, 50);
						pDC->LineTo(30, 95);
						pDC->LineTo(70, 95);
						pDC->LineTo(70, 50);
						pDC->LineTo(95, 50);
						//pDC->Transform(m);
//						g->FillPath(fillBrush, gp);
						pDC->FillPath();

						//N
						//gp = gcnew GraphicsPath();
						//gp->AddLine(40, 80, 40, 45);
						pDC->MoveTo(40, 80);
						pDC->LineTo(40, 45);
						//gp->StartFigure();
						//gp->AddLine(40, 45, 60, 80);
						pDC->LineTo(60, 80);
						//gp->StartFigure();
						//gp->AddLine(60, 80, 60, 45);
						pDC->LineTo(60, 45);
						pDC->FillPath();
						//gp->StartFigure();
						//pen.Color = Color->White;
						//mypen->Width = Size.Width / 20;
						//gp->Transform(m);
						//g->DrawPath(mypen, gp);
						break;

					case (NorthArrowStyle::Default):

						//draw the outline
						pDC->MoveTo(40, 40);
						pDC->LineTo(5, 50);
						pDC->LineTo(40, 60);
						pDC->LineTo(50, 95);
						pDC->LineTo(60, 60);
						pDC->LineTo(95, 50);
						pDC->LineTo(60, 40);
						m_points[m_nPoints++] = CPoint(60.0F, 40.0F);
						m_points[m_nPoints++] = CPoint(65.0F, 45.0F);
						m_points[m_nPoints++] = CPoint(65.0F, 55.0F);
						m_points[m_nPoints++] = CPoint(60.0F, 60.0F);
				//		gp->AddBezier(60.0F, 40.0F, 65.0F, 45.0F, 65.0F, 55.0F, 60.0F, 60.0F);
						m_points[m_nPoints++] = CPoint(55.0F, 65.0F);
						m_points[m_nPoints++] = CPoint(45.0F, 65.0F);
						m_points[m_nPoints++] = CPoint(40.0F, 60.0F);
				//		gp->AddBezier(60.0F, 60.0F, 55.0F, 65.0F, 45.0F, 65.0F, 40.0F, 60.0F);
						m_points[m_nPoints++] = CPoint(35.0F, 55.0F);
						m_points[m_nPoints++] = CPoint(35.0F, 45.0F);
						m_points[m_nPoints++] = CPoint(40.0F, 40.0F);
//						gp->AddBezier(40.0F, 60.0F, 35.0F, 55.0F, 35.0F, 45.0F, 40.0F, 40.0F);
						
						pDC->PolyBezier(m_points, m_nPoints);
						delete[] m_points;
						m_nPoints = 0;
						//		gp->CloseFigure();

						//Draw the N
						pDC->MoveTo(45, 57);
						pDC->LineTo(45, 43);
						//gp->AddLine(45, 57, 45, 43);
						//gp->StartFigure();
						pDC->LineTo(55, 57);
//						gp->AddLine(45, 43, 55, 57);
	//					gp->StartFigure();
						pDC->LineTo(55, 43);
		//				gp->AddLine(55, 57, 55, 43);
		//				gp->StartFigure();
		//				gp->Transform(m);
		//				g->DrawPath(mypen, gp);

						//Draw the top arrow
				//		gp = gcnew GraphicsPath();
				//		gp->AddLine(50, 5, 60, 40);
						pDC->MoveTo(50, 5);
						pDC->LineTo(60, 40);
						m_points[m_nPoints++] = CPoint(60.0F, 40.0F);
						m_points[m_nPoints++] = CPoint(55.0F, 35.0F);
						m_points[m_nPoints++] = CPoint(45.0F, 35.0F);
						m_points[m_nPoints++] = CPoint(40.0F, 40.0F);
						pDC->PolyBezier(m_points, m_nPoints);
						delete[] m_points;
						m_nPoints = 0;
//						gp->AddBezier(60, 40, 55, 35, 45, 35, 40, 40);
//						gp->CloseFigure();
//						gp->Transform(m);
//						g->DrawPath(mypen, gp);
//						g->FillPath(fillBrush, gp);

						break;

					case (NorthArrowStyle::CenterStar):

						//Outline
						//	gp->AddLine(40, 40, 5, 50);
						pDC->MoveTo(40, 40);
						pDC->LineTo(5, 50);
		//				gp->AddLine(5, 50, 40, 60);
						pDC->LineTo(40, 60);
					//	gp->AddLine(40, 60, 50, 95);
						pDC->LineTo(50, 95);
					//	gp->AddLine(50, 95, 60, 60);
						pDC->LineTo(60, 60);
					//	gp->AddLine(60, 60, 95, 50);
						pDC->LineTo(95, 50);
					//	gp->AddLine(95, 50, 60, 40);
						pDC->LineTo(60, 40);
//						gp->AddBezier(60.0F, 40.0F, 65.0F, 45.0F, 65.0F, 55.0F, 60.0F, 60.0F);
						m_points[m_nPoints++] = CPoint(60.0F, 40.0F);
						m_points[m_nPoints++] = CPoint(65.0F, 45.0F);
						m_points[m_nPoints++] = CPoint(65.0F, 55.0F);
						m_points[m_nPoints++] = CPoint(60.0F, 60.0F);
		//				gp->AddBezier(60.0F, 60.0F, 55.0F, 65.0F, 45.0F, 65.0F, 40.0F, 60.0F);
						m_points[m_nPoints++] = CPoint(55.0F, 65.0F);
						m_points[m_nPoints++] = CPoint(45.0F, 65.0F);
						m_points[m_nPoints++] = CPoint(40.0F, 60.0F);
					//	gp->AddBezier(40.0F, 60.0F, 35.0F, 55.0F, 35.0F, 45.0F, 40.0F, 40.0F);
						m_points[m_nPoints++] = CPoint(35.0F, 55.0F);
						m_points[m_nPoints++] = CPoint(35.0F, 45.0F);
						m_points[m_nPoints++] = CPoint(40.0F, 40.0F);
				//		gp->AddBezier(40.0F, 40.0F, 45.0F, 35.0F, 55.0F, 35.0F, 60.0f, 40.0F);
						m_points[m_nPoints++] = CPoint(45.0F, 35.0F);
						m_points[m_nPoints++] = CPoint(55.0F, 35.0F);
						m_points[m_nPoints++] = CPoint(60.0F, 40.0F);
						pDC->PolyBezier(m_points, m_nPoints);
						delete[] m_points;
						m_nPoints = 0;
				//		gp->AddLine(60, 40, 50, 5);
						pDC->MoveTo(60, 40);
						pDC->LineTo(50, 5);
				//		gp->CloseFigure();

						//N
					//	gp->AddLine(47, 33, 47, 20);
						pDC->MoveTo(47, 33);
						pDC->LineTo(47, 20);
					//	gp->StartFigure();
					//	gp->AddLine(47, 20, 53, 33);
						pDC->LineTo(53, 33);
					//	gp->StartFigure();
					//	gp->AddLine(53, 33, 53, 20);
						pDC->LineTo(53, 20);
					//	gp->StartFigure();
					//	gp->Transform(m);
					//	g->DrawPath(mypen, gp);

						//Draw the center circle
					//	gp = gcnew GraphicsPath();
					//	gp->AddLine(30, 30, 40, 50);
						pDC->MoveTo(30, 30);
						pDC->LineTo(40, 50);
					//	gp->AddLine(40, 50, 30, 70);
						pDC->LineTo(30, 70);
				//		gp->AddLine(30, 70, 50, 60);
						pDC->LineTo(50, 60);
				//		gp->AddLine(50, 60, 70, 70);
						pDC->LineTo(70, 70);
					//	gp->AddLine(70, 70, 60, 50);
						pDC->LineTo(60, 50);
				//		gp->AddLine(60, 50, 70, 30);
						pDC->LineTo(70, 30);
				//		gp->AddLine(70, 30, 50,40);
						pDC->LineTo(50, 40);
				//		gp->CloseFigure();
				//		gp->Transform(m);
				//		g->DrawPath(mypen, gp);
				//		g->FillPath(fillBrush, gp);

						break;

					case (NorthArrowStyle::TriangleN):
					//	pts = gcnew array<Point>(3);
						m_points[m_nPoints++] = CPoint(50.0F, 5.0F);
						m_points[m_nPoints++] = CPoint(50, 5);
						m_points[m_nPoints++] = CPoint(5, 95);
						m_points[m_nPoints++] = CPoint(95, 95);
					//	gp->AddLines(pts);
					//	gp->CloseFigure();
						pDC->Polygon(m_points, m_nPoints);
						delete[] m_points;
						m_nPoints = 0;

	//					gp->AddLine(40, 80, 40, 45);
	//					gp->StartFigure();
						pDC->MoveTo(40, 80);
						pDC->LineTo(40, 45);
					//	gp->AddLine(40, 45, 60, 80);
						pDC->LineTo(60, 80);
					//	gp->StartFigure();
				//		gp->AddLine(60, 80, 60, 45);
						pDC->LineTo(60, 45);
				//		gp->StartFigure();
				//		gp->Transform(m);
				//		g->DrawPath(mypen, gp);
						break;

					case (NorthArrowStyle::TriangleHat):
					//	pts = gcnew array<Point>(3);
						m_points[m_nPoints++] = CPoint(50, 5);
						m_points[m_nPoints++] = CPoint(5, 60);
						m_points[m_nPoints++] = CPoint(95, 60);
				//		gp->AddLines(pts);
						pDC->Polygon(m_points, m_nPoints);
						delete[] m_points;
						m_nPoints = 0;
				//		gp->CloseFigure();
				//		gp->AddLine(5, 95, 5, 65);
						pDC->MoveTo(5, 95);
						pDC->LineTo(5, 65);
				//		gp->StartFigure();
				//		gp->AddLine(5, 65, 95, 95);
						pDC->LineTo(95, 95);
				//		gp->StartFigure();
				//		gp->AddLine(95, 95, 95, 65);
				//		gp->StartFigure();
						pDC->LineTo(95, 65);
				//		gp->Transform(m);
				//		g->DrawPath(mypen, gp);
						break;

					case (NorthArrowStyle::ArrowN):
					//	pts = gcnew array<Point>(3);
					//	pts[0] = Point(5,25);
					//	pts[1] = Point(50, 5);
					//	pts[2] = Point(95, 25);
						m_points[m_nPoints++] = CPoint(5, 25);
						m_points[m_nPoints++] = CPoint(50, 5);
						m_points[m_nPoints++] = CPoint(95, 25);
						//		gp->AddLines(pts);
						pDC->Polygon(m_points, m_nPoints);
						delete[] m_points;
						m_nPoints = 0;
//						gp->CloseFigure();
			//			gp->AddLine(50, 25, 50, 95);
			//			gp->StartFigure();
						pDC->MoveTo(50, 25);
						pDC->LineTo(50, 95);
			//			gp->AddLine(5, 80, 5, 45);
			//			gp->StartFigure();
						pDC->LineTo(5, 45);
			//			gp->AddLine(5, 45, 95, 80);
			//			gp->StartFigure();
						pDC->LineTo(95, 80);
			//			gp->AddLine(95, 80, 95, 45);
			//			gp->StartFigure();
						pDC->LineTo(95, 45);
			//			gp->Transform(m);
			//			g->DrawPath(mypen, gp);
						break;
				}
	//			delete gp;
			}
			pDC->SelectObject(pOldBrush);
			pDC->SelectObject(pOldPen);

}

// position must be in logical coordinates
void CDrawNArrow::MoveTo(const CRect& position, CDrawView* pView)
{
	ASSERT_VALID(this);
	if (position == m_position)
		return;

#ifndef SHARED_HANDLERS
	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.left - m_position.left;
		m_points[i].y += position.top - m_position.top;
	}

	m_position = position;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif
	m_pDocument->SetModifiedFlag();
}

void CDrawNArrow::MoveTo(const CPoint& position)
{
	CDrawObj::MoveTo(position);
	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.x;
		m_points[i].y += position.y;
	}
}
int CDrawNArrow::GetHandleCount()
{
	return m_nPoints;
}

CPoint CDrawNArrow::GetHandle(int nHandle)
{
	ASSERT_VALID(this);

	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	return m_points[nHandle - 1];
}

HCURSOR CDrawNArrow::GetHandleCursor(int)
{
	return AfxGetApp()->LoadStandardCursor(IDC_ARROW);
}

// point is in logical coordinates
void CDrawNArrow::MoveHandleTo(int nHandle, CPoint point, CDrawView* pView)
{
	ASSERT_VALID(this);
	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	if (m_points[nHandle - 1] == point)
		return;

#ifndef SHARED_HANDLERS
	m_points[nHandle - 1] = point;
	RecalcBounds(pView);

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
	m_pDocument->SetModifiedFlag();
#endif
}

// rect must be in logical coordinates
BOOL CDrawNArrow::Intersects(const CRect& rect)
{
	ASSERT_VALID(this);
	CRgn rgn;
	rgn.CreatePolygonRgn(m_points, m_nPoints, ALTERNATE);
	return rgn.RectInRegion(rect);
}

CDrawObj* CDrawNArrow::Clone(CDrawDoc* pDoc)
{
	ASSERT_VALID(this);

#pragma warning(suppress:6211)
	CDrawNArrow* pClone = new CDrawNArrow(m_position);
	pClone->m_bPen = m_bPen;
	pClone->m_logpen = m_logpen;
	pClone->m_bBrush = m_bBrush;
	pClone->m_logbrush = m_logbrush;
	pClone->m_points = new CPoint[m_nAllocPoints];

	memcpy_s(pClone->m_points, sizeof(CPoint) * m_nAllocPoints, m_points, sizeof(CPoint) * m_nPoints);

	pClone->m_nAllocPoints = m_nAllocPoints;
	pClone->m_nPoints = m_nPoints;
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		pDoc->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}

// point is in logical coordinates
void CDrawNArrow::AddPoint(const CPoint& point, CDrawView* pView)
{
	ASSERT_VALID(this);

#ifndef SHARED_HANDLERS
	if (m_nPoints == m_nAllocPoints)
	{
		CPoint* newPoints = new CPoint[m_nAllocPoints + 10];
		if (m_points != NULL)
		{
			memcpy_s(newPoints, sizeof(CPoint) *(m_nAllocPoints + 10), m_points, sizeof(CPoint) * m_nAllocPoints);
			delete[] m_points;
		}
		m_points = newPoints;
		m_nAllocPoints += 10;
	}

	if (m_nPoints == 0 || m_points[m_nPoints - 1] != point)
	{
		m_points[m_nPoints++] = point;
		if (!RecalcBounds(pView))
		{
			if (pView == NULL)
				Invalidate();
			else
				pView->InvalObj(this);
		}
		m_pDocument->SetModifiedFlag();
	}
#endif
}

BOOL CDrawNArrow::RecalcBounds(CDrawView* pView)
{
	ASSERT_VALID(this);

	if (m_nPoints == 0)
		return FALSE;

#ifndef SHARED_HANDLERS
	CRect bounds(m_points[0], CSize(0, 0));
	for (int i = 1; i < m_nPoints; ++i)
	{
		if (m_points[i].x < bounds.left)
			bounds.left = m_points[i].x;
		if (m_points[i].x > bounds.right)
			bounds.right = m_points[i].x;
		if (m_points[i].y < bounds.top)
			bounds.top = m_points[i].y;
		if (m_points[i].y > bounds.bottom)
			bounds.bottom = m_points[i].y;
	}

	if (bounds == m_position)
		return FALSE;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	m_position = bounds;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif

	return TRUE;
}
#pragma endregion

#pragma region DrawTitle

IMPLEMENT_SERIAL(CDrawTitle, CDrawObj, 0)

CDrawTitle::CDrawTitle()
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;
}

CDrawTitle::CDrawTitle(const CRect& position)
	: CDrawObj(position)
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;

	m_bPen = TRUE;
	m_bBrush = FALSE;
}

CDrawTitle::~CDrawTitle()
{
	if (m_points != NULL)
		delete[] m_points;
}

void CDrawTitle::Serialize(CArchive& ar)
{
	int i;
	CDrawObj::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << (WORD)m_nPoints;
		ar << (WORD)m_nAllocPoints;
		for (i = 0; i < m_nPoints; i++)
			ar << m_points[i];
	}
	else
	{
		WORD wTemp;
		ar >> wTemp; m_nPoints = wTemp;
		ar >> wTemp; m_nAllocPoints = wTemp;
		m_points = new CPoint[m_nAllocPoints];
		for (i = 0; i < m_nPoints; i++)
			ar >> m_points[i];
	}
}

void CDrawTitle::Draw(CDC* pDC)
{
	ASSERT_VALID(this);

	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_bPen)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);

	pDC->Polygon(m_points, m_nPoints);

	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
}

// position must be in logical coordinates
void CDrawTitle::MoveTo(const CRect& position, CDrawView* pView)
{
	ASSERT_VALID(this);
	if (position == m_position)
		return;

#ifndef SHARED_HANDLERS
	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.left - m_position.left;
		m_points[i].y += position.top - m_position.top;
	}

	m_position = position;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif
	m_pDocument->SetModifiedFlag();
}

void CDrawTitle::MoveTo(const CPoint& position)
{
	CDrawObj::MoveTo(position);
	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.x;
		m_points[i].y += position.y;
	}
}
int CDrawTitle::GetHandleCount()
{
	return m_nPoints;
}

CPoint CDrawTitle::GetHandle(int nHandle)
{
	ASSERT_VALID(this);

	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	return m_points[nHandle - 1];
}

HCURSOR CDrawTitle::GetHandleCursor(int)
{
	return AfxGetApp()->LoadStandardCursor(IDC_ARROW);
}

// point is in logical coordinates
void CDrawTitle::MoveHandleTo(int nHandle, CPoint point, CDrawView* pView)
{
	ASSERT_VALID(this);
	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	if (m_points[nHandle - 1] == point)
		return;

#ifndef SHARED_HANDLERS
	m_points[nHandle - 1] = point;
	RecalcBounds(pView);

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
	m_pDocument->SetModifiedFlag();
#endif
}

// rect must be in logical coordinates
BOOL CDrawTitle::Intersects(const CRect& rect)
{
	ASSERT_VALID(this);
	CRgn rgn;
	rgn.CreatePolygonRgn(m_points, m_nPoints, ALTERNATE);
	return rgn.RectInRegion(rect);
}

CDrawObj* CDrawTitle::Clone(CDrawDoc* pDoc)
{
	ASSERT_VALID(this);

#pragma warning(suppress:6211)
	CDrawTitle* pClone = new CDrawTitle(m_position);
	pClone->m_bPen = m_bPen;
	pClone->m_logpen = m_logpen;
	pClone->m_bBrush = m_bBrush;
	pClone->m_logbrush = m_logbrush;
	pClone->m_points = new CPoint[m_nAllocPoints];

	memcpy_s(pClone->m_points, sizeof(CPoint) * m_nAllocPoints, m_points, sizeof(CPoint) * m_nPoints);

	pClone->m_nAllocPoints = m_nAllocPoints;
	pClone->m_nPoints = m_nPoints;
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		pDoc->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}

// point is in logical coordinates
void CDrawTitle::AddPoint(const CPoint& point, CDrawView* pView)
{
	ASSERT_VALID(this);

#ifndef SHARED_HANDLERS
	if (m_nPoints == m_nAllocPoints)
	{
		CPoint* newPoints = new CPoint[m_nAllocPoints + 10];
		if (m_points != NULL)
		{
			memcpy_s(newPoints, sizeof(CPoint) *(m_nAllocPoints + 10), m_points, sizeof(CPoint) * m_nAllocPoints);
			delete[] m_points;
		}
		m_points = newPoints;
		m_nAllocPoints += 10;
	}

	if (m_nPoints == 0 || m_points[m_nPoints - 1] != point)
	{
		m_points[m_nPoints++] = point;
		if (!RecalcBounds(pView))
		{
			if (pView == NULL)
				Invalidate();
			else
				pView->InvalObj(this);
		}
		m_pDocument->SetModifiedFlag();
	}
#endif
}

BOOL CDrawTitle::RecalcBounds(CDrawView* pView)
{
	ASSERT_VALID(this);

	if (m_nPoints == 0)
		return FALSE;

#ifndef SHARED_HANDLERS
	CRect bounds(m_points[0], CSize(0, 0));
	for (int i = 1; i < m_nPoints; ++i)
	{
		if (m_points[i].x < bounds.left)
			bounds.left = m_points[i].x;
		if (m_points[i].x > bounds.right)
			bounds.right = m_points[i].x;
		if (m_points[i].y < bounds.top)
			bounds.top = m_points[i].y;
		if (m_points[i].y > bounds.bottom)
			bounds.bottom = m_points[i].y;
	}

	if (bounds == m_position)
		return FALSE;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	m_position = bounds;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif

	return TRUE;
}
#pragma endregion

#pragma region DrawLegend

IMPLEMENT_SERIAL(CDrawLegend, CDrawObj, 0)

CDrawLegend::CDrawLegend()
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;
}

CDrawLegend::CDrawLegend(const CRect& position)
	: CDrawObj(position)
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;

	m_bPen = TRUE;
	m_bBrush = FALSE;
	_numCol = 0;
	_layoutMap = NULL;
	_color = RGB(0, 0, 0);
	//	TextRenderingHint ^_textHint;
}

CDrawLegend::~CDrawLegend()
{
	if (m_points != NULL)
		delete[] m_points;
}

void CDrawLegend::Serialize(CArchive& ar)
{
	int i;
	CDrawObj::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << (WORD)m_nPoints;
		ar << (WORD)m_nAllocPoints;
		for (i = 0; i < m_nPoints; i++)
			ar << m_points[i];
	}
	else
	{
		WORD wTemp;
		ar >> wTemp; m_nPoints = wTemp;
		ar >> wTemp; m_nAllocPoints = wTemp;
		m_points = new CPoint[m_nAllocPoints];
		for (i = 0; i < m_nPoints; i++)
			ar >> m_points[i];
	}
}

void CDrawLegend::Draw(CDC* pDC)
{
	ASSERT_VALID(this);

	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_bPen)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);

	pDC->Polygon(m_points, m_nPoints);

	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
}

// position must be in logical coordinates
void CDrawLegend::MoveTo(const CRect& position, CDrawView* pView)
{
	ASSERT_VALID(this);
	if (position == m_position)
		return;

#ifndef SHARED_HANDLERS
	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.left - m_position.left;
		m_points[i].y += position.top - m_position.top;
	}

	m_position = position;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif
	m_pDocument->SetModifiedFlag();
}

void CDrawLegend::MoveTo(const CPoint& position)
{
	CDrawObj::MoveTo(position);
	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.x;
		m_points[i].y += position.y;
	}
}

int CDrawLegend::GetHandleCount()
{
	return m_nPoints;
}

CPoint CDrawLegend::GetHandle(int nHandle)
{
	ASSERT_VALID(this);

	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	return m_points[nHandle - 1];
}

HCURSOR CDrawLegend::GetHandleCursor(int)
{
	return AfxGetApp()->LoadStandardCursor(IDC_ARROW);
}

// point is in logical coordinates
void CDrawLegend::MoveHandleTo(int nHandle, CPoint point, CDrawView* pView)
{
	ASSERT_VALID(this);
	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	if (m_points[nHandle - 1] == point)
		return;

#ifndef SHARED_HANDLERS
	m_points[nHandle - 1] = point;
	RecalcBounds(pView);

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
	m_pDocument->SetModifiedFlag();
#endif
}

// rect must be in logical coordinates
BOOL CDrawLegend::Intersects(const CRect& rect)
{
	ASSERT_VALID(this);
	CRgn rgn;
	rgn.CreatePolygonRgn(m_points, m_nPoints, ALTERNATE);
	return rgn.RectInRegion(rect);
}

CDrawObj* CDrawLegend::Clone(CDrawDoc* pDoc)
{
	ASSERT_VALID(this);

#pragma warning(suppress:6211)
	CDrawLegend* pClone = new CDrawLegend(m_position);
	pClone->m_bPen = m_bPen;
	pClone->m_logpen = m_logpen;
	pClone->m_bBrush = m_bBrush;
	pClone->m_logbrush = m_logbrush;
	pClone->m_points = new CPoint[m_nAllocPoints];

	memcpy_s(pClone->m_points, sizeof(CPoint) * m_nAllocPoints, m_points, sizeof(CPoint) * m_nPoints);

	pClone->m_nAllocPoints = m_nAllocPoints;
	pClone->m_nPoints = m_nPoints;
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		pDoc->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}

// point is in logical coordinates
void CDrawLegend::AddPoint(const CPoint& point, CDrawView* pView)
{
	ASSERT_VALID(this);

#ifndef SHARED_HANDLERS
	if (m_nPoints == m_nAllocPoints)
	{
		CPoint* newPoints = new CPoint[m_nAllocPoints + 10];
		if (m_points != NULL)
		{
			memcpy_s(newPoints, sizeof(CPoint) *(m_nAllocPoints + 10), m_points, sizeof(CPoint) * m_nAllocPoints);
			delete[] m_points;
		}
		m_points = newPoints;
		m_nAllocPoints += 10;
	}

	if (m_nPoints == 0 || m_points[m_nPoints - 1] != point)
	{
		m_points[m_nPoints++] = point;
		if (!RecalcBounds(pView))
		{
			if (pView == NULL)
				Invalidate();
			else
				pView->InvalObj(this);
		}
		m_pDocument->SetModifiedFlag();
	}
#endif
}

BOOL CDrawLegend::RecalcBounds(CDrawView* pView)
{
	ASSERT_VALID(this);

	if (m_nPoints == 0)
		return FALSE;

#ifndef SHARED_HANDLERS
	CRect bounds(m_points[0], CSize(0, 0));
	for (int i = 1; i < m_nPoints; ++i)
	{
		if (m_points[i].x < bounds.left)
			bounds.left = m_points[i].x;
		if (m_points[i].x > bounds.right)
			bounds.right = m_points[i].x;
		if (m_points[i].y < bounds.top)
			bounds.top = m_points[i].y;
		if (m_points[i].y > bounds.bottom)
			bounds.bottom = m_points[i].y;
	}

	if (bounds == m_position)
		return FALSE;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	m_position = bounds;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif

	return TRUE;
}
#pragma endregion

#pragma region DrawGrid

IMPLEMENT_SERIAL(CDrawGrid, CDrawObj, 0)

CDrawGrid::CDrawGrid()
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;
}

CDrawGrid::CDrawGrid(const CRect& position)
	: CDrawObj(position)
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;

	m_bPen = TRUE;
	m_bBrush = FALSE;
}

CDrawGrid::~CDrawGrid()
{
	if (m_points != NULL)
		delete[] m_points;
}

void CDrawGrid::Serialize(CArchive& ar)
{
	int i;
	CDrawObj::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << (WORD)m_nPoints;
		ar << (WORD)m_nAllocPoints;
		for (i = 0; i < m_nPoints; i++)
			ar << m_points[i];
	}
	else
	{
		WORD wTemp;
		ar >> wTemp; m_nPoints = wTemp;
		ar >> wTemp; m_nAllocPoints = wTemp;
		m_points = new CPoint[m_nAllocPoints];
		for (i = 0; i < m_nPoints; i++)
			ar >> m_points[i];
	}
}

void CDrawGrid::Draw(CDC* pDC)
{
	ASSERT_VALID(this);

	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_bPen)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);

	pDC->Polygon(m_points, m_nPoints);

	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
}

// position must be in logical coordinates
void CDrawGrid::MoveTo(const CRect& position, CDrawView* pView)
{
	ASSERT_VALID(this);
	if (position == m_position)
		return;

#ifndef SHARED_HANDLERS
	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.left - m_position.left;
		m_points[i].y += position.top - m_position.top;
	}

	m_position = position;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif
	m_pDocument->SetModifiedFlag();
}

void CDrawGrid::MoveTo(const CPoint& position)
{
	CDrawObj::MoveTo(position);
	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.x;
		m_points[i].y += position.y;
	}
}

int CDrawGrid::GetHandleCount()
{
	return m_nPoints;
}

CPoint CDrawGrid::GetHandle(int nHandle)
{
	ASSERT_VALID(this);

	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	return m_points[nHandle - 1];
}

HCURSOR CDrawGrid::GetHandleCursor(int)
{
	return AfxGetApp()->LoadStandardCursor(IDC_ARROW);
}

// point is in logical coordinates
void CDrawGrid::MoveHandleTo(int nHandle, CPoint point, CDrawView* pView)
{
	ASSERT_VALID(this);
	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	if (m_points[nHandle - 1] == point)
		return;

#ifndef SHARED_HANDLERS
	m_points[nHandle - 1] = point;
	RecalcBounds(pView);

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
	m_pDocument->SetModifiedFlag();
#endif
}

// rect must be in logical coordinates
BOOL CDrawGrid::Intersects(const CRect& rect)
{
	ASSERT_VALID(this);
	CRgn rgn;
	rgn.CreatePolygonRgn(m_points, m_nPoints, ALTERNATE);
	return rgn.RectInRegion(rect);
}

CDrawObj* CDrawGrid::Clone(CDrawDoc* pDoc)
{
	ASSERT_VALID(this);

#pragma warning(suppress:6211)
	CDrawGrid* pClone = new CDrawGrid(m_position);
	pClone->m_bPen = m_bPen;
	pClone->m_logpen = m_logpen;
	pClone->m_bBrush = m_bBrush;
	pClone->m_logbrush = m_logbrush;
	pClone->m_points = new CPoint[m_nAllocPoints];

	memcpy_s(pClone->m_points, sizeof(CPoint) * m_nAllocPoints, m_points, sizeof(CPoint) * m_nPoints);

	pClone->m_nAllocPoints = m_nAllocPoints;
	pClone->m_nPoints = m_nPoints;
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		pDoc->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}

// point is in logical coordinates
void CDrawGrid::AddPoint(const CPoint& point, CDrawView* pView)
{
	ASSERT_VALID(this);

#ifndef SHARED_HANDLERS
	if (m_nPoints == m_nAllocPoints)
	{
		CPoint* newPoints = new CPoint[m_nAllocPoints + 10];
		if (m_points != NULL)
		{
			memcpy_s(newPoints, sizeof(CPoint) *(m_nAllocPoints + 10), m_points, sizeof(CPoint) * m_nAllocPoints);
			delete[] m_points;
		}
		m_points = newPoints;
		m_nAllocPoints += 10;
	}

	if (m_nPoints == 0 || m_points[m_nPoints - 1] != point)
	{
		m_points[m_nPoints++] = point;
		if (!RecalcBounds(pView))
		{
			if (pView == NULL)
				Invalidate();
			else
				pView->InvalObj(this);
		}
		m_pDocument->SetModifiedFlag();
	}
#endif
}

BOOL CDrawGrid::RecalcBounds(CDrawView* pView)
{
	ASSERT_VALID(this);

	if (m_nPoints == 0)
		return FALSE;

#ifndef SHARED_HANDLERS
	CRect bounds(m_points[0], CSize(0, 0));
	for (int i = 1; i < m_nPoints; ++i)
	{
		if (m_points[i].x < bounds.left)
			bounds.left = m_points[i].x;
		if (m_points[i].x > bounds.right)
			bounds.right = m_points[i].x;
		if (m_points[i].y < bounds.top)
			bounds.top = m_points[i].y;
		if (m_points[i].y > bounds.bottom)
			bounds.bottom = m_points[i].y;
	}

	if (bounds == m_position)
		return FALSE;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	m_position = bounds;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif

	return TRUE;
}
#pragma endregion

#pragma region DrawBitmap
IMPLEMENT_SERIAL(CDrawBitmap, CDrawObj, 0)

CDrawBitmap::CDrawBitmap()
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;
}

CDrawBitmap::CDrawBitmap(const CRect& position)
	: CDrawObj(position)
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;

	m_bPen = TRUE;
	m_bBrush = FALSE;
}

CDrawBitmap::~CDrawBitmap()
{
	if (m_points != NULL)
		delete[] m_points;
}

void CDrawBitmap::Serialize(CArchive& ar)
{
	int i;
	CDrawObj::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << (WORD)m_nPoints;
		ar << (WORD)m_nAllocPoints;
		for (i = 0; i < m_nPoints; i++)
			ar << m_points[i];
	}
	else
	{
		WORD wTemp;
		ar >> wTemp; m_nPoints = wTemp;
		ar >> wTemp; m_nAllocPoints = wTemp;
		m_points = new CPoint[m_nAllocPoints];
		for (i = 0; i < m_nPoints; i++)
			ar >> m_points[i];
	}
}

void CDrawBitmap::Draw(CDC* pDC)
{
	ASSERT_VALID(this);

	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_bPen)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);

	pDC->Polygon(m_points, m_nPoints);

	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
}

// position must be in logical coordinates
void CDrawBitmap::MoveTo(const CRect& position, CDrawView* pView)
{
	ASSERT_VALID(this);
	if (position == m_position)
		return;

#ifndef SHARED_HANDLERS
	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.left - m_position.left;
		m_points[i].y += position.top - m_position.top;
	}

	m_position = position;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif
	m_pDocument->SetModifiedFlag();
}

void CDrawBitmap::MoveTo(const CPoint& position)
{
	CDrawObj::MoveTo(position);
	for (int i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.x;
		m_points[i].y += position.y;
	}
}

int CDrawBitmap::GetHandleCount()
{
	return m_nPoints;
}

CPoint CDrawBitmap::GetHandle(int nHandle)
{
	ASSERT_VALID(this);

	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	return m_points[nHandle - 1];
}

HCURSOR CDrawBitmap::GetHandleCursor(int)
{
	return AfxGetApp()->LoadStandardCursor(IDC_ARROW);
}

// point is in logical coordinates
void CDrawBitmap::MoveHandleTo(int nHandle, CPoint point, CDrawView* pView)
{
	ASSERT_VALID(this);
	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	if (m_points[nHandle - 1] == point)
		return;

#ifndef SHARED_HANDLERS
	m_points[nHandle - 1] = point;
	RecalcBounds(pView);

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
	m_pDocument->SetModifiedFlag();
#endif
}

// rect must be in logical coordinates
BOOL CDrawBitmap::Intersects(const CRect& rect)
{
	ASSERT_VALID(this);
	CRgn rgn;
	rgn.CreatePolygonRgn(m_points, m_nPoints, ALTERNATE);
	return rgn.RectInRegion(rect);
}

CDrawObj* CDrawBitmap::Clone(CDrawDoc* pDoc)
{
	ASSERT_VALID(this);

#pragma warning(suppress:6211)
	CDrawBitmap* pClone = new CDrawBitmap(m_position);
	pClone->m_bPen = m_bPen;
	pClone->m_logpen = m_logpen;
	pClone->m_bBrush = m_bBrush;
	pClone->m_logbrush = m_logbrush;
	pClone->m_points = new CPoint[m_nAllocPoints];

	memcpy_s(pClone->m_points, sizeof(CPoint) * m_nAllocPoints, m_points, sizeof(CPoint) * m_nPoints);

	pClone->m_nAllocPoints = m_nAllocPoints;
	pClone->m_nPoints = m_nPoints;
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		pDoc->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}

// point is in logical coordinates
void CDrawBitmap::AddPoint(const CPoint& point, CDrawView* pView)
{
	ASSERT_VALID(this);

#ifndef SHARED_HANDLERS
	if (m_nPoints == m_nAllocPoints)
	{
		CPoint* newPoints = new CPoint[m_nAllocPoints + 10];
		if (m_points != NULL)
		{
			memcpy_s(newPoints, sizeof(CPoint) *(m_nAllocPoints + 10), m_points, sizeof(CPoint) * m_nAllocPoints);
			delete[] m_points;
		}
		m_points = newPoints;
		m_nAllocPoints += 10;
	}

	if (m_nPoints == 0 || m_points[m_nPoints - 1] != point)
	{
		m_points[m_nPoints++] = point;
		if (!RecalcBounds(pView))
		{
			if (pView == NULL)
				Invalidate();
			else
				pView->InvalObj(this);
		}
		m_pDocument->SetModifiedFlag();
	}
#endif
}

BOOL CDrawBitmap::RecalcBounds(CDrawView* pView)
{
	ASSERT_VALID(this);

	if (m_nPoints == 0)
		return FALSE;

#ifndef SHARED_HANDLERS
	CRect bounds(m_points[0], CSize(0, 0));
	for (int i = 1; i < m_nPoints; ++i)
	{
		if (m_points[i].x < bounds.left)
			bounds.left = m_points[i].x;
		if (m_points[i].x > bounds.right)
			bounds.right = m_points[i].x;
		if (m_points[i].y < bounds.top)
			bounds.top = m_points[i].y;
		if (m_points[i].y > bounds.bottom)
			bounds.bottom = m_points[i].y;
	}

	if (bounds == m_position)
		return FALSE;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);

	m_position = bounds;

	if (pView == NULL)
		Invalidate();
	else
		pView->InvalObj(this);
#endif

	return TRUE;
}
#pragma endregion