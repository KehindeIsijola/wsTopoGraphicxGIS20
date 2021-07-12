#pragma once


// CRepFrame frame with splitter

class CTopoRepFrame : public CMDIChildWndEx
{
	DECLARE_DYNCREATE(CRepFrame)
protected:
	CTopoRepFrame();           // protected constructor used by dynamic creation
	virtual ~CTopoRepFrame();

	CSplitterWnd m_wndSplitter;

protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);

	DECLARE_MESSAGE_MAP()
};


