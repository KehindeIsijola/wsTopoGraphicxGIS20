// This MFC Samples source code demonstrates using MFC Microsoft Office Fluent User Interface 
// (the "Fluent UI") and is provided only as referential material to supplement the 
// Microsoft Foundation Classes Reference and related electronic documentation 
// included with the MFC C++ library software.  
// License terms to copy, use or distribute the Fluent UI are available separately.  
// To learn more about our Fluent UI licensing program, please visit 
// http://msdn.microsoft.com/officeui.
//
// Copyright (C) Microsoft Corporation
// All rights reserved.

#pragma once

//using namespace System::Drawing;

enum NorthArrowStyle
{
	/// <summary>
	/// A four point triangle with a circle in the middle and the letter N
	/// </summary>
	Default,
	/// <summary>
	/// A black arrow pointing north
	/// </summary>
	BlackArrow,
	/// <summary>
	/// Compas Rose style north arrow
	/// </summary>
	CenterStar,
	/// <summary>
	/// A triangle around the letter N
	/// </summary>
	TriangleN,
	/// <summary>
	/// A triangle with a hat-like adornment
	/// </summary>
	TriangleHat,
	/// <summary>
	/// An arrow with the letter N
	/// </summary>
	ArrowN,
};

#ifdef SHARED_HANDLERS
#define CDrawView CView
#else
class CPrintLayoutView;
#endif
class CPrintLayoutDoc;

/////////////////////////////////////////////////////////////////////////////
// CDrawObj - base class for all 'drawable objects'

class CDrawObj : public CObject
{
protected:
	DECLARE_SERIAL(CDrawObj);
	CDrawObj();

// Constructors
public:
	CDrawObj(const CRect& position);

// Attributes
	CRect m_position;
	CPrintLayoutDoc* m_pDocument;

	virtual int GetHandleCount();
	virtual CPoint GetHandle(int nHandle);
	CRect GetHandleRect(int nHandleID, CPrintLayoutView* pView);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void SetLineColor(COLORREF color, BOOL bPreview = FALSE);
	virtual void SetFillColor(COLORREF color, BOOL bPreview = FALSE);

// Operations
	virtual void Draw(CDC* pDC);
	virtual void MoveTo(const CPoint& position);

	enum TrackerState { normal, selected, active };
	virtual void DrawTracker(CDC* pDC, TrackerState state);
	virtual void MoveTo(const CRect& positon, CPrintLayoutView* pView = NULL);
	virtual int HitTest(CPoint point, CPrintLayoutView* pView, BOOL bSelected);
	virtual BOOL Intersects(const CRect& rect);
	virtual void MoveHandleTo(int nHandle, CPoint point, CPrintLayoutView* pView = NULL);
	virtual void OnOpen(CPrintLayoutView* pView);
	virtual void OnEditProperties();
	virtual CDrawObj* Clone(CPrintLayoutDoc* pDoc = NULL);
	virtual void Remove();
	void Invalidate();

	COLORREF GetLineColor() const
	{
		return m_logpen.lopnColor;
	}

	int GetLineWeight() const
	{
		return m_logpen.lopnWidth.x;
	}

	void SetLineWeight(int nWidth, BOOL bPreview = FALSE);

	COLORREF GetFillColor() const
	{
		return m_logbrush.lbColor;
	}

	BOOL IsEnableFill() const
	{
		return m_bBrush;
	}

	void EnableFill(BOOL bEnable, BOOL bPreview = FALSE);

	BOOL IsEnableLine() const
	{
		return m_bPen;
	}

	void EnableLine(BOOL bEnable, BOOL bPreview = FALSE);

	virtual BOOL CanChangeFillColor() const
	{
		return TRUE;
	}

	virtual BOOL CanChangeLineColor() const
	{
		return TRUE;
	}

	virtual BOOL CanChangeLineWeight() const
	{
		return TRUE;
	}

// Implementation
public:
	virtual ~CDrawObj();
	virtual void Serialize(CArchive& ar);
#ifdef _DEBUG
	void AssertValid();
#endif

// implementation data
protected:
	BOOL m_bPen;
	LOGPEN m_logpen;
	BOOL m_bBrush;
	LOGBRUSH m_logbrush;
};

// special 'list' class for this application(requires afxtempl.h)
typedef CTypedPtrList<CObList, CDrawObj*> CDrawObjList;

////////////////////////////////////////////////////////////////////////
// specialized draw objects

class CDrawRect : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawRect);
	CDrawRect();

public:
	CDrawRect(const CRect& position);

