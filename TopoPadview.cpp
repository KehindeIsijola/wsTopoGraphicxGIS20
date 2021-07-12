// TopoPadview.cpp : implementation of the CTopoPadView class
//
// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "TopoGraphicxGISDoc.h"
#include "InsPreview.h"
#include "Tpms\Calculator.h"
#include "tpms\tpms.h"
#include "TopoPaditem.h"
#include "TopoPadCntrItem.h"
#include "linkitem.h"
#include "tabstop.h"
#include <afxpriv.h>
#include <stdlib.h>
#include "TopoPadview.h"
#include "ContourConrecDoc.h"
#include "ContourDoc.h"
#include "TopoGraphicxGISView.h"

#include "3DContourDoc.h"
#define WM_USER_GETREPORT (WM_USER + 67)

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTopoPadView

IMPLEMENT_DYNCREATE(CTopoPadView, CEditView)

BEGIN_MESSAGE_MAP(CTopoPadView, CEditView)
	//{{AFX_MSG_MAP(CTopoPadView)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_SETFOCUS()
	ON_WM_SIZE()
	ON_WM_RBUTTONDOWN()
	ON_WM_TIMER()
	ON_WM_COPYDATA()
	ON_WM_CONTEXTMENU()

	ON_COMMAND(ID_CHOOSE_FONT, &CTopoPadView::OnChooseFont)
	ON_COMMAND(ID_WORD_WRAP, &CTopoPadView::OnWordWrap)
	ON_UPDATE_COMMAND_UI(ID_WORD_WRAP, &CTopoPadView::OnUpdateWordWrap)
	ON_COMMAND(ID_CHOOSE_PRINT_FONT, &CTopoPadView::OnChoosePrintFont)
	ON_COMMAND(ID_MIRROR_DISPLAY_FONT, &CTopoPadView::OnMirrorDisplayFont)
	ON_UPDATE_COMMAND_UI(ID_MIRROR_DISPLAY_FONT, &CTopoPadView::OnUpdateMirrorDisplayFont)
	ON_UPDATE_COMMAND_UI(ID_CHOOSE_PRINT_FONT, &CTopoPadView::OnUpdateChoosePrintFont)
	ON_CONTROL_REFLECT(EN_CHANGE, &CTopoPadView::OnEditChange)
	ON_COMMAND(ID_EDIT_COPY, &CTopoPadView::OnEditCopy)
	ON_COMMAND(ID_EDIT_CUT, &CTopoPadView::OnEditCut)
	ON_COMMAND(ID_FILE_PRINT, CEditView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CEditView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CEditView::OnFilePrintPreview)
	//ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)
	ON_COMMAND(ID_SET_TABSTOPS, &CTopoPadView::OnSetTabStops)
		
	ON_COMMAND(ID_OLE_INSERT_NEW, &CTopoPadView::OnInsertObject)
	ON_COMMAND(ID_CANCEL_EDIT_CNTR, &CTopoPadView::OnCancelEditCntr)
	ON_COMMAND(ID_PAGE_SETUP, &CTopoPadView::OnPageSetup)
	ON_COMMAND(ID_TOOLS_CALCULATOR, &CTopoPadView::OnProcessCalculator)
	ON_COMMAND(ID_HELP_REPORTHELP, &CTopoPadView::OnHelpReporthelp)
	ON_MESSAGE(WM_USER_GETREPORT, &CTopoPadView::OnGetReportData)
	/*	ON_COMMAND(ID_FILE_SAVEASTEXT, OnFileSaveastext)
		ON_COMMAND(ID_FILE_ENCRIPTED, OnFileEncripted)
		ON_UPDATE_COMMAND_UI(ID_FILE_SAVEASTEXT, OnUpdateFileSaveastext)
		ON_UPDATE_COMMAND_UI(ID_FILE_ENCRIPTED, OnUpdateFileEncripted)
	*/
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, &CTopoPadView::OnUpdateFilePrint)
	ON_COMMAND(ID_BTN_DXF, &CTopoPadView::OnBtnDxf)
	ON_UPDATE_COMMAND_UI(ID_BTN_DXF, &CTopoPadView::OnUpdateBtnDxf)
	ON_COMMAND(ID_PROCESS_INSERTTEXTTEMPLATE, &CTopoPadView::OnProcessInserttexttemplate)
END_MESSAGE_MAP()

