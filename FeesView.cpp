// Fees1.cpp : implementation file
//

#include "stdafx.h"
#include "comResource.h"
//#include "Resource.h"
#include "TopoGraphicxGIS.h"
#include "ConsultancyComponents.h"
#include "DFCComponents.h"
#include "ProjectComponents.h"
#include "projectPersonnels.h"
#include "FeesDoc.h"
#include "FeesView.h"
#include "FeesTypes.h"
#include "TpSymbols.h"
#include "tpms\Calculator.h"
#include "tpms\PrintingColumns.h"
#include "tpms\TableWidths.h"
#include <htmlhelp.h>
#include <cmath>
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#include "UserDefines.h"

/////////////////////////////////////////////////////////////////////////////
// CFees

static UINT WM_FINDREPLACE = ::RegisterWindowMessage(FINDMSGSTRING);
IMPLEMENT_DYNCREATE(CFeesView, CFormView)

CFeesView::CFeesView()
	: CFormView(CFeesView::IDD)
{
	m_bSummary = FALSE;	
	m_bConsultancy = FALSE;	
	m_bDfc = TRUE;
	m_bDfcbyPC = FALSE;
	m_bRates = FALSE;
	m_pRow = 0;
	m_pvalue = -1.0;
//	m_oldValue = -1.0;
	m_value = 1.0;
	m_pListTabs = NULL;
	m_pFeesObj = NULL;	
	m_nCurrentFees = 1;
	m_TotalFees = 0.0;
	//{{AFX_DATA_INIT(CFeesView)
	m_StaticFeeTitle = _T("");
	// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CFeesView::~CFeesView()
{	
	if(m_pListTabs)
		m_pListTabs->DestroyWindow();

	int n;
	if(m_pFeesObj)
	{
		for (n = 0; n < m_pFeesObj->GridTexts.GetSize(); n++)
		{
			delete m_pFeesObj->GridTexts[n];
		}
	m_pFeesObj->GridTexts.RemoveAll();
	}

	delete m_pFeesObj;
	m_pFeesObj = NULL;

/*	for (n = 0; n < m_pDoc->m_feesArray.GetSize(); n++)
	{
		delete m_pDoc->m_feesArray[n];
	}
	m_pDoc->m_feesArray.RemoveAll();
*/
}

void CFeesView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFeesView)
	DDX_Control(pDX, IDC_STATIC_TITLE, m_StaticTitleCtrl);
	DDX_Text(pDX, IDC_STATIC_TITLE, m_StaticFeeTitle);
	DDX_Control(pDX, IDC_FEESGRID, m_fees);
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFeesView, CFormView)
	//{{AFX_MSG_MAP(CFeesView)
	ON_COMMAND(ID_FEES_SUMMARY, OnFeesSummary)
	ON_COMMAND(ID_FEES_CONSULTANCY, OnFeesConsultancy)
	ON_COMMAND(ID_FEES_DFC, OnFeesDfc)
	ON_COMMAND(ID_FEES_DFCBYPC, OnFeesDfcbypc)
	ON_UPDATE_COMMAND_UI(ID_FEES_DFC, OnUpdateFeesDfc)
	ON_UPDATE_COMMAND_UI(ID_FEES_CONSULTANCY, OnUpdateFeesConsultancy)
	ON_UPDATE_COMMAND_UI(ID_FEES_DFCBYPC, OnUpdateFeesDfcbypc)
	ON_UPDATE_COMMAND_UI(ID_FEES_SUMMARY, OnUpdateFeesSummary)
	ON_COMMAND(ID_FEES_MANMONTHRATES, OnFeesManmonthrates)
	ON_UPDATE_COMMAND_UI(ID_FEES_MANMONTHRATES, OnUpdateFeesManmonthrates)
	ON_COMMAND(ID_EDIT_ADDROW, OnEditAddrow)
	ON_COMMAND(ID_EDIT_CLEARS, OnEditClears)
	ON_COMMAND(ID_EDIT_INSERTROW, OnEditInsertrow)
	ON_COMMAND(ID_EDIT_NEXT, OnEditNext)
	ON_COMMAND(ID_EDIT_PREVIOUS, OnEditPrevious)
	ON_COMMAND(ID_EDIT_REDROW, OnEditRedrow)
	ON_COMMAND(ID_TOOLS_CALCULATOR, OnToolsCalculator)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_NORMAL, OnSettingsDatainputmodeNormal)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_PREDICTIVE, OnSettingsDatainputmodePredictive)
	ON_COMMAND(ID_SETTINGS_DISPLAYTABLECOLUMN, OnSettingsDisplaytablecolumn)
	ON_COMMAND(ID_SETTINGS_FONT_ANNOTATIONS, OnSettingsFontAnnotations)
	ON_COMMAND(ID_SETTINGS_FONT_FORMENTRIES, OnSettingsFontFormentries)
	ON_COMMAND(ID_SETTINGS_FONT_HEADING, OnSettingsFontHeading)
	ON_COMMAND(ID_SETTINGS_PROJECT_DETAILS, OnSettingsProjectDetails)
	ON_COMMAND(ID_SETTINGS_SELECTCOLUMNS, OnSettingsSelectcolumns)
	ON_COMMAND(ID_EDIT_NEW, OnEditNew)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEW, OnUpdateEditNew)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEXT, OnUpdateEditNext)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PREVIOUS, OnUpdateEditPrevious)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REDROW, OnUpdateEditRedrow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_INSERTROW, OnUpdateEditInsertrow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CLEARS, OnUpdateEditClears)
	ON_COMMAND(ID_HELP_FEESHELP, OnHelpFeeshelp)
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_FILE_PRINT, CFormView::OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFilePrint)
	ON_REGISTERED_MESSAGE( WM_FINDREPLACE, OnFindReplace )
	ON_COMMAND(ID_ADDTOREPORT, OnAddtoreport)
	ON_UPDATE_COMMAND_UI(ID_ADDTOREPORT, OnUpdateAddtoreport)
	ON_WM_SETFOCUS()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFees diagnostics