// Implementation
public:
	virtual void Serialize(CArchive& ar);
	virtual void Draw(CDC* pDC);
	virtual int GetHandleCount();
	virtual CPoint GetHandle(int nHandle);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void MoveHandleTo(int nHandle, CPoint point, CPrintLayoutView* pView = NULL);
	virtual BOOL Intersects(const CRect& rect);
	virtual CDrawObj* Clone(CPrintLayoutDoc* pDoc);


	virtual BOOL CanChangeFillColor() const
	{
		return m_nShape != line;
	}

	enum Shape { rectangle, roundRectangle, ellipse, line, map, circle, northpoint, scalebar
	};
	Shape GetShape() const
	{
		return m_nShape;
	}
protected:
	
	Shape m_nShape;
	CPoint m_roundness; // for roundRect corners
	int m_nPoints;
	CPoint* m_points;

	friend class CRectTool;
};

/////////////////////////////////////////////////////////////////////////////

class CDrawPoly;

class CDrawPoly : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawPoly);
	CDrawPoly();

public:
	CDrawPoly(const CRect& position);

// Operations
	void AddPoint(const CPoint& point, CPrintLayoutView* pView = NULL);
	BOOL RecalcBounds(CPrintLayoutView* pView = NULL);

// Implementation
public:
	virtual ~CDrawPoly();
	virtual void Serialize(CArchive& ar);
	virtual void Draw(CDC* pDC);
	virtual void MoveTo (const CPoint& position);
	virtual void MoveTo(const CRect& position, CPrintLayoutView* pView = NULL);
	virtual int GetHandleCount();
	virtual CPoint GetHandle(int nHandle);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void MoveHandleTo(int nHandle, CPoint point, CPrintLayoutView* pView = NULL);
	virtual BOOL Intersects(const CRect& rect);
	virtual CDrawObj* Clone(CPrintLayoutDoc* pDoc);

protected:
	int m_nPoints;
	int m_nAllocPoints;
	CPoint* m_points;
	CDrawPoly* m_pDrawObj;

	friend class CPolyTool;
};

class CDrawNArrow;

class CDrawNArrow : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawNArrow);
	CDrawNArrow();

public:
	CDrawNArrow(const CRect& position);

	// Operations
	void AddPoint(const CPoint& point, CPrintLayoutView* pView = NULL);
	BOOL RecalcBounds(CPrintLayoutView* pView = NULL);

	// Implementation
public:
	virtual ~CDrawNArrow();
	virtual void Serialize(CArchive& ar);
	virtual void Draw(CDC* pDC);
	virtual void MoveTo(const CPoint& position);
	virtual void MoveTo(const CRect& position, CPrintLayoutView* pView = NULL);
	virtual int GetHandleCount();
	virtual CPoint GetHandle(int nHandle);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void MoveHandleTo(int nHandle, CPoint point, CPrintLayoutView* pView = NULL);
	virtual BOOL Intersects(const CRect& rect);
	virtual CDrawObj* Clone(CPrintLayoutDoc* pDoc);

	//protected:
	int m_nPoints;
	int m_nAllocPoints;
	CPoint* m_points;
	CDrawNArrow* m_pDrawObj;
	NorthArrowStyle GetStyle() const
	{
		return m_northarrowstyle;
	}
protected:
	NorthArrowStyle m_northarrowstyle;

	friend class CNArrowTool;
};

class CDrawTitle;

class CDrawTitle : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawTitle);
	CDrawTitle();

public:
	CDrawTitle(const CRect& position);

	// Operations
	void AddPoint(const CPoint& point, CPrintLayoutView* pView = NULL);
	BOOL RecalcBounds(CPrintLayoutView* pView = NULL);

	// Implementation
public:
	virtual ~CDrawTitle();
	virtual void Serialize(CArchive& ar);
	virtual void Draw(CDC* pDC);
	virtual void MoveTo(const CPoint& position);
	virtual void MoveTo(const CRect& position, CPrintLayoutView* pView = NULL);
	virtual int GetHandleCount();
	virtual CPoint GetHandle(int nHandle);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void MoveHandleTo(int nHandle, CPoint point, CPrintLayoutView* pView = NULL);
	virtual BOOL Intersects(const CRect& rect);
	virtual CDrawObj* Clone(CPrintLayoutDoc* pDoc);

protected:
	int m_nPoints;
	int m_nAllocPoints;
	CPoint* m_points;
	CDrawTitle* m_pDrawObj;

	friend class CTitleTool;
};

class CDrawLegend;

