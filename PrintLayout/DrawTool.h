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
#include "drawobj.h"

class CPrintLayoutView;

enum DrawShape
{
	selection
	, line
	, rect
	, roundRect
	, ellipse
	, circle
	, map
	, poly
	, scalebar
	, northarrow
	, titletext
	, legend
	, grid
	, bitmap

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

