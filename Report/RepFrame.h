#pragma once


// CRepFrame frame with splitter

class CRepFrame : public CMDIChildWndEx
{
	DECLARE_DYNCREATE(CRepFrame)
protected:
	CRepFrame();           // protected constructor used by dynamic creation
	virtual ~CRepFrame();

	CSplitterWnd m_wndSplitter;

protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);

	DECLARE_MESSAGE_MAP()
};


