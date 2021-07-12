#pragma once


// CListFrame frame with splitter

#ifdef CLIST_IMPL
   #define CLASS_DECL_CLIST   __declspec(dllexport)
#else
	#define CLASS_DECL_CLIST   __declspec(dllimport)
#endif


class CLASS_DECL_CLIST CListFrame : public CMDIChildWndEx
{
protected:
	CListFrame();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CListFrame)
public:
	void ActivateFrame(int nCmdShow);
	CMFCMenuBar m_wndMenuBar;
	CMFCToolBar     m_ProcessToolBar;
	CMFCToolBar     m_listToolBar;
	virtual ~CListFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	CSplitterWnd m_wndSplitter;
	BOOL CreateToolBar();

	static int m_nDefCmdShow;
	static int m_nDefCmdShowOld;
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);

	DECLARE_MESSAGE_MAP()
};