#ifdef _DEBUG
void CFeesView::AssertValid() const
{
	CFormView::AssertValid();
}

void CFeesView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CFeesDoc* CFeesView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CFeesDoc)));
	return (CFeesDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CFeesView message handlers

BEGIN_EVENTSINK_MAP(CFeesView, CFormView)
    //{{AFX_EVENTSINK_MAP(CFeesView)
	ON_EVENT(CFeesView, IDC_FEESGRID, -603 /* KeyPress */, OnKeyPressFeesgrid, VTS_PI2)
	ON_EVENT(CFeesView, IDC_FEESGRID, 71 /* EnterCell */, OnEnterCellFeesgrid, VTS_NONE)
	ON_EVENT(CFeesView, IDC_FEESGRID, 72 /* LeaveCell */, OnLeaveCellFeesgrid, VTS_NONE)
	ON_EVENT(CFeesView, IDC_FEESGRID, -601 /* DblClick */, OnDblClickFeesgrid, VTS_NONE)
	ON_EVENT(CFeesView, IDC_FEESGRID, -605 /* MouseDown */, OnMouseDownFeesgrid, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CFeesView::OnKeyPressFeesgrid(short FAR* KeyAscii) 
{
	int nChar = *KeyAscii;

	m_TP.KeyPress(m_fees, m_textString, nChar);
//	switch (nChar)
//	{
//		;
//	}
}

void CFeesView::OnEnterCellFeesgrid() 
{
	long i, c = m_fees.GetCol();
	long rw = m_fees.GetRow();
	long rs = m_fees.GetRows();
	CString str;
	double sum = 0.0;
	if(m_pvalue == (m_value = s2d(m_fees.GetTextMatrix(rw, 1L))))
		return;// return if value is not altered

	switch(m_FeesType)
	{
	case dfc:
	if(m_fees.GetTextMatrix(rw, 1L) != _T(""))
	{
//	m_value = s2d(m_fees.GetTextMatrix(rw, 1L));
	if(m_pRow == rw)
		return;
	m_dfc.SetProjectValue(m_value);
	}
	if(m_dfc.DoModal() == IDOK)
	{
	m_fees.SetTextMatrix(rw, 0L, m_dfc.GetComponent());
	str.Format(_T("%.2f"), m_dfc.GetFee());
	m_fees.SetTextMatrix(rw, 2L, str);
	str.Format(_T("%.2f"),m_dfc.GetProjectValue());
	m_fees.SetTextMatrix(rw, 1L, str);

	m_pRow = rw;
	}
	// cummulate sum
	for(i = 1; i < rs; i++)
	{
	sum+=s2d(m_fees.GetTextMatrix(i, 2L));
	str.Format(_T("%.2f"),sum);
	m_fees.SetTextMatrix(i, 3L, str);
	}
	m_TotalFees = sum;
	break;
	case consultancy:
	if(m_fees.GetTextMatrix(rw, 1L) != _T(""))
	{
//	m_value = s2d(m_fees.GetTextMatrix(rw, 1L));
	if(m_pRow == rw)
		return;
	}
	m_consultancy.SetProjectValue(m_value);
	if(m_consultancy.DoModal() == IDOK)
	{
	m_fees.SetTextMatrix(rw, 0L, m_consultancy.GetComponent());
	str.Format(_T("%.2f"), m_consultancy.GetFee());
	m_fees.SetTextMatrix(rw, 2L, str);
	str.Format(_T("%.2f"),m_consultancy.GetProjectValue());
	m_fees.SetTextMatrix(rw, 1L, str);
//	m_pvalue = m_value;
	m_pRow = rw;
	}
	// cummulate sum
	for(i = 1; i < rs; i++)
	{
	sum+=s2d(m_fees.GetTextMatrix(i, 2L));
	str.Format(_T("%.2f"),sum);
	m_fees.SetTextMatrix(i, 3L, str);
	}
	m_TotalFees = sum;
	break;
	case components:
	if(m_fees.GetTextMatrix(rw, 1L) != _T(""))
	{
//	m_value = s2d(m_fees.GetTextMatrix(rw, 1L));
	if((m_pRow == rw) & (m_pvalue == m_value))
		return;
	m_pc.SetProjectValue(m_value);
	}
	if(m_pc.DoModal() == IDOK)
	{
	m_fees.SetTextMatrix(rw, 0L, m_pc.GetComponent());//component
	str.Format(_T("%.2f"), m_pc.GetRate());//rate
	m_fees.SetTextMatrix(rw, 2L, str);
	str.Format(_T("%.2f"), m_pc.GetFee());//fee
	m_fees.SetTextMatrix(rw, 3L, str);
	str.Format(_T("%.2f"),m_pc.GetProjectValue());
	m_fees.SetTextMatrix(rw, 1L, str);
//	m_pvalue = m_value;
	m_pRow = rw;
	}
	// cummulate sum
	for(i = 1; i < rs; i++)
	{
	sum+=s2d(m_fees.GetTextMatrix(i, 3L));
	str.Format(_T("%.2f"),sum);
	m_fees.SetTextMatrix(i, 4L, str);
	}
	m_TotalFees = sum;
		break;
	case summary:
	for(i = 1; i < m_pDoc->m_feesArray.GetSize(); i++)
	{
		m_pFeesObj = m_pDoc->m_feesArray.GetAt((int)i);
		m_fees.SetTextMatrix(i, 0L, m_pFeesObj->FeesItem);
		str.Format(_T("%.2f"),m_pFeesObj->FeesTotal);
		m_fees.SetTextMatrix(i, 1L, str);
		str.Format(_T("%.2f"),SumRow(1L,1L,(long)i));
		m_fees.SetTextMatrix(i, 2L, str);
	}
	break;
	case mmrates:// get man-month rates
//	if(m_fees.GetTextMatrix(rw, 1L) != _T(""))
//	{
//	m_value = s2d(m_fees.GetTextMatrix(rw, 1L));
	if((m_pRow == rw) & (m_pvalue == m_value))
		return;
	m_pp.SetDays(int(m_value));
	if(m_pp.DoModal() == IDOK)
	{
	m_fees.SetTextMatrix(rw, 0L, m_pp.GetOfficer());
	str.Format(_T("%.2f"), m_pp.GetFee());
	m_fees.SetTextMatrix(rw, 2L, str);
	str.Format(_T("%.2d"),m_pp.GetValue());
	m_fees.SetTextMatrix(rw, 1L, str);
//	m_pvalue = m_value;
	m_pRow = rw;
	// cummulate sum
	for(i = 1; i < rs; i++)
	{
	sum+=s2d(m_fees.GetTextMatrix(i, 2L));
	str.Format(_T("%.2f"),sum);
	m_fees.SetTextMatrix(i, 3L, str);
	}
	m_TotalFees = sum;
	}
	}
	m_pvalue = m_value;
	UpdateFees();
}

void CFeesView::OnLeaveCellFeesgrid() 
{
//	long cols = m_fees.GetCols(), c = m_fees.GetCol();
//	long rs = m_fees.GetRows(), rw = m_fees.GetRow();
//	CString str;
	m_textString.Empty();
	if(m_TP.CountPoint(m_fees, m_nPointCount, m_pRow))
		m_TP.AddRow(m_fees);
	GetCellStates();
	
}

void CFeesView::OnInitialUpdate() 
{
	m_pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	m_pWnd = (CMainFrame*)AfxGetMainWnd();
	m_pDoc = (CFeesDoc*)GetDocument();
	m_pWnd->MakeCategoryActive(6);
	if(!CheckOpenPermission(m_pApp->m_AllowedUsers, m_pApp->m_AllowedUsers.GetSize() > 0))
		exit(0);
	//popup menu
	MenuPopUp(m_menuPopup);//popup menu

	CFormView::OnInitialUpdate();
//	m_pWnd->m_InputBox->SetWindowText(m_pDoc->GetPathName());

	SetValues();

	
}

void CFeesView::InitGrid()
{
	CString str;
	//m_strTransType.Empty();
	m_fees.SetCellAlignment (9);
	m_fees.SetWordWrap (TRUE);
	if(m_pFeesObj == NULL)
	{
		m_fees.SetRows(2);
		m_fees.Clear();// for new fees
		InitialiseFees();
		m_pDoc->m_feesArray.SetAt(m_nCurrentFees - 1, m_pFeesObj);
		GetCellStates();
	}
	else
	{
		m_fees.SetCols(m_pFeesObj->nCols);
		m_fees.SetRows(m_pFeesObj->nRows);
		SetCellStates();
		//as a result of starting on 1st row
		m_pvalue = s2d(m_fees.GetTextMatrix(1L, 1L));
	}

	m_fees.SetFixedRows(1);
	m_fees.SetFillStyle(1);
	m_fees.SetRow(1L);
	m_fees.SetCol(0L);
	m_fees.SetFillStyle(0);
	UpdateData(0);// update title control
	SetTableColWidths();
}


void CFeesView::OnFeesSummary() 
{
	m_FeesType = summary;
	m_bSummary = TRUE;
	m_bConsultancy = FALSE;	
	m_bDfc = FALSE;
	m_bDfcbyPC = FALSE;
	m_bRates = FALSE;
	InitGrid();
//	m_nFeesCount++;
	m_pFeesObj = NULL;
	UpdateFees();
	ListTabing();
}


void CFeesView::OnFeesConsultancy() 
{
	m_FeesType = consultancy;
	m_bSummary = FALSE;
	m_bConsultancy = TRUE;	
	m_bDfc = FALSE;
	m_bDfcbyPC = FALSE;
	m_bRates = FALSE;
	InitGrid();
	m_nFeesCount++;
	m_pFeesObj = NULL;
	UpdateFees();
	ListTabing();

}

void CFeesView::OnFeesDfc() 
{
	m_FeesType = dfc;
	m_bSummary = FALSE;
	m_bConsultancy = FALSE;	
	m_bDfc = TRUE;
	m_bDfcbyPC = FALSE;
	m_bRates = FALSE;
	InitGrid();
	m_nFeesCount++;
	m_pFeesObj = NULL;
	UpdateFees();
	ListTabing();
}

void CFeesView::OnFeesDfcbypc() 
{
	m_FeesType = components;
	m_bSummary = FALSE;
	m_bConsultancy = FALSE;	
	m_bDfc = FALSE;
	m_bDfcbyPC = TRUE;
	m_bRates = FALSE;
	InitGrid();
	m_nFeesCount++;
	m_pFeesObj = NULL;
	UpdateFees();
	ListTabing();
}

void CFeesView::OnUpdateFeesDfc(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bDfc);	
	
}

void CFeesView::OnUpdateFeesConsultancy(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bConsultancy);	
	
}