UINT CTopoPadView::m_nDefTabStops;
UINT CTopoPadView::m_nDefTabStopsOld;
BOOL CTopoPadView::m_bDefWordWrap;
BOOL CTopoPadView::m_bDefWordWrapOld;
LOGFONT NEAR CTopoPadView::m_lfDefFont;
LOGFONT NEAR CTopoPadView::m_lfDefFontOld;
LOGFONT NEAR CTopoPadView::m_lfDefPrintFont;
LOGFONT NEAR CTopoPadView::m_lfDefPrintFontOld;

/////////////////////////////////////////////////////////////////////////////
// Static initialization/termination

static TCHAR BASED_CODE szSettings[] = _T("Settings");
static TCHAR BASED_CODE szTabStops[] = _T("TabStops");
static TCHAR BASED_CODE szFont[] = _T("Font");
static TCHAR BASED_CODE szPrintFont[] = _T("PrintFont");
static TCHAR BASED_CODE szHeight[] = _T("Height");
static TCHAR BASED_CODE szWeight[] = _T("Weight");
static TCHAR BASED_CODE szItalic[] = _T("Italic");
static TCHAR BASED_CODE szUnderline[] = _T("Underline");
static TCHAR BASED_CODE szPitchAndFamily[] = _T("PitchAndFamily");
static TCHAR BASED_CODE szCharSet[] = _T("CharSet");
static TCHAR BASED_CODE szFaceName[] = _T("FaceName");
static TCHAR BASED_CODE szSystem[] = _T("System");
static TCHAR BASED_CODE szWordWrap[] = _T("WordWrap");

static void GetProfileFont(LPCTSTR szSec, LOGFONT* plf)
{
	CWinApp* pApp = AfxGetApp();
	plf->lfHeight = pApp->GetProfileInt(szSec, szHeight, 0);
	if (plf->lfHeight != 0)
	{
		plf->lfWeight = pApp->GetProfileInt(szSec, szWeight, 0);
		plf->lfItalic = (BYTE)pApp->GetProfileInt(szSec, szItalic, 0);
		plf->lfUnderline = (BYTE)pApp->GetProfileInt(szSec, szUnderline, 0);
		plf->lfPitchAndFamily = (BYTE)pApp->GetProfileInt(szSec, szPitchAndFamily, 0);
		plf->lfCharSet = (BYTE)pApp->GetProfileInt(szSec, szCharSet, DEFAULT_CHARSET);
		CString strFont = pApp->GetProfileString(szSec, szFaceName, szSystem);
		_tcsncpy_s((TCHAR*)plf->lfFaceName, LF_FACESIZE, strFont, _TRUNCATE);
		plf->lfFaceName[sizeof(plf->lfFaceName-1)] = 0;
	}
}

static void WriteProfileFont(LPCTSTR szSec, const LOGFONT* plf, LOGFONT* plfOld)
{
	CWinApp* pApp = AfxGetApp();

	if (plf->lfHeight != plfOld->lfHeight)
		pApp->WriteProfileInt(szSec, szHeight, plf->lfHeight);
	if (plf->lfHeight != 0)
	{
		if (plf->lfHeight != plfOld->lfHeight)
			pApp->WriteProfileInt(szSec, szHeight, plf->lfHeight);
		if (plf->lfWeight != plfOld->lfWeight)
			pApp->WriteProfileInt(szSec, szWeight, plf->lfWeight);
		if (plf->lfItalic != plfOld->lfItalic)
			pApp->WriteProfileInt(szSec, szItalic, plf->lfItalic);
		if (plf->lfUnderline != plfOld->lfUnderline)
			pApp->WriteProfileInt(szSec, szUnderline, plf->lfUnderline);
		if (plf->lfPitchAndFamily != plfOld->lfPitchAndFamily)
			pApp->WriteProfileInt(szSec, szPitchAndFamily, plf->lfPitchAndFamily);
		if (plf->lfCharSet != plfOld->lfCharSet)
			pApp->WriteProfileInt(szSec, szCharSet, plf->lfCharSet);
		if (_tcscmp(plf->lfFaceName, plfOld->lfFaceName) != 0)
			pApp->WriteProfileString(szSec, szFaceName, (LPCTSTR)plf->lfFaceName);
	}
	*plfOld = *plf;
}

