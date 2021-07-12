#pragma once


// CAstroFrame frame with splitter

#ifdef ASTRO_IMPL
   #define CLASS_DECL_ASTRO   __declspec(dllexport)
#else
   #define CLASS_DECL_ASTRO   __declspec(dllimport)
#endif
/////////////////////////////////////////////////////////////////////////////

class CLASS_DECL_ASTRO CAstroFrame : public CMDIChildWndEx
{
protected:
	CAstroFrame();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CAstroFrame)
public:
//	void ActivateFrame(int nCmdShow);
	virtual ~CAstroFrame();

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
};


