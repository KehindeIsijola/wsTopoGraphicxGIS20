#pragma once
#include "drawobj.h"

class CPrintLayoutView;

enum DrawShape
{
	lout_selection
	, lout_line
	, lout_rect
	, lout_roundRect
	, lout_ellipse
	, lout_poly
	, lout_map
	, lout_scalebar
	, lout_northarrow
	, lout_titletext
	, lout_legend
	, lout_grid
	, lout_bitmap
};

class CDrawTool
{
	// Constructors
public:
	CDrawTool(DrawShape nDrawShape);

	// Overridables
	virtual void OnLButtonDown(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnEditProperties(CPrintLayoutView* pView);
	virtual void OnCancel();

	// Attributes
	DrawShape m_drawShape;

	static CDrawTool* FindTool(DrawShape drawShape);
	static CPtrList c_tools;
	static CPoint c_down;
	static UINT c_nDownFlags;
	static CPoint c_last;
	static DrawShape c_drawShape;
};

class CSelectTool : public CDrawTool
{
	// Constructors
public:
	CSelectTool();

	// Implementation
	virtual void OnLButtonDown(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnEditProperties(CPrintLayoutView* pView);

	enum SelectMode
	{
		mode_none, mode_netSelect, mode_move, mode_size
	};
};

class CRectTool : public CDrawTool
{
	// Constructors
public:
	CRectTool(DrawShape drawShape);

	// Implementation
	virtual void OnLButtonDown(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
};

class CPolyTool : public CDrawTool
{
	// Constructors
public:
	CPolyTool();

	// Implementation
	virtual void OnLButtonDown(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnCancel();
private:
	CDrawPoly* m_pDrawObj;
};

/*
class CMapTool : public CDrawTool
{
	// Constructors
public:
	CMapTool();

	// Implementation
	virtual void OnLButtonDown(CDrawView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CDrawView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CDrawView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CDrawView* pView, UINT nFlags, const CPoint& point);
	virtual void OnCancel();
private:
	CDrawMap* m_pDrawObj;
};
*/
class CScaleTool : public CDrawTool
{
	// Constructors
public:
	CScaleTool();

	// Implementation
	virtual void OnLButtonDown(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnCancel();
private:
	CDrawScale* m_pDrawObj;
};

class CNArrowTool : public CDrawTool
{
	// Constructors
public:
	CNArrowTool(NorthArrowStyle northarrowstyle);
	CNArrowTool();

	// Implementation
	virtual void OnLButtonDown(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnCancel();
private:
	NorthArrowStyle m_northarrowstyle;
	CDrawNArrow* m_pDrawObj;
};

class CTitleTool : public CDrawTool
{
	// Constructors
public:
	CTitleTool();

	// Implementation
	virtual void OnLButtonDown(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnCancel();
private:
	CDrawTitle* m_pDrawObj;
};

class CLegendTool : public CDrawTool
{
	// Constructors
public:
	CLegendTool();

	// Implementation
	virtual void OnLButtonDown(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnCancel();
private:
	CDrawLegend* m_pDrawObj;
};

class CGridTool : public CDrawTool
{
	// Constructors
public:
	CGridTool();

	// Implementation
	virtual void OnLButtonDown(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnCancel();
private:
	CDrawGrid* m_pDrawObj;
};

class CBitmapTool : public CDrawTool
{
	// Constructors
public:
	CBitmapTool();

	// Implementation
	virtual void OnLButtonDown(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CPrintLayoutView* pView, UINT nFlags, const CPoint& point);
	virtual void OnCancel();
private:
	CDrawBitmap* m_pDrawObj;
};