void CTopoPadView::Initialize()
{
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	m_bDefWordWrap = pApp->GetProfileInt(szSettings, szWordWrap, 0);
	m_bDefWordWrapOld = m_bDefWordWrap;
	m_nDefTabStops = pApp->GetProfileInt(szSettings, szTabStops, 8*4);
	m_nDefTabStopsOld = m_nDefTabStops;
	GetProfileFont(szFont, &m_lfDefFont);
	m_lfDefFontOld = m_lfDefFont;
	GetProfileFont(szPrintFont, &m_lfDefPrintFont);
	m_lfDefPrintFontOld = m_lfDefPrintFont;
}

void CTopoPadView::Terminate()
{
	CWinApp* pApp = AfxGetApp();
	if (m_nDefTabStops != m_nDefTabStopsOld)
		pApp->WriteProfileInt(szSettings, szTabStops, m_nDefTabStops);
	if (m_bDefWordWrap != m_bDefWordWrapOld)
		pApp->WriteProfileInt(szSettings, szWordWrap, m_bDefWordWrap);
	WriteProfileFont(szFont, &m_lfDefFont, &m_lfDefFontOld);
	WriteProfileFont(szPrintFont, &m_lfDefPrintFont, &m_lfDefPrintFontOld);
}

/////////////////////////////////////////////////////////////////////////////
// CTopoPadView construction/destruction

CTopoPadView::CTopoPadView()
{
	m_nTabStops = m_nDefTabStops;
	m_uTimerID = 0;
	m_pDoc = GetDocument();
	Initialize();
}

BOOL CTopoPadView::PreCreateWindow(CREATESTRUCT& cs)
{
	if (!CEditView::PreCreateWindow(cs))
		return FALSE;

	if (m_bDefWordWrap)
		cs.style &= ~(WS_HSCROLL|ES_AUTOHSCROLL);

	return TRUE;
}

int CTopoPadView::OnCreate(LPCREATESTRUCT lpcs)
{
	if (CEditView::OnCreate(lpcs) != 0)
		return -1;
	if (m_lfDefFont.lfHeight != 0)
	{
		m_font.CreateFontIndirect(&m_lfDefFont);
		SetFont(&m_font);
	}
	if (m_lfDefPrintFont.lfHeight != 0)
	{
		m_fontPrint.CreateFontIndirect(&m_lfDefPrintFont);
		SetPrinterFont(&m_fontPrint);
	}
	((CMainFrame*)AfxGetMainWnd())->m_RHandle = this->m_hWnd;
	return 0;
}

/////////////////////////////////////////////////////////////////////////////
// CTopoPadView Word Wrap support

BOOL CTopoPadView::IsWordWrap() const
{
	return (GetStyle() & ES_AUTOHSCROLL) == 0;
}

BOOL CTopoPadView::SetWordWrap(BOOL bWordWrap)
{
	bWordWrap = !!bWordWrap;    // make sure ==TRUE || ==FALSE
	if (IsWordWrap() == bWordWrap)
		return FALSE;

	// preserve original control's state.
	CFont* pFont = GetFont();
	int nLen = GetBufferLength();
	TCHAR* pSaveText = new TCHAR[GetBufferLength()+1];
	GetWindowText(pSaveText, nLen+1);

	// create new edit control with appropriate style and size.
	DWORD dwStyle = dwStyleDefault & ~(ES_AUTOHSCROLL|WS_HSCROLL|WS_VISIBLE);
	if (!bWordWrap)
		dwStyle |= ES_AUTOHSCROLL|WS_HSCROLL;

	CWnd* pParent = GetParent();
	CRect rect;
	GetWindowRect(rect);
	pParent->ScreenToClient(rect);
	CWnd* pFocus = GetFocus();

	UINT_PTR nID = GetDlgCtrlID();

	HWND hWnd = ::CreateWindowEx(WS_EX_CLIENTEDGE, _T("edit"), NULL, dwStyle,
		rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top,
		pParent->m_hWnd, (HMENU)nID, AfxGetInstanceHandle(), NULL);

	if (hWnd == NULL)
	{
		delete[] pSaveText;
		return FALSE;
	}

	// set the window text to nothing to make sure following set doesn't fail
	SetWindowText(NULL);

	// restore visual state
	::SetWindowText(hWnd, pSaveText);
	delete[] pSaveText;
	if (pFont != NULL)
	{
		ASSERT(pFont->m_hObject != NULL);
		::SendMessage(hWnd, WM_SETFONT, (WPARAM)pFont->m_hObject, 0);
	}

	// detach old window, attach new
	SetDlgCtrlID((UINT)nID+1);
	HWND hWndOld = Detach();
	::SetWindowLongPtr(hWndOld, GWLP_WNDPROC, (LONG_PTR)*GetSuperWndProcAddr());
	ASSERT(m_hWnd == NULL);
	SubclassWindow(hWnd);
	ASSERT(m_hWnd == hWnd);
	GetParentFrame()->SendMessage(WM_RECALCPARENT);

	UINT nTabStops = m_nTabStops;
	GetEditCtrl().SetTabStops(nTabStops);

	GetClientRect(&rect);
	SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOZORDER|SWP_SHOWWINDOW);
	SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOZORDER|SWP_DRAWFRAME);
	SetWindowPos(NULL, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
	UpdateWindow();

	// destroy old
	::SetWindowPos(hWndOld, NULL, 0, 0, 0, 0,
		SWP_HIDEWINDOW|SWP_NOREDRAW|SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|
		SWP_NOZORDER);
	::DestroyWindow(hWndOld);

	// restore rest of state...
	GetEditCtrl().LimitText(nMaxSize);
	if (pFocus == this)
		SetFocus();

	// notify container that doc changed
	GetDocument()->UpdateAllItems(NULL);

	ASSERT_VALID(this);
	return TRUE;
}


