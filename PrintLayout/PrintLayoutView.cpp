// This MFC Samples source code demonstrates using MFC Microsoft Office Fluent User Interface
// (the "Fluent UI") and is provided only as referential material to supplement the
// Microsoft Foundation Classes Reference and related electronic documentation
// included with the MFC C++ library software.
// License terms to copy, use or distribute the Fluent UI are available separately.
// To learn more about our Fluent UI licensing program, please visit
// https://go.microsoft.com/fwlink/?LinkId=238214.
//
// Copyright (C) Microsoft Corporation
// All rights reserved.

// PrintLayoutView.cpp : implementation of the CPrintLayoutView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "PrintLayout.h"
#endif
#include "drawobj.h"
#include "drawtool.h"

#include "PrintLayoutDoc.h"
#include "cntritem.h"
#include "PrintLayoutView.h"
#include "mainfrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#include <afxpriv.h>

#include "LineWeightDlg.h"
#include "AtlImage.h"
#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif
static COLORREF Colors[11] = { RGB(127, 127, 127), RGB(0, 0, 127), RGB(0, 0, 255), RGB(0, 127, 127), RGB(0, 255, 0),
						RGB(127, 127, 0), RGB(255, 255, 0), RGB(0, 255, 255), RGB(255, 0, 255), RGB(255, 127, 0),
						RGB(255, 0, 0) };

const int FLAT_HEIGHT = 600;
const int LEGEND_WIDTH = 200;
#define WM_USER_IMAGEPRINT (WM_USER + 63)

// private clipboard format(list of Draw objects)
CLIPFORMAT CPrintLayoutView::m_tpLOUT = (CLIPFORMAT)
::RegisterClipboardFormat(_T("Topo Print Layout"));
CLIPFORMAT CPrintLayoutView::m_cfObjectDescriptor = NULL;


// CPrintLayoutView

IMPLEMENT_DYNCREATE(CPrintLayoutView, CScrollView)

BEGIN_MESSAGE_MAP(CPrintLayoutView, CScrollView)
	ON_COMMAND(ID_OLE_INSERT_NEW, &CPrintLayoutView::OnInsertObject)
	ON_COMMAND(ID_CANCEL_EDIT, &CPrintLayoutView::OnCancelEdit)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CPrintLayoutView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CPrintLayoutView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CPrintLayoutView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_SIZE()
	ON_WM_SETFOCUS()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
	ON_WM_CREATE()
	ON_WM_CONTEXTMENU()
	ON_WM_MOUSEWHEEL()
	ON_COMMAND(ID_FILE_SAVE, &CPrintLayoutView::OnFileSave)
	ON_COMMAND(ID_EDIT_SELECT_ALL, &CPrintLayoutView::OnEditSelectAll)
	ON_COMMAND(ID_EDIT_CLEAR, &CPrintLayoutView::OnEditClear)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CLEAR, &CPrintLayoutView::OnUpdateAnySelect)
	ON_COMMAND(ID_DRAW_SELECT, &CPrintLayoutView::OnDrawSelect)
	ON_COMMAND(ID_DRAW_ROUNDRECT, &CPrintLayoutView::OnDrawRoundRect)
	ON_COMMAND(ID_DRAW_RECT, &CPrintLayoutView::OnDrawRect)
	ON_COMMAND(ID_DRAW_LINE, &CPrintLayoutView::OnDrawLine)
	ON_COMMAND(ID_DRAW_ELLIPSE, &CPrintLayoutView::OnDrawEllipse)
	ON_COMMAND(ID_SHOWVALUES, &CPrintLayoutView::OnShowvalues)
	ON_COMMAND(ID_SHOWLEGEND, &CPrintLayoutView::OnShowlegend)
	ON_UPDATE_COMMAND_UI(ID_DRAW_ELLIPSE, &CPrintLayoutView::OnUpdateDrawEllipse)
	ON_UPDATE_COMMAND_UI(ID_DRAW_LINE, &CPrintLayoutView::OnUpdateDrawLine)
	ON_UPDATE_COMMAND_UI(ID_DRAW_RECT, &CPrintLayoutView::OnUpdateDrawRect)
	ON_UPDATE_COMMAND_UI(ID_DRAW_ROUNDRECT, &CPrintLayoutView::OnUpdateDrawRoundRect)
	ON_UPDATE_COMMAND_UI(ID_DRAW_SELECT, &CPrintLayoutView::OnUpdateDrawSelect)
	ON_COMMAND(ID_DRAW_POLYGON, &CPrintLayoutView::OnDrawPolygon)
	ON_UPDATE_COMMAND_UI(ID_DRAW_POLYGON, &CPrintLayoutView::OnUpdateDrawPolygon)
	ON_COMMAND(ID_VIEW_GRID, &CPrintLayoutView::OnViewGrid)
	ON_UPDATE_COMMAND_UI(ID_VIEW_GRID, &CPrintLayoutView::OnUpdateViewGrid)
	ON_COMMAND(ID_EDIT_COPY, &CPrintLayoutView::OnEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, &CPrintLayoutView::OnUpdateEditCopy)
	ON_COMMAND(ID_EDIT_CUT, &CPrintLayoutView::OnEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, &CPrintLayoutView::OnUpdateEditCut)
	ON_COMMAND(ID_EDIT_PASTE, &CPrintLayoutView::OnEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, &CPrintLayoutView::OnUpdateEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SELECT_ALL, &CPrintLayoutView::OnUpdateEditSelectAll)
	ON_COMMAND(ID_ZOOM_IN, &CPrintLayoutView::OnViewZoomin)
	ON_COMMAND(ID_ZOOM_OUT, &CPrintLayoutView::OnViewZoomout)
	ON_COMMAND(ID_ZOOM_EXTENT, &CPrintLayoutView::OnViewZoomfull)
	ON_COMMAND(ID_ZOOM_PAN, &CPrintLayoutView::OnViewPan)
	ON_UPDATE_COMMAND_UI(ID_ZOOM_IN, &CPrintLayoutView::OnUpdateViewZoomin)
	ON_UPDATE_COMMAND_UI(ID_ZOOM_OUT, &CPrintLayoutView::OnUpdateViewZoomout)
	ON_UPDATE_COMMAND_UI(ID_ZOOM_PAN, &CPrintLayoutView::OnUpdateViewPan)
	ON_COMMAND(ID_ADD_MAP, &CPrintLayoutView::OnDrawMap)
	ON_UPDATE_COMMAND_UI(ID_ADD_MAP, &CPrintLayoutView::OnUpdateAddMap)
	ON_COMMAND(ID_ADD_SCALE_BAR, &CPrintLayoutView::OnDrawScaleBar)
	ON_COMMAND(ID_ADD_NORTH_ARROW, &CPrintLayoutView::OnDrawNorthArrow)
	ON_COMMAND(ID_DATE_ELEMENT, &CPrintLayoutView::OnDrawDateElement)
	ON_COMMAND(ID_ADD_LEGEND, &CPrintLayoutView::OnAddLegend)
	ON_COMMAND(ID_ADD_GRID, &CPrintLayoutView::OnAddGrid)
	ON_COMMAND(ID_ADD_TITLE, &CPrintLayoutView::OnAddTitle)
	ON_COMMAND(ID_DRAW_CIRCLE, &CPrintLayoutView::OnDrawCircle)
	ON_COMMAND(ID_OBJECT_FILLCOLOR, &CPrintLayoutView::OnObjectFillColor)
	ON_COMMAND(ID_OBJECT_LINECOLOR, &CPrintLayoutView::OnObjectLineColor)
	ON_COMMAND_RANGE(ID_OBJECT_LINEWEIGHT, ID_OBJECT_LINEWEIGHT_MORE, &CPrintLayoutView::OnObjectLineWeight)
	ON_UPDATE_COMMAND_UI_RANGE(ID_OBJECT_LINEWEIGHT, ID_OBJECT_LINEWEIGHT_MORE, &CPrintLayoutView::OnUpdateObjectLineWeight)
	ON_COMMAND(ID_OBJECT_MOVEBACK, &CPrintLayoutView::OnObjectMoveBack)
	ON_COMMAND(ID_OBJECT_MOVEFORWARD, &CPrintLayoutView::OnObjectMoveForward)
	ON_COMMAND(ID_OBJECT_MOVETOBACK, &CPrintLayoutView::OnObjectMoveToBack)
	ON_COMMAND(ID_OBJECT_MOVETOFRONT, &CPrintLayoutView::OnObjectMoveToFront)
	ON_COMMAND(ID_VIEW_SHOWOBJECTS, &CPrintLayoutView::OnViewShowObjects)
	ON_UPDATE_COMMAND_UI(ID_VIEW_SHOWOBJECTS, &CPrintLayoutView::OnUpdateViewShowObjects)
	ON_COMMAND(ID_EDIT_PROPERTIES, &CPrintLayoutView::OnEditProperties)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PROPERTIES, &CPrintLayoutView::OnUpdateEditProperties)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SELECT_ALL, &CPrintLayoutView::OnUpdateEditSelectAll)
