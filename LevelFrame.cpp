// LevelFrame.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "TopoGraphicxGIS.h"
#include "LevelFrame.h"


// CLevelFrame

IMPLEMENT_DYNCREATE(CLevelFrame, CMDIChildWndEx)
// toolbar buttons - IDs are command buttons
static UINT BASED_CODE buttons[] =
{
	// same order as in the bitmap 'toolbar.bmp'
	ID_FILE_NEW,
	ID_FILE_SAVE,
		ID_SEPARATOR,
	ID_APP_ABOUT
};

static UINT BASED_CODE indicators[] =
{
	ID_PROCESS_STATUS0,
	ID_PROCESS_STATUS1,
	ID_PROCESS_STATUS2,
	ID_PROCESS_STATUS3,
	ID_PROCESS_STATUS4,
	ID_PROCESS_STATUS5,
	ID_PROCESS_STATUS6,
	ID_PROCESS_STATUS7,
	ID_PROCESS_STATUS8,
	ID_PROCESS_STATUS9
};

CLevelFrame::CLevelFrame()
{


}

CLevelFrame::~CLevelFrame()
{
}

BOOL CLevelFrame::OnCreateClient(LPCREATESTRUCT /*lpcs*/, CCreateContext* pContext)
{
	return m_wndSplitter.Create(this,
		2, 2,       // TODO: adjust the number of rows, columns
		CSize(20, 20),  // TODO: adjust the minimum pane size
		pContext);
}

BEGIN_MESSAGE_MAP(CLevelFrame, CMDIChildWndEx)
	ON_WM_CREATE()
END_MESSAGE_MAP()


// CLevelFrame message handlers

int CLevelFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIChildWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	return 0;
}
/////////////////////////////////////////////////////////////////////////////
// CLevelFrame diagnostics

#ifdef _DEBUG
void CLevelFrame::AssertValid() const
{
	CMDIChildWndEx::AssertValid();
}

void CLevelFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWndEx::Dump(dc);
}

#endif //_DEBUG