/////////////////////////////////////////////////////////////////////////////
// CTopoPadView Printing support

void CTopoPadView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	CEditView::OnBeginPrinting(pDC, pInfo);

	LPCTSTR pszFileName = GetDocument()->GetPathName();
	BOOL bForceSysTime = _tcschr(pszFileName, '.') == NULL;
	CTime timeSys = CTime::GetCurrentTime();
	CFileStatus status;
	CFile::GetStatus(pszFileName, status);

	if (dlgPageSetup.m_iHeaderTime != 0 || bForceSysTime)
		m_timeHeader = timeSys;
	else
		m_timeHeader = status.m_mtime;

	if (dlgPageSetup.m_iFooterTime != 0 || bForceSysTime)
		m_timeFooter = timeSys;
	else
		m_timeFooter = status.m_mtime;

	if (!pInfo->m_bPreview)
		return;

	CWaitCursor wait;
	pInfo->m_nCurPage = 0xFFFF;
	OnPrepareDC(pDC, pInfo);

	UINT nIndex = LOWORD(GetEditCtrl().GetSel());
	UINT nCurPage = 1;
	while (nCurPage < (UINT)m_aPageStart.GetSize())
	{
		if (nIndex < m_aPageStart[nCurPage])
			break;
		nCurPage++;
	}
	pInfo->m_nCurPage = nCurPage;
	pInfo->SetMaxPage((UINT)m_aPageStart.GetSize());
	m_nPreviewPage = nCurPage;
}

void CTopoPadView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	// get string to show as "filename" in header/footer
	LPCTSTR pszFileName = GetDocument()->GetPathName();
	if (pszFileName[0] == 0)
		pszFileName = GetDocument()->GetTitle();

	// go thru global CPageSetupDlg to format the header and footer
	CString strHeader;
	dlgPageSetup.FormatHeader(strHeader, m_timeHeader, pszFileName,
		pInfo->m_nCurPage);
	CString strFooter;
	dlgPageSetup.FormatFooter(strFooter, m_timeFooter, pszFileName,
		pInfo->m_nCurPage);

	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	int cyChar = tm.tmHeight;
	CRect rectPage = pInfo->m_rectDraw;

	// draw and exclude space for header
	if (!strHeader.IsEmpty())
	{
		pDC->TextOut(rectPage.left, rectPage.top, strHeader);
		rectPage.top += cyChar + cyChar / 4;
		pDC->MoveTo(rectPage.left, rectPage.top);
		pDC->LineTo(rectPage.right, rectPage.top);
		rectPage.top += cyChar / 4;
	}

	// allow space for footer
	pInfo->m_rectDraw = rectPage;
	if (!strFooter.IsEmpty())
		pInfo->m_rectDraw.bottom -= cyChar + cyChar/4 + cyChar/4;

	// draw body text
	CEditView::OnPrint(pDC, pInfo);

	// draw footer
	if (!strFooter.IsEmpty())
	{
		rectPage.bottom -= cyChar;
		pDC->TextOut(rectPage.left, rectPage.bottom, strFooter);
		rectPage.bottom -= cyChar / 4;
		pDC->MoveTo(rectPage.left, rectPage.bottom);
		pDC->LineTo(rectPage.right, rectPage.bottom);
		rectPage.bottom -= cyChar / 4;
	}
}

