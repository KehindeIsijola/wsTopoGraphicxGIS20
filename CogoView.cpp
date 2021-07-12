// CogoView.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGISDoc.h"
#include "Resource.h"
#include "CogoView.h"

//#import "C:\dev\MapWinGIS\MapWinGIS.ocx" rename("GetObject", "GISGetObject")
/*rename_namespace("mapWindow")*/ 
// CCogoView

IMPLEMENT_DYNCREATE(CCogoView,CView)

CCogoView::CCogoView()
{
}

CCogoView::~CCogoView()
{
}

BEGIN_MESSAGE_MAP(CCogoView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CCogoView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
    ON_COMMAND(ID_ZOOM_OUT, &CCogoView::OnZoomOut)
    ON_WM_CREATE()
END_MESSAGE_MAP()

void CCogoView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CCogoView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CCogoView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CCogoView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

void CCogoView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CCogoView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	//theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}

void CCogoView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

		if(m_Map.m_hWnd == NULL)return;
		if(IsWindow(m_Map.m_hWnd))
		{
			CRect rect;
			GetClientRect(&rect);
			m_Map.MoveWindow(rect,FALSE);
			m_Map.ZoomToPrev();
		}
}

// CCogoView diagnostics

#ifdef _DEBUG
void CCogoView::AssertValid() const
{
	CView::AssertValid();
}

#ifndef _WIN32_WCE
void CCogoView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif

CTopoGraphicxGISDoc* CCogoView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTopoGraphicxGISDoc)));
	return (CTopoGraphicxGISDoc*)m_pDocument;
}
#endif //_DEBUG


// CCogoView message handlers


void CCogoView::OnZoomOut()
    {
    // TODO: Add your command handler code here
    }


BOOL CCogoView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CMFCApplication1View drawing

void CCogoView::OnDraw(CDC* /*pDC*/)
{
	CTopoGraphicxGISDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
}





int CCogoView::OnCreate(LPCREATESTRUCT lpCreateStruct)
    {
    if (CView::OnCreate(lpCreateStruct) == -1)
        return -1;

    // TODO:  Add your specialized creation code here
		CRect rect;
		GetClientRect(&rect);
		m_Map.Create(NULL,WS_CHILD | WS_VISIBLE | WS_BORDER,rect,this,IDC_MAP1);

    return 0;
    }
