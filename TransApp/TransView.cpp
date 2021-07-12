// TransView.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "TransApp.h"
#include "..\Tpms\tpms.h"
#include "..\tpms\PrintingColumns.h"
#include "..\tpms\Calculator.h"
#include "..\tpms\TableWidths.h"
#include "..\tpms\ExelDialog.h"
#include "..\tpms\NumberSystem.h"
#include "TransTypes.h"
#include "TransDoc.h"
#include "TransView.h"
#include <cmath>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "..\UserDefines.h"
/////////////////////////////////////////////////////////////////////////////
// CTransView
//PROPDATA prodata;// global instance of PRODATA struct for this file
int PROPDATA::Index = 0;

static UINT WM_FINDREPLACE = ::RegisterWindowMessage(FINDMSGSTRING);
IMPLEMENT_DYNCREATE(CTransView, CFormView)

CTransView::CTransView()
	: CFormView(CTransView::IDD)
{
	m_RowSel.SetSize(0);
	m_ColSel.SetSize(0);
	m_BlockString = _T("");
	m_FileBlock = NULL;
	m_RegisterFile = NULL;
	m_pListTabs = NULL;
	m_pTransObj = NULL;
	m_pConversions = NULL;
	m_pRow = -1;
	m_prRow = 0;
	m_transType = _utmntmgeo;
	m_Counted = FALSE;
	m_GridText = _T("");
	m_nCurrentTrans = 1;
	//{{AFX_DATA_INIT(CTransView)
	//}}AFX_DATA_INIT
}

CTransView::~CTransView()
{
	if(m_pConversions)
		delete m_pConversions;

	if(m_pListTabs)
		m_pListTabs->DestroyWindow();
	}

void CTransView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTransView)
	DDX_Control(pDX, IDC_TRANS_GRID, m_trans);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTransView, CFormView)
	//{{AFX_MSG_MAP(CTransView)
	ON_WM_SETFOCUS()
	ON_COMMAND(ID_TRANS_GRID, &CTransView::OnTransGrid)
	ON_UPDATE_COMMAND_UI(ID_TRANS_GRID, &CTransView::OnUpdateTransGrid)
	ON_COMMAND(ID_TRANS_GRIDANGLE, &CTransView::OnTransGridangle)
	ON_UPDATE_COMMAND_UI(ID_TRANS_GRIDANGLE, &CTransView::OnUpdateTransGridangle)
	ON_COMMAND(ID_TRANS_UTMNTMGEO, &CTransView::OnTransUtmntmgeo)
	ON_UPDATE_COMMAND_UI(ID_TRANS_UTMNTMGEO, &CTransView::OnUpdateTransUtmntmgeo)
	ON_COMMAND(ID_SETTINGS_SELECTCOLUMNS, &CTransView::OnSettingsSelectcolumns)
	ON_COMMAND(ID_SETTINGS_DISPLAYTABLECOLUMN, &CTransView::OnSettingsDisplaytablecolumn)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_NORMAL, &CTransView::OnSettingsDatainputmodeNormal)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_PREDICTIVE, &CTransView::OnSettingsDatainputmodePredictive)
	ON_COMMAND(ID_TOOLS_CALCULATOR, &CTransView::OnToolsCalculator)
	ON_COMMAND(ID_EDIT_CLEARS, &CTransView::OnEditClears)
	ON_COMMAND(ID_EDIT_NEW, &CTransView::OnEditNew)
	ON_COMMAND(ID_EDIT_NEXT, &CTransView::OnEditNext)
	ON_COMMAND(ID_EDIT_PREVIOUS, &CTransView::OnEditPrevious)
	ON_COMMAND(ID_EDIT_ADDROW, &CTransView::OnEditAddrow)
	ON_COMMAND(ID_EDIT_REDROW, &CTransView::OnEditRedrow)
	ON_COMMAND(ID_EDIT_INSERTROW, &CTransView::OnEditInsertrow)
	ON_COMMAND(ID_PROCESS_PICK, &CTransView::OnProcessPick)
	ON_COMMAND(ID_MAKEBLOCKFILE, &CTransView::OnMakeblockfile)
	ON_UPDATE_COMMAND_UI(ID_MAKEBLOCKFILE, &CTransView::OnUpdateMakeblockfile)
	ON_COMMAND(ID_PROCESS_AREA_INVERSE, &CTransView::OnProcessAreaInverse)
	ON_COMMAND(ID_PROCESS_BOUNDARYLENGTH, &CTransView::OnProcessBoundarylength)
	ON_COMMAND(ID_PROCESS_REGISTER, &CTransView::OnProcessRegister)
	ON_COMMAND(ID_PROCESS_COMPUTEDISTANCE, &CTransView::OnProcessComputedistance)
	ON_COMMAND(ID_SETTINGS_PROJECTIONGRID, &CTransView::OnSettingsProjectiongrid)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_PROJECTIONGRID, &CTransView::OnUpdateSettingsProjectiongrid)
	ON_COMMAND(ID_TRANS_DATUM_7P, &CTransView::On7parametertransformations)
	ON_UPDATE_COMMAND_UI(ID_TRANS_DATUM_7P, &CTransView::OnUpdate7parmtransformations)
	ON_COMMAND(ID_HELP_TRANSFORMATIONHELP, &CTransView::OnHelpTransformationhelp)
	ON_NOTIFY_EX(TTN_NEEDTEXT, 0, &CTransView::OnToolTipNotify)
	//}}AFX_MSG_MAP
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, &CTransView::OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT, CFormView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CFormView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CFormView::OnFilePrintPreview)
	ON_REGISTERED_MESSAGE( WM_FINDREPLACE, OnFindReplace )
	ON_MESSAGE(WM_USER_SET_LISTING, &CTransView::OnSetListing)
	ON_MESSAGE(WM_USER_GET_RESPONSE, &CTransView::OnGetResponse)
	ON_COMMAND(ID_ADDTOREPORT, &CTransView::OnAddtoreport)
	ON_UPDATE_COMMAND_UI(ID_ADDTOREPORT, &CTransView::OnUpdateAddtoreport)
	ON_COMMAND(ID_PROCESS_GROWEXTERNALTABLE, &CTransView::OnProcessGrowexternaltable)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_GROWEXTERNALTABLE, &CTransView::OnUpdateProcessGrowexternaltable)
	ON_COMMAND(ID_PROCESS_WRITECSV, &CTransView::OnProcessWritecsv)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_WRITECSV, &CTransView::OnUpdateProcessWritecsv)
	ON_COMMAND(ID_PROCESS_EXPORTTOEXCEL, &CTransView::OnProcessExporttoexcel)
	ON_COMMAND(ID_SETTINGS_OUTPUTFORMATS, &CTransView::OnSettingsOutputformats)
	ON_COMMAND(ID_VIEW_PROPERTIES32788, &CTransView::OnViewProperties)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTransView diagnostics

#ifdef _DEBUG
void CTransView::AssertValid() const
{
	CFormView::AssertValid();
}

void CTransView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTransView message handlers

void CTransView::OnTransGrid() 
{
	// TODO: Add your command handler code here
	m_transType = _grid;
	UpdateTrans();
	OnEditNew();
	
}

