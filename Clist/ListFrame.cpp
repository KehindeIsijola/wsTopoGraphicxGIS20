// mainfrm.cpp : implementation of the CListFrame class
//


#include "stdafx.h"
#include "listframe.h"
#include "resource.h"
#include "..\tpms\toolbars.h"
#include "..\tpms\toolbarinfo.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define IDW_LISTTYPE  AFX_IDW_CONTROLBAR_FIRST + 37
#define IDW_PROCESS  AFX_IDW_CONTROLBAR_FIRST + 38
int CListFrame::m_nDefCmdShow = SW_SHOWMAXIMIZED;
int CListFrame::m_nDefCmdShowOld = SW_SHOWMAXIMIZED;


/////////////////////////////////////////////////////////////////////////////
// CListFrame


IMPLEMENT_DYNCREATE(CListFrame, CMDIChildWndEx)

BEGIN_MESSAGE_MAP(CListFrame, CMDIChildWndEx)
	//{{AFX_MSG_MAP(CListFrame)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
	ON_WM_SIZE()
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CListFrame construction/destruction

CListFrame::CListFrame()
{
}

CListFrame::~CListFrame()
{
}

int CListFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIChildWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;
/*	if (!m_wndMenuBar.Create(this))
	{
		TRACE0("Failed to create menubar\n");
		return -1;      // fail to create
	}

	m_wndMenuBar.SetPaneStyle(m_wndMenuBar.GetPaneStyle() | CBRS_SIZE_DYNAMIC | CBRS_TOOLTIPS | CBRS_FLYBY);
	m_wndMenuBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockPane(&m_wndMenuBar);
	*/
	if (!CreateToolBar())
		return -1;


	return 0;
}

void CListFrame::ActivateFrame(int nCmdShow)
{
	if (nCmdShow == -1)
		nCmdShow = m_nDefCmdShow;   // use our default
	CMDIChildWndEx::ActivateFrame(nCmdShow);
}


/////////////////////////////////////////////////////////////////////////////
// CListFrame diagnostics

#ifdef _DEBUG
void CListFrame::AssertValid() const
{
	CMDIChildWndEx::AssertValid();
}

void CListFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWndEx::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CListFrame message handlers

BOOL CListFrame::CreateToolBar()
{
	DWORD dwStyle = WS_BORDER | WS_VISIBLE | WS_CHILD | CBRS_TOP | CCS_ADJUSTABLE
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC;
	CRect rcBorders(0, 0, 0, 0);

//list toolbars
	if (!m_listToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
//	if (!m_listToolBar.CreateEx(this, TBSTYLE_FLAT, dwStyle, rcBorders, IDW_LISTTYPE) ||
		!m_listToolBar.LoadToolBar(IDR_LISTTYPE) )
	{
		TRACE0("Failed to create list toolbar\n");
		return FALSE;      // fail to create
	}

	EnableDocking(CBRS_ALIGN_ANY);
	m_listToolBar.EnableDocking(CBRS_ALIGN_ANY);
	DockPane(&m_listToolBar);
	m_listToolBar.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, _T("Customize..."));

//process toolbars
	if (!m_ProcessToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
//	if (!m_ProcessToolBar.CreateEx(this, TBSTYLE_FLAT, dwStyle, rcBorders, IDW_PROCESS) ||
		!m_ProcessToolBar.LoadToolBar(IDR_PROCESS) )
	{
		TRACE0("Failed to create PROCESS toolbar\n");
		return FALSE;      // fail to create
	}
	EnableDocking(CBRS_ALIGN_ANY);
	m_ProcessToolBar.EnableDocking(CBRS_ALIGN_ANY);
	DockPane(&m_ProcessToolBar);
	m_ProcessToolBar.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, _T("Customize..."));

		// enable Visual Studio 2005 style docking window behavior
	CDockingManager::SetDockingMode(DT_SMART);
	// enable Visual Studio 2005 style docking window auto-hide behavior
	EnableAutoHidePanes(CBRS_ALIGN_ANY);

//	BOOL bNameValid;

//	CString strToolBarName;
//	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_STANDARD);
//	ASSERT(bNameValid);
	m_ProcessToolBar.SetWindowText(_T("Processes Toolbar"));

	m_listToolBar.SetWindowText(_T("List Toolbar"));

//	CToolbarsInfo ti;
//	m_ProcessToolBar.SetWindowText(_T("Processes Toolbar"));
//	ti.SetToolsInfo(_T("Processes Toolbar"), FALSE, IDW_PROCESS);
//	CToolbars::m_toolsinfo.Add(ti);

//	m_listToolBar.SetWindowText(_T("List Toolbar"));
//	ti.SetToolsInfo(_T("List Toolbar"), FALSE, IDW_LISTTYPE);
//	CToolbars::m_toolsinfo.Add(ti);

	return TRUE;
}


void CListFrame::OnSize(UINT nType, int cx, int cy)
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



BOOL CListFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	// TODO: Add your specialized code here and/or call the base class
	return m_wndSplitter.Create(this,
		2, 2,       // TODO: adjust the number of rows, columns
		CSize(20, 20),  // TODO: adjust the minimum pane size
		pContext);

}


