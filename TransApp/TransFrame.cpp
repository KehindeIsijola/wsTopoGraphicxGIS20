// TransFrame.cpp : implementation file
//

#include "stdafx.h"
#include "Trans.h"
#include "resource.h"
#include "TransFrame.h"
#include "..\tpms\toolbars.h"
#include "..\tpms\toolbarinfo.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif
int CTransFrame::m_nDefCmdShow = SW_SHOWMAXIMIZED;
int CTransFrame::m_nDefCmdShowOld = SW_SHOWMAXIMIZED;


// CTransFrame

IMPLEMENT_DYNCREATE(CTransFrame, CMDIChildWndEx)

CTransFrame::CTransFrame()
{
}

CTransFrame::~CTransFrame()
{
}

BOOL CTransFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	return m_wndSplitter.Create(this,
		2, 2,       // TODO: adjust the number of rows, columns
		CSize(20, 20),  // TODO: adjust the minimum pane size
		pContext);
}

BEGIN_MESSAGE_MAP(CTransFrame, CMDIChildWndEx)
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CTransFrame message handlers

void CTransFrame::OnSize(UINT nType, int cx, int cy)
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

int CTransFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIChildWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here

	return 0;
}

void CTransFrame::ActivateFrame(int nCmdShow)
{
	if (nCmdShow == -1)
		nCmdShow = m_nDefCmdShow;   // use our default
	CMDIChildWndEx::ActivateFrame(nCmdShow);
}
