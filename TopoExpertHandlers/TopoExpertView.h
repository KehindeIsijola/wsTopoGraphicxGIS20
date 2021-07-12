
// TopoExpertView.h : interface of the CTopoExpertView class
//

#pragma once

#include "resource.h"


class CTopoExpertView : public CFormView
{
protected: // create from serialization only
	CTopoExpertView();
	DECLARE_DYNCREATE(CTopoExpertView)

public:
	enum{ IDD = IDD_TOPOEXPERT_FORM };

// Attributes
public:
	CTopoExpertDoc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // called first time after construct

// Implementation
public:
	virtual ~CTopoExpertView();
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
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in TopoExpertView.cpp
inline CTopoExpertDoc* CTopoExpertView::GetDocument() const
   { return reinterpret_cast<CTopoExpertDoc*>(m_pDocument); }
#endif