END_MESSAGE_MAP()

// CPrintLayoutView construction/destruction

CPrintLayoutView::CPrintLayoutView() noexcept
{
	// TODO: add construction code here
	// new
	if (m_cfObjectDescriptor == NULL)
		m_cfObjectDescriptor = (CLIPFORMAT)::RegisterClipboardFormat(_T("Object Descriptor"));
	m_prevDropEffect = DROPEFFECT_NONE;
	// end new
	m_DrawingSelection = 0;
	m_bGrid = TRUE;
	m_gridColor = RGB(0, 0, 128);
	m_bActive = FALSE;
//	m_pImage = NULL;
	m_bImageReady = false;
	m_nZoom = 3;
	m_nBaseWidth = 208;
	m_nBaseHeight = 208;
	m_nNumOfLevels = 11;
	m_bLegend = true;
	m_bValues = true;
	m_dThickMax = 0;
	m_dThickMin = 0;
}

CPrintLayoutView::~CPrintLayoutView()
{
	ResetPreviewState();

}

BOOL CPrintLayoutView::PreCreateWindow(CREATESTRUCT& cs)
{
	ASSERT(cs.style & WS_CHILD);
	if (cs.lpszClass == NULL)
		cs.lpszClass = AfxRegisterWndClass(CS_DBLCLKS);

	return CView::PreCreateWindow(cs);
}

void CPrintLayoutView::OnActivateView(BOOL bActivate, CView* pActiveView, CView* pDeactiveView)
{
	CView::OnActivateView(bActivate, pActiveView, pDeactiveView);

	if (!bActivate && GetDocument()->CanDeactivateInplace())
	{
		COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
		if (pActiveItem != NULL && pActiveItem->GetItemState() == COleClientItem::activeUIState)
		{
			pActiveItem->Deactivate();
		}
	}

	// invalidate selections when active status changes
	if (m_bActive != bActivate)
	{
		if (bActivate)  // if becoming active update as if active
			m_bActive = bActivate;
		if (!m_selection.IsEmpty())
			OnUpdate(NULL, HINT_UPDATE_SELECTION, NULL);
		m_bActive = bActivate;
	}

	//((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);
	((CMainFrame*)AfxGetMainWnd())->UpdateContextTab(this);
}

/////////////////////////////////////////////////////////////////////////////
// CDrawView drawing
void CPrintLayoutView::InvalObj(CDrawObj* pObj)
{
	CRect rect = pObj->m_position;
	DocToClient(rect);
	if (m_bActive && IsSelected(pObj))
	{
		rect.left -= 4;
		rect.top -= 5;
		rect.right += 5;
		rect.bottom += 4;
	}
	rect.InflateRect(1, 1); // handles CDrawOleObj objects

	InvalidateRect(rect, FALSE);
}

void CPrintLayoutView::OnUpdate(CView*, LPARAM lHint, CObject* pHint)
{
	switch (lHint)
	{
	case HINT_UPDATE_WINDOW:    // redraw entire window
		Invalidate(FALSE);
		break;

	case HINT_UPDATE_DRAWOBJ:   // a single object has changed
		InvalObj((CDrawObj*)pHint);
		break;

	case HINT_UPDATE_SELECTION: // an entire selection has changed
	{
		CDrawObjList* pList = pHint != NULL ?
			(CDrawObjList*)pHint : &m_selection;
		POSITION pos = pList->GetHeadPosition();
		while (pos != NULL)
		{
			InvalObj(pList->GetNext(pos));
		}
	}
	break;

	case HINT_DELETE_SELECTION: // an entire selection has been removed
		if (pHint != &m_selection)
		{
			CDrawObjList* pList = (CDrawObjList*)pHint;
			POSITION pos = pList->GetHeadPosition();
			while (pos != NULL)
			{
				CDrawObj* pObj = pList->GetNext(pos);
				InvalObj(pObj);
				Remove(pObj);   // remove it from this view's selection
			}
		}
		break;
	
	case HINT_UPDATE_OLE_ITEMS:
	{
		CPrintLayoutDoc* pDoc = GetDocument();
		POSITION pos = pDoc->GetObjects()->GetHeadPosition();
		while (pos != NULL)
		{
			CDrawObj* pObj = pDoc->GetObjects()->GetNext(pos);
			if (pObj->IsKindOf(RUNTIME_CLASS(CDrawOleObj)))
				InvalObj(pObj);
		}
	}
	break;

	default:
		ASSERT(FALSE);
		break;
	}

}

void CPrintLayoutView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo)
{
	CScrollView::OnPrepareDC(pDC, pInfo);

	// mapping mode is MM_ANISOTROPIC
	// these extents setup a mode similar to MM_LOENGLISH
	// MM_LOENGLISH is in .01 physical inches
	// these extents provide .01 logical inches

	pDC->SetMapMode(GetDocument()->m_nMapMode);

	pDC->SetMapMode(MM_ANISOTROPIC);
	pDC->SetViewportExt(pDC->GetDeviceCaps(LOGPIXELSX), pDC->GetDeviceCaps(LOGPIXELSY));
	pDC->SetWindowExt(100, -100);

	// set the origin of the coordinate system to the LOWER LEFT/center of the page
	CPoint ptOrg;
	ptOrg.x = GetDocument()->GetSize().cx;// 2;
	ptOrg.y = GetDocument()->GetSize().cy; // 2;

	// ptOrg is in logical coordinates
	pDC->OffsetWindowOrg(-ptOrg.x, ptOrg.y);

}

BOOL CPrintLayoutView::OnScrollBy(CSize sizeScroll, BOOL bDoScroll)
{
	// do the scroll
	if (!CScrollView::OnScrollBy(sizeScroll, bDoScroll))
		return FALSE;

	// update the position of any in-place active item
	if (bDoScroll)
	{
		UpdateActiveItem();
		UpdateWindow();
	}
	return TRUE;
}

