#pragma once


// CLevelFrame frame with splitter

#ifdef LEVEL_IMPL
   #define CLASS_DECL_LEVEL   __declspec(dllexport)
#else
	#define CLASS_DECL_LEVEL   __declspec(dllimport)
#endif

class CLASS_DECL_LEVEL  CLevelFrame : public CMDIChildWndEx
{
	DECLARE_DYNCREATE(CLevelFrame)
protected:
	CLevelFrame();           // protected constructor used by dynamic creation
	virtual ~CLevelFrame();

	CSplitterWnd m_wndSplitter;
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	CToolBar    m_wndToolBar;
//	CMFCToolBar       m_wndToolBar;
//	CMFCStatusBar     m_wndStatusBar;

	DECLARE_MESSAGE_MAP()
public:
	CStatusBar  m_wndStatusBar;
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
};


