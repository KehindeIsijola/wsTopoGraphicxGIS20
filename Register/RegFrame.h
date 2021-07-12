#pragma once


// CRegFrame frame with splitter

#ifdef CREG_IMPL
   #define CLASS_DECL_CREG   __declspec(dllexport)
#else
	#define CLASS_DECL_CREG   __declspec(dllimport)
#endif

class CLASS_DECL_CREG CRegFrame : public CMDIChildWndEx
{
	DECLARE_DYNCREATE(CRegFrame)
protected:
	CRegFrame();           // protected constructor used by dynamic creation
	virtual ~CRegFrame();
	CToolBar    m_RegToolBar;

	CSplitterWnd m_wndSplitter;

protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);

	DECLARE_MESSAGE_MAP()
public:
	BOOL CreateToolBar();

	static int m_nDefCmdShow;
	static int m_nDefCmdShowOld;

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void ActivateFrame(int nCmdShow = -1);
};


