// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#pragma once

/////////////////////////////////////////////////////////////////////////////
// COutputList window

class COutputList : public CListBox
{
// Construction
public:
	COutputList();

// Implementation
public:
	virtual ~COutputList();

protected:
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnEditCopy();
	afx_msg void OnEditClear();
	afx_msg void OnOutputGotoError();
	afx_msg void OnViewOutput();
	BOOL m_bDblClkOnItem;
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLbnDblclk();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnPopupGotorow();
};

class COutputViewBar : public CDockablePane
{
// Construction
public:
	COutputViewBar();
	void UpdateFonts();

// Attributes
	int m_CurrentRow;
	COutputList m_wndOutput;
protected:

protected:
	void AdjusrHorzScroll(CListBox& wndListBox);

// Implementation
public:
	void FillOutputWindow(CStringArray* sa);
	void AddToOutputWindow(CString str);
	virtual ~COutputViewBar();

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg LRESULT OnGotoRow(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnCopyOutwin(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnClearOutWin(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

