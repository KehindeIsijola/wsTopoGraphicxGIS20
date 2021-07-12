// ContourDoc.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "ContourConrecDoc.h"
#include "ContourConrecView.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */

/////////////////////////////////////////////////////////////////////////////
// CContourDoc

IMPLEMENT_DYNCREATE(CContourConrecDoc, CDocument)

CContourConrecDoc::CContourConrecDoc()
{
	m_nMapMode = MM_ISOTROPIC;
	m_paperColorLast = m_paperColor = RGB(255, 255, 255);
	ComputePageSize();
	map = new CContourMap();

}
/////////////////////////////////////////////////////////////////////////////
// CDrawDoc implementation
void CContourConrecDoc::ComputePageSize()
{
	CSize new_size(850, 1100);  // 8.5" x 11" default

	CPrintDialog dlg(FALSE);
	if (AfxGetApp()->GetPrinterDeviceDefaults(&dlg.m_pd))
	{
		// GetPrinterDC returns a HDC so attach it
		CDC dc;
		HDC hDC = dlg.CreatePrinterDC();
		ASSERT(hDC != NULL);
		dc.Attach(hDC);

		// Get the size of the page in loenglish
		new_size.cx = MulDiv(dc.GetDeviceCaps(HORZSIZE), 1000, 254);
		new_size.cy = MulDiv(dc.GetDeviceCaps(VERTSIZE), 1000, 254);
	}

#ifndef SHARED_HANDLERS
	// if size changed then iterate over views and reset
	if (new_size != m_size)
	{
		m_size = new_size;
		POSITION pos = GetFirstViewPosition();
		while (pos != NULL)
			((CContourConrecView*)GetNextView(pos))->SetPageSize(m_size);
	}
#endif
}
void CContourConrecDoc::Draw(CDC* pDC, CContourConrecView* pView)
{

	CSize szPage = m_rectDocumentBounds.Size();
	pDC->FillSolidRect(CRect(CPoint(0, 0), szPage), m_paperColor);

//	pDC->SetMapMode(MM_LOENGLISH);
	pDC->SetMapMode(MM_ISOTROPIC);

//	CSize dwExtent = pDC->GetViewportExt();
//	pDC->SetViewportExt(dwExtent);
//	pDC->SetViewportOrg(dwExtent.cx / 2, -dwExtent.cy / 2);

//	pDC->SetMapMode(MM_ISOTROPIC);
//	pDC->SetWindowExt(100, 100);
//	pDC->SetViewportExt(pDC->GetDeviceCaps(LOGPIXELSX), pDC->GetDeviceCaps(LOGPIXELSY));
//	pDC->SetViewportExt(szPage.cx / 2, szPage.cy / 2);
//	pDC->SetWindowOrg(szPage.cx / 2, szPage.cy / 2);

//	pDC->OffsetWindowOrg(-szPage.cx / 2, szPage.cy / 2);

//	Draw(pDC, NULL);
	map->contour(pView, _myFile , _rub, _cub, _max_x, _min_x, _max_y, _min_y, pDC);

//	pDC->SetViewportOrg(0, 0);
//	pDC->SetWindowOrg(0, 0);
//	pDC->SetMapMode(MM_TEXT);

}

// point is in logical coordinates
void CContourConrecDoc::Draw(CDC* pDC)
{
	CSize szPage = m_rectDocumentBounds.Size();
	pDC->FillSolidRect(CRect(CPoint(0, 0), szPage), m_paperColor);

//	pDC->SetMapMode(MM_LOMETRIC);
//	pDC->SetViewportExt(pDC->GetDeviceCaps(LOGPIXELSX),
//		pDC->GetDeviceCaps(LOGPIXELSY));

//	pDC->SetWindowExt(100, -100);
//	pDC->OffsetWindowOrg(-szPage.cx / 2, szPage.cy / 2);

	Draw(pDC, NULL);

//	pDC->SetViewportOrg(0, 0);
//	pDC->SetWindowOrg(0, 0);
//	pDC->SetMapMode(MM_TEXT);
}

void CContourConrecDoc::OnViewPaperColor()
{
#ifndef SHARED_HANDLERS
	COLORREF color = ((CMainFrame*)AfxGetMainWnd())->GetColorFromColorButton(ID_VIEW_PAPERCOLOR);
	m_paperColor = color == (COLORREF)-1 ? RGB(255, 255, 255) : color;
	m_paperColorLast = m_paperColor;

	SetModifiedFlag();
	UpdateAllViews(NULL);
#endif
}

BOOL CContourConrecDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
	return TRUE;
}

CContourConrecDoc::~CContourConrecDoc()
{
}


BEGIN_MESSAGE_MAP(CContourConrecDoc, CDocument)
	//{{AFX_MSG_MAP(CContourConrecDoc)
//	ON_COMMAND(ID_VIEW_PAPERCOLOR, OnViewPaperColor)
	// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CContourConrecDoc diagnostics

#ifdef _DEBUG
void CContourConrecDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CContourConrecDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CContourConreDoc serialization

void CContourConrecDoc::Serialize(CArchive& ar)
{
	CContourConrecView* pView = static_cast<CContourConrecView*>(m_viewList.GetHead());

	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CContourConreDoc commands

void CContourConrecDoc::Init(LPCTSTR lpszPathName)
{
	m_ir.ReadIn(lpszPathName);
	thisDocFilePath = lpszPathName;
	SetTitle(_T("Untitled.bmp"));
}
