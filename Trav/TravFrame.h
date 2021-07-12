#pragma once


// CTravFrame frame with splitter

#ifdef TRAV_IMPL
   #define CLASS_DECL_TRAV   __declspec(dllexport)
#else
   #define CLASS_DECL_TRAV   __declspec(dllimport)
#endif
/////////////////////////////////////////////////////////////////////////////

class CLASS_DECL_TRAV CTravFrame : public CMDIChildWndEx
{
protected:
	CTravFrame();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CTravFrame)
public:
//	void ActivateFrame(int nCmdShow);
	virtual ~CTravFrame();

	CSplitterWnd m_wndSplitter;
	static int m_nDefCmdShow;
	static int m_nDefCmdShowOld;

protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	virtual void ActivateFrame(int nCmdShow = -1);
protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
};


