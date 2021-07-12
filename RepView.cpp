// RepView.cpp : implementation file
//

#include "stdafx.h"
//#include "Resource.h"
#include "TopoGraphicxGIS.h"
#include "InsPreview.h"
#include "Tpms\Calculator.h"
#include "tpms\tpms.h"
#include "RepView.h"
#include "RepDoc.h"
#include "MainFrm.h"
#include "RepCntrItem.h"
#include "tabstop.h"
#include <afxpriv.h>
#include <stdlib.h>
#include <htmlhelp.h>

UINT CRepView::m_nDefTabStops;
UINT CRepView::m_nDefTabStopsOld;
BOOL CRepView::m_bDefWordWrap;
BOOL CRepView::m_bDefWordWrapOld;
LOGFONT NEAR CRepView::m_lfDefFont;
LOGFONT NEAR CRepView::m_lfDefFontOld;
LOGFONT NEAR CRepView::m_lfDefPrintFont;
LOGFONT NEAR CRepView::m_lfDefPrintFontOld;

class CRepCntrItem;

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
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	plf->lfHeight = pApp->GetProfileInt(szSec, szHeight, 0);
	if (plf->lfHeight != 0)
	{
		plf->lfWeight = pApp->GetProfileInt(szSec, szWeight, 0);
		plf->lfItalic = (BYTE)pApp->GetProfileInt(szSec, szItalic, 0);
		plf->lfUnderline = (BYTE)pApp->GetProfileInt(szSec, szUnderline, 0);
		plf->lfPitchAndFamily = (BYTE)pApp->GetProfileInt(szSec, szPitchAndFamily, 0);
		plf->lfCharSet = (BYTE)pApp->GetProfileInt(szSec, szCharSet, DEFAULT_CHARSET);
		CString strFont = pApp->GetProfileString(szSec, szFaceName, szSystem);
		lstrcpyn((TCHAR*)plf->lfFaceName, strFont, sizeof plf->lfFaceName);
		plf->lfFaceName[sizeof plf->lfFaceName-1] = 0;
	}
}

static void WriteProfileFont(LPCTSTR szSec, const LOGFONT* plf, LOGFONT* plfOld)
{
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();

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

CPageSetupDlg NEAR dlgPageSetup;

void CRepView::Initialize()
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
	dlgPageSetup.Initialize();
}

void CRepView::Terminate()
{
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	if (m_nDefTabStops != m_nDefTabStopsOld)
		pApp->WriteProfileInt(szSettings, szTabStops, m_nDefTabStops);
	if (m_bDefWordWrap != m_bDefWordWrapOld)
		pApp->WriteProfileInt(szSettings, szWordWrap, m_bDefWordWrap);
	WriteProfileFont(szFont, &m_lfDefFont, &m_lfDefFontOld);
	WriteProfileFont(szPrintFont, &m_lfDefPrintFont, &m_lfDefPrintFontOld);
}

// CRepView

IMPLEMENT_DYNCREATE(CRepView, CEditView)

CRepView::CRepView()
{
	m_nTabStops = m_nDefTabStops;
	m_uTimerID = 0;
	m_pDoc = GetDocument();
	Initialize();
}

BOOL CRepView::PreCreateWindow(CREATESTRUCT& cs)
{
	if (m_bDefWordWrap)
		cs.style &= ~(WS_HSCROLL|ES_AUTOHSCROLL);
	if (!CEditView::PreCreateWindow(cs))
		return FALSE;


	return TRUE;
}

CRepView::~CRepView()
{
	Terminate();
}

BEGIN_MESSAGE_MAP(CRepView, CEditView)
	ON_WM_DESTROY()
	ON_WM_SETFOCUS()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_RBUTTONDOWN()
	ON_WM_CREATE()
	ON_COMMAND(ID_OLE_INSERT_NEW, OnInsertObject)
	ON_COMMAND(ID_CANCEL_EDIT_CNTR, OnCancelEditCntr)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CEditView::OnFilePrint)
	ON_COMMAND(ID_CHOOSE_FONT, OnChooseFont)
	ON_COMMAND(ID_CHOOSE_PRINT_FONT, OnChoosePrintFont)
	ON_COMMAND(ID_MIRROR_DISPLAY_FONT, OnMirrorDisplayFont)
	ON_UPDATE_COMMAND_UI(ID_MIRROR_DISPLAY_FONT, OnUpdateMirrorDisplayFont)
	ON_COMMAND(ID_WORD_WRAP, OnWordWrap)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CEditView::OnFilePrintPreview)
	ON_COMMAND(ID_SET_TABSTOPS, OnSetTabStops)
	ON_CONTROL_REFLECT(EN_CHANGE, OnEditChange)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_COMMAND(ID_PAGE_SETUP, OnPageSetup)
	ON_WM_COPYDATA()
	ON_COMMAND(ID_PROCESS_INSERTTEXTTEMPLATE, OnProcessTemplate)
	ON_COMMAND(ID_TOOLS_CALCULATOR, OnProcessCalculator)
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_HELP_REPORTHELP, OnHelpReporthelp)
/*	ON_COMMAND(ID_FILE_SAVEASTEXT, OnFileSaveastext)
	ON_COMMAND(ID_FILE_ENCRIPTED, OnFileEncripted)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVEASTEXT, OnUpdateFileSaveastext)
	ON_UPDATE_COMMAND_UI(ID_FILE_ENCRIPTED, OnUpdateFileEncripted)
*/
ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFilePrint)
END_MESSAGE_MAP()


