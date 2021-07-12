
#include "stdafx.h"
#include "mainfrm.h"
#include "MapPanel.h"
#include "UserDefines.h"
#include "TopoGraphicxGISView.h"
#include "TopoGraphicxGIS.h"
#include "tpms\point3d.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif
class CTopoGraphicxGISView;
using namespace _MapWinGIS;
/////////////////////////////////////////////////////////////////////////////
// CMapPanel
CMapPanel::CMapPanel()
{
}

CMapPanel::~CMapPanel()
{
}

BEGIN_MESSAGE_MAP(CMapPanel, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_CONTEXTMENU()
	ON_WM_PAINT()
	ON_WM_SETFOCUS()
 //   ON_WM_LBUTTONDOWN()
	ON_COMMAND(ID_ZOOM_IN, &CMapPanel::OnZoomIn)
	ON_COMMAND(ID_ZOOM_OUT, &CMapPanel::OnZoomOut)
	ON_COMMAND(ID_ZOOM_PAN, &CMapPanel::OnZoomPan)
	ON_COMMAND(ID_ZOOM_ARROW, &CMapPanel::OnZoomNone)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////

int CMapPanel::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectClient(0, 0, lpCreateStruct->cx, lpCreateStruct->cy / 2);

	// Create map pane:
	const DWORD dwStyle = LBS_NOTIFY | WS_CHILD | WS_VISIBLE | WS_HSCROLL | WS_VSCROLL;
    if (!m_Panelmap.Create(_T(""), dwStyle, rectClient, this, IDC_MAP3))
	{
		TRACE0("Failed to create output window\n");
		return -1;      // fail to create
	}
	m_Panelmap.Put_SendMouseDown((VARIANT_BOOL)TRUE);
//	m_Panelmap.Put_SendMouseUp((VARIANT_BOOL)TRUE);
//	m_Panelmap.put_TrapRMouseDown(TRUE);
	m_wndToolBar.Create(this, AFX_DEFAULT_TOOLBAR_STYLE, IDR_MAPPREVIEW);
	m_wndToolBar.LoadToolBar(IDR_MAPPREVIEW, 0, 0, TRUE /* Is locked */);
	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() | CBRS_TOOLTIPS | CBRS_FLYBY);
	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() & ~(CBRS_GRIPPER | CBRS_SIZE_DYNAMIC | CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM | CBRS_BORDER_LEFT | CBRS_BORDER_RIGHT));
	m_wndToolBar.SetOwner(this);
	// All commands will be routed via this control , not via the parent frame:
	m_wndToolBar.SetRouteCommandsViaFrame(FALSE);
    ShowScrollBar(SB_BOTH);
	/*
		LPDISPATCH extents = m_Panelmap.get_Extents();
		IExtents* box;
		//box.CreateInstance(__uuidof(Tiles));
		extents->QueryInterface(IID_IExtents, (void**)&box);
		int left, right, bottom, top, nv;
		if (box != nullptr)
		{
			left = (int)box->GetxMin();
			right = (int)box->GetxMax();
			top = (int)box->GetyMax();
			bottom = (int)box->GetyMin();
		}
//		box->GetBounds(left, bottom, nv, right, top, nv);
		extents->Release();
		*/
		SetScrollRange(SB_VERT, 0, lpCreateStruct->cy);
		SetScrollRange(SB_HORZ, 0, lpCreateStruct->cx);
	AdjustLayout();

	return 0;
}

