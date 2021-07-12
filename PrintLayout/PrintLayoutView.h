// This MFC Samples source code demonstrates using MFC Microsoft Office Fluent User Interface
// (the "Fluent UI") and is provided only as referential material to supplement the
// Microsoft Foundation Classes Reference and related electronic documentation
// included with the MFC C++ library software.
// License terms to copy, use or distribute the Fluent UI are available separately.
// To learn more about our Fluent UI licensing program, please visit
// https://go.microsoft.com/fwlink/?LinkId=238214.
//
// Copyright (C) Microsoft Corporation
// All rights reserved.

// PrintLayoutView.h : interface of the CPrintLayoutView class
//

#pragma once
//#include "Dib.h"
#include "afxstr.h"

// Hints for UpdateAllViews/OnUpdate
#define HINT_UPDATE_WINDOW      0
#define HINT_UPDATE_DRAWOBJ     1
#define HINT_UPDATE_SELECTION   2
#define HINT_DELETE_SELECTION   3
#define HINT_UPDATE_OLE_ITEMS   4

class CDrawObj;
class CPrintLayoutDoc;
class CMainFrame;
class CTopoGraphicxGISDoc;


class CPrintLayoutView : public CScrollView
{
	friend class CDrawObjFriend;
protected: // create from serialization only
	CPrintLayoutView() noexcept;
	DECLARE_DYNCREATE(CPrintLayoutView)

// Attributes
public:
	CMainFrame* m_pWnd;
	CPrintLayoutDoc* m_pDoc;
	CPrintLayoutDoc* GetDocument()
	{
		return(CPrintLayoutDoc*)m_pDocument;
	}

// Operations
public:
	void SetPageSize(CSize size);
	CRect GetInitialPosition();

	// Operations
public:
	void DocToClient(CRect& rect);
	void DocToClient(CPoint& point);
	void ClientToDoc(CPoint& point);
	void ClientToDoc(CRect& rect);
	void Select(CDrawObj* pObj, BOOL bAdd = FALSE);
	void SelectWithinRect(CRect rect, BOOL bAdd = FALSE);
	void Deselect(CDrawObj* pObj);
	void CloneSelection();
	void UpdateActiveItem();
	void InvalObj(CDrawObj* pObj);
	void Remove(CDrawObj* pObj);
	void PasteNative(COleDataObject& dataObject);
	void PasteEmbedded(COleDataObject& dataObject, CPoint point);

	void PreviewFillColor(COLORREF color);
	void PreviewLineColor(COLORREF color);
	void PreviewLineWeight(int nWeight);

	void PreviewStyle(COLORREF clrFill, COLORREF clrLine);

	void StorePreviewState();
	void RestorePreviewState(BOOL bReset = TRUE);
	void ResetPreviewState();

// Overrides
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);  // overriden to record time/date
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual void OnActivateView(BOOL bActivate, CView* pActiveView, CView* pDeactiveView);
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo);
	virtual BOOL OnScrollBy(CSize sizeScroll, BOOL bDoScroll);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	void DrawGrid(CDC* pDC);

	// added for drop-target functionality
	virtual BOOL OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	virtual DROPEFFECT OnDragEnter(COleDataObject* pDataObject, DWORD grfKeyState, CPoint point);
	virtual DROPEFFECT OnDragOver(COleDataObject* pDataObject, DWORD grfKeyState, CPoint point);
	virtual void OnDragLeave();
	static CLIPFORMAT m_cfObjectDescriptor;
	// end of drop-target additions


protected:
	virtual void OnInitialUpdate(); // called first time after construct

	// OLE Container support
public:
	static CLIPFORMAT m_tpLOUT; // custom clipboard format

	CDrawObjList m_selection;
	BOOL m_bGrid;
	COLORREF m_gridColor;
	BOOL m_bActive; // is the view active?

	virtual BOOL IsSelected(const CObject* pDocItem) const;

// Implementation
	// added for drop-target functionality
	COleDropTarget m_dropTarget;        // for drop target functionality
	CPoint m_dragPoint;                 // current position
	CSize m_dragSize;                   // size of dragged object
	CSize m_dragOffset;                 // offset between pt and drag object corner
	DROPEFFECT m_prevDropEffect;
	BOOL m_bDragDataAcceptable;
	int m_DrawingSelection;
	BOOL GetObjectInfo(COleDataObject* pDataObject, CSize* pSize, CSize* pOffset);
	// end of drop-target additions

	bool	m_bImageReady;
	bool	m_bLegend;
	bool	m_bValues;
	int		m_nZoom;
	int		m_nNumOfLevels;

	int		m_nBaseWidth;
	int		m_nBaseHeight;

	float 	m_dThickMax;
	float 	m_dThickMin;

	void DrawValues(CDC* pDC);
	void DrawLegend(CDC* pDC);
	void ResizeFrame();

	struct XPreviewStateItem
	{
		BOOL m_bPen;
		LOGPEN m_logpen;
		BOOL m_bBrush;
		LOGBRUSH m_logbrush;

		XPreviewStateItem(const CDrawObj& rObj)
		{
			Store(rObj);
		}

		void Store(const CDrawObj& rObj);
		void Restore(CDrawObj& rObj) const;
	};
	typedef CArray<XPreviewStateItem*, XPreviewStateItem*> XPreviewState;

	XPreviewState m_PreviewState;
