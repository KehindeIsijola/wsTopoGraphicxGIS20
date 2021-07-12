#pragma once


// CTransFrame frame with splitter

#ifdef TRANS_IMPL
   #define CLASS_DECL_TRANS   __declspec(dllexport)
#else
   #define CLASS_DECL_TRANS   __declspec(dllimport)
#endif
/////////////////////////////////////////////////////////////////////////////

class CLASS_DECL_TRANS CTransFrame : public CMDIChildWndEx
{
protected:
	CTransFrame();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CTransFrame)
public:
//	void ActivateFrame(int nCmdShow);
	virtual ~CTransFrame();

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


