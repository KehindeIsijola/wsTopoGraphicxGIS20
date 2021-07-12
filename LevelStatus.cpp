// LevelStatus.cpp : implementation file
//

#include "stdafx.h"
#include "LevelStatus.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLevelStatus

CLevelStatus::CLevelStatus()
{
}

CLevelStatus::~CLevelStatus()
{
}


BEGIN_MESSAGE_MAP(CLevelStatus, CStatusBarCtrl)
	//{{AFX_MSG_MAP(CLevelStatus)
	ON_WM_SIZE()
	ON_WM_CHAR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLevelStatus message handlers


void CLevelStatus::OnSize(UINT nType, int cx, int cy) 
{
	CStatusBarCtrl::OnSize(nType, cx, cy);
}

BOOL CLevelStatus::SetText(LPCTSTR string)
{
	return CStatusBarCtrl::SetText(string, 255, SBT_POPOUT);
}		


BOOL CLevelStatus::Create(CWnd* pParent /*=NULL*/)
{
	DWORD dwStyle = WS_BORDER | WS_VISIBLE | WS_CHILD | CBRS_BOTTOM 
		| CBRS_GRIPPER;
	CRect stBorder(0, 0, 0, 0);
	if(!CStatusBarCtrl::Create(dwStyle, stBorder, pParent, AFX_IDW_STATUS_BAR + 1))
		return FALSE;
	return TRUE;

}



void CLevelStatus::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	
	CStatusBarCtrl::OnChar(nChar, nRepCnt, nFlags);
}