void CTransView::OnUpdateTransGrid(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CTransView::OnTransGridangle() 
{
	// TODO: Add your command handler code here
	m_transType = _gridangle;
	m_pTransObj->nCommonPoints = 1;
	UpdateTrans();
	OnEditNew();
	
}

void CTransView::OnUpdateTransGridangle(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CTransView::OnTransUtmntmgeo() 
{
	// TODO: Add your command handler code here
	m_transType = _utmntmgeo;
	UpdateTrans();
	OnEditNew();
	
}

void CTransView::OnUpdateTransUtmntmgeo(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}


void CTransView::InitGrid()
{
	m_trans.Clear();// for new transformation
	m_trans.SetCellAlignment (9);
	m_trans.SetWordWrap (TRUE);
	m_trans.SetFillStyle(1);
	m_trans.SetFixedRows(0);
	if(m_GridText.IsEmpty())
	{
		SetHeaderText();
		GetCellStates();
	}
	else
	{
		SetHeaderText();
		SetCellStates();
	}

	SetTableColWidths();

}

void CTransView::OnInitialUpdate() 
{
	m_pApp = (CTransApp*)AfxGetApp();
	if(!CheckOpenPermission(m_pApp->m_AllowedUsers, m_pApp->m_AllowedUsers.GetSize() > 0))
		exit(0);
	//popup menu
	MenuPopUp(m_menuPopup);//popup menu
	CString str;

	CFormView::OnInitialUpdate();
	m_pWnd = (CMainFrame*)AfxGetMainWnd();
	m_pWnd->GetWindowText(str);
	transdoc = m_pDoc = (CTransDoc*)GetDocument();
	str+=m_pDoc->GetTitle();
	//m_pWnd->m_InputBox->SetWindowText(str);
		if(m_pDoc->m_FirstPropertyIndex == 0)
		m_pDoc->m_FirstPropertyIndex =  PROPDATA::Index ;

	m_pConversions = new CUGNconversions();

	ListTabing();
	SetValues();
	InitGrid();
	int i = m_ToolTips.Create(this);
	m_ToolTips.EnableToolTips();
	m_ToolTips.AddTool(&m_trans, LPSTR_TEXTCALLBACK);
	m_ToolTips.SetDelayTime(100);
	m_ToolTips.SendMessage(TTM_SETDELAYTIME, TTDT_AUTOPOP, SHRT_MAX);
	
}

BOOL CTransView::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	switch(pMsg->message)
	{
	case WM_MOUSEMOVE:
	case WM_LBUTTONUP:
	case WM_RBUTTONUP:
	case WM_MBUTTONUP:
	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
	case WM_MBUTTONDOWN:
			m_ToolTips.RelayEvent(pMsg);
			break;
	}
	
	return CFormView::PreTranslateMessage(pMsg);
}

LPCTSTR CTransView::GetPrompt()
{
	m_ttText.Empty();
	long rw = m_trans.GetMouseRow();
	long mc = m_trans.GetMouseCol();
	m_ttText = m_trans.GetTextMatrix(0L, mc);
	if (m_ttText.Find('\r') != -1)
		m_ttText = m_ttText.Left(m_ttText.GetLength()-1);

	switch(m_transType)
	{
	case _utmntmgeo:// utm/ntm/geo conversions
	case _grid:// grid to grid transformations
	case _gridangle:
	case _datumtransformation:
	if(!m_trans.GetTextMatrix(rw, mc).IsEmpty())
        {
          m_ttText.AppendChar(' ');
          m_ttText.Append(m_trans.GetTextMatrix(rw, mc));
        }
	else 
		{
		if (m_ttText.Find(_T("Geographic")) != -1)
		   m_ttText.Append(_T(" as 000d 00' 00.00\" or see Help for more"));
	    //else if (m_ttText.Find(_T("Longitude")) != -1)
		 //  m_ttText.Append(_T(" as 000d 00' 00\""));
	    else if (m_ttText.Find(_T("Northing")) != -1)
		   m_ttText.Append(_T(" as 000.00 or see Help for more"));
	    else if (m_ttText.Find(_T("Easting")) != -1)
		   m_ttText.Append(_T(" as 000.00 or see Help for more"));

	CString s;
		s.LoadString(IDS_ENTER_VALUE);
		m_ttText = s + " " + m_ttText;
		}
		break;
	}
	
    return (m_ttText.GetBuffer(m_ttText.GetLength()));

}

BOOL CTransView::OnToolTipNotify(UINT id, NMHDR *pTTTStruct, LRESULT *pResult)
{
	TOOLTIPTEXT* pTTT = (TOOLTIPTEXT*)pTTTStruct;

	UINT nID = pTTTStruct->idFrom;

	if((pTTT->uFlags & TTF_IDISHWND))
	{
			pTTT->lpszText = (LPTSTR)GetPrompt();
			return (TRUE);
	}
return (FALSE);
}

void CTransView::SetTableColWidths()
{
	CStringArray CaptionArray;
	TableColumnWidths(m_trans, CaptionArray, m_pTransObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();
}


BEGIN_EVENTSINK_MAP(CTransView, CFormView)
    //{{AFX_EVENTSINK_MAP(CTransView)
	ON_EVENT(CTransView, IDC_TRANS_GRID, -603 /* KeyPress */, OnKeyPressTransGrid, VTS_PI2)
	ON_EVENT(CTransView, IDC_TRANS_GRID, 71 /* EnterCell */, OnEnterCellTransGrid, VTS_NONE)
	ON_EVENT(CTransView, IDC_TRANS_GRID, 72 /* LeaveCell */, OnLeaveCellTransGrid, VTS_NONE)
	ON_EVENT(CTransView, IDC_TRANS_GRID, -605 /* MouseDown */, OnMouseDownTransGrid, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CTransView, IDC_TRANS_GRID, -606 /* MouseMove */, OnMouseMoveTransGrid, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CTransView::OnKeyPressTransGrid(short FAR* KeyAscii) 
{
	UINT nChar = *KeyAscii;
	m_TP.KeyPress(m_trans, m_textString, nChar);

	switch (nChar)
	{
	case VK_RETURN:
	case VK_F10:
	case VK_F12:
		break;
	}
	
}

void CTransView::OnEnterCellTransGrid() 
{
	if(!(m_trans.GetText().IsEmpty()))
			return;// cell not blank
	m_textString.Empty();
	long rw = m_trans.GetRow();
	long c = m_trans.GetCol();
		switch(m_transType)
		{
		case utmntmgeo:// utm/ntm/geo conversions
		switch(c)
		{
			case 4:
			case 7:
			if(m_trans.GetTextMatrix(rw, 4L).IsEmpty())
				m_trans.SetTextMatrix(rw, 4L, m_pTransObj->Parameters[9]);
			if(m_trans.GetTextMatrix(rw, 7L).IsEmpty())
				m_trans.SetTextMatrix(rw, 7L, m_pTransObj->Parameters[4]);
		}
	}

	// enter predictive mode!
	if(m_pDoc->m_demPredictive == predictive)
	{
	m_textString = m_TP.PredictWord(m_trans);
	m_trans.SetText(m_textString);
	}
}

void CTransView::OnLeaveCellTransGrid() 
{
	long c = m_trans.GetCol();
	long rw = m_trans.GetRow();

	switch(m_transType)
	{
	case _utmntmgeo:// utm/ntm/geo conversions
	Utmntm(rw, c);
	break;
	case _grid:// grid to grid transformations
		Grid(rw, c);
	break;
	case _gridangle:
		GridAngle(rw, c);
	break;
	case _datumtransformation:
		Datum(rw, c);
	break;
	}
	GetCellStates();
	UpdateTrans();
}

void CTransView::SetProjectGrid()
{
//	double sf, cmd, fn, fe;
	CDms lon;
	CString str;
	str.LoadString(IDS_GRID/*_SETTING*/);
	CPropertySheet pg(str);
	
	CLtmgrids ltm;
	CNtmgrid ntm;
	CUtmzoning utm;
	CAngleFormats af;
	COutputSpecs os;

	ltm.SetFN(batlen(4.0 * DEGREE_TO_RADIAN, m_pDoc->m_MajorAxis, m_pDoc->m_Flattening));
	ntm.SetFN(batlen(4.0 * DEGREE_TO_RADIAN, m_pDoc->m_MajorAxis, m_pDoc->m_Flattening));

	pg.AddPage(&ltm);
	pg.AddPage(&utm);
	pg.AddPage(&ntm);
	pg.AddPage(&af);
	pg.AddPage(&os);

	m_pTransObj->Parameters.SetSize(10);
	if (pg.DoModal () == IDOK)
	{
//local grid
		if(ltm.m_local)
		{
//ltm		
		str.Format(_T("%f"),ltm.GetFN());
		m_pTransObj->Parameters[0] = str;
		str.Format(_T("%f"), ltm.GetFE());
		m_pTransObj->Parameters[1] = str;
		str.Format(_T("%f"),ltm.GetSF());
		m_pTransObj->Parameters[2] = str;
		lon = ltm.GetCM();
		str.Format(_T("%f"),lon.radian);
		m_pTransObj->Parameters[3] = str;
		m_pTransObj->Parameters[4] = ltm.GetGrid();
		}
		else
		{
		str.Format(_T("%f"),ntm.GetFN());
		m_pTransObj->Parameters[0] = str;
		str.Format(_T("%f"), ntm.GetFE());
		m_pTransObj->Parameters[1] = str;
		str.Format(_T("%f"),ntm.GetSF());
		m_pTransObj->Parameters[2] = str;
//		lon 
		str.Format(_T("%f"),ntm.GetCM().radian);
		m_pTransObj->Parameters[3] = str;
		m_pTransObj->Parameters[4] = ntm.GetBelt();
		}
//utm
		str.Format(_T("%f"),utm.GetFN());
		m_pTransObj->Parameters[5] = str;
		str.Format(_T("%f"), utm.GetFE());
		m_pTransObj->Parameters[6] = str;
		str.Format(_T("%f"),utm.GetSF());
		m_pTransObj->Parameters[7] = str;
//		CDms ucm = utm.GetCM();
		str.Format(_T("%f"),utm.GetCM().radian);
		m_pTransObj->Parameters[8] = str;
	//ucm.degree * DEGREE_TO_RADIAN + ucm.minute * SECOND_TO_RADIAN;	
		m_pTransObj->Parameters[9] = utm.GetZone();
		m_pDoc->m_utmzone = utm.GetZoneNumber();

	// format for latitude and longitude
		COutputSpecs::GEOFormat = af.m_angFormat;// angular, dms
		COutputSpecs::ANGFormat = af.m_angFormat;// angular, dms

		COutputSpecs::DSTFormat = os.m_distanceFormat;// distance format
		COutputSpecs::XYZFormat = os.m_coordinateFormat;//xyz format
}	

	
// to save these changes to document
		m_pDoc->SetModifiedFlag();

}


void CTransView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) 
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
	BeginPrinting(pDC, pInfo, m_trans);
	CFormView::OnBeginPrinting(pDC, pInfo);
}

void CTransView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
	UNREFERENCED_PARAMETER(pInfo);
	pDC->SelectObject(m_oldfont);
	
	CFormView::OnEndPrinting(pDC, pInfo);
}

void CTransView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo) 
{
	CFormView::OnPrepareDC(pDC, pInfo);
	if(pInfo == NULL)
		return;
	m_StartRow = CPrintingColumns::RowsPerPage * (pInfo->m_nCurPage - 1);
}

BOOL CTransView::OnPreparePrinting(CPrintInfo* pInfo) 
{
	return DoPreparePrinting(pInfo);
}


void CTransView::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{
//	if(m_pDoc->m_PrintLock)
//	{
//		AfxMessageBox(IDS_NOPRINT);
//		return;
//	}
	int nCols = m_trans.GetCols();
	for(int i = 0; i < nCols; i++)
		m_ColsToPrint[i] = m_pTransObj->ColumnWidth[i + nCols + 1];
	TablePrint(m_trans, pDC, pInfo, m_ColsToPrint, m_pDoc, m_pDoc->m_HFArray, FALSE);
//	CFormView::OnPrint(pDC, pInfo);
}

void CTransView::GetDocExtent(CDC* pDC)
{
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	int charHeight = tm.tmHeight + tm.tmExternalLeading;
	WIDTH = 80 * tm.tmAveCharWidth;
	HEIGHT = (6 + m_pTransObj->nPoints) * charHeight;
}

