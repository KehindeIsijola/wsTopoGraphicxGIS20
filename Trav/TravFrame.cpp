// TravFrame.cpp : implementation file
//

#include "stdafx.h"
#include "Trav.h"
#include "resource.h"
#include "TravFrame.h"
#include "..\tpms\toolbars.h"
#include "..\tpms\toolbarinfo.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif
int CTravFrame::m_nDefCmdShow = SW_SHOWMAXIMIZED;
int CTravFrame::m_nDefCmdShowOld = SW_SHOWMAXIMIZED;


// CTravFrame

IMPLEMENT_DYNCREATE(CTravFrame, CMDIChildWndEx)

CTravFrame::CTravFrame()
{
}

CTravFrame::~CTravFrame()
{
}

BOOL CTravFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	return m_wndSplitter.Create(this,
		2, 2,       // TODO: adjust the number of rows, columns
		CSize(20, 20),  // TODO: adjust the minimum pane size
		pContext);
}

BEGIN_MESSAGE_MAP(CTravFrame, CMDIChildWndEx)
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CTravFrame message handlers

void CTravFrame::OnSize(UINT nType, int cx, int cy)
{
	CMDIChildWndEx::OnSize(nType, cx, cy);
	if (!IsWindowVisible())
		return;

	switch (nType)
	{
	case SIZE_MAXIMIZED:
		m_nDefCmdShow = SW_SHOWMAXIMIZED;
		break;
	case SIZE_RESTORED:
		m_nDefCmdShow = SW_SHOWNORMAL;
		break;
	}
}

int CTravFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIChildWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here

	return 0;
}

void CTravFrame::ActivateFrame(int nCmdShow)
{
	if (nCmdShow == -1)
		nCmdShow = m_nDefCmdShow;   // use our default
	CMDIChildWndEx::ActivateFrame(nCmdShow);
}

BOOL CTravFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Add your specialized code here and/or call the base class
	int DesktopWidth  = GetSystemMetrics(SM_CXSCREEN);
	int DesktopHeight = GetSystemMetrics(SM_CYSCREEN);

	// Just Make It Small So We Will Not Feel a "Blink"
	CRect MainWindow_Rect(0,0, DesktopWidth, DesktopHeight); // First Opening Screen

	cs.x = (DesktopWidth - MainWindow_Rect.right)/4;
	cs.y = (DesktopHeight - MainWindow_Rect.bottom)/4;

    cs.cx = MainWindow_Rect.right - cs.x/4;
	cs.cy = MainWindow_Rect.bottom - cs.y/4;


	return CMDIChildWndEx::PreCreateWindow(cs);
}