class CDrawLegend : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawLegend);
	CDrawLegend();

public:
	CDrawLegend(const CRect& position);

	// Operations
	void AddPoint(const CPoint& point, CPrintLayoutView* pView = NULL);
	BOOL RecalcBounds(CPrintLayoutView* pView = NULL);

	// Implementation
public:
	virtual ~CDrawLegend();
	virtual void Serialize(CArchive& ar);
	virtual void Draw(CDC* pDC);
	virtual void MoveTo(const CPoint& position);
	virtual void MoveTo(const CRect& position, CPrintLayoutView* pView = NULL);
	virtual int GetHandleCount();
	virtual CPoint GetHandle(int nHandle);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void MoveHandleTo(int nHandle, CPoint point, CPrintLayoutView* pView = NULL);
	virtual BOOL Intersects(const CRect& rect);
	virtual CDrawObj* Clone(CPrintLayoutDoc* pDoc);

protected:
	int m_nPoints;
	int m_nAllocPoints;
	CPoint* m_points;
	CDrawLegend* m_pDrawObj;
	COLORREF _color;
	CFont _font;
	//	TextRenderingHint ^_textHint;
	int _numCol;

	friend class CLegendTool;
};

class CDrawGrid;

class CDrawGrid : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawGrid);
	CDrawGrid();

public:
	CDrawGrid(const CRect& position);

	// Operations
	void AddPoint(const CPoint& point, CPrintLayoutView* pView = NULL);
	BOOL RecalcBounds(CPrintLayoutView* pView = NULL);

	// Implementation
public:
	virtual ~CDrawGrid();
	virtual void Serialize(CArchive& ar);
	virtual void Draw(CDC* pDC);
	virtual void MoveTo(const CPoint& position);
	virtual void MoveTo(const CRect& position, CPrintLayoutView* pView = NULL);
	virtual int GetHandleCount();
	virtual CPoint GetHandle(int nHandle);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void MoveHandleTo(int nHandle, CPoint point, CPrintLayoutView* pView = NULL);
	virtual BOOL Intersects(const CRect& rect);
	virtual CDrawObj* Clone(CPrintLayoutDoc* pDoc);

	//protected:
	int m_nPoints;
	int m_nAllocPoints;
	CPoint* m_points;
	CDrawGrid* m_pDrawObj;

	friend class CGridTool;
};

class CDrawBitmap;

class CDrawBitmap : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawBitmap);
	CDrawBitmap();

public:
	CDrawBitmap(const CRect& position);

	// Operations
	void AddPoint(const CPoint& point, CPrintLayoutView* pView = NULL);
	BOOL RecalcBounds(CPrintLayoutView* pView = NULL);

	// Implementation
public:
	virtual ~CDrawBitmap();
	virtual void Serialize(CArchive& ar);
	virtual void Draw(CDC* pDC);
	virtual void MoveTo(const CPoint& position);
	virtual void MoveTo(const CRect& position, CPrintLayoutView* pView = NULL);
	virtual int GetHandleCount();
	virtual CPoint GetHandle(int nHandle);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void MoveHandleTo(int nHandle, CPoint point, CPrintLayoutView* pView = NULL);
	virtual BOOL Intersects(const CRect& rect);
	virtual CDrawObj* Clone(CPrintLayoutDoc* pDoc);

	//protected:
	int m_nPoints;
	int m_nAllocPoints;
	CPoint* m_points;
	CDrawBitmap* m_pDrawObj;

	friend class CBitmapTool;
};


class CDrawItem;    // COleClientItem derived class

class CDrawOleObj : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawOleObj);
	CDrawOleObj();

public:
	CDrawOleObj(const CRect& position);

	// Implementation
public:
	virtual void Serialize(CArchive& ar);
	virtual void Draw(CDC* pDC);
	virtual CDrawObj* Clone(CPrintLayoutDoc* pDoc);
	virtual void OnOpen(CPrintLayoutView* pView);
	virtual void MoveTo(const CRect& positon, CPrintLayoutView* pView = NULL);
	virtual void OnEditProperties();
	virtual void Remove();
	virtual ~CDrawOleObj();

	virtual BOOL CanChangeFillColor() const
	{
		return FALSE;
	}
	virtual BOOL CanChangeLineColor() const
	{
		return FALSE;
	}
	virtual BOOL CanChangeLineWeight() const
	{
		return FALSE;
	}

	static BOOL c_bShowItems;

	CDrawItem* m_pClientItem;
	CSize m_extent; // current extent is tracked separate from scaled position
};