void CTransView::CountPoint()
{
	if(m_Counted)
		return;// already counted, no count increment
	if(m_pTransObj->nPoints > m_trans.GetRows())
		return;// no count increment for repeat
	long rw = m_trans.GetRow();
	long nCol = m_trans.GetCols();
	for(long i = 0; i < nCol; i++)
	{
		if(m_trans.GetTextMatrix(rw, i) == _T(""))
			return;// no count increment for row with blank column
	}
	m_pTransObj->nPoints++;
	m_Counted = TRUE;
	ClipRow(rw, rw);
	AddRow();

}

void CTransView::ClipRow(long rowstart, long rowend)
{
// This function must be called as response to Enter or 
	long r = m_trans.GetRow();
	long c = m_trans.GetCol();
	int index = r * m_trans.GetCols() + c;
	if(m_pTransObj->GridTexts.GetSize() > index)
	{
		m_pCellState = m_pTransObj->GridTexts[index];
		m_pCellState->CellRow = r;
		m_pCellState->CellCol = c;
		m_pCellState->CellText = m_trans.GetTextMatrix(r, c);
		// save updated state
		m_pTransObj->GridTexts.SetAt(index, m_pCellState);
	}
	else
	{
		m_pCellState = new CCellState();
		m_pCellState->CellRow = r;
		m_pCellState->CellCol = c;
		m_pCellState->CellText = m_trans.GetTextMatrix(r, c);
		// add to array
		m_pTransObj->GridTexts.Add(m_pCellState);
	}
	m_pDoc->m_transArray.SetAtGrow(m_nCurrentTrans - 1, m_pTransObj);
	m_pDoc->SetModifiedFlag();

}


void CTransView::OnSettingsSelectcolumns() 
{
	SelectColumn(m_trans, m_pTransObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();
}

void CTransView::OnSettingsDisplaytablecolumn() 
{
	CStringArray CaptionArray;
	CDWordArray WidthArray;
	CString str;

	int nCols = m_trans.GetCols();
	CaptionArray.SetSize(nCols);
	m_pTransObj->ColumnWidth.SetSize(nCols);

	for(int i = 0; i < nCols; i++)
	{
		str = m_trans.GetTextMatrix(0L, i);
		m_pTransObj->ColumnWidth[i] = str.GetLength() * 120;
		CaptionArray[i] = m_trans.GetTextMatrix(0L, i);
	}

	CTableWidths tcw(CaptionArray, m_pTransObj->ColumnWidth, this);


	if(tcw.DoModal() == IDOK)
	{
	m_trans.SetRedraw(1);
	for(int i = 0; i < nCols; i++)
		m_pTransObj->ColumnWidth[i] = tcw.m_SldWidths[i];
	m_pDoc->SetModifiedFlag();
	SetTableColWidths();
	}
	
}

void CTransView::OnToolsCalculator() 
{
	CString s;
	Calculator(s, &m_trans);
}
void CTransView::OnSettingsDatainputmodeNormal() 
{
	m_pDoc->m_demPredictive = normal;	
	
}

void CTransView::OnSettingsDatainputmodePredictive() 
{
	m_pDoc->m_demPredictive = predictive;	
	
}

void CTransView::AddRow()
{
	// define a VARIANT datatype
	VARIANT vtIndex;
	vtIndex.lVal = m_trans.GetRows() + 1;
	vtIndex.vt = VT_I4;
		m_trans.AddItem(_T("\t"), vtIndex);
	m_trans.SetLeftCol(0L);
	m_trans.SetTopRow(m_pTransObj->nPoints);

}

void CTransView::OnEditClears() 
{
	m_trans.Clear();
	InitGrid ();
//	m_pDoc->m_PointCount = 0;
	m_GridText = _T("");
	m_pDoc->UpdateModifiedFlag();
	OnEditRedrow();
	
}

void CTransView::OnEditNew() 
{
	m_nCurrentTrans++;
	m_pDoc->m_transArray.Add(NULL);
	SetValues();
	InitGrid();
}

void CTransView::OnEditNext() 
{
	UpdateTrans();
	if(m_pDoc->m_transArray.GetSize() > m_nCurrentTrans)
	{
	SetValues();
	InitGrid();
	}
	
}

void CTransView::OnEditPrevious() 
{
	UpdateTrans();
	if(m_nCurrentTrans > 2)
	{
	SetValues();
	InitGrid();
	}
	
}

void CTransView::OnEditAddrow() 
{
	m_TP.AddRow(m_trans);
	m_pTransObj->nPoints = m_trans.GetRows() - 1;
	GetCellStates();
	
}

void CTransView::OnEditRedrow() 
{
	m_TP.RedRow(m_trans);
	m_pTransObj->nPoints = m_trans.GetRows() - 1;
	GetCellStates();
}

void CTransView::OnEditInsertrow() 
{
// insert a row at currentrow	
	// this wrapping is required to filter messages
	CString str = _T("");
	m_TP.AddItemToTable(m_trans, str, m_trans.GetRow());	
	m_trans.SetCol(0);
	m_trans.SetRow(m_trans.GetRows());
	
}
void CTransView::OnEditFind() 
{
 m_bFindDialogOnly = TRUE;
 m_lpszFindWhat = m_trans.GetText();
 m_lpszReplaceWith = NULL;
 DWORD dwFlags = FR_DOWN;

  if(!m_Find)
   {
	   m_Find = new CFindReplaceDialog;
       m_Find->Create(m_bFindDialogOnly, m_trans.GetText(), m_lpszReplaceWith, dwFlags, this);
   }
//	   m_Find->ShowWindow(SW_SHOW);
   
}

void CTransView::OnUpdateEditFind(CCmdUI* pCmdUI) 
{


}
void CTransView::OnEditFindAndReplace() 
{
 m_bFindDialogOnly = FALSE;
// m_lpszFindWhat = ;
 m_lpszReplaceWith = _T("");
 DWORD dwFlags = FR_DOWN;

  if(!m_FindReplace)
   {
	   m_FindReplace = new CFindReplaceDialog;
       m_FindReplace->Create(m_bFindDialogOnly, m_trans.GetText(), m_lpszReplaceWith, dwFlags, this);
   }
//	   m_FindReplace->ShowWindow(SW_SHOW);

}

void CTransView::OnUpdateEditFindAndReplace(CCmdUI* pCmdUI) 
{

}

LRESULT CTransView::OnFindReplace(WPARAM wParam, LPARAM lParam)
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
	FindAndReplace(m_trans, m_bFindDialogOnly ? m_Find : m_FindReplace, m_rowFind, m_bFindDialogOnly);
//	m_bRedundant = FALSE;
	GetCellStates();
	return 0;
}

void CTransView::OnProcessPick() 
{
	CString prompts;
	prompts.LoadString(IDS_BLOCK_STRING);
	//m_pWnd->m_InputBox->SetPrompt(prompts, IDC_BLOCK_STRING, WM_USER_GET_RESPONSE, this);
	//m_pWnd->m_InputBox->SendMessage(WM_USER_SET_RESPONSE);
	if(!m_FileBlock)
	{
		UINT thisOpenFlag = CFile::modeWrite | CFile::shareDenyNone | CFile::typeText;
		m_FileBlock = GetBlockFileName(thisOpenFlag);
	}
	m_pRow = PickPoint(m_FileBlock,m_trans, m_BlockString, 0L, m_pRow);
	
}


void CTransView::OnUpdateMakeblockfile(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(int(m_FileBlock));
	
}

void CTransView::OnMakeblockfile() 
{
	// TODO: Add your command handler code here
	UINT thisOpenFlag = CFile::modeWrite | CFile::shareDenyNone | CFile::typeText;
	m_FileBlock = GetBlockFileName(thisOpenFlag);
	
}

void CTransView::OnProcessAreaInverse() 
{
//	m_AreaCommand = !m_AreaCommand;
	
}

void CTransView::OnProcessBoundarylength() 
{
//	m_BoundaryCommand = !m_BoundaryCommand;
	
}
void CTransView::OnUpdateProcessPick(CCmdUI* pCmdUI) 
{	
	pCmdUI->Enable(int(m_FileBlock));
	
}
void CTransView::OnUpdateProcessRegister(CCmdUI* pCmdUI) 
{	
	pCmdUI->Enable(int(m_RegisterFile));
	
}
void CTransView::OnProcessRegister() 
{
	CString str = _T("");
	if(!m_RegisterFile)
	{
		UINT thisOpenFlag = CFile::modeWrite | CFile::shareDenyNone | CFile::typeText;
		m_RegisterFile = GetBlockFileName(thisOpenFlag);
	}
	m_prRow = AddPointToRegister(m_RegisterFile, m_trans, 0L, m_prRow); 	
}

void CTransView::OnProcessComputedistance() 
{
//	m_DistanceCommand = !m_DistanceCommand;
	
}