void CPrintLayoutView::OnDraw(CDC* pDC)
{
	CPrintLayoutDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

		CDC dc;
		CDC* pDrawDC = pDC;
		CBitmap bitmap;
		CBitmap* pOldBitmap = 0;

		// only paint the rect that needs repainting
		CRect client;
		pDC->GetClipBox(client);
		CRect rect = client;
		DocToClient(rect);

		if (!pDC->IsPrinting())
		{
			// draw to offscreen bitmap for fast looking repaints
			if (dc.CreateCompatibleDC(pDC))
			{
				if (bitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height()))
				{
					OnPrepareDC(&dc, NULL);
					pDrawDC = &dc;

					// offset origin more because bitmap is just piece of the whole drawing
					dc.OffsetViewportOrg(-rect.left, -rect.top);
					pOldBitmap = dc.SelectObject(&bitmap);
					dc.SetBrushOrg(rect.left % 8, rect.top % 8);

					// might as well clip to the same rectangle
					dc.IntersectClipRect(client);
				}
			}
		}


	// paint background
		CBrush brush;
		if (!brush.CreateSolidBrush(pDoc->GetPaperColor()))
			return;

		brush.UnrealizeObject();
		pDrawDC->FillRect(client, &brush);


		if (!pDC->IsPrinting() && m_bGrid)
			DrawGrid(pDrawDC);

		pDoc->Draw(pDrawDC, this);


		if (pDrawDC != pDC)
		{
			pDC->SetViewportOrg(0, 0);
			pDC->SetWindowOrg(0,0);
			pDC->SetMapMode(MM_TEXT);
			dc.SetViewportOrg(0, 0);
			dc.SetWindowOrg(0,0);
			dc.SetMapMode(MM_TEXT);
			pDC->BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &dc, 0, 0, SRCCOPY);
			dc.SelectObject(pOldBitmap);
		}
	

}

void CPrintLayoutView::Remove(CDrawObj* pObj)
{
	POSITION pos = m_selection.Find(pObj);
	if (pos != NULL)
	{
		m_selection.RemoveAt(pos);
		//		((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);
				((CMainFrame*)AfxGetMainWnd())->UpdateContextTab(this);
	}
}

void CPrintLayoutView::PasteNative(COleDataObject& dataObject)
{
	// get file refering to clipboard data
	CFile* pFile = dataObject.GetFileData(m_tpLOUT);
	if (pFile == NULL)
		return;

	// connect the file to the archive
	CArchive ar(pFile, CArchive::load);
	TRY
	{
		ar.m_pDocument = GetDocument(); // set back-pointer in archive

		// read the selection
		m_selection.Serialize(ar);
	}
		CATCH_ALL(e)
	{
		ar.Close();
		delete pFile;
		THROW_LAST();
	}
	END_CATCH_ALL

		ar.Close();
	delete pFile;
}

void CPrintLayoutView::PasteEmbedded(COleDataObject& dataObject, CPoint point)
{
	BeginWaitCursor();

	// paste embedded
	CDrawOleObj* pObj = new CDrawOleObj(GetInitialPosition());
	ASSERT_VALID(pObj);

#pragma warning(suppress:6014)
	CDrawItem* pItem = new CDrawItem(GetDocument(), pObj);
	ASSERT_VALID(pItem);
	pObj->m_pClientItem = pItem;

	TRY
	{
		if (!pItem->CreateFromData(&dataObject) && !pItem->CreateStaticFromData(&dataObject))
		{
			AfxThrowMemoryException();      // any exception will do
		}

	// add the object to the document
	GetDocument()->Add(pObj);
	m_selection.AddTail(pObj);

//	((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);
	((CMainFrame*)AfxGetMainWnd())->UpdateContextTab(this);

	ClientToDoc(point);
	pObj->MoveTo(CRect(point, pObj->m_extent), this);

	// try to get initial presentation data
	pItem->UpdateLink();
	pItem->UpdateExtent();
	}
		CATCH_ALL(e)
	{
		// clean up item
		pItem->Delete();
		pObj->m_pClientItem = NULL;
		GetDocument()->Remove(pObj);
		pObj->Remove();

		AfxMessageBox(IDP_FAILED_TO_CREATE);
	}
	END_CATCH_ALL

		EndWaitCursor();
}

void CPrintLayoutView::DrawGrid(CDC* pDC)
{
	CPrintLayoutDoc* pDoc = GetDocument();

	COLORREF oldBkColor = pDC->SetBkColor(pDoc->GetPaperColor());

	CRect rect;
	rect.left = -pDoc->GetSize().cx / 2;
	rect.top = -pDoc->GetSize().cy / 2;
	rect.right = rect.left + pDoc->GetSize().cx;
	rect.bottom = rect.top + pDoc->GetSize().cy;

	// Center lines
	CPen penDash;
	penDash.CreatePen(PS_DASH, 0, m_gridColor);
	CPen* pOldPen = pDC->SelectObject(&penDash);

	pDC->MoveTo(0, rect.top);
	pDC->LineTo(0, rect.bottom);
	pDC->MoveTo(rect.left, 0);
	pDC->LineTo(rect.right, 0);

	// Major unit lines
	CPen penDot;
	penDot.CreatePen(PS_DOT, 0, m_gridColor);
	pDC->SelectObject(&penDot);

	for (int x = rect.left / 100 * 100; x < rect.right; x += 100)
	{
		if (x != 0)
		{
			pDC->MoveTo(x, rect.top);
			pDC->LineTo(x, rect.bottom);
		}
	}

	for (int y = rect.top / 100 * 100; y < rect.bottom; y += 100)
	{
		if (y != 0)
		{
			pDC->MoveTo(rect.left, y);
			pDC->LineTo(rect.right, y);
		}
	}

	// Outlines
	CPen penSolid;
	penSolid.CreatePen(PS_SOLID, 0, m_gridColor);
	pDC->SelectObject(&penSolid);
	pDC->MoveTo(rect.left, rect.top);
	pDC->LineTo(rect.right, rect.top);
	pDC->LineTo(rect.right, rect.bottom);
	pDC->LineTo(rect.left, rect.bottom);
	pDC->LineTo(rect.left, rect.top);

	pDC->SelectObject(pOldPen);
	pDC->SetBkColor(oldBkColor);

}

void CPrintLayoutView::OnInitialUpdate()
{
	m_pDoc = GetDocument();
	m_pWnd = (CMainFrame*)AfxGetMainWnd();

	CSize size = GetDocument()->GetSize();
	CClientDC dc(NULL);
	size.cx = MulDiv(size.cx, dc.GetDeviceCaps(LOGPIXELSX), 100);
	size.cy = MulDiv(size.cy, dc.GetDeviceCaps(LOGPIXELSY), 100);
	SetScrollSizes(GetDocument()->m_nMapMode, size);

	m_DrawingSelection = 1;

}

void CPrintLayoutView::SetPageSize(CSize size)
{
	CClientDC dc(NULL);
	size.cx = MulDiv(size.cx, dc.GetDeviceCaps(LOGPIXELSX), 100);
	size.cy = MulDiv(size.cy, dc.GetDeviceCaps(LOGPIXELSY), 100);
	SetScrollSizes(MM_TEXT, size);
	GetDocument()->UpdateAllViews(NULL, HINT_UPDATE_WINDOW, NULL);

}



// CPrintLayoutView printing


BOOL CPrintLayoutView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}


void CPrintLayoutView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

void CPrintLayoutView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	CView::OnBeginPrinting(pDC, pInfo);

	// check page size -- user could have gone into print setup
	// from print dialog and changed paper or orientation
	GetDocument()->ComputePageSize();
}


void CPrintLayoutView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

// CPrintLayoutView message handlers



/////////////////////////////////////////////////////////////////////////////
// OLE Client support and commands

BOOL CPrintLayoutView::IsSelected(const CObject* pDocItem) const
{
	CDrawObj* pDrawObj = (CDrawObj*)pDocItem;
	if (pDocItem->IsKindOf(RUNTIME_CLASS(CDrawItem)))
		pDrawObj = ((CDrawItem*)pDocItem)->m_pDrawObj;
	return m_selection.Find(pDrawObj) != NULL;
}

