
// ChildFrm.h : interface of the CChildFrame class
//
#include "MapPanel.h"
#include "LegendView.h"

#pragma once

class CTopoFrame : public CMDIChildWndEx
{
	DECLARE_DYNCREATE(CTopoFrame)
public:
	CTopoFrame();
// Attributes
protected:
	CSplitterWndEx m_wndSplitter;

// Attributes
public:
	CMapPanel m_wndMapPanel;
	CLegendView  m_wndLegendView;

// Operations
public:
	// Ribbon bar for the application
	CMFCRibbonBar  m_wndRibbonBar;

// Overrides
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

// Implementation
public:
	virtual ~CTopoFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
protected:
	CMFCToolBar       m_wndZoomBar;

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd);
	afx_msg void OnChildActivate();
};
