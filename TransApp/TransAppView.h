
// TransAppView.h : interface of the CTransAppView class
//

#pragma once

#include "resource.h"


class CTransAppView : public CFormView
{
protected: // create from serialization only
	CTransAppView();
	DECLARE_DYNCREATE(CTransAppView)

public:
	enum{ IDD = IDD_TRANSAPP_FORM };

// Attributes
public:
	CTransAppDoc* GetDocument() const;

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
	virtual ~CTransAppView();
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

#ifndef _DEBUG  // debug version in TransAppView.cpp
inline CTransAppDoc* CTransAppView::GetDocument() const
   { return reinterpret_cast<CTransAppDoc*>(m_pDocument); }
#endif

