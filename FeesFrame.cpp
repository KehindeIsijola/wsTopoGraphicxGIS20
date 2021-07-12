// FeesFrame.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "FeesFrame.h"


// CFeesFrame

IMPLEMENT_DYNCREATE(CFeesFrame, CMDIChildWndEx)

CFeesFrame::CFeesFrame()
{
}

CFeesFrame::~CFeesFrame()
{
}

BOOL CFeesFrame::OnCreateClient(LPCREATESTRUCT /*lpcs*/, CCreateContext* pContext)
{
	return m_wndSplitter.Create(this,
		2, 2,       // TODO: adjust the number of rows, columns
		CSize(10, 10),  // TODO: adjust the minimum pane size
		pContext);
}

BEGIN_MESSAGE_MAP(CFeesFrame, CMDIChildWndEx)
END_MESSAGE_MAP()


// CFeesFrame message handlers