void CPrintLayoutView::OnInsertObject()
{
	// Invoke the standard Insert Object dialog box to obtain information
	//  for new CDrawItem object.
	COleInsertDialog dlg;
	if (dlg.DoModal() != IDOK)
		return;

	BeginWaitCursor();

	// First create the C++ object
	CDrawOleObj* pObj = new CDrawOleObj(GetInitialPosition());
	ASSERT_VALID(pObj);
	CDrawItem* pItem = new CDrawItem(GetDocument(), pObj);
	ASSERT_VALID(pItem);
	pObj->m_pClientItem = pItem;

	// Now create the OLE object/item
	TRY
	{
		if (!dlg.CreateItem(pObj->m_pClientItem))
			AfxThrowMemoryException();

	// add the object to the document
	GetDocument()->Add(pObj);

	// try to get initial presentation data
	pItem->UpdateLink();
	pItem->UpdateExtent();

	// if insert new object -- initially show the object
	if (dlg.GetSelectionType() == COleInsertDialog::createNewItem)
		pItem->DoVerb(OLEIVERB_SHOW, this);
	}
		CATCH_ALL(e)
	{
		// clean up item
		pItem->Delete();
		pObj->m_pClientItem = NULL;
		GetDocument()->Remove(pObj);
		pObj->Remove();

		AfxMessageBox(IDP_FAILED_TO_CREATE);
	}
	END_CATCH_ALL

		EndWaitCursor();
}

// The following command handler provides the standard keyboard
//  user interface to cancel an in-place editing session.
void CPrintLayoutView::OnCancelEdit()
{
	// deactivate any in-place active item on this view!
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL)
	{
		// if we found one, deactivate it
		pActiveItem->Close();
	}
	ASSERT(GetDocument()->GetInPlaceActiveItem(this) == NULL);

	// escape also brings us back into select mode
	ReleaseCapture();

	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
	{
		pTool->OnCancel();
	}

	CDrawTool::c_drawShape = selection;
}

void CPrintLayoutView::OnSetFocus(CWnd* pOldWnd)
{
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL && pActiveItem->GetItemState() == COleClientItem::activeUIState)
	{
		// need to set focus to this item if it is in the same view
		CWnd* pWnd = pActiveItem->GetInPlaceWindow();
		if (pWnd != NULL)
		{
			pWnd->SetFocus();
			return;
		}
	}

	CScrollView::OnSetFocus(pOldWnd);
}

CRect CPrintLayoutView::GetInitialPosition()
{
	CRect client;
	GetClientRect(&client);
	CRect rect = client;
	rect.DeflateRect(20, 20);
	ClientToDoc(rect);
	return rect;
}

void CPrintLayoutView::ClientToDoc(CPoint& point)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.DPtoLP(&point);
}

void CPrintLayoutView::ClientToDoc(CRect& rect)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.DPtoLP(rect);
	ASSERT(rect.left <= rect.right);
	ASSERT(rect.bottom <= rect.top);
}

void CPrintLayoutView::DocToClient(CPoint& point)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.LPtoDP(&point);
}

void CPrintLayoutView::DocToClient(CRect& rect)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.LPtoDP(rect);
	rect.NormalizeRect();
}

void CPrintLayoutView::Select(CDrawObj* pObj, BOOL bAdd)
{
	CPrintLayoutDoc* pDoc = GetDocument();
	if (pDoc->IsSearchAndOrganizeHandler())
	{
		return;
	}

	if (!bAdd)
	{
		OnUpdate(NULL, HINT_UPDATE_SELECTION, NULL);
		m_selection.RemoveAll();
		//		((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);
	}

	if (pObj == NULL || IsSelected(pObj))
	{
		((CMainFrame*)AfxGetMainWnd())->UpdateContextTab(this);
		return;
	}

	m_selection.AddTail(pObj);
	//	((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);
	InvalObj(pObj);

		((CMainFrame*)AfxGetMainWnd())->UpdateContextTab(this);
}

// rect is in device coordinates
void CPrintLayoutView::SelectWithinRect(CRect rect, BOOL bAdd)
{
	if (!bAdd)
		Select(NULL);

	ClientToDoc(rect);

	CDrawObjList* pObList = GetDocument()->GetObjects();
	POSITION posObj = pObList->GetHeadPosition();
	while (posObj != NULL)
	{
		CDrawObj* pObj = pObList->GetNext(posObj);
		if (pObj->Intersects(rect))
			Select(pObj, TRUE);
	}
}

void CPrintLayoutView::Deselect(CDrawObj* pObj)
{
	POSITION pos = m_selection.Find(pObj);
	if (pos != NULL)
	{
		InvalObj(pObj);
		m_selection.RemoveAt(pos);
		//		((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);
				((CMainFrame*)AfxGetMainWnd())->UpdateContextTab(this);
	}
}

void CPrintLayoutView::CloneSelection()
{
	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		pObj->Clone(pObj->m_pDocument);
		// copies object and adds it to the document
	}
}

void CPrintLayoutView::UpdateActiveItem()
{
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL && pActiveItem->GetItemState() == COleClientItem::activeUIState)
	{
		// this will update the item rectangles by calling
		//  OnGetPosRect & OnGetClipRect.
		pActiveItem->SetItemRects();
	}
}

/////////////////////////////////////////////////////////////////////////////
// CDrawView message handlers

void CPrintLayoutView::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (!m_bActive)
		return;
	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
	{
		pTool->OnLButtonDown(this, nFlags, point);
	}
}

void CPrintLayoutView::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (!m_bActive)
		return;
	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
		pTool->OnLButtonUp(this, nFlags, point);
}

void CPrintLayoutView::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bActive)
		return;
	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
		pTool->OnMouseMove(this, nFlags, point);
}

void CPrintLayoutView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	if (!m_bActive)
		return;
	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
		pTool->OnLButtonDblClk(this, nFlags, point);
}

void CPrintLayoutView::OnDestroy()
{
	CScrollView::OnDestroy();

	// deactivate the inplace active item on this view
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL && pActiveItem->GetActiveView() == this)
	{
		pActiveItem->Deactivate();
		ASSERT(GetDocument()->GetInPlaceActiveItem(this) == NULL);
	}
}

void CPrintLayoutView::OnDrawSelect()
{
	CDrawTool::c_drawShape = selection;
}

void CPrintLayoutView::OnDrawRoundRect()
{
	CDrawTool::c_drawShape = roundRect;
}

void CPrintLayoutView::OnDrawRect()
{
	CDrawTool::c_drawShape = rect;
}

void CPrintLayoutView::OnDrawMap()
{
	CDrawTool::c_drawShape = map;
}

void CPrintLayoutView::OnDrawScaleBar()
{
	CRectTool::c_drawShape = scalebar;
}


void CPrintLayoutView::OnDrawNorthArrow()
{
	CRectTool::c_drawShape = northarrow;
}


void CPrintLayoutView::OnDrawDateElement()
{
	CDrawTool::c_drawShape = scalebar;
}


void CPrintLayoutView::OnAddLegend()
{
	CDrawTool::c_drawShape = legend;
}


void CPrintLayoutView::OnAddGrid()
{
	CDrawTool::c_drawShape = grid;
}


void CPrintLayoutView::OnAddTitle()
{
	CDrawTool::c_drawShape = titletext;
}


void CPrintLayoutView::OnDrawCircle()
{
	;// CDrawTool::c_drawShape = scalebar;
}


void CPrintLayoutView::OnDrawLine()
{
	CDrawTool::c_drawShape = line;
}

void CPrintLayoutView::OnDrawEllipse()
{
	CDrawTool::c_drawShape = ellipse;
}

void CPrintLayoutView::OnDrawPolygon()
{
	CDrawTool::c_drawShape = poly;
}

void CPrintLayoutView::OnUpdateDrawEllipse(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio(CDrawTool::c_drawShape == ellipse);
}

void CPrintLayoutView::OnUpdateDrawLine(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio(CDrawTool::c_drawShape == line);
}

void CPrintLayoutView::OnUpdateDrawRect(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio(CDrawTool::c_drawShape == rect);
}

void CPrintLayoutView::OnUpdateDrawRoundRect(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio(CDrawTool::c_drawShape == roundRect);
}

void CPrintLayoutView::OnUpdateDrawSelect(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio(CDrawTool::c_drawShape == selection);
}

void CPrintLayoutView::OnUpdateSingleSelect(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_selection.GetCount() == 1);
}

