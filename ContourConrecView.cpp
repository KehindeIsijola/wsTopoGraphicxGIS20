// ContourView.cpp : implementation file
//

#include "stdafx.h"
#include "ContourConrecView.h"
#include "TopoGraphicxGIS.h"
#include "ContourConrec.h"
#include "MainFrm.h"
#include <fstream>
#include "tpms/CSVFile.h"//for tpms.dll

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
static COLORREF Colors[11] = { RGB(127, 127, 127), RGB(0, 0, 127), RGB(0, 0, 255), RGB(0, 127, 127), RGB(0, 255, 0), 
						RGB(127, 127, 0), RGB(255, 255, 0), RGB(0, 255, 255), RGB(255, 0, 255), RGB(255, 127, 0), 
						RGB(255, 0, 0) };

const int FLAT_HEIGHT = 600;
const int LEGEND_WIDTH = 200;
enum { SCALE = 0, TRANSLATE, ROTATE, SHEAR, REFLECT, NORMAL };

#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */
#pragma warning(disable : 4244) /* Ignore warnings for types macro redefinition */
/////////////////////////////////////////////////////////////////////////////
// CContourView

IMPLEMENT_DYNCREATE(CContourConrecView, CScrollView)

CContourConrecView::CContourConrecView() :
	m_pImage(NULL),
	m_bImageReady(false),
	m_nZoom(3),
	m_nBaseWidth(208),
	m_nBaseHeight(208),
	m_nNumOfLevels(11),
	m_bLegend(true),
	m_bValues(true)
{
	m_bGrid = TRUE;
	m_gridColor = RGB(0, 0, 128);

}

CContourConrecView::~CContourConrecView()
{
	if(m_pImage)
		delete m_pImage;
}


BEGIN_MESSAGE_MAP(CContourConrecView, CScrollView)
	//{{AFX_MSG_MAP(CContourConrecView)
	ON_COMMAND(ID_SHOWVALUES, OnShowvalues)
	ON_COMMAND(ID_SHOWLEGEND, OnShowlegend)
	ON_UPDATE_COMMAND_UI(ID_SHOWVALUES, OnUpdateShowvalues)
	ON_UPDATE_COMMAND_UI(ID_SHOWLEGEND, OnUpdateShowlegend)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_FILE_SAVE, OnFileSave)
	ON_COMMAND(ID_ZOOM_PAN, &CContourConrecView::OnZoomPan)
	ON_COMMAND(ID_ZOOM_OUT, &CContourConrecView::OnZoomOut)
	ON_COMMAND(ID_ZOOM_IN, &CContourConrecView::OnZoomIn)
	ON_COMMAND(ID_ZOOM_EXTENT, &CContourConrecView::OnZoomExtent)
	//}}AFX_MSG_MAP
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CContourView drawing