void CTransView::Utmntm(long rw, long c)
{
	ANGULARTYPES oldtype = CDms::SetAngularType(ang_dms);// remove line for user control
	CString str;
	m_pConversions->SeteConstants(m_pDoc->m_MajorAxis, m_pDoc->m_Flattening);
	switch(c)
		{
		case 2:// utm northing
			{
			if(m_trans.GetTextMatrix(rw, 2L).IsEmpty())
				return;// easting blank?
			if(m_trans.GetTextMatrix(rw, 3L).IsEmpty())
				return;// easting blank?
			m_ue = s2d(m_trans.GetTextMatrix(rw, 3L));
			m_un = s2d(m_trans.GetTextMatrix(rw, 2L));
			GridConstants();//set utm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe);
			m_pConversions->SetUtmNE(m_un, m_ue);
			m_pConversions->UtmToGeo();
			CDms la(m_pConversions->m_latitude);
	//		la.SetAngularType(ang_dms);
			CDms lo(m_pConversions->m_longitude);
	//		lo.SetAngularType(ang_dms);
			GridConstants(FALSE);//set ntm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe);
			m_pConversions->GeoToLtm();
			str.Format(_T("%-12.4f"), m_pConversions->m_LtmNorthing);
			m_trans.SetTextMatrix(rw, 5L, str);// set ntm n
			str.Format(_T("%-12.4f"), m_pConversions->m_LtmEasting);
			m_trans.SetTextMatrix(rw, 6L, str);// set ntm n
		//	str = an.rtodms(m_pConversions->m_latitude);
			m_trans.SetTextMatrix(rw, 8L, la.m_sResult);// set latitude n
		//	str = an.rtodms(m_pConversions->m_longitude);
			m_trans.SetTextMatrix(rw, 9L, lo.m_sResult);// set longitude
			m_trans.SetTextMatrix(rw, 7L, m_pTransObj->Parameters[4]);// set ntm belt
			m_trans.SetTextMatrix(rw, 4L, m_pTransObj->Parameters[9]);// set ntm zone
			}
		break;
		case 3:// utm easting
			{
			if(m_trans.GetTextMatrix(rw, 3L).IsEmpty())
				return;// northing blank?
			if(m_trans.GetTextMatrix(rw, 2L).IsEmpty())
				return;// northing blank?
			m_ue = s2d(m_trans.GetTextMatrix(rw, 3L));
			m_un = s2d(m_trans.GetTextMatrix(rw, 2L));
			GridConstants();//set utm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe);
			m_pConversions->SetUtmNE(m_un, m_ue);
			m_pConversions->UtmToGeo();
			CDms la(m_pConversions->m_latitude);
		//	la.SetAngularType(ang_dms);
			CDms lo(m_pConversions->m_longitude);
	//		lo.SetAngularType(ang_dms);
			GridConstants(FALSE);//set ntm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe,FALSE);
			m_pConversions->GeoToLtm();
			str.Format(_T("%-12.4f"), m_pConversions->m_LtmNorthing);
			m_trans.SetTextMatrix(rw, 5L, str);// set ntm n
			str.Format(_T("%-12.4f"), m_pConversions->m_LtmEasting);
			m_trans.SetTextMatrix(rw, 6L, str);// set ntm n
		//	str = an.rtodms(m_pConversions->m_latitude);
			m_trans.SetTextMatrix(rw, 8L, la.m_sResult);// set latitude n
		//	str = an.rtodms(m_pConversions->m_longitude);
			m_trans.SetTextMatrix(rw, 9L, lo.m_sResult);// set longitude
			m_trans.SetTextMatrix(rw, 7L, m_pTransObj->Parameters[4]);// set ntm belt
			m_trans.SetTextMatrix(rw, 4L, m_pTransObj->Parameters[9]);// set ntm zone
			}
			break;
		case 5:// ntm northing
			{
			if(m_trans.GetTextMatrix(rw, 5L).IsEmpty())
				return;// easting blank?
			if(m_trans.GetTextMatrix(rw, 6L).IsEmpty())
				return;// easting blank?
			m_ln = s2d(m_trans.GetTextMatrix(rw, 5L));
			m_le = s2d(m_trans.GetTextMatrix(rw, 6L));
			GridConstants(FALSE);//set ntm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe, FALSE);
			m_pConversions->SetLtmNE(m_ln, m_le);
			m_pConversions->LtmToGeo();
			CDms la(m_pConversions->m_latitude);
	//		la.SetAngularType(ang_dms);
			CDms lo(m_pConversions->m_longitude);
	//		lo.SetAngularType(ang_dms);
			GridConstants();//set utm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe);
			m_pConversions->GeoToUtm();
			str.Format(_T("%-12.4f"), m_pConversions->m_UtmNorthing);
			m_trans.SetTextMatrix(rw, 2L, str);// set utm n
			str.Format(_T("%-12.4f"), m_pConversions->m_UtmEasting);
			m_trans.SetTextMatrix(rw, 3L, str);// set utm n
		//	str = an.rtodms(m_pConversions->m_latitude);
			m_trans.SetTextMatrix(rw, 8L, la.m_sResult);// set latitude n
	//		str = an.rtodms(m_pConversions->m_longitude);
			m_trans.SetTextMatrix(rw, 9L, lo.m_sResult);// set longitude
			m_trans.SetTextMatrix(rw, 7L, m_pTransObj->Parameters[4]);// set ntm belt
			m_trans.SetTextMatrix(rw, 4L, m_pTransObj->Parameters[9]);// set ntm zone
			}
			break;
		case 6:// ntm easting
			{
			if(m_trans.GetTextMatrix(rw, 6L).IsEmpty())
				return;// northing blank?
			if(m_trans.GetTextMatrix(rw, 5L).IsEmpty())
				return;// northing blank?
			m_le = s2d(m_trans.GetTextMatrix(rw, 6L));
			m_ln = s2d(m_trans.GetTextMatrix(rw, c - 1));
			GridConstants(FALSE);//set ntm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe, FALSE);
			m_pConversions->SetLtmNE(m_ln, m_le);
			m_pConversions->LtmToGeo();
			CDms la(m_pConversions->m_latitude);
	//		la.SetAngularType(ang_dms);
			CDms lo(m_pConversions->m_longitude);
	//		lo.SetAngularType(ang_dms);
			GridConstants();//set utm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe);
			m_pConversions->GeoToUtm();
			str.Format(_T("%-12.4f"), m_pConversions->m_UtmNorthing);
			m_trans.SetTextMatrix(rw, 2L, str);// set utm n
			str.Format(_T("%-12.4f"), m_pConversions->m_UtmEasting);
			m_trans.SetTextMatrix(rw, 3L, str);// set utm n
	//		str = an.rtodms(m_pConversions->m_latitude);
			m_trans.SetTextMatrix(rw, 8L, la.m_sResult);// set latitude n
//			str = an.rtodms(m_pConversions->m_longitude);
			m_trans.SetTextMatrix(rw, 9L, lo.m_sResult);// set longitude
			m_trans.SetTextMatrix(rw, 7L, m_pTransObj->Parameters[4]);// set ntm belt
			m_trans.SetTextMatrix(rw, 4L, m_pTransObj->Parameters[9]);// set ntm zone
			}
		break;
		case 8:// latitude
			{
			if(m_trans.GetTextMatrix(rw, 9L).IsEmpty())
				return;// longitude blank?
			CDms la(m_trans.GetTextMatrix(rw, 8L));
			CDms lo(m_trans.GetTextMatrix(rw, 9L));
			m_pConversions->Setgeo(la.radian, lo.radian);
			GridConstants(FALSE);//set ntm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe, FALSE);
			m_pConversions->GeoToLtm();
			GridConstants();//set utm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe);
			m_pConversions->GeoToUtm();
			str.Format(_T("%-12.4f"), m_pConversions->m_UtmNorthing);
			m_trans.SetTextMatrix(rw, 2L, str);// set utm n
			str.Format(_T("%-12.4f"), m_pConversions->m_UtmEasting);
			m_trans.SetTextMatrix(rw, 3L, str);// set utm e
			str.Format(_T("%-12.4f"), m_pConversions->m_LtmNorthing);
			m_trans.SetTextMatrix(rw, 5L, str);// set ntm n
			str.Format(_T("%-12.4f"), m_pConversions->m_LtmEasting);
			m_trans.SetTextMatrix(rw, 6L, str);// set ntm e
			str = la.rtodms(la.radian);
			m_trans.SetTextMatrix(rw, 8L, str);// set latitude n
			str = lo.rtodms(lo.radian);
			m_trans.SetTextMatrix(rw, 9L, str);// set longitude
			m_trans.SetTextMatrix(rw, 7L, m_pTransObj->Parameters[4]);// set ntm belt
			m_trans.SetTextMatrix(rw, 4L, m_pTransObj->Parameters[9]);// set ntm zone
			}
			break;
		case 9:// longitude
			{
		if(m_trans.GetTextMatrix(rw, 8L).IsEmpty())
			return;// latutude blank?
			CDms la(m_trans.GetTextMatrix(rw, 8L));
			CDms lo(m_trans.GetTextMatrix(rw, 9L));

			m_pConversions->Setgeo(la.radian, lo.radian);
			GridConstants(FALSE);//set ntm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe,FALSE);
			m_pConversions->GeoToLtm();
			GridConstants();//set utm sf, cmd, fn, fe
			m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe);
			m_pConversions->GeoToUtm();
			str.Format(_T("%-12.4f"), m_pConversions->m_UtmNorthing);
			m_trans.SetTextMatrix(rw, 2L, str);// set utm n
			str.Format(_T("%-12.4f"), m_pConversions->m_UtmEasting);
			m_trans.SetTextMatrix(rw, 3L, str);// set utm e
			str.Format(_T("%-12.4f"), m_pConversions->m_LtmNorthing);
			m_trans.SetTextMatrix(rw, 5L, str);// set ntm n
			str.Format(_T("%-12.4f"), m_pConversions->m_LtmEasting);
			m_trans.SetTextMatrix(rw, 6L, str);// set ntm e
			str = la.rtodms(la.radian);
			m_trans.SetTextMatrix(rw, 8L, str);// set latitude n
			str = lo.rtodms(lo.radian);
			m_trans.SetTextMatrix(rw, 9L, str);// set longitude
			m_trans.SetTextMatrix(rw, 7L, m_pTransObj->Parameters[4]);// set ntm belt
			m_trans.SetTextMatrix(rw, 4L, m_pTransObj->Parameters[9]);// set ntm zone
			}
	}
	(void)CDms::SetAngularType(oldtype);// remove line for user control

}

void CTransView::GridAngle(long rw, long c)
{
	CString str;
//	CDms an;
	switch(c)
		{
		case 2:// Source Northing
		case 3:// Source Easting
			if(rw <= m_pTransObj->nCommonPoints)
				GridParms();
			else
				ComputeXY(FALSE);// compute target x and y
			break;
		case 4:// Source Height
			break;
		case 5:// Target Northing
		case 6:// Target Easting
			if(rw <= m_pTransObj->nCommonPoints)
				GridParms();
		case 7:// Target Height
		break;
	}

}

