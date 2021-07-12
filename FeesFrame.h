#pragma once


// CFeesFrame frame with splitter

class CFeesFrame : public CMDIChildWndEx
{
	DECLARE_DYNCREATE(CFeesFrame)
protected:
	CFeesFrame();           // protected constructor used by dynamic creation
	virtual ~CFeesFrame();

	CSplitterWnd m_wndSplitter;

protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);

	DECLARE_MESSAGE_MAP()
};