void CPrintLayoutView::OnEditSelectAll()
{
	CDrawObjList* pObList = GetDocument()->GetObjects();
	POSITION pos = pObList->GetHeadPosition();
	while (pos != NULL)
		Select(pObList->GetNext(pos), TRUE);
}

void CPrintLayoutView::OnUpdateEditSelectAll(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(GetDocument()->GetObjects()->GetCount() != 0);
}

void CPrintLayoutView::OnEditProperties()
{
	if (m_selection.GetCount() == 1 && CDrawTool::c_drawShape == selection)
	{
		CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
		ASSERT(pTool != NULL);
		pTool->OnEditProperties(this);
	}
}

void CPrintLayoutView::OnUpdateEditProperties(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_selection.GetCount() == 1 &&
		CDrawTool::c_drawShape == selection);
}

void CPrintLayoutView::OnEditClear()
{
	// update all the views before the selection goes away
	GetDocument()->UpdateAllViews(NULL, HINT_DELETE_SELECTION, &m_selection);
	OnUpdate(NULL, HINT_UPDATE_SELECTION, NULL);

	// now remove the selection from the document
	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		GetDocument()->Remove(pObj);
		pObj->Remove();
	}
	//Cleanup Tool members such as CPolyTool::m_pDrawObj, that should be NULL at this point.
	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
	{
		pTool->OnCancel();
	}
	m_selection.RemoveAll();
	//	((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);
		((CMainFrame*)AfxGetMainWnd())->UpdateContextTab(this);
}

void CPrintLayoutView::OnUpdateAnySelect(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(!m_selection.IsEmpty());
}

void CPrintLayoutView::OnUpdateDrawPolygon(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio(CDrawTool::c_drawShape == poly);
}

void CPrintLayoutView::OnSize(UINT nType, int cx, int cy)
{
	CScrollView::OnSize(nType, cx, cy);
	UpdateActiveItem();
}

void CPrintLayoutView::OnViewGrid()
{
	m_bGrid = !m_bGrid;
	Invalidate(FALSE);
}

void CPrintLayoutView::OnUpdateViewGrid(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_bGrid);

}

BOOL CPrintLayoutView::OnEraseBkgnd(CDC*)
{
	return TRUE;
}

void CPrintLayoutView::PreviewFillColor(COLORREF color)
{
	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);

		if (pObj->CanChangeFillColor())
		{
			pObj->EnableFill(TRUE);
			pObj->SetFillColor(color, TRUE /* Preview */);
		}
	}
}
void CPrintLayoutView::OnObjectFillColor()
{
	COLORREF color = ((CMainFrame*)AfxGetMainWnd())->GetColorFromColorButton(ID_OBJECT_FILLCOLOR);

	if (color == (COLORREF) -1)
	{
		return;
	}

	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		if (pObj->CanChangeFillColor())
		{
			pObj->EnableFill(TRUE);
			pObj->SetFillColor(color);
		}
	}

	//((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);

	Invalidate();

	ResetPreviewState();
/**/
}

void CPrintLayoutView::OnUpdateObjectFillColor(CCmdUI* pCmdUI)
{
	if (m_selection.GetCount() == 1)
	{
		pCmdUI->Enable(m_selection.GetHead()->CanChangeFillColor());
	}
	else
	{
		OnUpdateSelection(pCmdUI);
	}
}

void CPrintLayoutView::OnObjectNoFill()
{
	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		if (pObj->CanChangeFillColor())
		{
			pObj->EnableFill(FALSE);
		}
	}

	//((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);

	Invalidate();
}

void CPrintLayoutView::OnUpdateObjectNoFill(CCmdUI* pCmdUI)
{
	if (m_selection.GetCount() == 1)
	{
		pCmdUI->Enable(m_selection.GetHead()->CanChangeFillColor());
		pCmdUI->SetCheck(!m_selection.GetHead()->IsEnableFill());
	}
	else
	{
		OnUpdateSelection(pCmdUI);
	}
}

void CPrintLayoutView::OnObjectLineColor()
{
	CColorDialog dlg;
	if (dlg.DoModal() != IDOK)
		return;

	COLORREF color = dlg.GetColor();

	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		pObj->SetLineColor(color);
	}
}
void CPrintLayoutView::PreviewLineColor(COLORREF color)
{
	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		if (pObj->CanChangeLineColor())
		{
			pObj->EnableLine(TRUE);
			pObj->SetLineColor(color, TRUE /* Preview */);
		}
	}
}

void CPrintLayoutView::OnUpdateObjectLineColor(CCmdUI* pCmdUI)
{
	if (m_selection.GetCount() == 1)
	{
		pCmdUI->Enable(m_selection.GetHead()->CanChangeLineColor());
	}
	else
	{
		OnUpdateSelection(pCmdUI);
	}
}

void CPrintLayoutView::OnObjectNoLine()
{
	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		if (pObj->CanChangeLineColor())
		{
			pObj->EnableLine(FALSE);
		}
	}

//	((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);

	Invalidate();

	ResetPreviewState();
}

void CPrintLayoutView::OnUpdateObjectNoLine(CCmdUI* pCmdUI)
{
	if (m_selection.GetCount() == 1)
	{
		pCmdUI->Enable(m_selection.GetHead()->CanChangeLineColor());
		pCmdUI->SetCheck(!m_selection.GetHead()->IsEnableLine());
	}
	else
	{
		OnUpdateSelection(pCmdUI);
	}
}

void CPrintLayoutView::PreviewLineWeight(int weight)
{
	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		if (pObj->CanChangeLineWeight())
		{
			pObj->EnableLine(weight > 0);
			pObj->SetLineWeight(weight);
		}
	}
}

void CPrintLayoutView::OnObjectLineWeight(UINT nID)
{
	int weight = -1;
	if (nID == ID_OBJECT_LINEWEIGHT)
	{
		weight = ((CMainFrame*)AfxGetMainWnd())->GetWeightFromLineWeight(ID_OBJECT_LINEWEIGHT);
	}
	else if (nID == ID_OBJECT_LINEWEIGHT_MORE)
	{
		CLineWeightDlg dlg(AfxGetMainWnd());

		if (m_selection.GetCount() == 1)
		{
			dlg.m_penSize = m_selection.GetHead()->IsEnableLine() ? m_selection.GetHead()->GetLineWeight() : 0;
		}

		if (dlg.DoModal() == IDOK)
		{
			weight = dlg.m_penSize;
		}
	}

	if (weight == -1)
	{
		return;
	}

	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		if (pObj->CanChangeLineWeight())
		{
			pObj->EnableLine(weight > 0);
			pObj->SetLineWeight(weight);
		}
	}

//	((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);

	Invalidate();

	ResetPreviewState();
}

void CPrintLayoutView::OnUpdateObjectLineWeight(CCmdUI* pCmdUI)
{
	if (m_selection.GetCount() == 1)
	{
		pCmdUI->Enable(m_selection.GetHead()->CanChangeLineWeight());
	}
	else
	{
		OnUpdateSelection(pCmdUI);
	}
}

void CPrintLayoutView::OnObjectProperties()
{
	CDrawObj* pObj = m_selection.GetHead();
	if (pObj != NULL)
	{
		pObj->OnEditProperties();
	}
}

void CPrintLayoutView::OnUpdateObjectProperties(CCmdUI* pCmdUI)
{
	BOOL bEnable = m_selection.GetCount() == 1;

	pCmdUI->Enable(bEnable);
}

void CPrintLayoutView::OnObjectStyles()
{
	CMainFrame::XStyle style;

	if (!((CMainFrame*)AfxGetMainWnd())->GetStyleFromStyles(style))
	{
		return;
	}

	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);

		if (pObj->CanChangeFillColor())
		{
			pObj->EnableFill(style.clrFill != (COLORREF)-1);
			if (style.clrFill != (COLORREF)-1)
			{
				pObj->SetFillColor(style.clrFill, TRUE);
			}
		}
		if (pObj->CanChangeLineColor())
		{
			pObj->EnableLine(style.clrLine != (COLORREF)-1);
			if (style.clrLine != (COLORREF)-1)
			{
				pObj->SetLineColor(style.clrLine, TRUE);
			}
		}
	}

