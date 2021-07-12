// RepFrame.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "RepFrame.h"


// CRepFrame

IMPLEMENT_DYNCREATE(CRepFrame, CMDIChildWndEx)

CRepFrame::CRepFrame()
{
}

CRepFrame::~CRepFrame()
{
}

BOOL CRepFrame::OnCreateClient(LPCREATESTRUCT /*lpcs*/, CCreateContext* pContext)
{
	return m_wndSplitter.Create(this,
		2, 2,       // TODO: adjust the number of rows, columns
		CSize(10, 10),  // TODO: adjust the minimum pane size
		pContext);
}

BEGIN_MESSAGE_MAP(CRepFrame, CMDIChildWndEx)
END_MESSAGE_MAP()


// CRepFrame message handlers
