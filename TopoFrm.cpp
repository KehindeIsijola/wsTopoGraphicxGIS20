
// ChildFrm.cpp : implementation of the CChildFrame class
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "UserDefines.h"
#include "MainFrm.h"

#include "TopoFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#define WM_USER_LOADRIBBON (WM_USER + 51)

// CTopoFrame

IMPLEMENT_DYNCREATE(CTopoFrame, CMDIChildWndEx)

BEGIN_MESSAGE_MAP(CTopoFrame, CMDIChildWndEx)
	ON_WM_CREATE()
	ON_WM_MDIACTIVATE()
	ON_WM_CHILDACTIVATE()
END_MESSAGE_MAP()

// CChildFrame construction/destruction

CTopoFrame::CTopoFrame()
{
	// TODO: add member initialization code here
}

CTopoFrame::~CTopoFrame()
{

}


BOOL CTopoFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying the CREATESTRUCT cs
	if( !CMDIChildWndEx::PreCreateWindow(cs) )
		return FALSE;

	return TRUE;
}

// CTopoFrame diagnostics

#ifdef _DEBUG
void CTopoFrame::AssertValid() const
{
	CMDIChildWndEx::AssertValid();
}

void CTopoFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWndEx::Dump(dc);
}
#endif //_DEBUG

// CTopoFrame message handlers
BOOL CTopoFrame::OnCreateClient(LPCREATESTRUCT /*lpcs*/, CCreateContext* pContext)
{
	return m_wndSplitter.Create(this,
		2, 2,			// TODO: adjust the number of rows, columns
		CSize(10, 10),	// TODO: adjust the minimum pane size
		pContext);
}

int CTopoFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIChildWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;
/*
	BOOL bNameValid;
	// TODO:  Add your specialized creation code here
	if (!m_wndZoomBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndZoomBar.LoadToolBar(IDR_ZOOM_TOOLBAR))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	CString strZoomBarName;
	bNameValid = strZoomBarName.LoadString(IDS_ZOOM_TOOLBAR);
	ASSERT(bNameValid);
	m_wndZoomBar.SetWindowText(strZoomBarName);
	m_wndZoomBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockPane(&m_wndZoomBar);
*/
//	(CMainFrame*)AfxGetMainWnd()->SendMessage(WM_USER_OPEN_MAPPANES, WPARAM(1), LPARAM(0));
// Create map panel view:
//	if (!m_wndMapPanel.Create(_T("Map Panel"), (CMainFrame*)AfxGetMainWnd()/*this*/, CRect(0, 0, 200, 200), TRUE, ID_PANEL_MAPPREVIEW, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI | CBRS_SIZE_DYNAMIC))
//	{
//		TRACE0("Failed to create Map Panel\n");
//		return FALSE; // fail to create
//	}
//	// Create map legend view:
//	if (!m_wndLegendView.Create(_T("Map Legend"), (CMainFrame*)AfxGetMainWnd()/*this*/, CRect(0, 0, 200, 200), TRUE, ID_PANEL_LEGEND, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI | CBRS_SIZE_DYNAMIC))
//	{
//		TRACE0("Failed to create Map Legend\n");
//		return FALSE;      // fail to create
//	}

/*	// TODO: Delete these five lines if you don't want the toolbar and menubar to be dockable
	m_wndLegendView.EnableDocking (CBRS_ALIGN_ANY);
	m_wndMapPanel.EnableDocking (CBRS_ALIGN_ANY);
	DockPane(&m_wndLegendView);
	DockPane(&m_wndMapPanel);

	EnableDocking(CBRS_ALIGN_ANY);


		// enable Visual Studio 2005 style docking window behavior
	CDockingManager::SetDockingMode(DT_SMART);
	// enable Visual Studio 2005 style docking window auto-hide behavior
	EnableAutoHidePanes(CBRS_ALIGN_ANY);

	// Navigation pane will be created at left, so temporary disable docking at the left side:
	EnableDocking(CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM | CBRS_ALIGN_RIGHT);
	EnableDocking(CBRS_ALIGN_LEFT);
	EnableAutoHidePanes(CBRS_ALIGN_RIGHT);
	*/

	return 0;
}

void CTopoFrame::OnSize(UINT nType, int cx, int cy)
{
	CMDIChildWndEx::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here
//	RECT rc;
//	m_wndStatusBar.GetItemRect(1, &rc);

	// Reposition the progress control correctly!
//	m_wndProgress.SetWindowPos(&wndTop, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, 0); 
}

void CTopoFrame::OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd)
{
	CMDIChildWndEx::OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd);

	// TODO: Add your message handler code here
}
void CTopoFrame::OnChildActivate()
{
	CMDIChildWndEx::OnChildActivate();
	// TODO: Add your message handler code here
}