void CContourConrecView::DrawGrid(CDC* pDC)
{
	CContourConrecDoc* pDoc = GetDocument();

	COLORREF oldBkColor = pDC->SetBkColor(pDoc->GetPaperColor());

	CRect rect;
	rect.left = -pDoc->GetSize().cx / 2;
	rect.top = pDoc->GetSize().cy / 2;
	rect.right = pDoc->GetSize().cx;
	rect.bottom = -pDoc->GetSize().cy;

	// Center lines
	CPen penDash;
	penDash.CreatePen(PS_DASH, 0, m_gridColor);
	CPen* pOldPen = pDC->SelectObject(&penDash);
/*
	pDC->MoveTo(rect.left, rect.top);
	pDC->LineTo(rect.left, rect.bottom);
	pDC->MoveTo(rect.left, rect.right);
	pDC->LineTo(rect.right, rect.top);

	// Major unit lines
	CPen penDot;
	penDot.CreatePen(PS_DOT, 0, m_gridColor);
	pDC->SelectObject(&penDot);

	for (int x = rect.left / 100 * 100; x < rect.right; x += 100)
	{
		if (x != 0)
		{
			pDC->MoveTo(x, rect.top);
			pDC->LineTo(x, rect.bottom);
		}
	}

	for (int y = rect.top / 100 * 100; y < rect.bottom; y += 100)
	{
		if (y != 0)
		{
			pDC->MoveTo(rect.left, y);
			pDC->LineTo(rect.right, y);
		}
	}

	// Outlines
	CPen penSolid;
	penSolid.CreatePen(PS_SOLID, 0, m_gridColor);
	pDC->SelectObject(&penSolid);
	pDC->MoveTo(rect.left, rect.top);
	pDC->LineTo(rect.right, rect.top);
	pDC->LineTo(rect.right, rect.bottom);
	pDC->LineTo(rect.left, rect.bottom);
	pDC->LineTo(rect.left, rect.top);
	*/
	CPen PenBlack(PS_SOLID, 1, RGB(0, 0, 0));
	pDC->SelectObject(PenBlack);

	pDC->MoveTo(21, 20);
	pDC->LineTo(21, 75);
	// Up arrow
	pDC->MoveTo(16, 75);
	pDC->LineTo(21, 90);
	pDC->LineTo(26, 75);
	pDC->LineTo(16, 75);

	pDC->MoveTo(21, 22);
	pDC->LineTo(75, 22);
	// Right arrow
	pDC->MoveTo(75, 17);
	pDC->LineTo(90, 22);
	pDC->LineTo(75, 27);
	pDC->LineTo(75, 17);

	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(RGB(0, 0, 0));
	pDC->TextOut(16, 114, L"Y");
	pDC->TextOut(100, 32, L"X");
	pDC->Rectangle(15, 15, 30, 30);
	pDC->SelectObject(pOldPen);
	pDC->SetBkColor(oldBkColor);
}
void CContourConrecView::OnViewGrid()
{
	m_bGrid = !m_bGrid;
	Invalidate(FALSE);
}

void CContourConrecView::OnUpdateViewGrid(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_bGrid);

}

void CContourConrecView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo)
{
	// set the origin of the coordinate system to the center of the page
	CScrollView::OnPrepareDC(pDC, pInfo);
	CPoint ptOrg;
	ptOrg.x = GetDocument()->GetSize().cx;
	ptOrg.y = GetDocument()->GetSize().cy;

	// ptOrg is in logical coordinates
	pDC->SetMapMode(MM_ISOTROPIC);
	pDC->SetViewportOrg(ptOrg.x / 2, ptOrg.y/2);
	pDC->SetWindowExt(100, 100);
	pDC->SetViewportExt(pDC->GetDeviceCaps(LOGPIXELSX), -pDC->GetDeviceCaps(LOGPIXELSY));

//	pDC->SetViewportOrg(0, 440);
//	pDC->SetWindowExt(480, -480);
//	pDC->SetViewportExt(440, 680);

//	pDC->OffsetWindowOrg(-ptOrg.x, ptOrg.y);

}

BOOL CContourConrecView::OnScrollBy(CSize sizeScroll, BOOL bDoScroll)
{
	// do the scroll
	if (!CScrollView::OnScrollBy(sizeScroll, bDoScroll))
		return FALSE;

	return TRUE;
}

void CContourConrecView::OnDraw(CDC* pDC)
{

	CContourConrecDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	CDC dc;
	CDC* pDrawDC = pDC;
	CBitmap bitmap;
	CBitmap* pOldBitmap = 0;

	// only paint the rect that needs repainting
	CRect client;
	pDC->GetClipBox(client);
	CRect rect = client;
	DocToClient(rect);

	if (!pDC->IsPrinting())
	{
		// draw to offscreen bitmap for fast looking repaints
		if (dc.CreateCompatibleDC(pDC))
		{
			if (bitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height()))
			{
				OnPrepareDC(&dc, NULL);
				pDrawDC = &dc;

				// offset origin more because bitmap is just piece of the whole drawing
				dc.OffsetViewportOrg(-rect.left, -rect.top);
				pOldBitmap = dc.SelectObject(&bitmap);
				dc.SetBrushOrg(rect.left % 8, rect.top % 8);

				// might as well clip to the same rectangle
				dc.IntersectClipRect(client);
			}
		}
	}

	// paint background
	CBrush brush;
	if (!brush.CreateSolidBrush(pDoc->GetPaperColor()))
		return;

	brush.UnrealizeObject();
	pDrawDC->FillRect(client, &brush);

	if (!pDC->IsPrinting() && m_bGrid)
		DrawGrid(pDrawDC);