void CFeesView::OnUpdateFeesDfcbypc(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bDfcbyPC);	
	
}

void CFeesView::OnUpdateFeesSummary(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bSummary);	
}

void CFeesView::SetTableColWidths()
{
	CStringArray CaptionArray;
	TableColumnWidths(m_fees, CaptionArray, m_pFeesObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();
}

void CFeesView::OnFeesManmonthrates() 
{
	m_FeesType = mmrates;
	m_bSummary = FALSE;
	m_bConsultancy = FALSE;	
	m_bDfc = FALSE;
	m_bDfcbyPC = FALSE;
	m_bRates = TRUE;
	InitGrid();
	m_pFeesObj = NULL;
	UpdateFees();
	ListTabing();
	
}

void CFeesView::OnUpdateFeesManmonthrates(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bRates);	
	
}


void CFeesView::SetValues()
{
label :;
	if((m_pFeesObj = m_pDoc->m_feesArray[m_nCurrentFees - 1]) == NULL)
	{
	CFeesTypes ft;
	if(ft.DoModal() == IDOK)
	{
		m_FeesType = (FEESTYPES)ft.m_selection;
		m_nPointCount = 0;
		m_TotalFees = 0.0;
	}
	else
	{
		if(m_nCurrentFees > 1)
			m_nCurrentFees--;
		goto label;
	}
	
	}
	else
	{
	m_FeesType = m_pFeesObj->FeesType;
	}
	InitGrid();
	UpdateFees();
	ListTabing();	


}

