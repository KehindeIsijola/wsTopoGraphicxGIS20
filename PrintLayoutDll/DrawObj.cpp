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

#include "pch.h"
#include "framework.h"

#ifndef SHARED_HANDLERS
#include "..\TopoGraphicxGIS.h"
#endif

#include "MapPrintdoc.h"

#ifndef SHARED_HANDLERS
#include "MapPrintView.h"
#endif

#include "..\MapObject.h"

#include "drawobj.h"
#include "cntritem.h"

#ifndef SHARED_HANDLERS
#include "rectdlg.h"
#endif
#include <math.h>

LPCTSTR  i2s(int intInput)
{
	CString str;
	str.Format(_T("%d"), intInput);
	str.Trim();
	LPCTSTR lpSTR = (LPCTSTR)str.GetString();
	return lpSTR;

}

CRect CMapObject::m_mapSelection = CRect(0, 0, 0, 0);// extent of map selection in screen coordinates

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
		m_pDocument = (CMapPrintDoc*)ar.m_pDocument;
		ASSERT_VALID(m_pDocument);
		ASSERT_KINDOF(CMapPrintDoc, m_pDocument);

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
void CDrawObj::MoveTo(const CRect& position, CMapPrintView* pView)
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
int CDrawObj::HitTest(CPoint point, CMapPrintView* pView, BOOL bSelected)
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
CRect CDrawObj::GetHandleRect(int nHandleID, CMapPrintView* pView)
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
void CDrawObj::MoveHandleTo(int nHandle, CPoint point, CMapPrintView* pView)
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
		//HINT_UPDATE_DRAWOBJ
		m_pDocument->UpdateAllViews(NULL, HINT_UPDATE_WINDOW, this);
	}
#endif
}

CDrawObj* CDrawObj::Clone(CMapPrintDoc* pDoc)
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

void CDrawObj::OnOpen(CMapPrintView* /*pView*/ )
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