//	((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);

	Invalidate();

	ResetPreviewState();
}

void CPrintLayoutView::PreviewStyle(COLORREF clrFill, COLORREF clrLine)
{
	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);

		if (pObj->CanChangeFillColor())
		{
			pObj->EnableFill(clrFill != (COLORREF)-1);
			if (clrFill != (COLORREF)-1)
			{
				pObj->SetFillColor(clrFill);
			}
		}
		if (pObj->CanChangeLineColor())
		{
			pObj->EnableLine(clrLine != (COLORREF)-1);
			if (clrLine != (COLORREF)-1)
			{
				pObj->SetLineColor(clrLine);
			}
		}
	}
}

void CPrintLayoutView::OnUpdateObjectStyles(CCmdUI* pCmdUI)
{
	if (m_selection.GetCount() == 1)
	{
		pCmdUI->Enable(m_selection.GetHead()->CanChangeFillColor());
	}
	else
	{
		OnUpdateSelection(pCmdUI);
	}
}


void CPrintLayoutView::OnObjectMoveBack()
{
	CPrintLayoutDoc* pDoc = GetDocument();
	CDrawObj* pObj = m_selection.GetHead();
	CDrawObjList* pObjects = pDoc->GetObjects();
	POSITION pos = pObjects->Find(pObj);
	ASSERT(pos != NULL);
	if (pos != pObjects->GetHeadPosition())
	{
		POSITION posPrev = pos;
		pObjects->GetPrev(posPrev);
		pObjects->RemoveAt(pos);
		pObjects->InsertBefore(posPrev, pObj);
		InvalObj(pObj);
	}
}

void CPrintLayoutView::OnObjectMoveForward()
{
	CPrintLayoutDoc* pDoc = GetDocument();
	CDrawObj* pObj = m_selection.GetHead();
	CDrawObjList* pObjects = pDoc->GetObjects();
	POSITION pos = pObjects->Find(pObj);
	ASSERT(pos != NULL);
	if (pos != pObjects->GetTailPosition())
	{
		POSITION posNext = pos;
		pObjects->GetNext(posNext);
		pObjects->RemoveAt(pos);
		pObjects->InsertAfter(posNext, pObj);
		InvalObj(pObj);
	}
}

void CPrintLayoutView::OnObjectMoveToBack()
{
	CPrintLayoutDoc* pDoc = GetDocument();
	CDrawObj* pObj = m_selection.GetHead();
	CDrawObjList* pObjects = pDoc->GetObjects();
	POSITION pos = pObjects->Find(pObj);
	ASSERT(pos != NULL);
	pObjects->RemoveAt(pos);
	pObjects->AddHead(pObj);
	InvalObj(pObj);
}

void CPrintLayoutView::OnObjectMoveToFront()
{
	CPrintLayoutDoc* pDoc = GetDocument();
	CDrawObj* pObj = m_selection.GetHead();
	CDrawObjList* pObjects = pDoc->GetObjects();
	POSITION pos = pObjects->Find(pObj);
	ASSERT(pos != NULL);
	pObjects->RemoveAt(pos);
	pObjects->AddTail(pObj);
	InvalObj(pObj);
}


void CPrintLayoutView::OnUpdateSelection(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(!m_selection.IsEmpty());
}


void CPrintLayoutView::OnEditCopy()
{
	ASSERT_VALID(this);
	ASSERT(m_tpLOUT != NULL);

	// Create a shared file and associate a CArchive with it
	CSharedFile file;
	CArchive ar(&file, CArchive::store);

	// Serialize selected objects to the archive
	m_selection.Serialize(ar);
	ar.Close();
}

void CPrintLayoutView::OnUpdateEditCopy(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(!m_selection.IsEmpty());
}

void CPrintLayoutView::OnEditCut()
{
	OnEditCopy();
	OnEditClear();
}

void CPrintLayoutView::OnUpdateEditCut(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(!m_selection.IsEmpty());
}

void CPrintLayoutView::OnEditPaste()
{
	COleDataObject dataObject;
	dataObject.AttachClipboard();

	// invalidate current selection since it will be deselected
	OnUpdate(NULL, HINT_UPDATE_SELECTION, NULL);
	m_selection.RemoveAll();
	//((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);

	if (dataObject.IsDataAvailable(m_tpLOUT))
	{
		PasteNative(dataObject);

		// now add all items in m_selection to document
		POSITION pos = m_selection.GetHeadPosition();
		while (pos != NULL)
			GetDocument()->Add(m_selection.GetNext(pos));
	}
	else
		PasteEmbedded(dataObject, GetInitialPosition().TopLeft());

	GetDocument()->SetModifiedFlag();

	// invalidate new pasted stuff
	GetDocument()->UpdateAllViews(NULL, HINT_UPDATE_SELECTION, &m_selection);

	((CMainFrame*)AfxGetMainWnd())->UpdateContextTab(this);
}

void CPrintLayoutView::OnUpdateEditPaste(CCmdUI* pCmdUI)
{
	// determine if private or standard OLE formats are on the clipboard
	COleDataObject dataObject;
	BOOL bEnable = dataObject.AttachClipboard() &&
		(dataObject.IsDataAvailable(m_tpLOUT) || COleClientItem::CanCreateFromData(&dataObject));

	// enable command based on availability
	pCmdUI->Enable(bEnable);
}

void CPrintLayoutView::OnFilePrint()
{
	CView::OnFilePrint();
	GetDocument()->ComputePageSize();
}

void CPrintLayoutView::OnFilePrintPreview()
{

	AFXPrintPreview(this);
}

void CPrintLayoutView::OnViewShowObjects()
{
	GetDocument()->UpdateAllViews(NULL, HINT_UPDATE_OLE_ITEMS, NULL);
}

void CPrintLayoutView::OnUpdateViewShowObjects(CCmdUI* pCmdUI)
{
}


/////////////////////////////////////////////////////////////////////////////
// CDrawView diagnostics

#ifdef _DEBUG
void CPrintLayoutView::AssertValid() const
{
	CView::AssertValid();
}

void CPrintLayoutView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// new
// support for drag/drop

int CPrintLayoutView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// register drop target
	if (m_dropTarget.Register(this))
		return 0;
	else
		return -1;
}

BOOL CPrintLayoutView::GetObjectInfo(COleDataObject* pDataObject, CSize* pSize, CSize* pOffset)
{
	ENSURE(pSize != NULL);

	// get object descriptor data
	HGLOBAL hObjDesc = pDataObject->GetGlobalData(m_cfObjectDescriptor);
	if (hObjDesc == NULL)
	{
		if (pOffset != NULL)
			*pOffset = CSize(0, 0); // fill in defaults instead
		*pSize = CSize(0, 0);
		return FALSE;
	}
	ASSERT(hObjDesc != NULL);

	// otherwise, got CF_OBJECTDESCRIPTOR ok.  Lock it down and extract size.
	LPOBJECTDESCRIPTOR pObjDesc = (LPOBJECTDESCRIPTOR)GlobalLock(hObjDesc);
	ENSURE(pObjDesc != NULL);
	pSize->cx = (int)pObjDesc->sizel.cx;
	pSize->cy = (int)pObjDesc->sizel.cy;
	if (pOffset != NULL)
	{
		pOffset->cx = (int)pObjDesc->pointl.x;
		pOffset->cy = (int)pObjDesc->pointl.y;
	}
	GlobalUnlock(hObjDesc);
	GlobalFree(hObjDesc);

	// successfully retrieved pSize & pOffset info
	return TRUE;
}