void CFeesView::ClipRow(long rowstart, long rowend)
{
	m_TP.ClipRow(m_fees, m_GridText, rowstart, rowend);
	UpdateFees();

}

void CFeesView::UpdateFees()
{
	CString str;
	m_pDoc->m_CurrentFees = m_nCurrentFees;
	str.LoadString(IDS_FEES0 + int(m_FeesType));
	m_pFeesObj->FeesItem = str;//m_fees.GetTextMatrix(0L, 0L);
	m_pFeesObj->FeesTotal = m_TotalFees;
	m_pFeesObj->nPoints = m_nPointCount;
	m_pFeesObj->nRows = m_fees.GetRows();
	m_pFeesObj->nCols = m_fees.GetCols();

	m_pFeesObj->FeesType = m_FeesType;

	m_pDoc->m_feesArray.SetAt(m_nCurrentFees - 1, m_pFeesObj);
	m_pDoc->SetModifiedFlag();
}

void CFeesView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
/*
	GetDocExtent(pDC);
	m_PageHeight = pDC->GetDeviceCaps(VERTRES);
	m_PageWidth = pDC->GetDeviceCaps(HORZRES);
	m_NumRows = HEIGHT / m_PageHeight + (HEIGHT % m_PageHeight > 0);
	m_NumCols = WIDTH / m_PageWidth + (WIDTH % m_PageWidth > 0);
	pInfo->SetMinPage(1);
	pInfo->SetMaxPage(m_NumRows * m_NumCols);
*/
	BeginPrinting(pDC, pInfo, m_fees);
	CFormView::OnBeginPrinting(pDC, pInfo);
}