void CTopoPadView::OnScrollTo(CDC*, CPrintInfo* pInfo, POINT)
{
	UINT nPage = pInfo->m_nCurPage;
	ASSERT(nPage < (UINT)m_aPageStart.GetSize());
	if (nPage != m_nPreviewPage)
	{
		UINT nIndex = m_aPageStart[nPage];
		GetEditCtrl().SetSel((int)nIndex, (int)nIndex);
	}
}
/////////////////////////////////////////////////////////////////////////////
// CTopoPadView OLE support
void CTopoPadView::OnDestroy()
{
	// Deactivate the item on destruction; this is important
	// when a splitter view is being used
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL && pActiveItem->GetActiveView() == this)
	{
		pActiveItem->Deactivate();
		ASSERT(GetDocument()->GetInPlaceActiveItem(this) == NULL);
	}
	CEditView::OnDestroy();
}

// Special handling of OnSetFocus and OnSize are required for a container
//  when an object is being edited in-place
void CTopoPadView::OnSetFocus(CWnd* pOldWnd)
{
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL &&
		pActiveItem->GetItemState() == COleClientItem::activeUIState)
	{
		// need to set focus to this item if it is in the same view
		CWnd* pWnd = pActiveItem->GetInPlaceWindow();
		if (pWnd != NULL)
		{
			pWnd->SetFocus();   // don't call the base class
			return;
		}
	}

	//	SetVoiceParent( this );
	CEditView::OnSetFocus(pOldWnd);
}

void CTopoPadView::OnInsertObject()
{
	// Invoke the standard Insert Object dialog box to obtain information
	//  for new Cjunk3CntrItem object
	COleInsertDialog dlg;
	if (dlg.DoModal() != IDOK)
		return;

	BeginWaitCursor();

	CTopoPadCntrItem* pItem = NULL;
	try
	{
		// Create new item connected to this document
		CTopoPadDoc* pDoc = GetDocument();
		ASSERT_VALID(pDoc);
		pItem = new CTopoPadCntrItem(pDoc);
		ASSERT_VALID(pItem);

		// Initialize the item from the dialog data
		if (!dlg.CreateItem(pItem))
			AfxThrowMemoryException();  // any exception will do
		ASSERT_VALID(pItem);

		if (dlg.GetSelectionType() == COleInsertDialog::createNewItem)
			pItem->DoVerb(OLEIVERB_SHOW, this);

		ASSERT_VALID(pItem);
		// As an arbitrary user interface design, this sets the selection
		//  to the last item inserted

		// TODO: reimplement selection as appropriate for your application
		m_pSelection = pItem;   // set selection to last inserted item
		pDoc->UpdateAllViews(NULL);
	}
	catch (CException* /*e*/)
	{
		if (pItem != NULL)
		{
			ASSERT_VALID(pItem);
			pItem->Delete();
		}
		AfxMessageBox(IDP_FAILED_TO_CREATE);
	}


	EndWaitCursor();
}

// The following command handler provides the standard keyboard
//  user interface to cancel an in-place editing session.  Here,
//  the container (not the server) causes the deactivation
void CTopoPadView::OnCancelEditCntr()
{
	// Close any in-place active item on this view.
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL)
	{
		pActiveItem->Close();
	}
	ASSERT(GetDocument()->GetInPlaceActiveItem(this) == NULL);
}


void CTopoPadView::OnEditCopy()
{
	CWaitCursor wait;

	// get the current selection
	UINT nFrom, nTo;
	GetEditCtrl().GetSel((int&)nFrom, (int&)nTo);

	// what gets copied depends on partial vs. full selection
	if ((nFrom == 0 && nTo == (UINT)GetWindowTextLength()))
	{
		// copy entire document to the clipboard
		GetEditCtrl().Copy();
		//	GetDocument()->GetEmbeddedItem()->CopyToClipboard(TRUE);
	}
	else
	{
		// copy linked item to clipboard
		CTopoPadCntrItem item(GetDocument());
		item.CopyToClipboard(TRUE);
	}
}


void CTopoPadView::OnTimer(UINT nIDEvent)
{
	if (m_uTimerID != nIDEvent) // not our timer
	{
		CEditView::OnTimer(nIDEvent);
		return;
	}

	KillTimer(m_uTimerID); // kill one-shot timer
	m_uTimerID = 0;
	GetDocument()->UpdateAllViews(NULL);
	//	GetDocument()->UpdateAllItems(NULL);

}