//	pDoc->Draw(pDrawDC, this);

	if (pDrawDC != pDC)
	{
		dc.SetViewportOrg(0, 0);
		dc.SetWindowOrg(0, 0);
		dc.SetMapMode(MM_TEXT);
		pDC->BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &dc, 0, 0, SRCCOPY);
		dc.SelectObject(pOldBitmap);
	}
	
}
void CContourConrecView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	OnDraw(pDC);
}

/////////////////////////////////////////////////////////////////////////////
// CContourConrecView diagnostics

#ifdef _DEBUG
void CContourConrecView::AssertValid() const
{
	CView::AssertValid();
}

void CContourConrecView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CContourConrecDoc* CContourConrecView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CContourConrecDoc)));
	return (CContourConrecDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CContourConrecView message handlers
void CContourConrecView::ClientToDoc(CPoint& point)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.DPtoLP(&point);
}

void CContourConrecView::ClientToDoc(CRect& rect)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.DPtoLP(rect);
	ASSERT(rect.left <= rect.right);
	ASSERT(rect.bottom <= rect.top);
}

void CContourConrecView::DocToClient(CPoint& point)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.LPtoDP(&point);
}

void CContourConrecView::DocToClient(CRect& rect)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.LPtoDP(rect);
	rect.NormalizeRect();
}

void CContourConrecView::OnInitialUpdate() 
{
	CScrollView::OnInitialUpdate();

	CSize size = GetDocument()->GetSize();
	SetScrollSizes(MM_TEXT, size);
	CContourConrecDoc* pDoc = GetDocument();

	// TODO: Add your specialized code here and/or call the base class
	CTopoGraphicxGISApp* pApp = static_cast<CTopoGraphicxGISApp*>(::AfxGetApp());
	int nDia = pApp->m_nDiameter;
	int nDiameter = 200;
	if(nDia == 1)
		nDiameter = 300;

	CWaitCursor wait;

	vector<Point3D>& input = const_cast<vector<Point3D>&>(pDoc->m_ir.Get3DPoints());
	pDoc->_myFile = pDoc->thisDocFilePath;

	pDoc->_rub = pDoc->m_ir.GetRows();
	pDoc->_cub = pDoc->m_ir.GetCols();
	const int nc = 6;
	int lineLength = pDoc->m_ir.GetBytes();
	int lineLength0 = pDoc->m_ir.GetStartBytes();
	pDoc->_max_x = pDoc->m_ir.GetMaxX();
	pDoc->_min_x = pDoc->m_ir.GetMinX();
	pDoc->_max_y = pDoc->m_ir.GetMaxY();
	pDoc->_min_y = pDoc->m_ir.GetMinY();


	
//	CRaster* rInput = (CRaster*)pDoc->m_ir.Get3DRaster();
//	Interpolater* pInterpolater = NULL;
//	if(nInterpolater == 0)
//		pInterpolater = new InverseDist(200, 4);
//	else if(nInterpolater == 1)
//		pInterpolater = new Kriging(input.begin(), input.end(), 4);

	int nRadius = nDiameter / 2;
//	for(int i=0; i<nDiameter; i++) {
//		for(int j=0; j<nDiameter; j++) {
//			double z = pInterpolater->GetInterpolatedZ(j - nRadius, i - nRadius, input.begin(), input.end());
//			vecZs.push_back(z);			
//		}
//	}

	m_dThickMax = 5;
	m_dThickMin = 0;
	pDoc->map->generate_levels(m_dThickMin, m_dThickMax, m_nNumOfLevels);

	vector<float>::iterator iter;
	iter = max_element(pDoc->map->levels.begin(), pDoc->map->levels.end());
	pDoc->map->m_dThickMax = *iter;
	iter = min_element(pDoc->map->levels.begin(), pDoc->map->levels.end());
	pDoc->map->m_dThickMin = *iter;
	double interval = (m_dThickMax - m_dThickMin) / (m_nNumOfLevels - 1);


	// fill in CDib structure
	//int isize = nDiameter * nDiameter;
	int iWidthBytes = ((nDiameter * 24 + 15) & ~15) >> 3 ;
	DWORD dwImgSize = iWidthBytes * nDiameter;

	// Data bits
//	LPBYTE pDibBits;
//	pDibBits = new BYTE[dwImgSize];
//	LPBYTE pBit = pDibBits;

/*
	for(int i=0; i<(int)contour.n_levels; i++) {
		double z = contour.level[i];
		int index = (int)((z - m_dThickMin) / interval);
		*pBit = GetBValue(Colors[index]);
		pBit++;
		*pBit = GetGValue(Colors[index]);
		pBit++;
		*pBit = GetRValue(Colors[index]);
		pBit++;
	}
*/
//	printf("Consolidating Vectors\n");
//	map->consolidate();
	m_pImage = new CBitmap();

	try {
		m_pImage->CreateBitmap(nDiameter, nDiameter, 24, 1,  NULL);
	} catch(CImageException& e) 
	{
		CString s(e.what());
		AfxMessageBox(s);
//		delete[] pDibBits;
		return;
	}
	m_bImageReady = true;
//	ResizeFrame();
}