void CFeesView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo) 
{
	CFormView::OnPrepareDC(pDC, pInfo);
	if(pInfo == NULL)
		return;
	m_StartRow = CPrintingColumns::RowsPerPage * (pInfo->m_nCurPage - 1);
//	int CurRow = pInfo->m_nCurPage / m_NumCols + (pInfo->m_nCurPage % m_NumCols > 0);
//	int CurCol = (pInfo->m_nCurPage - 1) % m_NumCols + 1;
//	pDC->SetViewportOrg(-m_PageWidth * (CurCol - 1), -m_PageHeight * (CurRow - 1));
	
}

BOOL CFeesView::OnPreparePrinting(CPrintInfo* pInfo) 
{
	if (!CView::DoPreparePrinting(pInfo))
		return FALSE;
	

	return TRUE;
}

void CFeesView::GetDocExtent(CDC* pDC)
{
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	int charHeight = tm.tmHeight + tm.tmExternalLeading;
	WIDTH = 80 * tm.tmAveCharWidth;
	HEIGHT = (1 + m_nPointCount) * charHeight;
}



void CFeesView::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{
//	if(!m_pApp->m_Legal || m_pDoc->m_PrintLock)
//	{
//		AfxMessageBox(IDS_NOPRINT);
//		return;
//	}
	int nCols = m_fees.GetCols();
	for(int i = 0; i < nCols; i++)
		m_ColsToPrint[i] = m_pFeesObj->ColumnWidth[i + nCols + 1];
	TablePrint(m_fees, pDC, pInfo, m_ColsToPrint, m_pDoc, m_pDoc->m_HFArray, FALSE);
	CFormView::OnPrint(pDC, pInfo);
}

void CFeesView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
	UNREFERENCED_PARAMETER(pInfo);
	pDC->SelectObject(m_oldfont);
	
	CFormView::OnEndPrinting(pDC, pInfo);
}

void CFeesView::OnDblClickFeesgrid() 
{
	//if(m_fees.GetRows() > 1)
		
}

void CFeesView::OnEditAddrow() 
{
	m_TP.AddRow(m_fees);
	
}

void CFeesView::OnEditClears() 
{
	m_fees.Clear();
	
}

void CFeesView::OnEditInsertrow() 
{
//	m_TP.AddRow(m_fees);
	
}

void CFeesView::OnEditNext() 
{
	UpdateFees();
	if(m_nFeesCount > m_nCurrentFees + 1)
	{
	m_nCurrentFees++;
//	UpdateData(0);//update control
	m_fees.Clear();
	SetValues();
	InitGrid();
//	m_pDoc->SetModifiedFlag();
	}
	
}

void CFeesView::OnEditPrevious() 
{
	UpdateFees();
	if(m_nCurrentFees > 1)
	{
	m_nCurrentFees--;
//	UpdateData(0);//update control
	m_fees.Clear();
	SetValues();
	InitGrid();
	}
	
}