void CTopoPadView::OnRButtonDown(UINT nFlags, CPoint point)
{
	GetParentFrame()->BringWindowToTop();

	//	CEditView::OnRButtonDown(nFlags, point);
}


/////////////////////////////////////////////////////////////////////////////
// CTopoPadView Font Handling

void CTopoPadView::OnChooseFont()
{
   // get current font description
   CFont* pFont = GetFont();
   LOGFONT lf;
   if (pFont != NULL)
	   pFont->GetObject(sizeof(LOGFONT), &lf);
   else
	   ::GetObject(GetStockObject(SYSTEM_FONT), sizeof(LOGFONT), &lf);

	CFontDialog dlg(&lf, CF_SCREENFONTS|CF_INITTOLOGFONTSTRUCT);
	if (dlg.DoModal() == IDOK)
	{
		// switch to new font.
		m_font.DeleteObject();
		if (m_font.CreateFontIndirect(&lf))
		{
			CWaitCursor wait;
			SetFont(&m_font);
			m_lfDefFont = lf;

			if (GetPrinterFont() == NULL)
			{
				// notify container that content has changed
				GetDocument()->UpdateAllItems(NULL);
			}
		}
	}
}

static void ScaleLogFont(LPLOGFONT plf, const CDC& dcFrom, const CDC& dcTo)
	// helper to scale log font member from one DC to another!
{
	plf->lfHeight = MulDiv(plf->lfHeight,
		dcTo.GetDeviceCaps(LOGPIXELSY), dcFrom.GetDeviceCaps(LOGPIXELSY));
	plf->lfWidth = MulDiv(plf->lfWidth,
		dcTo.GetDeviceCaps(LOGPIXELSX), dcFrom.GetDeviceCaps(LOGPIXELSX));
}

void CTopoPadView::OnChoosePrintFont()
{
	CWaitCursor wait;
	CFont* pFont = GetPrinterFont();
	LOGFONT lf;
	LPLOGFONT plf = NULL;
	if (pFont != NULL)
	{
		pFont->GetObject(sizeof(LOGFONT), &lf);
		plf = &lf;
	}

	// magic to get printer dialog that would be used if we were printing!
	CPrintDialog dlgPrint(FALSE);
	if (!AfxGetApp()->GetPrinterDeviceDefaults(&dlgPrint.m_pd))
	{
		AfxMessageBox(IDP_ERR_GET_DEVICE_DEFAULTS);
		return;
	}
	wait.Restore();
	HDC hdcPrint = dlgPrint.CreatePrinterDC();
	if (hdcPrint == NULL)
	{
		AfxMessageBox(IDP_ERR_GET_PRINTER_DC);
		return;
	}

	CDC dcScreen;
	dcScreen.Attach(::GetDC(NULL));
	CDC dcPrint;
	dcPrint.Attach(hdcPrint);

	if (plf != NULL)
	{
		// need to map initial logfont to screen metrics.
		::ScaleLogFont(plf, dcPrint, dcScreen);
	}

	// now bring up the dialog since we know the printer DC
	CFontDialog dlg(plf, CF_PRINTERFONTS, &dcPrint);
	if (dlg.DoModal() == IDOK)
	{
		// map the resulting logfont back to printer metrics.
		lf = dlg.m_lf;
		::ScaleLogFont(&lf, dcScreen, dcPrint);

		SetPrinterFont(NULL);
		m_fontPrint.DeleteObject();
		if (m_fontPrint.CreateFontIndirect(&lf))
		{
			SetPrinterFont(&m_fontPrint);
			m_lfDefPrintFont = lf;

			// notify container that content has changed
			GetDocument()->UpdateAllItems(NULL);
		}
	}
	//NOTE: destructor will call dcPrint.DeleteDC

	::ReleaseDC(NULL, dcScreen.Detach());
}

void CTopoPadView::OnMirrorDisplayFont()
{
	/*	if (GetPrinterFont() != NULL)
	{
		SetPrinterFont(NULL);
		m_lfDefPrintFont.lfHeight = 0;

		// notify container that content changed
		GetDocument()->UpdateAllItems(NULL);
	}
*/
}

void CTopoPadView::OnUpdateChoosePrintFont(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetPrinterFont() != NULL);
}

void CTopoPadView::OnUpdateMirrorDisplayFont(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetPrinterFont() == NULL);
}