void CContourConrecView::ResizeFrame()
{
	CMDIChildWnd* pChild = static_cast<CMDIChildWnd*>(GetParent());
	int nWidth = m_nBaseWidth * m_nZoom + 2*(::GetSystemMetrics(SM_CXSIZEFRAME)+::GetSystemMetrics(SM_CXEDGE));
	int nHeight = m_nBaseHeight * m_nZoom + 2*(::GetSystemMetrics(SM_CYSIZEFRAME)+::GetSystemMetrics(SM_CYEDGE))
		+ ::GetSystemMetrics(SM_CYCAPTION);
	if(m_bLegend)
		nWidth += LEGEND_WIDTH;

	WINDOWPLACEMENT wp;
	pChild->GetWindowPlacement(&wp);
	pChild->MoveWindow(wp.rcNormalPosition.left, wp.rcNormalPosition.top, nWidth, nHeight);
}

void CContourConrecView::DrawValues(CDC* pDC)
{
	CContourConrecDoc* pDoc = GetDocument();
	vector<Point3D>& input = const_cast<vector<Point3D>&>(pDoc->m_ir.Get3DPoints());

	CBrush br;
	br.CreateSolidBrush(RGB(0, 0, 0));
	CBrush* pOld;
	pOld = pDC->SelectObject(&br);
	CString thickness;
	pDC->SetBkMode(TRANSPARENT);
	
	for(int i=0; i<(int)input.size(); i++) {
		int x1 = (int)(m_nZoom*(input[i].x+m_nBaseWidth/2-1));
		int y1 = (int)(m_nZoom*(0.5 * m_nBaseHeight-input[i].y+1));
		int x2 = (int)(m_nZoom*(input[i].x+m_nBaseWidth/2+1));
		int y2 = (int)(m_nZoom*(0.5 * m_nBaseHeight-input[i].y-1));
		pDC->Ellipse(x1, y1, x2, y2);
		thickness.Format(_T("%4.2f"), input[i].z);
		pDC->TextOut(x1-20, y1+4, thickness);
	}
	pDC->SelectObject(pOld);
}

void CContourConrecView::DrawLegend(CDC* pDC)
{
	const int RECT_HEIGHT = 18;
	const int RECT_WIDTH = 40;

	int x1 = m_nZoom * m_nBaseWidth + 10;
	pDC->Rectangle(x1, 16, x1+164, (m_nNumOfLevels+1)*(RECT_HEIGHT+2));
	CString thickness;
	double interval = (m_dThickMax - m_dThickMin) / m_nNumOfLevels;
	for(int i=0; i<m_nNumOfLevels; i++) {
		CBrush br;
		br.CreateSolidBrush(Colors[i]);
		pDC->SelectObject(&br);
		pDC->Rectangle(x1+3, 20+i*20, x1+RECT_WIDTH, 30+i*20);
		thickness.Format(_T("%4.2f - %4.2f"), m_dThickMin+(i*interval), m_dThickMin+((i+1)*interval));
		pDC->TextOut(x1+RECT_WIDTH+4, 20+i*20, thickness);
	}
}