void CFeesView::OnEditRedrow() 
{
	m_TP.RedRow( m_fees);
	
}

void CFeesView::OnEditFind() 
{
 m_bFindDialogOnly = TRUE;
 m_lpszFindWhat = m_fees.GetText();
 m_lpszReplaceWith = NULL;
 DWORD dwFlags = FR_DOWN;

  if(!m_Find)
   {
	   m_Find = new CFindReplaceDialog;
       m_Find->Create(m_bFindDialogOnly, m_fees.GetText(), m_lpszReplaceWith, dwFlags, this);
   }
//	   m_Find->ShowWindow(SW_SHOW);
   
}

void CFeesView::OnUpdateEditFind(CCmdUI* pCmdUI) 
{


}
void CFeesView::OnEditFindAndReplace() 
{
 m_bFindDialogOnly = FALSE;
// m_lpszFindWhat = ;
 m_lpszReplaceWith = _T("");
 DWORD dwFlags = FR_DOWN;

  if(!m_FindReplace)
   {
	   m_FindReplace = new CFindReplaceDialog;
       m_FindReplace->Create(m_bFindDialogOnly, m_fees.GetText(), m_lpszReplaceWith, dwFlags, this);
   }
//	   m_FindReplace->ShowWindow(SW_SHOW);

}

void CFeesView::OnUpdateEditFindAndReplace(CCmdUI* pCmdUI) 
{

}

LRESULT CFeesView::OnFindReplace(WPARAM wParam, LPARAM lParam)
{
	if(m_bFindDialogOnly)
	{
		if(m_Find->IsTerminating())
		{
			m_Find = NULL;
			return 0;
		}
	}
	else
	{
		if(m_FindReplace->IsTerminating())
		{
			m_FindReplace = NULL;
			return 0;
		}
	}

//	m_bRedundant = TRUE;
	FindAndReplace(m_fees, m_bFindDialogOnly ? m_Find : m_FindReplace, m_rowFind, m_bFindDialogOnly);
//	m_bRedundant = FALSE;
	GetCellStates();
	return 0;
}

void CFeesView::OnSettingsDatainputmodeNormal() 
{
	m_pDoc->m_demPredictive = normal;	
	
}

void CFeesView::OnSettingsDatainputmodePredictive() 
{
	m_pDoc->m_demPredictive = predictive;	
	
}

void CFeesView::OnSettingsDisplaytablecolumn() 
{
	CStringArray CaptionArray;
	CDWordArray WidthArray;
	CString str;

	int nCols = m_fees.GetCols();
	CaptionArray.SetSize(nCols);
	if(m_pFeesObj->ColumnWidth.GetSize() == 0)
		m_pFeesObj->ColumnWidth.SetSize(nCols);

	for(int i = 0; i < nCols; i++)
	{
		str = m_fees.GetTextMatrix(0L, i);
		m_pFeesObj->ColumnWidth[i] = str.GetLength()*100;
		CaptionArray[i] = m_fees.GetTextMatrix(0L, i);
	}

	CTableWidths tcw(CaptionArray, m_pFeesObj->ColumnWidth, this);

	if(tcw.DoModal() == IDOK)
	{
	m_fees.SetRedraw(1);
	for(int i = 0; i < nCols; i++)
		m_pFeesObj->ColumnWidth[i] = tcw.m_SldWidths[i];
	m_pDoc->SetModifiedFlag();
	SetTableColWidths();
	}
	
}

void CFeesView::OnToolsCalculator() 
{
	CString s;
	Calculator(s, &m_fees);
}

void CFeesView::OnSettingsFontAnnotations() 
{
	// TODO: Add your command handler code here
	
}

void CFeesView::OnSettingsFontFormentries() 
{
	// TODO: Add your command handler code here
	
}

void CFeesView::OnSettingsFontHeading() 
{
	// TODO: Add your command handler code here
	
}

void CFeesView::OnSettingsProjectDetails() 
{
	// TODO: Add your command handler code here
	
}