/////////////////////////////////////////////////////////////////////////////
// CTopoPadView Tab Stops

void CTopoPadView::OnSetTabStops()
{
	CSetTabStops dlg;
	dlg.m_nTabStops = m_nTabStops/4;
	if (dlg.DoModal() == IDOK)
	{
		CWaitCursor wait;
		SetTabStops(dlg.m_nTabStops*4);
		m_nDefTabStops = m_nTabStops;

		// notify container that content changed
		GetDocument()->UpdateAllItems(NULL);
	}
}

/////////////////////////////////////////////////////////////////////////////
// CTopoPadView Word Wrap

void CTopoPadView::OnUpdateWordWrap(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(IsWordWrap());
}

void CTopoPadView::OnWordWrap()
{
	CWaitCursor wait;
	SetWordWrap(!IsWordWrap());
	m_bDefWordWrap = IsWordWrap();
}

/////////////////////////////////////////////////////////////////////////////
// CTopoPadView commands

void CTopoPadView::OnSize(UINT nType, int cx, int cy)
{
	CWaitCursor wait;
	CEditView::OnSize(nType, cx, cy);

	CFrameWnd* pFrameWnd = GetParentFrame();
	ASSERT_VALID(pFrameWnd);

	if ((pFrameWnd->GetStyle() & WS_VISIBLE) &&
		pFrameWnd->IsKindOf(RUNTIME_CLASS(COleIPFrameWnd)))
	{
		// update the cx part of the extent to the width of the control
		COleServerItem* pItem = GetDocument()->GetEmbeddedItem();

		// only update if it has actually changed
		if ((int)pItem->m_sizeExtent.cx != cx)
		{
			pItem->m_sizeExtent.cx = cx;
			OnEditChange();
		}
	}
}

/////////////////////////////////////////////////////////////////////////////
// CTopoPadView OLE support

void CTopoPadView::OnEditChange()
{
	CEditView::OnEditChange();

	if (m_uTimerID != 0) // if outstanding timer kill it
		KillTimer(m_uTimerID);
	m_uTimerID = (UINT)SetTimer(1, 200, NULL); //set a timer for 200 milliseconds
	if (m_uTimerID == 0) // no timer available so force update now
		GetDocument()->UpdateAllItems(NULL);
}


void CTopoPadView::OnEditCut()
{
	OnEditCopy();
	CEditView::OnEditCut();
}

CPageSetupDlg NEAR dlgPageSetup;
void CTopoPadView::OnPageSetup()
{
	dlgPageSetup.DoModal();
}


BOOL CTopoPadView::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
{
	// TODO: Add your message handler code here and/or call default
	// cancel all selection
	// position cursor at the insertion location
	LPCTSTR userData = (LPCTSTR)pCopyDataStruct->lpData;
	GetEditCtrl().SetSel(-1, 0);// cancel all selections
	// put data at current position of cursor
	GetEditCtrl().ReplaceSel(userData);
	GetEditCtrl().UpdateWindow();
	return 0;
	//	return CEditView::OnCopyData(pWnd, pCopyDataStruct);
}
void CTopoPadView::OnSettingsDocaccess()
{
	SetDocaccess(m_pApp->m_AllowedUsers, m_pDoc->m_ViewLock, m_pDoc->m_PrintLock, m_pDoc->m_EditLock);
	m_pDoc->SetModifiedFlag();
}
/*
void CTopoPadView::OnProcessTemplate()
{
	CInsPreview Ip;
	if (Ip.DoModal() == IDOK)
	{
		// put data at current position of cursor
		GetEditCtrl().ReplaceSel(Ip.m_Insert);
		GetEditCtrl().UpdateWindow();
	}
	// TODO: Add your command handler code here
}
*/
void CTopoPadView::OnProcessCalculator()
{
	CString s;
	Calculator(s, NULL);
	// put data at current position of cursor
	GetEditCtrl().ReplaceSel(s);
	GetEditCtrl().UpdateWindow();
}

void CTopoPadView::OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/)
{
	// TODO: Add your message handler code here
}