void CDrawRect::Draw(CDC* pDC)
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
		case rectangle:
			pDC->Rectangle(rect);
			break;

		case roundRectangle:
			pDC->RoundRect(rect, m_roundness);
			break;

		case ellipse:
			pDC->Ellipse(rect);
			break;

		case circle:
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
		case map:
		{
			CRect rectm = CMapObject::m_mapSelection;// extent of map selection in screen coordinates
			pDC->Rectangle(rect);
			double xMin, yMin, xMax, yMax;
			double left = rectm.left, bottom = rectm.bottom, right = rectm.right, top = rectm.top;
			//	 Convert the boundaries of the selection box from pixel units to projected map coordinates
			m_pDocument->m_map->PixelToProj(left, bottom, &xMin, &yMin);
			m_pDocument->m_map->PixelToProj(right, top, &xMax, &yMax);

			_MapWinGIS::IExtentsPtr extents;
			extents.CreateInstance(__uuidof(_MapWinGIS::Extents));
			extents->SetBounds(xMin, yMin, 0.0, xMax, yMax, 0.0);

			long Width = m_pixelrect.Width();// here rect.Width in pixel
//			float OffsetX, OffsetY, ClipX, ClipY, clipWidth, clipHeight;
			m_pDocument->m_map->SnapShotToDC(pDC->m_hDC, extents, Width);// here Width in pixel
			//m_pDocument->m_map->SnapShotToDC2(pDC->m_hDC, Extents, Width, OffsetX, OffsetY, ClipX, ClipY, clipWidth, clipHeight);
/*			CBitmap BmpMap;
			CDC MemDCMap;
			// Load the bitmap from file
			HBITMAP hBitmap = NULL;
			hBitmap = (HBITMAP)LoadImage(NULL, _T("myTempBitmapFile.bmp"), IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION | LR_DEFAULTSIZE);
			BmpMap.Attach(hBitmap);
			CSize sz = BmpMap.GetBitmapDimension();
		
			//				BmpMap.SetBitmapBits((HBITMAP)(DWORD)LoadImage(NULL, _T("myTempBitmapFile.bmp"), IMAGE_BITMAP, rect.Width(), rect.Height(), LR_LOADFROMFILE));
						// Create a memory device compatible with the above CPaintDC variable
			if (!MemDCMap.CreateCompatibleDC(pDC))
			{
				AfxMessageBox(_T("Cannot create Compartible DC"));
			}
			// Select the new bitmap
			CBitmap *BmpPrevious = MemDCMap.SelectObject(&BmpMap);
			pDC->SetBrushOrg(rect.left % 8, rect.top % 8);

			// might as well clip to the same rectangle
			pDC->IntersectClipRect(rect);
			//This is the best stretch mode
			pDC->SetStretchBltMode(HALFTONE);
			// Copy the bits from the memory DC into the current dc
			pDC->StretchBlt (rect.left, rect.top, rect.Width(), rect.Height(), &MemDCMap, 0, 0, 400, 400, SRCPAINT);

			// Restore the old bitmap
			pDC->SelectObject(BmpPrevious);
*/

		}
			break;
		case northpoint:
		{
			pDC->Rectangle(rect);
			int w = rect.Height() / 4;
			m_points = new CPoint[4];
			m_nPoints = 4;
			m_points[0].x = rect.right;
			m_points[0].y = rect.top + w;
			m_points[1].y = m_points[0].y;
			m_points[1].x = rect.left;
			m_points[2].y = rect.top;
			m_points[2].x = (rect.left + rect.right)/2;
			m_points[3].x = m_points[2].x;;
			m_points[3].y = rect.bottom + 1;


			//m_points[2].x = rect.right;
			//m_points[2].y = rect.top + w;
			//m_points[3].y = m_points[0].y;
			//m_points[3].x = rect.left;
			//m_points[1].y = rect.top;
			//m_points[1].x = (rect.left + rect.right) / 2;
			//m_points[0].x = m_points[2].x;;
			//m_points[0].y = rect.bottom + 1;
			//pDC->MoveTo(m_points[0]);
			//pDC->LineTo(m_points[1]);
			//pDC->MoveTo(m_points[1]);
			//pDC->LineTo(m_points[2]);
			//pDC->MoveTo(m_points[2]);
			//pDC->LineTo(m_points[3]);

			pDC->Polyline(m_points, m_nPoints);
			pDC->MoveTo(m_points[2]);
			pDC->LineTo(m_points[0]);
			pDC->DrawText(_T("N"), CRect(rect.TopLeft(), m_points[0]), DT_LEFT);
			break;
		}
		case scalebar:
		{
			float l = 1.0;
			pDC->Rectangle(rect);
			CPoint s = rect.TopLeft();
			CPoint e = rect.BottomRight();

			s.y = e.y =  (rect.top + rect.bottom) / 2;
			pDC->MoveTo(s);// mid line
			pDC->LineTo(e);

			int w;
			if (fmod(float(e.x) - float(s.x), 7.0) == 0.0)
				w = (e.x - s.x) / 7;
			else
				w = int(((float(e.x) - float(s.x)) - 0.5) / 7.0);
			e.y = rect.bottom;

			int X = s.x;
			bool drawsolid = true;
			CString str;
			int Scale = 500;
			for (int i = 0; i < 7 ; i++)
			{
				X += w;// smaller subdivision marks
				pDC->MoveTo(X, s.y);
				pDC->LineTo(X, e.y);
				CRect Rectsub(s.x, (s.y + e.y)/2, e.x, e.y);
				CRect Recttxt(s.x, (s.y + e.y) / 2, e.x, e.y);
				{
					if (i == 0)
					{
						l = 0.5f;
						str.Format(_T("%03dm"), Scale / 100); str.Trim();
						drawsolid = true;
					}
					else if (i == 1)
					{
						l = 0.5f;
						str.Format(_T("%03dm"), Scale / 200); str.Trim();
						drawsolid = false;
					}
					else if (i == 2)
					{
						l = 1.0f;// i == 2, etc
						str.Format(_T("%03dm"), (int)0 * (Scale / 100)); str.Trim();
						drawsolid = true;
					}
					else// 3,4
					{
						l = 1.0f;// i == 3, 4, etc
						str.Format(_T("%03dm"), (int)((i - 2) * Scale / 100)); str.Trim();
						drawsolid = !drawsolid;
						if (i == 8)
							drawsolid = false;

					}
					pDC->DrawText(str, Recttxt, DT_SINGLELINE | DT_LEFT | DT_CALCRECT);
					//if (drawsolid)
					//	pDC->Rectangle(Rectsub);

				}
			}

		}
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
void CDrawRect::MoveHandleTo(int nHandle, CPoint point, CMapPrintView* pView)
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
	case map:
	case northpoint:
	case scalebar:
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

CDrawObj* CDrawRect::Clone(CMapPrintDoc* pDoc)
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
void CDrawPoly::MoveTo(const CRect& position, CMapPrintView* pView)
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
void CDrawPoly::MoveHandleTo(int nHandle, CPoint point, CMapPrintView* pView)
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

CDrawObj* CDrawPoly::Clone(CMapPrintDoc* pDoc)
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
void CDrawPoly::AddPoint(const CPoint& point, CMapPrintView* pView)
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

BOOL CDrawPoly::RecalcBounds(CMapPrintView* pView)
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

////////////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CDrawOleObj, CDrawObj, 0)

BOOL CDrawOleObj::c_bShowItems = TRUE;

CDrawOleObj::CDrawOleObj() : m_extent(0, 0)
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

void CDrawOleObj::Serialize(CArchive& ar)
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

CDrawObj* CDrawOleObj::Clone(CMapPrintDoc* pDoc)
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