DROPEFFECT CPrintLayoutView::OnDragEnter(COleDataObject* pDataObject, DWORD grfKeyState, CPoint point)
{
	ASSERT(m_prevDropEffect == DROPEFFECT_NONE);
	m_bDragDataAcceptable = FALSE;
	if (!COleClientItem::CanCreateFromData(pDataObject))
		return DROPEFFECT_NONE;

	m_bDragDataAcceptable = TRUE;
	GetObjectInfo(pDataObject, &m_dragSize, &m_dragOffset);
	CClientDC dc(NULL);
	dc.HIMETRICtoDP(&m_dragSize);
	dc.HIMETRICtoDP(&m_dragOffset);

	return OnDragOver(pDataObject, grfKeyState, point);
}

DROPEFFECT CPrintLayoutView::OnDragOver(COleDataObject*, DWORD grfKeyState, CPoint point)
{
	if (m_bDragDataAcceptable == FALSE)
		return DROPEFFECT_NONE;

	point -= m_dragOffset;  // adjust target rect by original cursor offset

	// check for point outside logical area -- i.e. in hatched region
	// GetTotalSize() returns the size passed to SetScrollSizes
	CRect rectScroll(CPoint(0, 0), GetTotalSize());

	CRect rectItem(point, m_dragSize);
	rectItem.OffsetRect(GetDeviceScrollPosition());

	DROPEFFECT de = DROPEFFECT_NONE;
	CRect rectTemp;
	if (rectTemp.IntersectRect(rectScroll, rectItem))
	{
		// check for force link
		if ((grfKeyState &(MK_CONTROL | MK_SHIFT)) == (MK_CONTROL | MK_SHIFT))
			de = DROPEFFECT_NONE; // DRAWCLI isn't a linking container
		// check for force copy
		else if ((grfKeyState & MK_CONTROL) == MK_CONTROL)
			de = DROPEFFECT_COPY;
		// check for force move
		else if ((grfKeyState & MK_ALT) == MK_ALT)
			de = DROPEFFECT_MOVE;
		// default -- recommended action is move
		else
			de = DROPEFFECT_MOVE;
	}

	if (point == m_dragPoint)
		return de;

	// otherwise, cursor has moved -- need to update the drag feedback
	CClientDC dc(this);
	if (m_prevDropEffect != DROPEFFECT_NONE)
	{
		// erase previous focus rect
		dc.DrawFocusRect(CRect(m_dragPoint, m_dragSize));
	}
	m_prevDropEffect = de;
	if (m_prevDropEffect != DROPEFFECT_NONE)
	{
		m_dragPoint = point;
		dc.DrawFocusRect(CRect(point, m_dragSize));
	}
	return de;

}

BOOL CPrintLayoutView::OnDrop(COleDataObject* pDataObject, DROPEFFECT /*dropEffect*/, CPoint point)
{
	ASSERT_VALID(this);

	// clean up focus rect
	OnDragLeave();

	// offset point as appropriate for dragging
	GetObjectInfo(pDataObject, &m_dragSize, &m_dragOffset);
	CClientDC dc(NULL);
	dc.HIMETRICtoDP(&m_dragSize);
	dc.HIMETRICtoDP(&m_dragOffset);
	point -= m_dragOffset;

	// invalidate current selection since it will be deselected
	OnUpdate(NULL, HINT_UPDATE_SELECTION, NULL);
	m_selection.RemoveAll();
	//	((CMainFrame*)AfxGetMainWnd())->UpdateUI(this);

	if (m_bDragDataAcceptable)
		PasteEmbedded(*pDataObject, point);

	// update the document and views
	GetDocument()->SetModifiedFlag();
	GetDocument()->UpdateAllViews(NULL, 0, NULL);      // including this view
	
	return TRUE;
}

void CPrintLayoutView::OnDragLeave()
{
	CClientDC dc(this);
	if (m_prevDropEffect != DROPEFFECT_NONE)
	{
		dc.DrawFocusRect(CRect(m_dragPoint, m_dragSize)); // erase previous focus rect
		m_prevDropEffect = DROPEFFECT_NONE;
	}
}

void CPrintLayoutView::OnContextMenu(CWnd* /*pWnd*/, CPoint point)
{
	if (GetDocument()->IsSearchAndOrganizeHandler())
	{
		return;
	}

	// make sure window is active
	GetParentFrame()->ActivateFrame();

	CPoint local = point;
	ScreenToClient(&local);
	ClientToDoc(local);

	CDrawObj* pObj;
	pObj = GetDocument()->ObjectAt(local);
	if (pObj != NULL)
	{
		if (!IsSelected(pObj))
			Select(pObj, FALSE);          // reselect item if appropriate
		UpdateWindow();

		CMenu menu;
		if (menu.LoadMenu(ID_POPUP_MENU))
		{
			CMenu* pPopup = menu.GetSubMenu(0);
			ENSURE(pPopup != NULL);

			CMFCPopupMenu* pPopupMenu = new CMFCPopupMenu;
			pPopupMenu->SetAutoDestroy(FALSE);
			pPopupMenu->Create(this, point.x, point.y, pPopup->GetSafeHmenu());
		}
	}
}

void CPrintLayoutView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	//	if (pInfo->m_bPreview == FALSE)
	//		((CPrintLayoutDoc*)GetDocument())->m_pSummInfo->RecordPrintDate();
	OnDraw(pDC);
}


class CDrawObjFriend : public CDrawObj
{
	friend struct CPrintLayoutView::XPreviewStateItem;
};

void CPrintLayoutView::XPreviewStateItem::Store(const CDrawObj& rObj)
{
	const CDrawObjFriend* pMyObj = (CDrawObjFriend*)(&rObj);

	m_bPen = pMyObj->m_bPen;
	memcpy(&m_logpen, &pMyObj->m_logpen, sizeof(LOGPEN));
	m_bBrush = pMyObj->m_bBrush;
	memcpy(&m_logbrush, &pMyObj->m_logbrush, sizeof(LOGBRUSH));
}

void CPrintLayoutView::XPreviewStateItem::Restore(CDrawObj& rObj) const
{
	CDrawObjFriend* pMyObj = (CDrawObjFriend*)(&rObj);

	pMyObj->m_bPen = m_bPen;
	memcpy(&pMyObj->m_logpen, &m_logpen, sizeof(LOGPEN));
	pMyObj->m_bBrush = m_bBrush;
	memcpy(&pMyObj->m_logbrush, &m_logbrush, sizeof(LOGBRUSH));
}

void CPrintLayoutView::StorePreviewState()
{
	if (m_PreviewState.GetSize() > 0)
	{
		return;
	}

	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		if (pObj != NULL)
		{
			m_PreviewState.Add(new XPreviewStateItem(*pObj));
		}
	}
}

void CPrintLayoutView::RestorePreviewState(BOOL bReset)
{
	if (m_PreviewState.GetSize() == 0)
	{
		return;
	}

	int index = 0;

	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		if (pObj != NULL)
		{
			m_PreviewState[index]->Restore(*pObj);
		}

		index++;
	}

	if (bReset)
	{
		ResetPreviewState();
	}

	Invalidate();
}

void CPrintLayoutView::ResetPreviewState()
{
	if (m_PreviewState.GetSize() == 0)
	{
		return;
	}

	for (int i = 0; i < m_PreviewState.GetSize(); i++)
	{
		delete m_PreviewState[i];
	}

	m_PreviewState.RemoveAll();
}
/*---------------------------------------------------------------------------
   FUNCTION: OnViewZoomin
   PURPOSE : User pressed the ZOOM IN toolbutton or menu
---------------------------------------------------------------------------*/
void CPrintLayoutView::OnViewZoomin()
{
	// Toggle zoomin mode
} // OnViewZoomin

/*---------------------------------------------------------------------------
   FUNCTION: OnViewZoomout
   PURPOSE : User pressed the ZOOM OUT toolbutton or menu
---------------------------------------------------------------------------*/
void CPrintLayoutView::OnViewZoomout()
{
} // OnViewZoomout

