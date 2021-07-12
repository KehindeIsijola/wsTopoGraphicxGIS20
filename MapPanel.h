
#pragma once

#include "CDMap.h"

class CMapPanelToolBar : public CMFCToolBar
{
	virtual void OnUpdateCmdUI(CFrameWnd* /*pTarget*/, BOOL bDisableIfNoHndler)
	{
		CMFCToolBar::OnUpdateCmdUI((CFrameWnd*) GetOwner(), bDisableIfNoHndler);
	}

	virtual BOOL AllowShowOnList() const { return FALSE; }
};

class CMapPanel : public CDockablePane
{
// Construction
public:
	CMapPanel();

	void AdjustLayout();
// Attributes
protected:

    CDMap m_Panelmap;

	CImageList m_MapPanelImages;
	CMapPanelToolBar m_wndToolBar;
	long m_CursoMode;

// Implementation
public:
	virtual ~CMapPanel();
void SetMap(long nProjection);
void SetPreviewTileProvider(long nTileProvider);
protected:
	DECLARE_MESSAGE_MAP()
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnZoomIn();
	afx_msg void OnZoomOut();
	afx_msg void OnZoomPan();
	afx_msg void OnZoomNone();
	void OnChangeVisualStyle ();
public:
    DECLARE_EVENTSINK_MAP()
	void MouseDownMap3(short Button, short Shift, long x, long y);
	void MouseMoveMap3(short Button, short Shift, long x, long y);
	void MouseUpMap3(short Button, short Shift, long x, long y);
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);

};

