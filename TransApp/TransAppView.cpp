
// TransAppView.cpp : implementation of the CTransAppView class
//

#include "stdafx.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "TransApp.h"
#endif

#include "TransAppDoc.h"
#include "TransAppView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTransAppView

IMPLEMENT_DYNCREATE(CTransAppView, CFormView)

BEGIN_MESSAGE_MAP(CTransAppView, CFormView)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

// CTransAppView construction/destruction

CTransAppView::CTransAppView()
	: CFormView(CTransAppView::IDD)
{
	// TODO: add construction code here

}

CTransAppView::~CTransAppView()
{
}

void CTransAppView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BOOL CTransAppView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CFormView::PreCreateWindow(cs);
}

void CTransAppView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	ResizeParentToFit();

}

void CTransAppView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CTransAppView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// CTransAppView diagnostics

#ifdef _DEBUG
void CTransAppView::AssertValid() const
{
	CFormView::AssertValid();
}

void CTransAppView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CTransAppDoc* CTransAppView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTransAppDoc)));
	return (CTransAppDoc*)m_pDocument;
}
#endif //_DEBUG


// CTransAppView message handlers