void CContourConrecView::OnShowvalues()
{
	// TODO: Add your command handler code here
	m_bValues = !m_bValues;
	Invalidate();
}

void CContourConrecView::OnShowlegend()
{
	// TODO: Add your command handler code here
	m_bLegend = !m_bLegend;
	Invalidate();
	ResizeFrame();
}

void CContourConrecView::OnUpdateShowvalues(CCmdUI* pCmdUI)
{
	// TODO: Add your command update UI handler code here
	pCmdUI->SetCheck(m_bValues);
}

void CContourConrecView::OnUpdateShowlegend(CCmdUI* pCmdUI)
{
	// TODO: Add your command update UI handler code here
	pCmdUI->SetCheck(m_bLegend);
}
void CContourConrecView::SetPageSize(CSize size)
{
	CClientDC dc(this);
	size.cx = MulDiv(size.cx, dc.GetDeviceCaps(LOGPIXELSX), 100);
	size.cy = MulDiv(size.cy, dc.GetDeviceCaps(LOGPIXELSY), 100);
//	size.cx = MulDiv(dc.GetDeviceCaps(HORZSIZE), 1000, 254);
//	size.cy = MulDiv(dc.GetDeviceCaps(VERTSIZE), 1000, 254);
	SetScrollSizes(MM_LOENGLISH, size);
	Invalidate();
//	GetDocument()->UpdateAllViews(NULL, HINT_UPDATE_WINDOW, NULL);
}

void CContourConrecView::OnEditCopy()
{
	// TODO: Add your command handler code here
	if(!m_bImageReady)
		return;
	CWaitCursor wait;

	CClientDC scrDC(this);
	CDC memDC;           // screen DC and memory DC
	CBitmap bitmap;
	CBitmap* pOldBitmap;  // handles to deice-dependent bitmaps

	CRect rect;
	GetClientRect(&rect);

	memDC.CreateCompatibleDC(&scrDC);
	/* create a bitmap compatible with the screen DC */
	bitmap.CreateCompatibleBitmap(&scrDC, rect.Width(), rect.Height());

	pOldBitmap = memDC.SelectObject(&bitmap);// select new bitmap into memory DC

	memDC.BitBlt(0, 0, rect.Width(), rect.Height(), &scrDC, 0, 0, SRCCOPY);
	HBITMAP hBitmap = (HBITMAP)bitmap.Detach();

	memDC.SelectObject(pOldBitmap);

	// Place the copy on the clipboard.
	::OpenClipboard(m_hWnd);
    ::EmptyClipboard();
    ::SetClipboardData(CF_BITMAP, hBitmap);
    ::CloseClipboard();

	// clean up 
	memDC.DeleteDC();
}

void CContourConrecView::OnFileSave()
{
	// TODO: Add your command handler code here
	CWaitCursor wait;

	CClientDC scrDC(this);
	CDC memDC;           // screen DC and memory DC
	CBitmap bitmap;
	CBitmap* pOldBitmap;  // handles to deice-dependent bitmaps

	CRect rect;
	GetClientRect(&rect);

	memDC.CreateCompatibleDC(&scrDC);
	bitmap.CreateCompatibleBitmap(&scrDC, rect.Width(), rect.Height());

	pOldBitmap = memDC.SelectObject(&bitmap);// select new bitmap into memory DC

	memDC.BitBlt(0, 0, rect.Width(), rect.Height(), &scrDC, 0, 0, SRCCOPY);

	TCHAR szFilters[] = _T ("bmp files (*.bmp)|*.bmp|All files (*.*)|*.*||");
	CFileDialog dlg(FALSE, _T ("bmp"), _T ("*.bmp"), OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		szFilters);
	
	CString filename;
	if(dlg.DoModal() == IDOK)
		filename = dlg.GetPathName();
	else
		return;
 
	CDib dib;
	try {
		dib.Create(&bitmap);
		dib.Save(filename);
	} catch(CImageException& e) 
	{
		CString s(e.what());
		AfxMessageBox(s);
	}

	memDC.SelectObject(pOldBitmap);
	memDC.DeleteDC();

	CContourConrecDoc* pDoc = GetDocument();
	pDoc->SetTitle(dlg.GetFileName());
}