void CTransView::Datum(long rw, long c)
{

	CString str;
	double latitude, longitude, height;
	double x, y, z, h;
	CDms lat, lon;
//	BOOL g;
//	if(m_trans.GetRows() - 1 < m_pTransObj->nCommonPoints)
//		return;// not enough filled rows
	switch(c)
		{
		case 0:// Name
		case 1:// Location
		break;
		case 2:// Source Northing
		case 3:// Source Easting
		case 4:// Source Height
		if(m_trans.GetTextMatrix(rw, 2L).IsEmpty() || m_trans.GetTextMatrix(rw, 3L).IsEmpty() || m_trans.GetTextMatrix(rw, 4L).IsEmpty())
			return;
		y = s2d(m_trans.GetTextMatrix(rw, 2L));
		x = s2d(m_trans.GetTextMatrix(rw, 3L));
		z = s2d(m_trans.GetTextMatrix(rw, 4L));
		ComputeGeographics(m_as, m_es, x, y, z,latitude, longitude, height);
		m_trans.SetTextMatrix(rw, 5L, lon.rtodms(longitude));
		m_trans.SetTextMatrix(rw, 6L, lat.rtodms(latitude));
		str.Format(_T("%-12.4f"),height);
		m_trans.SetTextMatrix(rw, 7L, str);
			break;
		case 5:// source Latitude
		case 6:// Source Longitude
		case 7:// Source h
		if(m_trans.GetTextMatrix(rw, 5L).IsEmpty() ||  m_trans.GetTextMatrix(rw, 6L).IsEmpty() || m_trans.GetTextMatrix(rw, 7L).IsEmpty())
			return;
		lat.addmstor(m_trans.GetTextMatrix(rw, 5L));
		lon.addmstor(m_trans.GetTextMatrix(rw, 6L));
		h = s2d(m_trans.GetTextMatrix(rw, 7L));
		SpaceXYZ(m_as,m_es,lat.radian,lon.radian, h,x,y,z);
		str.Format(_T("%-12.4f"),y);
		m_trans.SetTextMatrix(rw, 2L, str);
		str.Format(_T("%-12.4f"),x);
		m_trans.SetTextMatrix(rw, 3L, str);
		str.Format(_T("%-12.4f"),z);
		m_trans.SetTextMatrix(rw, 4L, str);
		break;
		case 8:// Target Northing
		case 9:// Target Easting
		case 10:// Target Height
		if(m_trans.GetTextMatrix(rw, 8L).IsEmpty() ||  m_trans.GetTextMatrix(rw, 9L).IsEmpty() || m_trans.GetTextMatrix(rw, 10L).IsEmpty())
			return;
		y = s2d(m_trans.GetTextMatrix(rw, 8L));
		x = s2d(m_trans.GetTextMatrix(rw, 9L));
		z = s2d(m_trans.GetTextMatrix(rw, 7L));
		ComputeGeographics(m_at, m_et, x, y, z,latitude, longitude, height);
		m_trans.SetTextMatrix(rw, 11L, lon.rtodms(longitude));
		m_trans.SetTextMatrix(rw, 12L, lat.rtodms(latitude));
		str.Format(_T("%-12.4f"),height);
		m_trans.SetTextMatrix(rw, 13L, str);
			break;
		case 11:// Target Latitude
		case 12:// Target Longitude
		case 13:// Target h
		if(m_trans.GetTextMatrix(rw, 11L).IsEmpty() ||  m_trans.GetTextMatrix(rw, 12L).IsEmpty() || m_trans.GetTextMatrix(rw, 13L).IsEmpty())
			return;
		lat.addmstor(m_trans.GetTextMatrix(rw, 11L));
		lon.addmstor(m_trans.GetTextMatrix(rw, 12L));
		h = s2d(m_trans.GetTextMatrix(rw, 13L));
		SpaceXYZ(m_at,m_et,lat.radian,lon.radian, h,x,y,z);
		str.Format(_T("%-12.4f"),y);
		m_trans.SetTextMatrix(rw, 8L, str);
		str.Format(_T("%-12.4f"),x);
		m_trans.SetTextMatrix(rw, 9L, str);
		str.Format(_T("%-12.4f"),z);
		m_trans.SetTextMatrix(rw, 10L, str);
		break;
		}
		if(m_trans.GetRow() <= m_pTransObj->nCommonPoints)
			DatumParms();
		else
		{
		// target space
		if(TransForm(x, y, z))
			{
			str.Format(_T("%-12.4f"),y);
			m_trans.SetTextMatrix(rw, 8L, str);
			str.Format(_T("%-12.4f"),x);
			m_trans.SetTextMatrix(rw, 9L, str);
			str.Format(_T("%-12.4f"),z);
			m_trans.SetTextMatrix(rw, 10L, str);
			//target geos
			ComputeGeographics(m_at, m_et, x, y, z, latitude, longitude, height);
			m_trans.SetTextMatrix(rw, 11L, lon.rtodms(longitude));
			m_trans.SetTextMatrix(rw, 12L, lat.rtodms(latitude));
			str.Format(_T("%-12.4f"),height);
			m_trans.SetTextMatrix(rw, 13L, str);
			}
		}

}

void CTransView::Grid(long rw, long c)
{
	BOOL g;
	if(m_trans.GetRows() - 1 < m_pTransObj->nCommonPoints)
		return;// not enough filled rows
	g = m_trans.GetRow() <= m_pTransObj->nCommonPoints;
	CString str;
//	CDms an;
	switch(c)
		{
		case 2:// source northing
		case 3:// source easting
			if(g)// on common point row
				GridParms();
			else
				ComputeXY();
		case 4:// source height
		break;
		case 5:// target northing
		case 6:// target easting
			if(g)// on common point row
				GridParms();
//			else
//				ComputeXY();
		break;
		case 7:// target height
			break;
	}
}


void CTransView::GridParms()
{
	CString string;
	double xs[10];
	double xt[10];
	double ys[10];
	double yt[10];
	BOOL gse, gsn, gte, gtn;
	int i;
	for(i = 1; i <= m_pTransObj->nCommonPoints; i++)
	{
		gse = !m_trans.GetTextMatrix(i, 3L).IsEmpty();
		gsn = !m_trans.GetTextMatrix(i, 2L).IsEmpty();
		gte = !m_trans.GetTextMatrix(i, 6L).IsEmpty();
		gtn = !m_trans.GetTextMatrix(i, 5L).IsEmpty();
	}
	if(!(gse && gsn && gte && gtn))
		return;// all input must be completed 

	switch(m_transType)
	{
	case grid:
	{

	double T1 = 0.0, T2 = 0.0, T3 = 0.0, T4 = 0.0, T5 = 0.0, T6 = 0.0, T7 =0.0;
    for(i = 0; i < m_pTransObj->nCommonPoints; i++)
	{
		xs[i] = s2d(m_trans.GetTextMatrix(1 + i, 3L));
		ys[i] = s2d(m_trans.GetTextMatrix(1 + i, 2L));
		xt[i] = s2d(m_trans.GetTextMatrix(1 + i, 6L));
		yt[i] = s2d(m_trans.GetTextMatrix(1 + i, 5L));
      T1+=(xs[i] * xt[i] + ys[i]*yt[i]);
      T2+=xs[i];
      T3+=xt[i];
      T4+=ys[i];
      T5+=yt[i];
      T6+=(xs[i]*xs[i] + ys[i]*ys[i]);
      T7+=(xs[i]*yt[i] - ys[i]*xt[i]);
	}// end parameter count

    float np = float(m_pTransObj->nCommonPoints);
    double K1=(T1 - (T2*T3 + T4*T5)/np)/(T6-(T2*T2+T4*T4)/np);
    double K2=(T7 - (T2*T5 - T3*T4)/np)/(T6-(T2*T2+T4*T4)/np);
    double ET=(T3 - K1*T2 + K2*T4)/np;
    double NT=(T5 - K1*T4 - K2*T2)/np;
	m_pTransObj->Parameters.SetSize(4);
	string.Format(_T("%f"), NT);
	m_pTransObj->Parameters[0] = string;// n translation
	string.Format(_T("%f"), ET);
	m_pTransObj->Parameters[1] = string;// e translation
	string.Format(_T("%f"), K1);
	m_pTransObj->Parameters[2] = string;// K1
	string.Format(_T("%f"), K2);
	m_pTransObj->Parameters[3] = string;// K2 
	break;
	}
	}
	m_pDoc->SetModifiedFlag();		

}

void CTransView::ComputeXY(BOOL bGridNoAngle)
{
	BOOL gse, gsn;
	long rw = m_trans.GetRow();
		gse = !m_trans.GetTextMatrix(rw, 3L).IsEmpty();
		gsn = !m_trans.GetTextMatrix(rw, 2L).IsEmpty();
	if(!(gse && gsn))
		return;// source can not be empty 

	CString str;
	double NT, ET, K1, K2, R0, GridSF, W, H, xt, yt;
	long row = m_trans.GetRow();
	double ys = s2d(m_trans.GetTextMatrix(row, 2L));
	double xs = s2d(m_trans.GetTextMatrix(row, 3L));
	double ys1 = s2d(m_trans.GetTextMatrix(1L, 2L));
	double xs1 = s2d(m_trans.GetTextMatrix(1L, 3L));

      if(bGridNoAngle)
	  {
		NT = s2d(m_pTransObj->Parameters[0]);
		ET = s2d(m_pTransObj->Parameters[1]);
 		K1 = s2d(m_pTransObj->Parameters[2]);
		K2 = s2d(m_pTransObj->Parameters[3]);
		xt = K1 * xs - K2 * ys + ET;
		yt = K1 * ys + K2 * xs + NT;
	  }
      else
	  {
      ET = xs - xs1;
      NT = ys - ys1;
      if( (ET == 0.) || (NT == 0.) )
	  {
      xt = xs;
      xt = ys;
	  }
	  else
	  {
 		R0 = s2d(m_pTransObj->Parameters[0]);
		GridSF = s2d(m_pTransObj->Parameters[1]);
		W = atan(ET / NT) + R0;
		H = GridSF * sqrt(ET * ET + NT * NT);
		xt = xs1 + H * sin(W);
		xt = ys1 + H * cos(W);
	  }
   }
	str.Format(_T("%f"), xt); 
	m_trans.SetTextMatrix(row, 6L, str);
	str.Format(_T("%f"), yt); 
	m_trans.SetTextMatrix(row, 5L, str);

}

