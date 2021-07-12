#if !defined(AFX_CONTOURCONRECVIEW_H__F1D75CCE_6DF2_4DB6_96EE_F9207A771C9D__INCLUDED_)
#define AFX_CONTOURCONRECVIEW_H__F1D75CCE_6DF2_4DB6_96EE_F9207A771C9D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ContourView.h : header file
//

#include "ContourConrecDoc.h"
#include "Dib.h"

/////////////////////////////////////////////////////////////////////////////
// CContourView view

class CContourConrecView : public CScrollView
{
protected:
	CContourConrecView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CContourConrecView)

// Attributes
public:
	CContourConrecDoc* GetDocument();

// Operations
public:
//	CImager* m_pImage;
	CBitmap* m_pImage;
	void SetPageSize(CSize size);
public:
	void DocToClient(CRect& rect);
	void DocToClient(CPoint& point);
	void ClientToDoc(CPoint& point);
	void ClientToDoc(CRect& rect);
private:
	bool	m_bImageReady;
	bool	m_bLegend;
	bool	m_bValues;
	int		m_nZoom;
	int		m_nNumOfLevels;

	int		m_nBaseWidth;
	int		m_nBaseHeight;

	double	m_dThickMax;
	double	m_dThickMin;
	int _max_x;
	int _min_x;
	int _max_y;
	int _min_y;
	int _rub;
	int _cub;
	CString _myFile;
	CContourMap* map;

	void DrawValues(CDC* pDC);
	void DrawLegend(CDC* pDC);
	void ResizeFrame();
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);  // overriden to record time/date
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo);
	virtual BOOL OnScrollBy(CSize sizeScroll, BOOL bDoScroll);
	void DrawGrid(CDC* pDC);
	void TransformAndDraw(int iTransform, CDC* pDC);
	BOOL m_bGrid;
	COLORREF m_gridColor;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CContourView)
	public:
	virtual void OnInitialUpdate();
	protected:
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CContourConrecView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
	double *m_y;
	double *m_x;
	float **m_d;
		// Generated message map functions
protected:
	//{{AFX_MSG(CContourConrecView)
	afx_msg void OnShowvalues();
	afx_msg void OnShowlegend();
	afx_msg void OnUpdateShowvalues(CCmdUI* pCmdUI);
	afx_msg void OnUpdateShowlegend(CCmdUI* pCmdUI);
	afx_msg void OnEditCopy();
	afx_msg void OnFileSave();
	afx_msg void OnViewGrid();
	afx_msg void OnUpdateViewGrid(CCmdUI* pCmdUI);
	afx_msg void OnZoomPan();
	afx_msg void OnZoomOut();
	afx_msg void OnZoomIn();
	afx_msg void OnZoomExtent();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};

#ifndef _DEBUG  
inline CContourConrecDoc* CContourConrecView::GetDocument()
   { return reinterpret_cast<CContourConrecDoc*>(m_pDocument); }
#endif


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONTOURCONRECVIEW_H__F1D75CCE_6DF2_4DB6_96EE_F9207A771C9D__INCLUDED_)