// CRepView diagnostics

#ifdef _DEBUG
void CRepView::AssertValid() const
{
	CEditView::AssertValid();
}

void CRepView::Dump(CDumpContext& dc) const
{
	CEditView::Dump(dc);
}
#endif //_DEBUG


// CRepView message handlers

/////////////////////////////////////////////////////////////////////////////
// CPadView OLE support
void CRepView::OnDestroy()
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
void CRepView::OnSetFocus(CWnd* pOldWnd)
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

void CRepView::OnSize(UINT nType, int cx, int cy)
{
	CEditView::OnSize(nType, cx, cy);
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL)
		pActiveItem->SetItemRects();
}

void CRepView::OnInsertObject()
{
	// Invoke the standard Insert Object dialog box to obtain information
	//  for new Cjunk3CntrItem object
	COleInsertDialog dlg;
	if (dlg.DoModal() != IDOK)
		return;

	BeginWaitCursor();

	CRepCntrItem* pItem = NULL;
	try
	{
		// Create new item connected to this document
		CRepDoc* pDoc = GetDocument();
		ASSERT_VALID(pDoc);
		pItem = new CRepCntrItem(pDoc);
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
	catch(CException* /*e*/)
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
void CRepView::OnCancelEditCntr()
{
	// Close any in-place active item on this view.
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL)
	{
		pActiveItem->Close();
	}
	ASSERT(GetDocument()->GetInPlaceActiveItem(this) == NULL);
}


void CRepView::OnEditChange()
{
	CEditView::OnEditChange();

	if (m_uTimerID != 0) // if outstanding timer kill it
		KillTimer(m_uTimerID);
	m_uTimerID = (UINT)SetTimer(1, 200, NULL); //set a timer for 200 milliseconds
	if (m_uTimerID == 0) // no timer available so force update now
		GetDocument()->UpdateAllViews(NULL);
	//	GetDocument()->UpdateAllItems(NULL);
}

void CRepView::OnEditCopy()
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
		CRepCntrItem item(GetDocument());
		item.CopyToClipboard(TRUE);
	}
}

void CRepView::OnEditCut()
{
	OnEditCopy();
	CEditView::OnEditCut();
}

void CRepView::OnTimer(UINT nIDEvent)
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

void CRepView::OnRButtonDown(UINT nFlags, CPoint point)
{
	GetParentFrame()->BringWindowToTop();

//	CEditView::OnRButtonDown(nFlags, point);
}

int CRepView::OnCreate(LPCREATESTRUCT lpcs)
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
// CRepView Font Handling

void CRepView::OnChooseFont()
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
				//GetDocument()->UpdateAllItems(NULL);
				GetDocument()->UpdateAllViews(NULL);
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

//CPageSetupDlg NEAR dlgPageSetup;
void CRepView::OnPageSetup()
{
	dlgPageSetup.DoModal();
}

void CRepView::OnFilePrint()
{
//	if(!m_pApp_m_Legal || m_pDoc->m_PrintLock)
//	{
//		AfxMessageBox(IDS_NOPRINT);
//		return;
//	}
	//By default, we ask the Active document to print itself
	//using IOleCommandTarget. If you don't want this behavior
	//remove the call to COleDocObjectItem::DoDefaultPrinting.
	//If the call fails for some reason, we will try printing
	//the docobject using the IPrint interface.
	CPrintInfo printInfo;
	ASSERT(printInfo.m_pPD != NULL); 
	if (S_OK == COleDocObjectItem::DoDefaultPrinting(this, &printInfo))
		return;
	
	CEditView::OnFilePrint();

}


void CRepView::OnChoosePrintFont()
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
			GetDocument()->UpdateAllViews(NULL);
		//	GetDocument()->UpdateAllItems(NULL);
		}
	}
	//NOTE: destructor will call dcPrint.DeleteDC

	::ReleaseDC(NULL, dcScreen.Detach());
}