void CTransView::SetValues()
{
	if((m_pTransObj = m_pDoc->m_transArray[m_nCurrentTrans-1]) == NULL)
	{//	m_nCurrentAstro = m_pDoc->m_CurrentAstro;
	CTransTypes lt;
	if(lt.DoModal() == IDOK)
		{
		m_transType = (TRANSTYPES)lt.m_selection;
		}
	m_pTransObj = new CTransObj();
	m_pTransObj->nPoints = 1;
	m_pTransObj->TransType = m_transType;
	m_pDoc->m_transArray.SetAt(m_nCurrentTrans - 1, m_pTransObj);

	Initialise();

	m_pDoc->SetModifiedFlag();
	ListTabing();
	m_GridText = _T("");
	}
	else
	{
		m_transType = m_pTransObj->TransType;
		m_GridText = _T("Not Blank");
	}

	if(m_transType == utmntmgeo)
		m_pConversions->SeteConstants(m_pDoc->m_MajorAxis, m_pDoc->m_Flattening);

}

void CTransView::UpdateTrans()
{
	m_pDoc->m_transArray.SetAt(m_nCurrentTrans - 1, m_pTransObj);
	m_pDoc->SetModifiedFlag();


}

void CTransView::DatumParms()
{
	CString str;
	double *A, *B, *Bt, *t, *t1, *Delta, *N, *N1;// A[3][6],B[3][7],Delta[7],N[7][7];
	double *M, *F, *V, *M1, *M2, *M3,/**R3,*/*R;// M[3][3],F[6],V[6],M1[3][3], M2[3][3],M3[3][3], R[3][3];
	double iv/*initial value*/;
	double m_av = 1.0, m_bv = 1.0, m_s = 1.0, m_beta;
	double x,y,z;
	int n, i, nRows = m_trans.GetRows();
	BOOL OneColIsEmpty;
	N = new double[49];// 7 x 7 matrix
    for(n = 0; n < 7; n++)
		for(i = 0; i < 7; i++)
			N[7*n +i]= 0.0;
	N1 = new double[49];// 7 x 7 matrix
    for(n = 0; n < 7; n++)
		for(i = 0; i < 7; i++)
			N1[7*n +i]= 0.0;

    A = new double[21];// 3 x 7 matrix
	for(n = 0; n < 3; n++)
		for(i = 0; i < 7; i++)
			A[3*n +i] = 0.0;

    B = new double[18]; // 3 x 6 matrix
    Bt = new double[18]; // 3 x 6 matrix B transpose
	for(n = 0; n < 3; n++)
		for(i = 0; i < 6; i++)
		{
			B[3*n +i] = 0.0;
			Bt[3*n+i] = 0.0;
		}

    F = new double[3];// array of 3 elements;
	t1 = new double[7];
	t = new double[7];
	Delta = new double[7];// initial values of parameteres
	m_pTransObj->Parameters.SetSize(14);
	iv = 1.0;//scale
	str.Format(_T("%f"), iv);
	m_pTransObj->Parameters[0] = str;
	iv = 0.0;//rotation w
	str.Format(_T("%f"), iv);
	m_pTransObj->Parameters[1] = str;
	iv = 0.0;//rotation k
	str.Format(_T("%f"), iv);
	m_pTransObj->Parameters[2] = str;
	iv = 0.0;//rotation p
	str.Format(_T("%f"), iv);
	m_pTransObj->Parameters[3] = str;
	iv = 0.0;//shift x
	str.Format(_T("%f"), iv);
	m_pTransObj->Parameters[4] = str;
	iv = 0.0;//shift y
	str.Format(_T("%f"), iv);
	m_pTransObj->Parameters[5] = str;
	iv = 0.0;//shift z
	str.Format(_T("%f"), iv);
	m_pTransObj->Parameters[6] = str;

	V = new double[6];
	for(n = 0; n < 6; n++)//do 21 n=1,3
		V[n] = 0.0;
	for(n = 0; n < 7; n++)//do 21 n=1,3
		t1[n] = t[n] = 0.0;

	M1 = new double[9];//3x3 matrix M1
	M2 = new double[9];//3x3 matrix M2
	M3 = new double[9];//3x3 matrix M3
	M = new double[9];//3x3 matrix M
	MR3(Delta[1], M1);// Delat[1]
	MR1(Delta[2], M2);// Delat[2]
	MR2(Delta[3], M3);// Delat[3]
	pMATM3(M1, M2, M3, M, 3);
	R = new double[9];//3*3 matrix R
	for(n = 0; n < 3; n++)
		for(i = 0; i < 3; i++)
			R[3*n+i] = 0.0;
	R[1*3+2] = 1.0;
	R[2*3+1] = -1.0;
	pMATM(M, R, M1, 3, 3, 3);
	m_beta = 1.0 / (m_av * m_s * m_s + m_bv);
	while (nRows <= m_pTransObj->nCommonPoints)
		  {
			for(i = 1; i <=nRows; i++)
			{
			OneColIsEmpty = FALSE;
				for(n = 0; n < 3; n++)
				{
				OneColIsEmpty = m_trans.GetTextMatrix(i, 3+n).IsEmpty();
				OneColIsEmpty = m_trans.GetTextMatrix(i, 6+n).IsEmpty();
				OneColIsEmpty = m_trans.GetTextMatrix(i, 10+n).IsEmpty();
				}
			}
	if(OneColIsEmpty)
		continue;
    x = s2d(m_trans.GetTextMatrix(i, 4L));
    y = s2d(m_trans.GetTextMatrix(i, 3L));
    z = s2d(m_trans.GetTextMatrix(i, 5L));
	//B matrix
	B[7*0+0] = M[0]*x + M[1]*y + M[2]*z;
	B[7*1+0] = M[3]*x + M[4]*y + M[5]*z;
	B[7*2+0] = M[6]*x + M[7]*y + M[8]*z;

	B[7*0+1] = M1[0]*x + M1[1]*y + M1[2]*z;
	B[7*1+1] = M1[3]*x + M1[4]*y + M1[5]*z;
	B[7*2+1] = M1[6]*x + M1[7]*y + M1[8]*z;

	B[7*0+2] = M2[0]*x + M2[1]*y + M2[2]*z;
	B[7*1+2] = M2[3]*x + M2[4]*y + M2[5]*z;
	B[7*2+2] = M2[6]*x + M2[7]*y + M2[8]*z;

	B[7*0+3] = M3[0]*x + M3[1]*y + M3[2]*z;
	B[7*1+3] = M3[3]*x + M3[4]*y + M3[5]*z;
	B[7*2+3] = M3[6]*x + M3[7]*y + M3[8]*z;
	B[7*0+4] = B[7*1*5]=B[7*2+6]=1.0;
	B[7*0+5] = B[7*0*6]=B[7*1+4]=B[7*1+6]=B[7*2*4]=B[7*2+5]=0.0;
	pMATRANS(B, Bt, 3, 7);
	pMATM(Bt, B, N1, 7, 3, 7);
	CArray<double, double> NN;
	NN.SetSize(47);
	for(i = 0; i < 7; i++)
		for(n = 0; n < 7; n++)
			NN[7*i+n]+=N1[7*i+n];

	MATINV(NN);
	//cummulate normals
	for(i = 0; i < 7; i++)
		for(n = 0; n < 7; n++)
			N[7*i+n]+=NN[7*i+n];

    F[0] = s2d(m_trans.GetTextMatrix(i, 11L));
    F[1] = s2d(m_trans.GetTextMatrix(i, 10L));
    F[2] = s2d(m_trans.GetTextMatrix(i, 12L));
	pMATM(Bt, F, t1, 7, 3, 1);
	for(n = 0; n < 7; n++)
		t[n]+=t1[n];
	  }

	pMATM(N, t, Delta, 7, 7, 1);
	str.Format(_T("%f"), Delta[0]);//scale
	m_pTransObj->Parameters[0] = str;
	str.Format(_T("%f"), Delta[1]);//rotation w
	m_pTransObj->Parameters[1] = str;
	str.Format(_T("%f"), Delta[2]);//rotation k
	m_pTransObj->Parameters[2] = str;
	str.Format(_T("%f"), Delta[3]);//rotation p
	m_pTransObj->Parameters[3] = str;
	str.Format(_T("%f"), Delta[4]);//shift x
	m_pTransObj->Parameters[4] = str;
	str.Format(_T("%f"), Delta[5]);//shift y
	m_pTransObj->Parameters[5] = str;
	str.Format(_T("%f"), Delta[6]);//shift z
	m_pTransObj->Parameters[6] = str;
	//store stds
	str.Format(_T("%f"), sqrt(N[0]));//for scale (element at 0,0)
	m_pTransObj->Parameters[7] = str;
	str.Format(_T("%f"), sqrt(N[7*1+1]));//for rotation w (element at 1,1)
	m_pTransObj->Parameters[1] = str;
	str.Format(_T("%f"), sqrt(N[7*2+2]));//for rotation k (element at 2,2)
	m_pTransObj->Parameters[2] = str;
	str.Format(_T("%f"), sqrt(N[7*3+3]));//for rotation p (element at 3,3)
	m_pTransObj->Parameters[3] = str;
	str.Format(_T("%f"), sqrt(N[7*4+4]));//for shift x (element at 4,4)
	m_pTransObj->Parameters[4] = str;
	str.Format(_T("%f"), sqrt(N[7*5+5]));//fornshift y (element at 5,5)
	m_pTransObj->Parameters[5] = str;
	str.Format(_T("%f"), sqrt(N[7*6+6]));//for shift z (element at 6,6)
	m_pTransObj->Parameters[6] = str;

}