/*---------------------------------------------------------------------------
   FUNCTION: OnViewZoomfull
   PURPOSE : User pressed the ZOOM FULL toolbutton or menu
---------------------------------------------------------------------------*/
void CPrintLayoutView::OnViewZoomfull()
{
} // OnViewZoomfull
void CPrintLayoutView::OnViewPan()
{
}


void CPrintLayoutView::OnUpdateViewPan(CCmdUI *pCmdUI)
{
}

/*---------------------------------------------------------------------------
   FUNCTION: OnUpdateViewZoomin
   PURPOSE : Tell MFC whether to depress the button or check the menu
---------------------------------------------------------------------------*/
void CPrintLayoutView::OnUpdateViewZoomin(CCmdUI* pCmdUI)
{
} // OnUpdateViewZoomin

/*---------------------------------------------------------------------------
   FUNCTION: OnUpdateViewZoomout
   PURPOSE : Tell MFC whether to depress the button or check the menu
---------------------------------------------------------------------------*/
void CPrintLayoutView::OnUpdateViewZoomout(CCmdUI* pCmdUI)
{
} // OnUpdateViewZoomout

void CPrintLayoutView::OnUpdateAddMap(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}
void CPrintLayoutView::ResizeFrame()
{
	CMDIChildWnd* pChild = static_cast<CMDIChildWnd*>(GetParent());
	int nWidth = m_nBaseWidth * m_nZoom + 2 * (::GetSystemMetrics(SM_CXSIZEFRAME) + ::GetSystemMetrics(SM_CXEDGE));
	int nHeight = m_nBaseHeight * m_nZoom + 2 * (::GetSystemMetrics(SM_CYSIZEFRAME) + ::GetSystemMetrics(SM_CYEDGE))
		+ ::GetSystemMetrics(SM_CYCAPTION);
	if (m_bLegend)
		nWidth += LEGEND_WIDTH;

	WINDOWPLACEMENT wp;
	pChild->GetWindowPlacement(&wp);
	pChild->MoveWindow(wp.rcNormalPosition.left, wp.rcNormalPosition.top, nWidth, nHeight);
}

void CPrintLayoutView::DrawValues(CDC* pDC)
{
	/*

	CDrawDoc* pDoc = GetDocument();
	vector<Point3D>& input = const_cast<vector<Point3D>&>(pDoc->m_ir.Get3DPoints());

	CBrush br;
	br.CreateSolidBrush(RGB(0, 0, 0));
	CBrush* pOld;
	pOld = pDC->SelectObject(&br);
	CString thickness;
	pDC->SetBkMode(TRANSPARENT);
	for (int i = 0; i < (int)input.size(); i++) {
		int x1 = (int)(m_nZoom*(input[i].x + m_nBaseWidth / 2 - 1));
		int y1 = (int)(m_nZoom*(0.5 * m_nBaseHeight - input[i].y + 1));
		int x2 = (int)(m_nZoom*(input[i].x + m_nBaseWidth / 2 + 1));
		int y2 = (int)(m_nZoom*(0.5 * m_nBaseHeight - input[i].y - 1));
		pDC->Ellipse(x1, y1, x2, y2);
		thickness.Format(_T("%4.2f"), input[i].z);
		pDC->TextOut(x1 - 20, y1 + 4, thickness);
	}
	pDC->SelectObject(pOld);
*/
}

void CPrintLayoutView::DrawLegend(CDC* pDC)
{
	const int RECT_HEIGHT = 18;
	const int RECT_WIDTH = 40;

	int x1 = m_nZoom * m_nBaseWidth + 10;
	pDC->Rectangle(x1, 16, x1 + 164, (m_nNumOfLevels + 1)*(RECT_HEIGHT + 2));
	CString thickness;
	float  interval = (m_dThickMax - m_dThickMin) / m_nNumOfLevels;
	for (int i = 0; i < m_nNumOfLevels; i++) {
		CBrush br;
		br.CreateSolidBrush(Colors[i]);
		pDC->SelectObject(&br);
		pDC->Rectangle(x1 + 3, 20 + i * 20, x1 + RECT_WIDTH, 30 + i * 20);
		thickness.Format(_T("%4.2f - %4.2f"), m_dThickMin + (i*interval), m_dThickMin + ((i + 1)*interval));
		pDC->TextOut(x1 + RECT_WIDTH + 4, 20 + i * 20, thickness);
	}
}

void CPrintLayoutView::OnShowvalues()
{
	// TODO: Add your command handler code here
	m_bValues = !m_bValues;
	Invalidate();
}

void CPrintLayoutView::OnShowlegend()
{
	// TODO: Add your command handler code here
	m_bLegend = !m_bLegend;
	Invalidate();
	ResizeFrame();
}

void CPrintLayoutView::OnUpdateShowvalues(CCmdUI* pCmdUI)
{
	// TODO: Add your command update UI handler code here
	pCmdUI->SetCheck(m_bValues);
}

void CPrintLayoutView::OnUpdateShowlegend(CCmdUI* pCmdUI)
{
	// TODO: Add your command update UI handler code here
	pCmdUI->SetCheck(m_bLegend);
}

void CPrintLayoutView::OnFileSave()
{
	// TODO: Add your command handler code here
	CWaitCursor wait;

	CClientDC scrDC(this);
	CDC memDC;           // screen DC and memory DC
	CBitmap bitmap;
	CBitmap* pOldBitmap;  // handles to deice-dependent bitmaps

	CRect rect;
	GetClientRect(&rect);

	memDC.CreateCompatibleDC(&scrDC);
	bitmap.CreateCompatibleBitmap(&scrDC, rect.Width(), rect.Height());

	pOldBitmap = memDC.SelectObject(&bitmap);// select new bitmap into memory DC

	memDC.BitBlt(0, 0, rect.Width(), rect.Height(), &scrDC, 0, 0, SRCCOPY);

	TCHAR szFilters[] = _T("bmp files (*.bmp)|*.bmp|All files (*.*)|*.*||");
	CFileDialog dlg(FALSE, _T("bmp"), _T("*.bmp"), OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		szFilters);

	CString filename;
	if (dlg.DoModal() == IDOK)
		filename = dlg.GetPathName();
	else
		return;

	//CDib dib;
	CImage dib;
	try {
		dib.Attach(bitmap);
	//	dib.Create(&bitmap);
		dib.Save(filename);
	}
	catch (CException& e) {

		//AfxMessageBox((LPCTSTR)e.GetErrorMessage(s));
	}

	memDC.SelectObject(pOldBitmap);
	memDC.DeleteDC();

	CPrintLayoutDoc* pDoc = GetDocument();
	pDoc->SetTitle(dlg.GetFileName());
}

LRESULT CPrintLayoutView::OnMapImagePrint(WPARAM wParam, LPARAM lParam)
{
	//	LPBITMAP lpBm = (LPBITMAP)(LPARAM)lParam;
	//	CBitmap* bitmap = new CBitmap();
	//	bitmap->CreateBitmapIndirect(lpBm);

//	m_pImage = new CDib();
//	m_pImage = new CImage();
	//	m_pImage->Create(bitmap);
	//	m_pImage->Create(500, 500, NULL );

	double *box = (double*)(WPARAM)wParam;
	//	char *str = (char*)(LPARAM)lParam;
	//	CString myFileName(str);

//	m_pImage->Load(CString("myTempBitmapFile.bmp"));

	double left, right, top, bottom, imsize;
	long width;

	left = box[0];
	right = box[1];
	top = box[2];
	bottom = box[3];
	width = (long)box[4];
	imsize = box[5];
	SendMessage(ID_SHOWVALUES);
	//m_bImageReady = true;
	return (LRESULT)0;

}

void CPrintLayoutView::OnUpdateMapImagePrint(CCmdUI* pCmdUI)
{

}

void CPrintLayoutView::OnButton2()
{
	// TODO: Add your command handler code here
}