void CDrawOleObj::OnOpen(CMapPrintView* pView)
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
void CDrawOleObj::MoveTo(const CRect& position, CMapPrintView* pView)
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
			m_points[m_nPoints++] = CPoint(60, 40);
			m_points[m_nPoints++] = CPoint(65, 45);
			m_points[m_nPoints++] = CPoint(65, 55);
			m_points[m_nPoints++] = CPoint(60, 60);
			//		gp->AddBezier(60.0F, 40.0F, 65.0F, 45.0F, 65.0F, 55.0F, 60.0F, 60.0F);
			m_points[m_nPoints++] = CPoint(55, 65);
			m_points[m_nPoints++] = CPoint(45, 65);
			m_points[m_nPoints++] = CPoint(40, 60);
			//		gp->AddBezier(60.0F, 60.0F, 55.0F, 65.0F, 45.0F, 65.0F, 40.0F, 60.0F);
			m_points[m_nPoints++] = CPoint(35, 55);
			m_points[m_nPoints++] = CPoint(35, 45);
			m_points[m_nPoints++] = CPoint(40, 40);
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
			m_points[m_nPoints++] = CPoint(60, 40);
			m_points[m_nPoints++] = CPoint(55, 35);
			m_points[m_nPoints++] = CPoint(45, 35);
			m_points[m_nPoints++] = CPoint(40, 40);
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
			m_points[m_nPoints++] = CPoint(60, 40);
			m_points[m_nPoints++] = CPoint(65, 45);
			m_points[m_nPoints++] = CPoint(65, 55);
			m_points[m_nPoints++] = CPoint(60, 60);
			//				gp->AddBezier(60.0F, 60.0F, 55.0F, 65.0F, 45.0F, 65.0F, 40.0F, 60.0F);
			m_points[m_nPoints++] = CPoint(55, 65);
			m_points[m_nPoints++] = CPoint(45, 65);
			m_points[m_nPoints++] = CPoint(40, 60);
			//	gp->AddBezier(40.0F, 60.0F, 35.0F, 55.0F, 35.0F, 45.0F, 40.0F, 40.0F);
			m_points[m_nPoints++] = CPoint(35, 55);
			m_points[m_nPoints++] = CPoint(35, 45);
			m_points[m_nPoints++] = CPoint(40, 40);
			//		gp->AddBezier(40.0F, 40.0F, 45.0F, 35.0F, 55.0F, 35.0F, 60.0f, 40.0F);
			m_points[m_nPoints++] = CPoint(45, 35);
			m_points[m_nPoints++] = CPoint(55, 35);
			m_points[m_nPoints++] = CPoint(60, 40);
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
			m_points[m_nPoints++] = CPoint(50, 5);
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
void CDrawNArrow::MoveTo(const CRect& position, CMapPrintView* pView)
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
void CDrawNArrow::MoveHandleTo(int nHandle, CPoint point, CMapPrintView* pView)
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

CDrawObj* CDrawNArrow::Clone(CMapPrintDoc* pDoc)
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
void CDrawNArrow::AddPoint(const CPoint& point, CMapPrintView* pView)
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

BOOL CDrawNArrow::RecalcBounds(CMapPrintView* pView)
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
void CDrawTitle::MoveTo(const CRect& position, CMapPrintView* pView)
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
void CDrawTitle::MoveHandleTo(int nHandle, CPoint point, CMapPrintView* pView)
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

CDrawObj* CDrawTitle::Clone(CMapPrintDoc* pDoc)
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
void CDrawTitle::AddPoint(const CPoint& point, CMapPrintView* pView)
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

BOOL CDrawTitle::RecalcBounds(CMapPrintView* pView)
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
void CDrawLegend::MoveTo(const CRect& position, CMapPrintView* pView)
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
void CDrawLegend::MoveHandleTo(int nHandle, CPoint point, CMapPrintView* pView)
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

CDrawObj* CDrawLegend::Clone(CMapPrintDoc* pDoc)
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
void CDrawLegend::AddPoint(const CPoint& point, CMapPrintView* pView)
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

BOOL CDrawLegend::RecalcBounds(CMapPrintView* pView)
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
void CDrawGrid::MoveTo(const CRect& position, CMapPrintView* pView)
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
void CDrawGrid::MoveHandleTo(int nHandle, CPoint point, CMapPrintView* pView)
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

CDrawObj* CDrawGrid::Clone(CMapPrintDoc* pDoc)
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
void CDrawGrid::AddPoint(const CPoint& point, CMapPrintView* pView)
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

BOOL CDrawGrid::RecalcBounds(CMapPrintView* pView)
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
void CDrawBitmap::MoveTo(const CRect& position, CMapPrintView* pView)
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
void CDrawBitmap::MoveHandleTo(int nHandle, CPoint point, CMapPrintView* pView)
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

CDrawObj* CDrawBitmap::Clone(CMapPrintDoc* pDoc)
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
void CDrawBitmap::AddPoint(const CPoint& point, CMapPrintView* pView)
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

BOOL CDrawBitmap::RecalcBounds(CMapPrintView* pView)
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