void CTransView::SpaceXYZ(double a, double e, double p, double g, double h, double &x, double &y, double &z)
{
      double W = sqrt(1.0 - e * sin(p)* sin(p));
      double RN = a / W;
      x = (RN+h) * cos(p) * cos(g);
      y = (RN+h) * cos(p) * sin(g);
      z = (RN * (1.0 - e) + h) * sin(p);

}

void CTransView::OnMouseDownTransGrid(short Button, short Shift, long x, long y) 
{
 	y=300+m_trans.GetCaretPos().y;
 	if(Button == 1)// left button down
	{
		if(Shift == 2)//Ctrl Key + leftbutton
		{//use to pick point to plot
			m_bRedundant = TRUE;
			int sz = m_RowSel.GetSize();
			if(!sz)
				m_RowSel.Add((WORD)m_trans.GetRow());
			else
				if(m_RowSel[sz-1] != m_trans.GetRow())
					m_RowSel.Add((WORD)m_trans.GetRow());
		}else
		if(Shift == 1)// Shift Key + leftbutton
		{
			m_bRedundant = TRUE;
			int sz = m_ColSel.GetSize();
			if(!sz)
				m_ColSel.Add((WORD)m_trans.GetCol());
			else
				if(m_ColSel[sz-1] != m_trans.GetCol())
					m_ColSel.Add((WORD)m_trans.GetCol());
		}
	}
	else if(Button == 2)
	{
	m_menuPopup.TrackPopupMenu(TPM_RIGHTALIGN || TPM_RIGHTBUTTON, x, y,this);
	}
	
}

void CTransView::OnMouseMoveTransGrid(short Button, short Shift, long x, long y) 
{
	m_ToolTips.Update();
	
}
void CTransView::GetCellStates()
{
	long r, c;
	int n, rows = m_trans.GetRows();
	int cols = m_trans.GetCols();
	int nObjects = m_pTransObj->GridTexts.GetSize();
	if(nObjects)
	{
		for (n = 0; n < nObjects; n++)
		{
			delete m_pTransObj->GridTexts[n];
		}
		m_pTransObj->GridTexts.RemoveAll();
	m_pTransObj->GridTexts.SetSize(0);
	}

	for(r = 0; r < rows; r++)
	{
		for(c = 0; c < cols; c++)
		{
			if(m_trans.GetTextMatrix(r, c).IsEmpty())
				continue;
			m_pCellState = new CCellState();
			m_pCellState->CellRow = r;
			m_pCellState->CellCol = c;
			m_pCellState->CellText = m_trans.GetTextMatrix(r, c);
			m_pTransObj->GridTexts.Add(m_pCellState); 
		}
	}
	m_pTransObj->nPoints = m_trans.GetRows() - 1;
	m_pDoc->m_transArray.SetAtGrow(m_nCurrentTrans - 1, m_pTransObj);
	m_pDoc->SetModifiedFlag();
}

void CTransView::SetCellStates()
{
//	m_trans.SetRows(m_pTransObj->nPoints + 1);
	for(int index = 0; index < m_pTransObj->GridTexts.GetSize(); index++)
		{
		m_pCellState = m_pTransObj->GridTexts[index];
		m_trans.SetTextMatrix(m_pCellState->CellRow, m_pCellState->CellCol, m_pCellState->CellText);
		}

}
BOOL CTransView::ExtractList()
{
	CTransObj* pTransObj;
	m_wList.SetSize(0);
	int i;
	for(i = 0; i < m_pDoc->m_transArray.GetSize(); i++)
	{
	if((pTransObj = m_pDoc->m_transArray[i]) == NULL)
		continue;
	m_wList.Add(int(pTransObj->TransType));
	}

	i = m_wList.GetSize();
	return i;
}

LRESULT CTransView::OnSetListing(WPARAM wParam, LPARAM lParam)
{
	CString string;
	int i, iCurrent = int(wParam);
	i = m_pDoc->m_transArray.GetSize();
	if(iCurrent == m_pDoc->m_transArray.GetSize() + 1)
	{

		string.Format(IDS_WANT_NEW);
		if(AfxMessageBox( string, MB_YESNO ) == IDNO)
			return 0;
		m_nCurrentTrans = --iCurrent;
		UpdateTrans();
		OnEditNew();
	}
	else
	{
	UpdateTrans();
	//update static control
	m_nCurrentTrans = iCurrent;
	SetValues();
	InitGrid();
	GetCellStates();
	}
	return 0;	
}

void CTransView::ListTabing()
{
	CString string;
	if(m_pListTabs == NULL)
		m_pListTabs = new CListTabs(this);
	if(!m_pListTabs->IsWindowVisible())
		m_pListTabs->ShowWindow(SW_SHOW);
	string = m_pWnd->GetTitle() + "-"+m_pDoc->GetTitle();
	m_pListTabs->SetWindowText(string);
	ExtractList();
	m_pListTabs->SetTitle(m_wList, IDS_TRANS0, IDS_TRANS_NEW);

}

void CTransView::SetHeaderText()
{
	CString str;
//	m_trans.SetFillStyle(1);
	m_trans.SetRow(0L);
	m_trans.SetCol(0L);
	m_trans.SetRows(m_pTransObj->nPoints + 1);
	switch(m_transType)
	{
	case _utmntmgeo:// utm/ntm/geo conversions
	m_trans.SetCols(10L);
	if(m_pTransObj->nPoints == 1)
	{
	str.Format(IDS_TRANS_HEADER1);
	m_TP.AddItemToTable(m_trans,str);
	}
	break;
	case _grid:// grid to grid transformations
	case _gridangle:
	m_trans.SetCols(9L);
	if(m_pTransObj->nPoints == 1)
	{
	str.Format(IDS_TRANS_HEADER2);
	m_TP.AddItemToTable(m_trans,str);
	}
	break;
	case _datumtransformation:
	m_trans.SetCols(16L);
	if(m_pTransObj->nPoints == 1)
	{
	str.Format(IDS_TRANS_HEADER4);
	m_TP.AddItemToTable(m_trans,str);
	}
	}
	m_trans.SetFixedRows(1);
	m_trans.SetFillStyle(0);
}

void CTransView::GridConstants(BOOL utm)
{
	if(utm)
		{
			m_fn = s2d(m_pTransObj->Parameters[5]);
			m_fe = s2d(m_pTransObj->Parameters[6]);
			m_sf = s2d(m_pTransObj->Parameters[7]);
			m_cmd = s2d(m_pTransObj->Parameters[8]);
		}
	else
		{
			m_fn = s2d(m_pTransObj->Parameters[0]);
			m_fe = s2d(m_pTransObj->Parameters[1]);
			m_sf = s2d(m_pTransObj->Parameters[2]);
			m_cmd = s2d(m_pTransObj->Parameters[3]);
		}



}

void CTransView::OnSettingsProjectiongrid() 
{
	SetProjectGrid();	
}

void CTransView::OnUpdateSettingsProjectiongrid(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_transType == utmntmgeo);
	
}

void CTransView::Initialise()
{
	CString prompts;
	switch(m_transType)
	{
	case _utmntmgeo:
		m_pDoc->OnSettingsReferenceellipsoid();
		SetProjectGrid();
		break;
	case _gridangle:
	m_pTransObj->nCommonPoints = 1;
		{
	prompts.LoadString(IDS_ROTATION_SFACTOR);
	m_pWnd->m_InputBox->SetPrompt(prompts, IDC_ROTATION_ANGLE, WM_USER_GET_RESPONSE, this);
	m_pWnd->m_InputBox->SendMessage(WM_USER_SET_RESPONSE);
		}
		break;
	case _grid:
	case _datumtransformation:
		{
	m_pDoc->OnSettingsReferenceellipsoid();
	prompts.LoadString(IDS_COMMON_POINTS);
	m_pWnd->m_InputBox->SetPrompt(prompts, IDC_COMMON_POINTS, WM_USER_GET_RESPONSE, this);
	m_pWnd->m_InputBox->SendMessage(WM_USER_SET_RESPONSE);
		}
	}
}

LRESULT CTransView::OnGetResponse(WPARAM wParam, LPARAM lParam)
{	
	UINT nID = UINT(wParam);
	CString str;
	switch(nID)
	{
		case IDC_BLOCK_STRING:
		m_BlockString = m_pWnd->m_InputBox->m_Responses[0];
		break;
		case IDC_COMMON_POINTS:
		m_pTransObj->nCommonPoints = s2i(m_pWnd->m_InputBox->m_Responses[0]);
		break;
		case IDC_ROTATION_ANGLE:
		m_pTransObj->Parameters.SetSize(2);
		CDms dms(m_pWnd->m_InputBox->m_Responses[0]);
		str.Format(_T("%f"),dms.radian);
		m_pTransObj->Parameters[0] = str;
		m_pTransObj->Parameters[1] = m_pWnd->m_InputBox->m_Responses[0];
	}

	m_pDoc->SetModifiedFlag();

	return 0;
}

void CTransView::ComputeGeographics(double a, double e, double &x, double &y, double &z, double &lat, double &lon, double &h)
{
      double tanP, W, RN;
	  double p1=sqrt(x*x + y*y);
      double p0=z/p1*(1.0+e/(1.0-e));
      double dp=atan(p0);
      int iter=0;
      do
	  {
      p0 = dp;
      W = sqrt(1.0 - e * pow(sin(p0),2.0));
      RN=a/W;
      tanP=(z+e*RN*sin(p0))/p1;
      dp=atan(tanP);
      iter++;
	  }
      while ( (fabs(p0-dp) < 1.0e-015)||(iter < 20) );
      lat=dp;
      lon=atan(y/x);
      h=p1/cos(lat)-RN;

}



