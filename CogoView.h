#pragma once



// CCogoView form view
#include "CDMap.h"

//class CCogoView : public CFormView
class CCogoView : public CView
{

protected: // create from serialization only
	CCogoView();
	DECLARE_DYNCREATE(CCogoView)

// Attributes
public:
	CTopoGraphicxGISDoc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CCogoView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	DECLARE_MESSAGE_MAP()
    CDMap m_Map;
    afx_msg void OnZoomOut();
public:
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    };


#ifndef _DEBUG  // debug version in MFCApplication1View.cpp
inline CTopoGraphicxGISDoc* CCogoView::GetDocument() const
   { return reinterpret_cast<CTopoGraphicxGISDoc*>(m_pDocument); }
#endif
