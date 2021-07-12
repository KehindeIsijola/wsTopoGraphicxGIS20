
// TopoExpertView.cpp : implementation of the CTopoExpertView class
//

#include "stdafx.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "TopoExpert.h"
#endif

#include "TopoExpertDoc.h"
#include "TopoExpertView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTopoExpertView

IMPLEMENT_DYNCREATE(CTopoExpertView, CFormView)

BEGIN_MESSAGE_MAP(CTopoExpertView, CFormView)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

// CTopoExpertView construction/destruction

CTopoExpertView::CTopoExpertView()
	: CFormView(CTopoExpertView::IDD)
{
	// TODO: add construction code here

}

CTopoExpertView::~CTopoExpertView()
{
}

void CTopoExpertView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BOOL CTopoExpertView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CFormView::PreCreateWindow(cs);
}

void CTopoExpertView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	ResizeParentToFit();

}

void CTopoExpertView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CTopoExpertView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// CTopoExpertView diagnostics

#ifdef _DEBUG
void CTopoExpertView::AssertValid() const
{
	CFormView::AssertValid();
}

void CTopoExpertView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CTopoExpertDoc* CTopoExpertView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTopoExpertDoc)));
	return (CTopoExpertDoc*)m_pDocument;
}
#endif //_DEBUG


// CTopoExpertView message handlers