void CTransView::GetEllipsoids()
{
	CString str;
	CRefEllipsoid refell;
		str.LoadString(IDS_SOURCE_DATUM);
		refell.SetWindowText(str);
		if(refell.DoModal() == IDOK)
		{
//		m_Ellipsoid = refell.GetName();
		m_as = refell.GetSemiMajorAxis();
		m_fs = refell.GetFlattening();
		}

		str.LoadString(IDS_TARGET_DATUM);
		refell.SetWindowText(str);
		if(refell.DoModal() == IDOK)
		{
	//	m_et = refell.GetName();
		m_at = refell.GetSemiMajorAxis();
		m_ft = refell.GetFlattening();
		}

}


void CTransView::On7parametertransformations() 
{
	m_transType = _datumtransformation;
	UpdateTrans();
	OnEditNew();
	
}

void CTransView::OnUpdate7parmtransformations(CCmdUI* pCmdUI) 
{
	
}

BOOL CTransView::TransForm(double &x, double &y, double &z)
{
	CString str;
	double *M, *M1, *M2, *M3;// M[3][3],M1[3][3], M2[3][3],M3[3][3];
	double *X;//source coordinates vector
	double *Y;//transformed coordinates vecor
	double *K;//translation vecor
	int i, nRow = m_trans.GetRow();
	BOOL OneColIsEmpty = FALSE;
	for(i = 0; i < 3; i++)
			OneColIsEmpty = m_trans.GetTextMatrix(nRow, 3+i).IsEmpty();
	if(OneColIsEmpty)
		return FALSE;

	X = new double[3];
	Y = new double[3];
	K = new double[3];
	M1 = new double[9];//3x3 matrix M1
	M2 = new double[9];//3x3 matrix M2
	M3 = new double[9];//3x3 matrix M3
	M = new double[9];//3x3 matrix M rotation
	MR3(s2d(m_pTransObj->Parameters[1]), M1);// w
	MR1(s2d(m_pTransObj->Parameters[2]), M2);// p
	MR2(s2d(m_pTransObj->Parameters[3]), M3);// k
	pMATM3(M1, M2, M3, M, 3);

    X[0] = s2d(m_trans.GetTextMatrix(i, 4L));
    X[1] = s2d(m_trans.GetTextMatrix(i, 3L));
    X[2] = s2d(m_trans.GetTextMatrix(i, 5L));
	K[0] = s2d(m_pTransObj->Parameters[4]);
	K[1] = s2d(m_pTransObj->Parameters[5]);
	K[2] = s2d(m_pTransObj->Parameters[6]);

	pMATM(M, X, Y, 3, 3, 1);
	for(i = 0; i < 3; i++)
		Y[i] = s2d(m_pTransObj->Parameters[0])*Y[i] + K[i];
	x = Y[0];
	y = Y[1];
	z = Y[2];
	return TRUE;
}

void CTransView::OnHelpTransformationhelp() 
{
			CString s = AfxGetApp()->m_pszHelpFilePath;
		s += "::/afx_transformations.htm";
       ::HtmlHelp(NULL,s,	HH_DISPLAY_TOPIC,	0);
	
}
void CTransView::OnSettingsDocaccess()
{
	SetDocaccess(m_pApp->m_AllowedUsers, m_pDoc->m_ViewLock, m_pDoc->m_PrintLock, m_pDoc->m_EditLock);
	m_pDoc->SetModifiedFlag();
}

void CTransView::OnAddtoreport()
{
//	SendToReport(m_trans, m_RowSel, m_ColSel, m_pWnd->m_RHandle, this);
	m_RowSel.SetSize(0);
	m_ColSel.SetSize(0);
}

void CTransView::OnUpdateAddtoreport(CCmdUI *pCmdUI)
{
;//	pCmdUI->Enable(m_RowSel.GetSize() > 0 && m_ColSel.GetSize());
}

void CTransView::OnSetFocus(CWnd* pOldWnd)
{
	CFormView::OnSetFocus(pOldWnd);
//	SetVoiceParent( this );
	// TODO: Add your message handler code here
}

void CTransView::OnUpdateFilePrint(CCmdUI *pCmdUI)
{
//	pCmdUI->Enable(m_pApp->m_Legal || !m_pDoc->m_PrintLock);
}

void CTransView::OnProcessGrowexternaltable()
{
	//GrowTable(m_pWnd->m_GridFile, m_trans, 1);
	// TODO: Add your command handler code here
}

void CTransView::OnUpdateProcessGrowexternaltable(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_trans.GetRows() > 2);
	// TODO: Add your command update UI handler code here
}

void CTransView::OnProcessWritecsv()
{
	// write a extended csv file with the coordinates
	// to export to a shapefile processor
	WriteCSV(m_trans, 1L, m_trans.GetRows(), m_ColSel,1L);// TODO: Add your command handler code here
}

void CTransView::OnUpdateProcessWritecsv(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(m_trans.GetRows() > 2);
}

void CTransView::OnProcessExporttoexcel()
{
	/*
	CExelDialog* exd = new CExelDialog(this);
	if(exd)
	{
		exd->ShowWindow(SW_NORMAL);
		exd->RunExcel(&m_trans);
	}
	*/
		ExportTableToExcel(m_ColSel, &m_trans);

	// TODO: Add your command handler code here
}
void CTransView::OnSettingsOutputformats()
{
		SetOutputFormats();
	// TODO: Add your command handler code here
}
void CTransView::PropertyUpdate()
{
	int FirstPropertyIndex = m_pDoc->m_FirstPropertyIndex;
	CString Name =_T("Coordinate Transformations");
	CString Value =_T("");
	CString Desc =_T("");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex));


	Value =_T("");
	Desc = _T("Tranformation type");
//	Value.Format(IDS_CURRENT_LISTING, m_nCurrentList);
	Name =_T("Trans Type");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));
  /*  
	Name =_T("Number  Of Block");
	Desc = _T("Number of Block Computed");
	Value.Format(_T("%d"), m_BlockCount);
	FirstPropertyIndex = SetPV(Name, FirstPropertyIndex, Value, Desc, 3);

	Value.Format(_T("%d"), m_PlotCount);
	Name =_T("Number  Of Plots");
	Desc = _T("Number of Plots Computed");
	FirstPropertyIndex = SetPV(Name, FirstPropertyIndex, Value, Desc, 3);
*/
	Name =_T("Input Mode");
	Value = m_pDoc->m_demPredictive == predictive ? _T("Predictive") : _T("Normal");
	Desc = _T("Data Input Mode");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Name = _T("Local Grid");
	Value = _T("Local Grid");
	Desc = _T("");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 999));

	Name = _T("Local Grid");
	Value = _T("");
	Desc = _T("");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex));

	Value = m_pTransObj->Parameters[2];
	Name =_T("Scale Factor");
	Desc = _T("Local Grid Scale Factor");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Value = m_pTransObj->Parameters[1];
	Name =_T("False Easting");
	Desc = _T("Local Grid False Easting");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Value = m_pTransObj->Parameters[0];
	Name =_T("False Northing");
	Desc = _T("Local Grid False Northing");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Value = m_pTransObj->Parameters[3];
	Name =_T("Central Meridian");
	Desc = _T("Local Grid Central Meridian");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Name =_T("Belo/Zone");
	Value = m_pTransObj->Parameters[4];
	Desc = _T("Local Grid Belt/Zone");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Value = _T("UTM Grid");
	Desc = _T("");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 999));
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex));

	Value = m_pTransObj->Parameters[7];
	Name =_T("Scale Factor");
	Desc = _T("UTM Grid Scale Factor");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Value = m_pTransObj->Parameters[6];
	Name =_T("False Easting");
	Desc = _T("UTM Grid False Easting");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Value = m_pTransObj->Parameters[5];
	Name =_T("False Northing");
	Desc = _T("UTM Grid False Northing");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Value = m_pTransObj->Parameters[8];
	Name =_T("Central Meridian");
	Desc = _T("UTM Grid Central Meridian");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Name =_T("UTM Zone");
	Value = m_pTransObj->Parameters[9];
	Desc = _T("UTM Grid Belt/Zone");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Value = _T("Reference Ellipsoid");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 999));

	Name = _T("Reference Ellipsoid");
//	Value = CRegData::Ellipsoid;
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex));

	Name =_T("Name");
	Value = m_pDoc->m_Ellipsoid;
	Desc = _T("The currently selected ellipsoid");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Value.Format(_T("%f"), m_pDoc->m_MajorAxis);
	Name =_T("Semi-Major Axis");
	Desc = _T("Semi Major Axis");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));

	Value.Format(_T("%f"), m_pDoc->m_Flattening);
	Name =_T("1//Flattening");
	Desc = _T("Inverse Flattening");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 3));
/*
	Value.Format(_T("%f"), m_pDoc->m_MeanRadius);
	Name =_T("Mean Radius");
	Desc = _T("The Mean Radius");
	FirstPropertyIndex = SetPV(Name, FirstPropertyIndex, Value, Desc, 3);
*/
	Name =_T("Mean Radius");
    ListPropValues.Add(SetPV(NULL, Name, FirstPropertyIndex, Value, Desc, 999));
	if(PROPDATA::Index < FirstPropertyIndex)
		PROPDATA::Index = FirstPropertyIndex;

}
void CTransView::OnViewProperties() 
{
	ViewProperties(3);
}
void CTransView::ViewProperties(DWORD aggregate) 
{
		PropertyUpdate();
		COPYDATASTRUCT cds;
		EData* ed = new EData();
		ed->Aggregate.highword = aggregate;
		ed->Aggregate.lowword = 0;
		cds.dwData = (ULONG_PTR)ed;

		cds.cbData = ListPropValues.GetSize() * sizeof(CPropertyValues);
		cds.lpData = &ListPropValues;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (WPARAM)this->m_hWnd;
		m_pWnd->SendMessage(WM_COPYDATA, wParam, lParam);
		delete ed;
}


