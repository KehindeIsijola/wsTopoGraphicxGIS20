// RegFrame.cpp : implementation file
//

#include "stdafx.h"
#include "Register.h"
#include "RegFrame.h"
#include "resource.h"
#include "..\tpms\toolbars.h"
#include "..\tpms\toolbarinfo.h"

#define IDW_REGTYPE  AFX_IDW_CONTROLBAR_FIRST + 41
int CRegFrame::m_nDefCmdShow = SW_SHOWMAXIMIZED;
int CRegFrame::m_nDefCmdShowOld = SW_SHOWMAXIMIZED;

// CRegFrame

IMPLEMENT_DYNCREATE(CRegFrame, CMDIChildWndEx)

CRegFrame::CRegFrame()
{
}

CRegFrame::~CRegFrame()
{
}

BOOL CRegFrame::OnCreateClient(LPCREATESTRUCT /*lpcs*/, CCreateContext* pContext)
{
	return m_wndSplitter.Create(this,
		2, 2,       // TODO: adjust the number of rows, columns
		CSize(10, 10),  // TODO: adjust the minimum pane size
		pContext);
}

BEGIN_MESSAGE_MAP(CRegFrame, CMDIChildWndEx)
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CRegFrame message handlers

int CRegFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIChildWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;

//	if (!CreateToolBar())
	//	return -1;

	return 0;
}

void CRegFrame::OnSize(UINT nType, int cx, int cy)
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

BOOL CRegFrame::CreateToolBar()
{
	DWORD dwStyle = WS_BORDER | WS_VISIBLE | WS_CHILD | CBRS_TOP | CCS_ADJUSTABLE
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC;
	CRect rcBorders(0, 0, 0, 0);

//register toolbars
	if (!m_RegToolBar.CreateEx(this, TBSTYLE_FLAT, dwStyle, rcBorders, IDW_REGTYPE) ||
		!m_RegToolBar.LoadToolBar(IDR_REGISTERTYPE) )
	{
		TRACE0("Failed to create register toolbar\n");
		return FALSE;      // fail to create
	}

	m_RegToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_RegToolBar);

/*
	CToolbarsInfo ti;
	m_RegToolBar.SetWindowText(_T("Register Toolbar"));
	ti.SetToolsInfo(_T("Register Toolbar"), FALSE, IDW_REGTYPE);
	CToolbars::m_toolsinfo.Add(ti);
*/
	return TRUE;
}

void CRegFrame::ActivateFrame(int nCmdShow)
{
	if (nCmdShow == -1)
		nCmdShow = m_nDefCmdShow;   // use our default
	CMDIChildWndEx::ActivateFrame(nCmdShow);
}
