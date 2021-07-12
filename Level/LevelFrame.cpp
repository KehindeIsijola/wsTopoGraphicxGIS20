// LevelFrame.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "Level.h"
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
/*
/////////////////////////////////////////////////////////////////////////////
// CLevelFrame message handlers
void CLevelFrame::OnUpdateProcessNextstatus(CCmdUI* pCmdUI) 
{
	// Update the pane to reflect the current date
	// send update message
//	CMDIFrameWndEx *pFrame = 
//             (CMDIFrameWndEx*)AfxGetApp()->m_pMainWnd;

// Get the active MDI child window.
//	CLevelFrame *pChild = 
	//	STATIC_DOWNCAST( CLevelFrame, pFrame->MDIGetActive() );
 //   if(pChild)
	{
		pCmdUI->Enable(TRUE);
		int PaneIndex = pCmdUI->m_nID - ID_PROCESS_STATUS0;
		CSize size;
		{
			HGDIOBJ hOldFont = NULL;
		//	HFONT hFont = (HFONT)pChild->m_wndStatusBar.SendMessage(WM_GETFONT);
			HFONT hFont = (HFONT)m_wndStatusBar.SendMessage(WM_GETFONT);
			CClientDC dc(NULL);
			if (hFont != NULL) 
				hOldFont = dc.SelectObject(hFont);
			size = dc.GetTextExtent(m_statusText[PaneIndex]);
			if (hOldFont != NULL) 
				dc.SelectObject(hOldFont);
		}
		m_wndStatusBar.SetPaneInfo(PaneIndex, pCmdUI->m_nID, SBPS_POPOUT, size.cx);
		pCmdUI->SetText(m_statusText[PaneIndex]);
	}
}
*/