void CFeesView::OnSettingsSelectcolumns() 
{
	SelectColumn(m_fees, m_pFeesObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();
	
}

void CFeesView::OnEditNew() 
{
	UpdateFees();
	if(!m_GridText.IsEmpty())
	{
	m_nFeesCount++;
	m_nCurrentFees++;
	m_fees.Clear();
	m_pDoc->m_feesArray.Add(NULL);
	SetValues();
	InitGrid();
	m_pDoc->SetModifiedFlag();
	}
	
}

void CFeesView::OnUpdateEditNew(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CFeesView::OnUpdateEditNext(CCmdUI* pCmdUI) 
{
	if(m_nCurrentFees == m_nFeesCount - 1)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
	
}

void CFeesView::OnUpdateEditPrevious(CCmdUI* pCmdUI) 
{
	if(m_nFeesCount > 1 && m_nCurrentFees > 0)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
	
}

void CFeesView::OnUpdateEditRedrow(CCmdUI* pCmdUI) 
{
	if(m_fees.GetRows() > 1)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
	
}

void CFeesView::OnUpdateEditInsertrow(CCmdUI* pCmdUI) 
{
	if(m_fees.GetRows() > 1)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
	
}

void CFeesView::OnUpdateEditClears(CCmdUI* pCmdUI) 
{
	if(m_fees.GetRows() > 1)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
	
}

double CFeesView::CalculateFee()
{
	long r = m_fees.GetRows();
	return SumRow(1L,1L,r);
}

double CFeesView::SumRow(long col, long startrow, long endrow)
	{//summing with rows along columns
	double fee = 0.0;
	for(int i = startrow; i < endrow; i++)
	{
//		if(!(m_fees.GetTextMatrix(i, nCol)).IsEmpty())
		fee+=s2d(m_fees.GetTextMatrix(i, col));
	}
	return fee;

}

void CFeesView::OnMouseDownFeesgrid(short Button, short Shift, long x, long y) 
{
 	y=300+m_fees.GetCaretPos().y;
 	if(Button == 1)// left button down
	{
		if(Shift == 2)//Ctrl Key + leftbutton
		{//use to pick point to plot
			m_bRedundant = TRUE;
			int sz = m_RowSel.GetSize();
			if(!sz)
				m_RowSel.Add((WORD)m_fees.GetRow());
			else
				if(m_RowSel[sz-1] != m_fees.GetRow())
					m_RowSel.Add((WORD)m_fees.GetRow());
		}else
		if(Shift == 1)// Shift Key + leftbutton
		{
			m_bRedundant = TRUE;
			int sz = m_ColSel.GetSize();
			if(!sz)
				m_ColSel.Add((WORD)m_fees.GetCol());
			else
				if(m_ColSel[sz-1] != m_fees.GetCol())
					m_ColSel.Add((WORD)m_fees.GetCol());
		}
	}
	else if(Button == 2)
	{
	m_menuPopup.TrackPopupMenu(TPM_RIGHTALIGN || TPM_RIGHTBUTTON, x, y,this);
	return;
	}

	
}

void CFeesView::GetCellStates()
{
	long r, c;
	int rows = m_fees.GetRows(),cols = m_fees.GetCols();

	RemoveFeesObject();
	for(r = 0; r < rows; r++)
	{
		for(c = 0; c < cols; c++)
		{
		//	if(m_fees.GetTextMatrix(r, c).IsEmpty())
			//	continue;
			m_pCellState = new CCellState();
			m_pCellState->CellRow = r;
			m_pCellState->CellCol = c;
			m_pCellState->CellText = m_fees.GetTextMatrix(r, c);
			m_pFeesObj->GridTexts.Add(m_pCellState); 
		}
	}
	UpdateFees();

}

void CFeesView::SetCellStates()
{
	for(int index = 0; index < m_pFeesObj->GridTexts.GetSize(); index++)
		{
		m_pCellState = m_pFeesObj->GridTexts[index];
		m_fees.SetTextMatrix(m_pCellState->CellRow, m_pCellState->CellCol, m_pCellState->CellText);
		}

}
void CFeesView::RemoveFeesObject()
{
	int n;

	int nObjects = m_pFeesObj->GridTexts.GetSize();
	if(nObjects)
	{
		for (n = 0; n < nObjects; n++)
		{
			delete m_pFeesObj->GridTexts[n];
		}
	m_pFeesObj->GridTexts.RemoveAll();
	m_pFeesObj->GridTexts.SetSize(0);
	}

}

void CFeesView::InitialiseFees()
{
	CString str;
	m_pFeesObj = new CFeesObj;
	switch(m_FeesType)
	{
	case dfc:
	// Work Components	Number of Days\Quantity	Rates	Total Cost
	m_pFeesObj->nCols = 4L;
	m_fees.SetCols(4L);
	m_fees.SetFixedRows(0);
	str.Format(IDS_DFC_HEADER);
	m_TP.AddItemToTable(m_fees,str);
	m_StaticFeeTitle.Format(IDS_DFC_TITLE);
	break;
	case consultancy:
	// Work Components  Quantity/Value/Size of Work Total Cost
	m_pFeesObj->nCols = 3L;
	m_fees.SetCols(3L);
	m_fees.SetFixedRows(0);
	str.Format(IDS_CONSUL_HEADER);
	m_TP.AddItemToTable(m_fees,str);
	m_StaticFeeTitle.Format(IDS_CONSUL_TITLE);
	break;
	case components:
	// Project Component Quantity Rate Cost Cummulative Cost
	m_fees.SetCols(5L);
	m_pFeesObj->nCols = 5L;
	m_fees.SetFixedRows(0);
	str.Format(IDS_COMP_HEADER);
	m_TP.AddItemToTable(m_fees,str);
	m_StaticFeeTitle.Format(IDS_COMP_TITLE);
	break;
	case summary:
		// Fees Item	Cost	Cummulative Total 
	m_pFeesObj->nCols = 4L;
	m_fees.SetCols(4L);
	m_fees.SetFixedRows(0);
	str.Format(IDS_SUMMARY_HEADER);
	m_TP.AddItemToTable(m_fees,str);
	m_StaticFeeTitle.Format(IDS_SUMMARY_TITLE);
	break;
	case mmrates:
	// Project Personnels\Number of Days\Cost\Cummulative Total 
	m_pFeesObj->nCols = 4L;
	m_fees.SetCols(4L);
	m_fees.SetFixedRows(0);
	str.Format(IDS_MMR_HEADER);
	m_TP.AddItemToTable(m_fees,str);
	m_StaticFeeTitle.Format(IDS_MMR_TITLE);
	break;
	}

}
BOOL CFeesView::ExtractList()
{
	CFeesObj* pFeesObj;
	m_wList.SetSize(0);
	int i;
	for(i = 0; i < m_pDoc->m_feesArray.GetSize(); i++)
	{
	if((pFeesObj = m_pDoc->m_feesArray[i]) == NULL)
		continue;
	m_wList.Add(int(pFeesObj->FeesType));
	}

	i = m_wList.GetSize();
	return i;
}

void CFeesView::ListTabing()
{
	CString string;
	if(m_pListTabs == NULL)
		m_pListTabs = new CListTabs(this);
	if(!m_pListTabs->IsWindowVisible())
		m_pListTabs->ShowWindow(SW_SHOW);
	string = m_pWnd->GetTitle() + "-"+m_pDoc->GetTitle();
	m_pListTabs->SetWindowText(string);
	ExtractList();
	m_pListTabs->SetTitle(m_wList, IDS_FEES0, IDS_FEES_NEW);

}
LRESULT CFeesView::OnSetListing(WPARAM wParam, LPARAM lParam)
{
	CString string;
	int iCurrent = int(wParam);
	if(iCurrent == m_pDoc->m_feesArray.GetSize() + 1)
	{

		string.Format(IDS_WANT_NEW);
		if(AfxMessageBox( string, MB_YESNO ) == IDNO)
			return 0;
		m_nCurrentFees = --iCurrent;
		OnEditNew();

		ExtractList();
		m_pListTabs->SetTitle(m_wList, IDS_FEES0, IDS_FEES_NEW);

	}
	else
	{
	UpdateFees();
	//update static control
	m_nCurrentFees = iCurrent;
	SetValues();
	}
	return 0;	
}


void CFeesView::OnHelpFeeshelp() 
{
			CString s = AfxGetApp()->m_pszHelpFilePath;
		s += "::/afx_fees.htm";
	::HtmlHelp(NULL, s,	HH_DISPLAY_TOPIC,0);
	
}
void CFeesView::OnSettingsDocaccess()
{
	SetDocaccess(m_pApp->m_AllowedUsers, m_pDoc->m_ViewLock, m_pDoc->m_PrintLock, m_pDoc->m_EditLock);
	m_pDoc->SetModifiedFlag();
}

void CFeesView::OnAddtoreport()
{
	SendToReport(m_fees, m_RowSel, m_ColSel, m_pWnd->m_RHandle, this);
	m_RowSel.SetSize(0);
	m_ColSel.SetSize(0);
}

void CFeesView::OnUpdateAddtoreport(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_RowSel.GetSize() > 0 && m_ColSel.GetSize());
}

void CFeesView::OnSetFocus(CWnd* pOldWnd)
{
	CFormView::OnSetFocus(pOldWnd);
	m_pWnd->MakeCategoryActive(6);
	// TODO: Add your message handler code here
}

void CFeesView::OnUpdateFilePrint(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pApp->m_Legal || !m_pDoc->m_PrintLock);
}