public:
	virtual ~CPrintLayoutView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
protected:
	afx_msg LRESULT OnMapImagePrint(WPARAM wParam, LPARAM lParam);
	afx_msg void OnUpdateMapImagePrint(CCmdUI* pCmdUI);
	afx_msg void OnShowvalues();
	afx_msg void OnShowlegend();
	afx_msg void OnUpdateShowvalues(CCmdUI* pCmdUI);
	afx_msg void OnUpdateShowlegend(CCmdUI* pCmdUI);
	afx_msg void OnEditCopy();
	afx_msg void OnFileSave();
	//{{AFX_MSG(CDrawView)
	afx_msg void OnInsertObject();
	afx_msg void OnCancelEdit();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnDrawSelect();
	afx_msg void OnDrawRoundRect();
	afx_msg void OnDrawRect();
	afx_msg void OnDrawLine();
	afx_msg void OnDrawEllipse();
	afx_msg void OnUpdateDrawEllipse(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDrawLine(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDrawRect(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDrawRoundRect(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDrawSelect(CCmdUI* pCmdUI);
	afx_msg void OnUpdateSingleSelect(CCmdUI* pCmdUI);
	afx_msg void OnEditSelectAll();
	afx_msg void OnEditClear();
	afx_msg void OnUpdateAnySelect(CCmdUI* pCmdUI);
	afx_msg void OnDrawPolygon();
	afx_msg void OnUpdateDrawPolygon(CCmdUI* pCmdUI);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnViewGrid();
	afx_msg void OnUpdateViewGrid(CCmdUI* pCmdUI);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnObjectFillColor();
	afx_msg void OnUpdateObjectFillColor(CCmdUI* pCmdUI);
	afx_msg void OnObjectNoFill();
	afx_msg void OnUpdateObjectNoFill(CCmdUI* pCmdUI);
	afx_msg void OnObjectLineColor();
	afx_msg void OnUpdateObjectLineColor(CCmdUI* pCmdUI);
	afx_msg void OnObjectNoLine();
	afx_msg void OnUpdateObjectNoLine(CCmdUI* pCmdUI);
	afx_msg void OnObjectLineWeight(UINT nID);
	afx_msg void OnUpdateObjectLineWeight(CCmdUI* pCmdUI);
	afx_msg void OnObjectProperties();
	afx_msg void OnUpdateObjectProperties(CCmdUI* pCmdUI);
	afx_msg void OnEditProperties();
	afx_msg void OnUpdateEditProperties(CCmdUI* pCmdUI);
	afx_msg void OnObjectStyles();
	afx_msg void OnUpdateObjectStyles(CCmdUI* pCmdUI);
	afx_msg void OnObjectMoveBack();
	afx_msg void OnObjectMoveForward();
	afx_msg void OnObjectMoveToBack();
	afx_msg void OnObjectMoveToFront();
	//	afx_msg void OnEditCopy();
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnEditCut();
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnEditPaste();
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnFilePrint();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnViewShowObjects();
	afx_msg void OnUpdateViewShowObjects(CCmdUI* pCmdUI);
	afx_msg void OnDestroy();
	afx_msg void OnUpdateEditSelectAll(CCmdUI* pCmdUI);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnUpdateSelection(CCmdUI* pCmdUI);
	afx_msg void OnViewZoomin();
	afx_msg void OnViewZoomout();
	afx_msg void OnViewZoomfull();
	afx_msg void OnUpdateViewZoomin(CCmdUI* pCmdUI);
	afx_msg void OnUpdateViewZoomout(CCmdUI* pCmdUI);
	afx_msg void OnViewPan();
	afx_msg void OnUpdateViewPan(CCmdUI *pCmdUI);

	DECLARE_MESSAGE_MAP()

private:
	//COLORREF GetColorFromColorButton(int nButtonID);
public:
	afx_msg void OnDrawMap();
	afx_msg void OnUpdateAddMap(CCmdUI *pCmdUI);
	afx_msg void OnDrawScaleBar();
	afx_msg void OnDrawNorthArrow();
	afx_msg void OnDrawDateElement();
	afx_msg void OnAddLegend();
	afx_msg void OnAddGrid();
	afx_msg void OnAddTitle();
	afx_msg void OnDrawCircle();
	afx_msg void OnButton2();
	afx_msg void OnObjectLineweight();
};
/*
#ifndef _DEBUG  // debug version in PrintLayoutView.cpp
inline CPrintLayoutDoc* CPrintLayoutView::GetDocument()// const
   { return reinterpret_cast<CPrintLayoutDoc*>(m_pDocument); }
#endif
*/