void CContourConrecView::OnMouseMove(UINT nFlags, CPoint point)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	// set the origin of the coordinate system to the center of the page
	// ptOrg is in logical coordinates
//	CPoint ptOrg;
//	ptOrg.x = GetDocument()->GetSize().cx;
//	ptOrg.y = GetDocument()->GetSize().cy;
//	dc.SetMapMode(MM_ISOTROPIC);

//	dc.SetViewportOrg(ptOrg.x / 4, ptOrg.y/2);
//	dc.SetWindowExt(100, 100);
//	dc.SetViewportExt(dc.GetDeviceCaps(LOGPIXELSX), -dc.GetDeviceCaps(LOGPIXELSY));

	
//	dc.SetViewportOrg(0, 440);
//	dc.SetWindowExt(480, 480);
//	dc.SetViewportExt(440, -680);

	dc.DPtoLP(&point);
	// TODO: Add your message handler code here and/or call default
	((CMainFrame*)AfxGetMainWnd())->m_XPos.Format(_T("E:%8d"), point.x);
	((CMainFrame*)AfxGetMainWnd())->m_YPos.Format(_T("N:%8d"), point.y);

	CScrollView::OnMouseMove(nFlags, point);
}
void CContourConrecView::TransformAndDraw(int iTransform, CDC* pDC)
{
	XFORM xForm;
//	RECT rect;

	// Retrieve a DC handle for the application's window.  

	// Set the mapping mode to LOENGLISH. This moves the  
	// client area origin from the upper left corner of the  
	// window to the lower left corner (this also reorients  
	// the y-axis so that drawing operations occur in a true  
	// Cartesian space). It guarantees portability so that  
	// the object drawn retains its dimensions on any display.  

	pDC->SetGraphicsMode(GM_ADVANCED);
//	pDC->SetMapMode(MM_LOENGLISH);

	// Set the appropriate world transformation (based on the  
	// user's menu selection).  

	switch (iTransform)
	{
	case SCALE:        // Scale to 1/2 of the original size.  
		xForm.eM11 = (FLOAT) 0.5;
		xForm.eM12 = (FLOAT) 0.0;
		xForm.eM21 = (FLOAT) 0.0;
		xForm.eM22 = (FLOAT) 0.5;
		xForm.eDx = (FLOAT) 0.0;
		xForm.eDy = (FLOAT) 0.0;
		pDC->SetWorldTransform(&xForm);
		break;

	case TRANSLATE:   // Translate right by 3/4 inch.  
		xForm.eM11 = (FLOAT) 1.0;
		xForm.eM12 = (FLOAT) 0.0;
		xForm.eM21 = (FLOAT) 0.0;
		xForm.eM22 = (FLOAT) 1.0;
		xForm.eDx = (FLOAT) 75.0;
		xForm.eDy = (FLOAT) 0.0;
		pDC->SetWorldTransform(&xForm);
		break;

	case ROTATE:      // Rotate 30 degrees counterclockwise.  
		xForm.eM11 = (FLOAT) 0.8660;
		xForm.eM12 = (FLOAT) 0.5000;
		xForm.eM21 = (FLOAT)-0.5000;
		xForm.eM22 = (FLOAT) 0.8660;
		xForm.eDx = (FLOAT) 0.0;
		xForm.eDy = (FLOAT) 0.0;
		pDC->SetWorldTransform(&xForm);
		break;

	case SHEAR:       // Shear along the x-axis with a  
					  // proportionality constant of 1.0.  
		xForm.eM11 = (FLOAT) 1.0;
		xForm.eM12 = (FLOAT) 1.0;
		xForm.eM21 = (FLOAT) 0.0;
		xForm.eM22 = (FLOAT) 1.0;
		xForm.eDx = (FLOAT) 0.0;
		xForm.eDy = (FLOAT) 0.0;
		pDC->SetWorldTransform(&xForm);
		break;

	case REFLECT:     // Reflect about a horizontal axis.  
		xForm.eM11 = (FLOAT) 1.0;
		xForm.eM12 = (FLOAT) 0.0;
		xForm.eM21 = (FLOAT) 0.0;
		xForm.eM22 = (FLOAT)-1.0;
		xForm.eDx = (FLOAT) 0.0;
		xForm.eDy = (FLOAT) 0.0;
		pDC->SetWorldTransform(&xForm);
		break;

	case NORMAL:      // Set the unity transformation.  
		xForm.eM11 = (FLOAT) 1.0;
		xForm.eM12 = (FLOAT) 0.0;
		xForm.eM21 = (FLOAT) 0.0;
		xForm.eM22 = (FLOAT) 1.0;
		xForm.eDx = (FLOAT) 0.0;
		xForm.eDy = (FLOAT) 0.0;
		pDC->SetWorldTransform(&xForm);
		break;

	}

	/*
	// Find the midpoint of the client area.  

	GetClientRect(hWnd, (LPRECT)&rect);
	DPtoLP(hDC, (LPPOINT)&rect, 2);

	// Select a hollow brush.  

	SelectObject(hDC, GetStockObject(HOLLOW_BRUSH));

	// Draw the exterior circle.  

	Ellipse(hDC, (rect.right / 2 - 100), (rect.bottom / 2 + 100),
		(rect.right / 2 + 100), (rect.bottom / 2 - 100));

	// Draw the interior circle.  

	Ellipse(hDC, (rect.right / 2 - 94), (rect.bottom / 2 + 94),
		(rect.right / 2 + 94), (rect.bottom / 2 - 94));

	// Draw the key.  

	Rectangle(hDC, (rect.right / 2 - 13), (rect.bottom / 2 + 113),
		(rect.right / 2 + 13), (rect.bottom / 2 + 50));
	Rectangle(hDC, (rect.right / 2 - 13), (rect.bottom / 2 + 96),
		(rect.right / 2 + 13), (rect.bottom / 2 + 50));

	// Draw the horizontal lines.  

	MoveToEx(hDC, (rect.right / 2 - 150), (rect.bottom / 2 + 0), NULL);
	LineTo(hDC, (rect.right / 2 - 16), (rect.bottom / 2 + 0));

	MoveToEx(hDC, (rect.right / 2 - 13), (rect.bottom / 2 + 0), NULL);
	LineTo(hDC, (rect.right / 2 + 13), (rect.bottom / 2 + 0));

	MoveToEx(hDC, (rect.right / 2 + 16), (rect.bottom / 2 + 0), NULL);
	LineTo(hDC, (rect.right / 2 + 150), (rect.bottom / 2 + 0));

	// Draw the vertical lines.  

	MoveToEx(hDC, (rect.right / 2 + 0), (rect.bottom / 2 - 150), NULL);
	LineTo(hDC, (rect.right / 2 + 0), (rect.bottom / 2 - 16));

	MoveToEx(hDC, (rect.right / 2 + 0), (rect.bottom / 2 - 13), NULL);
	LineTo(hDC, (rect.right / 2 + 0), (rect.bottom / 2 + 13));

	MoveToEx(hDC, (rect.right / 2 + 0), (rect.bottom / 2 + 16), NULL);
	LineTo(hDC, (rect.right / 2 + 0), (rect.bottom / 2 + 150));

	ReleaseDC(hWnd, hDC);
	*/
}
void CContourConrecView::OnZoomPan()
{
	// TODO: Add your command handler code here
}


void CContourConrecView::OnZoomOut()
{
	//	m_map.Redraw();
		// TODO: Add your command handler code here
}


void CContourConrecView::OnZoomIn()
{
}


void CContourConrecView::OnZoomExtent()
{
	// TODO: Add your command handler code here
}