void CTopoPadView::OnHelpReporthelp()
{
	CWinApp* pApp = AfxGetApp();
	CString s, s1 = pApp->m_pszHelpFilePath;
	s = s1 + _T("::/afx_report.htm");
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC, 0);
}
void CTopoPadView::OnFileSaveastext()
{
	m_pDoc->m_SaveAsText = !m_pDoc->m_SaveAsText;
	// TODO: Add your command handler code here
}
void CTopoPadView::OnUpdateFileSaveastext(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_pDoc->m_SaveAsText);
	// TODO: Add your command update UI handler code here
}
void CTopoPadView::Encript()
{
	CString s;
	int l;
	GetEditCtrl().SetSel(0, -1);// select all
	GetSelectedText(s);
	if((l = s.GetLength()) == 0)
		return;
	LPTSTR p = s.GetBuffer();
	if(m_pDoc->m_SaveAsEncripted)
	{
		for(int i = 0; i < l; i++)
			p[i] = p[i]++;
	}
	else
	{
		for(int i = 0; i < l; i++)
			p[i] = p[i]--;
	}
		GetEditCtrl().ReplaceSel(s);
		GetEditCtrl().UpdateWindow();
		s.ReleaseBuffer( );
}
void CTopoPadView::OnFileEncripted()
{
	m_pDoc->m_SaveAsEncripted = !m_pDoc->m_SaveAsEncripted;
	Encript();
}
void CTopoPadView::OnUpdateFileEncripted(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_pDoc->m_SaveAsEncripted);
}
void CTopoPadView::OnUpdateFilePrint(CCmdUI *pCmdUI)
{
	;//	pCmdUI->Enable(m_pApp->m_Legal || !m_pDoc->m_PrintLock);
}

void CTopoPadView::OnInitialUpdate()
{
	CEditView::OnInitialUpdate();
	m_pWnd = (CMainFrame*)AfxGetMainWnd();
	m_pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	m_pDoc = GetDocument();
	if (!CheckOpenPermission(m_pApp->m_AllowedUsers, m_pApp->m_AllowedUsers.GetSize() > 0))
		exit(0);
	m_pWnd->MakeCategoryActive(12);
	//OnSetTabStops();
	// TODO: Add your specialized code here and/or call the base class
}

LRESULT CTopoPadView::OnGetReportData(WPARAM wParam, LPARAM lParam)
{
	LPCSTR txtData = (LPCSTR)(LPARAM)lParam;
	CString textData(txtData);
	textData.Append(_T("\r\n"));
	GetEditCtrl().SetWindowText(textData);
	m_pDoc->m_strText = textData;

	return (LRESULT)0;
}

/////////////////////////////////////////////////////////////////////////////
// CTopoPadView diagnostics

#ifdef _DEBUG
void CTopoPadView::AssertValid() const
{
	CEditView::AssertValid();
}

void CTopoPadView::Dump(CDumpContext& dc) const
{
	CEditView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////


void CTopoPadView::OnBtnDxf()
{
	CMSFlexGrid grid;
	CString strText, strLine;

	GetEditCtrl().GetWindowText(strText);
	if (strText.IsEmpty())
		return;
	int i, nLineCount = GetEditCtrl().GetLineCount();
	if (nLineCount < 3)
		return;
	grid.SetRows(nLineCount);
	grid.SetCols(7);
	int NoOfCols = 0;
	for (i = 0; i < nLineCount; i++)
	{
		// length of line i: 
		int len = GetEditCtrl().LineLength(GetEditCtrl().LineIndex(i));
		GetEditCtrl().GetLine(i, strLine.GetBuffer(len), len);
		strLine.ReleaseBuffer(len);
		if (strLine.Find(_T(";;")) == 0)
			continue;

		if (NoOfCols == 0)
		{
			for (int ic = 0; ic < strLine.GetLength(); ic++)
			{
				if (strLine[ic] == ',')
					NoOfCols++;
			} 
		    grid.SetCols(NoOfCols + 1);
		}

		CAtlString resToken;
		int curPos = 0, j = 0;
		resToken = strLine.Tokenize(_T(","), curPos);
		while (resToken != _T(""))
		{
			grid.SetTextMatrix(i, j, resToken);
			resToken = strLine.Tokenize(_T(","), curPos);
			j++;
		};
	}
	CStringArray strColumns;
	theApp.CreateACADDXF(&grid, 0, nLineCount);
		// TODO: Add your command handler code here
}


void CTopoPadView::OnUpdateBtnDxf(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetEditCtrl().GetLineCount() > 3);
}


void CTopoPadView::OnProcessInserttexttemplate()
{
	CInsPreview Ip;
	if (Ip.DoModal() == IDOK)
	{
		// put data at current position of cursor
		GetEditCtrl().ReplaceSel(Ip.m_Insert);
		GetEditCtrl().UpdateWindow();
	}
}