void CRepView::OnMirrorDisplayFont()
{
	if (GetPrinterFont() != NULL)
	{
		SetPrinterFont(NULL);
		m_lfDefPrintFont.lfHeight = 0;

		// notify container that content changed
		//GetDocument()->UpdateAllItems(NULL);
		GetDocument()->UpdateAllViews(NULL);
	}
}

void CRepView::OnUpdateChoosePrintFont(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetPrinterFont() != NULL);
}

void CRepView::OnUpdateMirrorDisplayFont(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetPrinterFont() == NULL);
}


/////////////////////////////////////////////////////////////////////////////
// CRepView Tab Stops

void CRepView::OnSetTabStops()
{
	CSetTabStops dlg;
	dlg.m_nTabStops = m_nTabStops/4;
	if (dlg.DoModal() == IDOK)
	{
		CWaitCursor wait;
		SetTabStops(dlg.m_nTabStops*4);
		m_nDefTabStops = m_nTabStops;

		// notify container that content changed
		GetDocument()->UpdateAllViews(NULL);
	}
}

/////////////////////////////////////////////////////////////////////////////
// CRepView Word Wrap

void CRepView::OnUpdateWordWrap(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(IsWordWrap());
	pCmdUI->Enable(0);
}

void CRepView::OnWordWrap()
{
	CWaitCursor wait;
	SetWordWrap(!IsWordWrap());
	m_bDefWordWrap = IsWordWrap();
}

/////////////////////////////////////////////////////////////////////////////
// CRepView Word Wrap support

BOOL CRepView::IsWordWrap() const
{
	return (GetStyle() & ES_AUTOHSCROLL) == 0;
}

BOOL CRepView::SetWordWrap(BOOL bWordWrap)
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
	::SetWindowLongPtr(hWndOld, GWL_WNDPROC, (LONG_PTR)*GetSuperWndProcAddr());
//	ASSERT(m_hWnd == NULL);
//	SubclassWindow(hWnd);
//	ASSERT(m_hWnd == hWnd);
//	GetParentFrame()->SendMessage(WM_RECALCPARENT);

	UINT nTabStops = m_nTabStops;
	GetEditCtrl().SetTabStops(nTabStops);
return true;
//	GetClientRect(&rect);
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
	GetDocument()->UpdateAllViews(NULL);
//	GetDocument()->UpdateAllItems(NULL);

	ASSERT_VALID(this);
	return TRUE;
}



BOOL CRepView::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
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
void CRepView::OnSettingsDocaccess()
{
	SetDocaccess(m_pApp->m_AllowedUsers, m_pDoc->m_ViewLock, m_pDoc->m_PrintLock, m_pDoc->m_EditLock);
	m_pDoc->SetModifiedFlag();
}

void CRepView::OnProcessTemplate()
{
	CInsPreview Ip;
	if(Ip.DoModal() == IDOK)
	{
		// put data at current position of cursor
		GetEditCtrl().ReplaceSel(Ip.m_Insert);
		GetEditCtrl().UpdateWindow();
	}
	// TODO: Add your command handler code here
}

void CRepView::OnProcessCalculator()
{
	CString s;
	Calculator(s, NULL);
	// put data at current position of cursor
	GetEditCtrl().ReplaceSel(s);
	GetEditCtrl().UpdateWindow();
}

void CRepView::OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/)
{
	// TODO: Add your message handler code here
}

void CRepView::OnHelpReporthelp()
{
	CWinApp* pApp = AfxGetApp();
	CString s, s1 = pApp->m_pszHelpFilePath;
	s = s1 + _T("::/afx_report.htm");
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC,	0);
}
void CRepView::OnFileSaveastext()
{
	m_pDoc->m_SaveAsText = !m_pDoc->m_SaveAsText;
	// TODO: Add your command handler code here
}
void CRepView::OnUpdateFileSaveastext(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_pDoc->m_SaveAsText);
	// TODO: Add your command update UI handler code here
}
/*
void CRepView::Encripted()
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
void CRepView::OnFileEncripted()
{
	m_pDoc->m_SaveAsEncripted = !m_pDoc->m_SaveAsEncripted;
	Encript();
}
void CRepView::OnUpdateFileEncripted(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_pDoc->m_SaveAsEncripted);
}
*/
void CRepView::OnUpdateFilePrint(CCmdUI *pCmdUI)
{
;//	pCmdUI->Enable(m_pApp->m_Legal || !m_pDoc->m_PrintLock);
}

void CRepView::OnInitialUpdate()
{
	CEditView::OnInitialUpdate();
	m_pWnd = (CMainFrame*)AfxGetMainWnd();
	m_pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	if(!CheckOpenPermission(m_pApp->m_AllowedUsers, m_pApp->m_AllowedUsers.GetSize() > 0))
		exit(0);
	OnSetTabStops();
	// TODO: Add your specialized code here and/or call the base class
}
