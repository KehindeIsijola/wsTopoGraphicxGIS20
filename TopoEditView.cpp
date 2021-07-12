// TopoEditView.cpp : implementation of the CTopoEditView class
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"

#include "TopoEditDoc.h"
#include "TopoEditView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTopoEditView

IMPLEMENT_DYNCREATE(CTopoEditView, CEditView)

BEGIN_MESSAGE_MAP(CTopoEditView, CEditView)
	//{{AFX_MSG_MAP(CTopoEditView)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CEditView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CEditView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CEditView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTopoEditView construction/destruction

CTopoEditView::CTopoEditView()
{
	// TODO: add construction code here

}

CTopoEditView::~CTopoEditView()
{
}

BOOL CTopoEditView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	BOOL bPreCreated = CEditView::PreCreateWindow(cs);
	cs.style &= ~(ES_AUTOHSCROLL|WS_HSCROLL);	// Enable word-wrapping

	return bPreCreated;
}

/////////////////////////////////////////////////////////////////////////////
// CTopoEditView drawing

void CTopoEditView::OnDraw(CDC* pDC)
{
	CTopoEditDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	// TODO: add draw code for native data here
}

/////////////////////////////////////////////////////////////////////////////
// CTopoEditView printing

BOOL CTopoEditView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default CEditView preparation
	return CEditView::OnPreparePrinting(pInfo);
}

void CTopoEditView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	// Default CEditView begin printing.
	CEditView::OnBeginPrinting(pDC, pInfo);
}

void CTopoEditView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	// Default CEditView end printing
	CEditView::OnEndPrinting(pDC, pInfo);
}

/////////////////////////////////////////////////////////////////////////////
// CTopoEditView diagnostics

#ifdef _DEBUG
void CTopoEditView::AssertValid() const
{
	CEditView::AssertValid();
}

void CTopoEditView::Dump(CDumpContext& dc) const
{
	CEditView::Dump(dc);
}

CTopoEditDoc* CTopoEditView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTopoEditDoc)));
	return (CTopoEditDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTopoEditView message handlers