void CMapPanel::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);
	AdjustLayout();
}
void CMapPanel::OnContextMenu(CWnd* pWnd, CPoint point)
{
//	if (m_Panelmap.GetCursorMode() == (long)tkCursorMode::cmNone)
//	{
		CDMap* pPanelmap = &m_Panelmap;
		ASSERT_VALID(pPanelmap);

		if (pWnd != pPanelmap)
		{
			CDockablePane::OnContextMenu(pWnd, point);
			return;
		}

		pPanelmap->SetFocus();
		theApp.GetContextMenuManager()->ShowPopupMenu(IDR_MAPPREVIEW, point.x, point.y, this, TRUE);
//	}
}
void CMapPanel::AdjustLayout()
{
	if (GetSafeHwnd() == NULL)
	{
		return;
	}

	CRect rectClient;
	GetClientRect(rectClient);

	int cyTlb = m_wndToolBar.CalcFixedLayout(FALSE, TRUE).cy;

	m_wndToolBar.SetWindowPos(NULL, rectClient.left, rectClient.top, rectClient.Width(), cyTlb, SWP_NOACTIVATE | SWP_NOZORDER);
	m_Panelmap.SetWindowPos(NULL, rectClient.left + 1, rectClient.top + cyTlb + 1, rectClient.Width() - 2, rectClient.Height() - cyTlb - 2, SWP_NOACTIVATE | SWP_NOZORDER);
}
void CMapPanel::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	CRect rectTree;
	m_Panelmap.GetWindowRect(rectTree);
	ScreenToClient(rectTree);

	rectTree.InflateRect(1, 1);
	dc.Draw3dRect(rectTree, ::GetSysColor(COLOR_3DSHADOW), ::GetSysColor(COLOR_3DSHADOW));
}
void CMapPanel::OnSetFocus(CWnd* pOldWnd)
{
	CDockablePane::OnSetFocus(pOldWnd);

}
void CMapPanel::SetMap(long nProjection)
{
	 m_Panelmap.put_Projection(nProjection);
     m_Panelmap.Redraw2(_MapWinGIS::tkRedrawType::RedrawMinimal);

}
void CMapPanel::SetPreviewTileProvider(long nTileProvider)
{
    m_Panelmap.put_Projection((long)_MapWinGIS::tkMapProjection::PROJECTION_GOOGLE_MERCATOR);
    m_Panelmap.SetMapUnits((int)_MapWinGIS::tkUnitsOfMeasure::umDecimalDegrees);
  	m_Panelmap.put_TileProvider(nTileProvider);
    m_Panelmap.Redraw3(_MapWinGIS::tkRedrawType::RedrawAll, TRUE);
}
BOOL CMapPanel::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add your specialized code here and/or call the base class

	return CDockablePane::OnNotify(wParam, lParam, pResult);
}
void CMapPanel::OnLButtonDown(UINT nFlags, CPoint point)
{
    CDockablePane::OnLButtonDown(nFlags, point);
	AfxMessageBox(_T("In OnLButtonDown"));
}

#pragma region MapMouse Events
BEGIN_EVENTSINK_MAP(CMapPanel, CDockablePane)
	ON_EVENT(CMapPanel, IDC_MAP3, 1, CMapPanel::MouseDownMap3, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CMapPanel, IDC_MAP3, 2, CMapPanel::MouseUpMap3, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CMapPanel, IDC_MAP3, 3, CMapPanel::MouseMoveMap3, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
END_EVENTSINK_MAP()

void CMapPanel::MouseDownMap3(short Button, short Shift, long x, long y)
{

	if (m_CursoMode == (long)_MapWinGIS::tkCursorMode::cmNone)
	{

        CPoint3d* p3d = new CPoint3d();
        double Lat, Lon, zz = 0.0;
		m_Panelmap.PixelToDegrees((double)x, (double)y, &Lon, &Lat);
        p3d->xx = Lon;
        p3d->yy = Lat;
        if(theApp.m_pDrawingView)
        {
        theApp.m_pDrawingView->SendMessage(WM_USER_ZOOMTOPOINT, (WPARAM)p3d, (LPARAM)p3d);

        }
	}

}
void CMapPanel::MouseMoveMap3(short Button, short Shift, long x, long y)
	{

	}
void CMapPanel::MouseUpMap3(short Button, short Shift, long x, long y)
{
//	if (m_Panelmap.GetCursorMode() == (long)tkCursorMode::cmNone)
//	{
		if (Button == WM_RBUTTONUP)
		{
			CPoint point;
			point.x = x; point.y = y;
			ClientToScreen(&point);
			OnContextMenu(this, point);
		}
//	}
}
#pragma endregion
void CMapPanel::OnZoomIn()
{
	m_Panelmap.SetCursorMode(_MapWinGIS::tkCursorMode::cmZoomIn);
	m_CursoMode = (long)_MapWinGIS::tkCursorMode::cmZoomIn;
	m_Panelmap.Redraw2(_MapWinGIS::tkRedrawType::RedrawMinimal);
}
void CMapPanel::OnZoomOut()
{
	m_Panelmap.SetCursorMode(_MapWinGIS::tkCursorMode::cmZoomOut);
	m_CursoMode = (long)_MapWinGIS::tkCursorMode::cmZoomOut;
	m_Panelmap.Redraw2(_MapWinGIS::tkRedrawType::RedrawMinimal);

}
void CMapPanel::OnZoomPan()
{
	m_Panelmap.SetCursorMode(_MapWinGIS::tkCursorMode::cmPan);
	m_CursoMode = (long)_MapWinGIS::tkCursorMode::cmPan;
	m_Panelmap.Redraw2(_MapWinGIS::tkRedrawType::RedrawMinimal);
}
void CMapPanel::OnZoomNone()
{
	m_Panelmap.SetCursorMode(_MapWinGIS::tkCursorMode::cmNone);
	m_CursoMode = (long)_MapWinGIS::tkCursorMode::cmNone;
	m_Panelmap.Redraw2(_MapWinGIS::tkRedrawType::RedrawMinimal);
}
