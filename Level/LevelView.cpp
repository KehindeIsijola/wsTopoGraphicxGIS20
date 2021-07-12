// LevelView.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "..\comResource.h"
#include "..\tpms\tpms.h"
#include "..\TpSymbols.h"
#include "LevelDoc.h"
#include "LevelView.h"
#include "LevelFrame.h"
#include "LevelTypes.h"
#include "..\TopoGraphicxGIS.h"
#include "..\tpms\Calculator.h"
#include "..\tpms\tpms.h"
#include "..\tpms\PrintingColumns.h"
#include "..\tpms\TableWidths.h"
#include <cmath>

CStringArray m_statusText;
PROPDATA prodata;// global instance of PRODATA struct for this file
int PROPDATA::Index = 0;
CString PROPDATA::subject = _T("Level");

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#define WM_USER_SET_LISTING (WM_USER + 9)

/////////////////////////////////////////////////////////////////////////////
// CLevelView

static UINT WM_FINDREPLACE = ::RegisterWindowMessage(FINDMSGSTRING);
IMPLEMENT_DYNCREATE(CLevelView, CFormView)

CLevelView::CLevelView()
	: CFormView(CLevelView::IDD)
{
	m_nParts = 7;
	m_StatusTextIndex = 0;
	m_bRandF = TRUE;
	m_bCollimation = FALSE;
	m_bNormal = FALSE;
	m_bPredictive = TRUE;
	m_pLevelObj = new CLevelsObj();
	m_nCurrentLevel = 1;
	m_statusText.SetSize(10);

	//{{AFX_DATA_INIT(CLevelView)
//	m_StaticTitle = _T("");
	//}}AFX_DATA_INIT
}

CLevelView::~CLevelView()
{
	ViewProperties(2);
	for(int n = 0; n < LevelPropValues.GetSize(); n++)
		delete LevelPropValues[n];
	LevelPropValues.RemoveAll();

}

void CLevelView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLevelView)
	DDX_Control(pDX, IDC_HEIGHTGRID, m_level);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLevelView, CFormView)
	//{{AFX_MSG_MAP(CLevelView)
	ON_COMMAND(ID_SETTINGS_SELECTCOLUMNS, OnSettingsSelectcolumns)
	ON_COMMAND(ID_SETTINGS_DISPLAYTABLECOLUMN, OnSettingsDisplaytablecolumn)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_PREDICTIVE, OnSettingsDatainputmodePredictive)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_DATAINPUTMODE_PREDICTIVE, OnUpdateSettingsDatainputmodePredictive)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_NORMAL, OnSettingsDatainputmodeNormal)
	ON_COMMAND(ID_TOOLS_CALCULATOR, OnToolsCalculator)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_DATAINPUTMODE_NORMAL, OnUpdateSettingsDatainputmodeNormal)
	ON_COMMAND(ID_PROCESS_UNDOPICK, OnProcessUndopick)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_UNDOPICK, OnUpdateProcessUndopick)
	ON_COMMAND(ID_PROCESS_REGISTER, OnProcessRegister)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_REGISTER, OnUpdateProcessRegister)
	ON_COMMAND(ID_PROCESS_PICK, OnProcessPick)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_PICK, OnUpdateProcessPick)
	ON_COMMAND(ID_MAKEBLOCKFILE, OnMakeblockfile)
	ON_UPDATE_COMMAND_UI(ID_MAKEBLOCKFILE, OnUpdateMakeblockfile)
	ON_COMMAND(ID_LEVELLING_RISEANDFALL, OnLevellingRiseandfall)
	ON_UPDATE_COMMAND_UI(ID_LEVELLING_RISEANDFALL, OnUpdateLevellingRiseandfall)
	ON_COMMAND(ID_LEVELLING_HEIGHTOFINSTRUMENT, OnLevellingHeightofinstrument)
	ON_UPDATE_COMMAND_UI(ID_LEVELLING_HEIGHTOFINSTRUMENT, OnUpdateLevellingHeightofinstrument)
	ON_COMMAND(ID_EDIT_PREVIOUS, OnEditPrevious)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PREVIOUS, OnUpdateEditPrevious)
	ON_COMMAND(ID_EDIT_REDROW, OnEditRedrow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REDROW, OnUpdateEditRedrow)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_COMMAND(ID_EDIT_NEXT, OnEditNext)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEXT, OnUpdateEditNext)
	ON_COMMAND(ID_EDIT_NEW, OnEditNew)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEW, OnUpdateEditNew)
	ON_COMMAND(ID_EDIT_INSERTROW, OnEditInsertrow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_INSERTROW, OnUpdateEditInsertrow)
	ON_COMMAND(ID_EDIT_CLEARS, OnEditClears)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CLEARS, OnUpdateEditClears)
	ON_COMMAND(ID_EDIT_ADDROW, OnEditAddrow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_ADDROW, OnUpdateEditAddrow)
	ON_WM_CANCELMODE()
	ON_WM_SIZE()
//	ON_UPDATE_COMMAND_UI_RANGE(ID_PROCESS_STATUS0, ID_PROCESS_STATUS9, OnUpdateProcessNextstatus)
	ON_COMMAND(ID_HELP_LEVELHELP, OnHelpLevelhelp)
	ON_NOTIFY_EX(TTN_NEEDTEXT, 0, OnToolTipNotify)
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_FILE_PRINT, CFormView::OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFilePrint)
	ON_REGISTERED_MESSAGE( WM_FINDREPLACE, OnFindReplace )
	ON_MESSAGE(WM_USER_SET_LISTING, OnSetListing) 
	ON_COMMAND(ID_PROCESS_ADDTOREPORT, OnAddtoreport)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_ADDTOREPORT, OnUpdateAddtoreport)
	ON_WM_SETFOCUS()
	ON_COMMAND(ID_PROCESS_GROWEXTERNALTABLE, OnProcessGrowexternaltable)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_GROWEXTERNALTABLE, OnUpdateProcessGrowexternaltable)
	ON_COMMAND(ID_VIEW_PROPERTIES, OnViewProperties)
	ON_UPDATE_COMMAND_UI(ID_VIEW_PROPERTIES, OnUpdateViewProperties)
	ON_WM_KILLFOCUS()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLevelView diagnostics

#ifdef _DEBUG
void CLevelView::AssertValid() const
{
	CFormView::AssertValid();
}

void CLevelView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CLevelDoc* CLevelView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CLevelDoc)));
	return (CLevelDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CLevelView message handlers
void CLevelView::InitGrid()
{
	CString str;
	m_level.SetCellAlignment (9);
	m_level.SetWordWrap (TRUE);
	m_level.SetRows(2);
	m_level.Clear();// for new Levels
	m_pIndex = m_pDoc->m_FirstPropertyIndex;
	prop = new CPropertyValues();
	prop->Name =_T("Levelling");
	prop->Value =_T("");
	prop->Description =_T("");
	prop->PropType = 0;
	LevelPropValues.SetAtGrow(m_pIndex, prop);
	m_pIndex++;

	if(m_pLevelObj == NULL)
	{
		m_pLevelObj = new CLevelsObj();
		m_pLevelObj->LevelType = m_levelType;
		switch(m_levelType)
		{
		case riseandfall:
    //BS\IS\FS\Rise\Fall\RL\PointId\Remark
		m_level.SetCols(8L);
		m_level.SetFixedRows(0);
		str.Format(IDS_RANDF_HEADER);
		m_TP.AddItemToTable(m_level,str);
		m_StaticTitle.Format(IDS_RANDF_TITLE);
		m_statusText.SetAt(0, m_StaticTitle);
	
		prop = new CPropertyValues();
		prop->Name =_T("Method");
		prop->Value =_T("Rise And Fall");
		prop->Description =_T("Levelling Computation by Rise And Fall Method");
		prop->PropType = 3;
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;
		break;
		case collimation:
    //BS\IS\FS\HC\RL\Point Id\Remark
		m_level.SetCols(7L);
		m_level.SetFixedRows(0);
		str.Format(IDS_COLLIM_HEADER);
		m_TP.AddItemToTable(m_level,str);
		m_StaticTitle.Format(IDS_COLLIM_TITLE);
		m_statusText.SetAt(0, m_StaticTitle);
	
		prop = new CPropertyValues();
		prop->Name =_T("Method");
		prop->Value =_T("Collimation");
		prop->Description =_T("Levelling Computation by Collimation");
		prop->PropType = 3;
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;
		break;
	}
		m_level.SetFixedRows(1);
		m_level.SetFillStyle(1);
		m_level.SetRow(1L);
		m_level.SetCol(0L);
		m_level.SetFillStyle(0);
		GetCellStates();
}
	else
	{
		SetCellStates();
	}
	UpdateData(0);// update title control
	SetTableColWidths();
	m_level.SetRow(1L);
	m_level.SetCol(1L);
	m_level.SetCol(0L);
}

void CLevelView::SetTableColWidths()
{
	CStringArray CaptionArray;
	TableColumnWidths(m_level, CaptionArray, m_pLevelObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();

}

void CLevelView::GetDocExtent(CDC* pDC)
{
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	int charHeight = tm.tmHeight + tm.tmExternalLeading;
	WIDTH = 80 * tm.tmAveCharWidth;
	HEIGHT = (1 + m_nPointCount) * charHeight;
}


void CLevelView::SetValues()
{
label :;
	if((m_pLevelObj = m_pDoc->m_levelArray[m_nCurrentLevel - 1]) == NULL)
	{
	CLevelTypes lt;
	if(lt.DoModal() == IDOK)
		m_levelType = (LEVELTYPES)lt.m_selection;
	else
	{
		if(m_nCurrentLevel > 1)
			m_nCurrentLevel--;
		goto label;
	}

	m_nPointCount = 0;//m_pLevelObj->PointCount;

	}
	else
	{
		m_levelType = m_pLevelObj->LevelType;
	}

	if(m_levelType == riseandfall)
		OnLevellingRiseandfall();
	else
		OnLevellingHeightofinstrument();

}

void CLevelView::ClipRow(long rowstart, long rowend)
{
	m_TP.ClipRow(m_level, m_GridText, rowstart, rowend);
	UpdateLevels();

}

void CLevelView::UpdateLevels()
{
	m_pDoc->m_CurrentLevel = m_nCurrentLevel;
	m_pLevelObj->PointCount = m_nPointCount;
	m_pLevelObj->LevelType = m_levelType;

	m_pDoc->m_levelArray.SetAt(m_nCurrentLevel - 1, m_pLevelObj);
	m_pDoc->SetModifiedFlag();
}


void CLevelView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
	GetDocExtent(pDC);
	m_PageHeight = pDC->GetDeviceCaps(VERTRES);
	m_PageWidth = pDC->GetDeviceCaps(HORZRES);
	m_NumRows = HEIGHT / m_PageHeight + (HEIGHT % m_PageHeight > 0);
	m_NumCols = WIDTH / m_PageWidth + (WIDTH % m_PageWidth > 0);
	pInfo->SetMinPage(1);
	pInfo->SetMaxPage(m_NumRows * m_NumCols);

	CFormView::OnBeginPrinting(pDC, pInfo);
}

void CLevelView::OnDraw(CDC* pDC) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	
}

void CLevelView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
	UNREFERENCED_PARAMETER(pInfo);
	pDC->SelectObject(m_oldfont);
	
	CFormView::OnEndPrinting(pDC, pInfo);
}

void CLevelView::OnEndPrintPreview(CDC* pDC, CPrintInfo* pInfo, POINT point, CPreviewView* pView) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	CFormView::OnEndPrintPreview(pDC, pInfo, point, pView);
}

void CLevelView::OnInitialUpdate() 
{
	CString s;
	m_pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	m_pWnd = (CMainFrame*)AfxGetMainWnd();
	m_pDoc = (CLevelDoc*)GetDocument();

	if(!CheckOpenPermission(m_pApp->m_AllowedUsers, m_pApp->m_AllowedUsers.GetSize() > 0))
		exit(0);
	//popup menu
	MenuPopUp(m_menuPopup);//popup menu
	
	m_pWnd->m_InputBox->SetWindowText(m_pDoc->GetPathName());

	CFormView::OnInitialUpdate();
	if(m_pDoc->m_FirstPropertyIndex == 0)
		m_pDoc->m_FirstPropertyIndex =  PROPDATA::Index ;
// Get the active MDI child window.
//	m_pChild = (CLevelFrame*)m_pWnd->MDIGetActive();
// Get the active MDI child window.
//	m_pChild = STATIC_DOWNCAST( CLevelFrame, m_pWnd->MDIGetActive() );
//	m_pChild = (CLevelFrame*)m_hWndMDIClient;
	SetValues();
//	InitGrid();	
	int i;


	i = m_ToolTips.Create(this);
	m_ToolTips.EnableToolTips();
	m_ToolTips.AddTool(&m_level, LPSTR_TEXTCALLBACK);
	m_ToolTips.SetDelayTime(100);
	m_ToolTips.SendMessage(TTM_SETDELAYTIME, TTDT_AUTOPOP, SHRT_MAX);
	
}

void CLevelView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo) 
{
	CFormView::OnPrepareDC(pDC, pInfo);
	if(pInfo == NULL)
		return;
	m_StartRow = CPrintingColumns::RowsPerPage * (pInfo->m_nCurPage - 1);
}

BOOL CLevelView::OnPreparePrinting(CPrintInfo* pInfo) 
{
	return DoPreparePrinting(pInfo);
}

void CLevelView::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{
	int nCols = m_level.GetCols();
	for(int i = 0; i < nCols; i++)
		m_ColsToPrint[i] = m_pLevelObj->ColumnWidth[i + nCols + 1];
	TablePrint(m_level, pDC, pInfo, m_ColsToPrint, m_pDoc, m_pDoc->m_HFArray, FALSE);
	CFormView::OnPrint(pDC, pInfo);
}

BEGIN_EVENTSINK_MAP(CLevelView, CFormView)
    //{{AFX_EVENTSINK_MAP(CLevelView)
	ON_EVENT(CLevelView, IDC_HEIGHTGRID, -603 /* KeyPress */, OnKeyPressHeightgrid, VTS_PI2)
	ON_EVENT(CLevelView, IDC_HEIGHTGRID, 71 /* EnterCell */, OnEnterCellHeightgrid, VTS_NONE)
	ON_EVENT(CLevelView, IDC_HEIGHTGRID, 72 /* LeaveCell */, OnLeaveCellHeightgrid, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
	ON_EVENT(CLevelView, IDC_HEIGHTGRID, DISPID_MOUSEDOWN, OnMouseDownHeightgrid, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CLevelView, IDC_HEIGHTGRID, DISPID_MOUSEMOVE, OnMouseMoveHeightgrid, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
END_EVENTSINK_MAP()

void CLevelView::OnKeyPressHeightgrid(short FAR* KeyAscii) 
{
	UINT nChar = *KeyAscii;

	m_TP.KeyPress(m_level, m_textString, nChar);
//	switch (nChar)
//	{
//		;
//	}
	
}

void CLevelView::OnEnterCellHeightgrid() 
{
		// enter predictive mode!
	m_textString.Empty();
	if(m_pDoc->m_demPredictive == predictive)
	{
	m_textString = m_TP.PredictWord(m_level);
	m_level.SetText(m_textString);
	}
	m_pRow = m_TP.CountPoint(m_level, m_nPointCount, m_pRow);
	m_TP.AddRow(m_level);

}

void CLevelView::OnLeaveCellHeightgrid() 
{
	long c = m_level.GetCol();
	long rw = m_level.GetRow();
	CString str;
	switch(m_levelType)
	{
	case riseandfall:
    //BS\IS\FS\Rise\Fall\RL\PointId\Remark
		switch(c)
		{
		case 0:// back site
			m_bs = 	s2d(m_level.GetText());
			if(!(m_level.GetTextMatrix(rw, 5L)).IsEmpty())
				m_RL = 	s2d(m_level.GetTextMatrix(rw, 5L));
			break;
		case 1:// inter site
			m_is = s2d(m_level.GetText());
			m_bs = Rise();
			break;
		case 2:// fore site
			m_fs = 	s2d(m_level.GetText());
			m_bs = Rise(FALSE);
			break;
		case 3:// rise
		case 4:// fall
			break;
		case 5:// reduced level
		m_iRL =m_RL = 	s2d(m_level.GetTextMatrix(rw, 5L));
			break;
		case 6:// point id
			break;
		case 7:// remark
			break;
		}
		break;
	case collimation:
    //BS\IS\FS\HC\RL\Point Id\Remark
	switch(c)
		{
		case 0:// back site
		m_bs = 	s2d(m_level.GetText());
		m_dSumbs += m_bs;
		if(!(m_level.GetTextMatrix(rw, 4L)).IsEmpty())
			m_colheight = 	m_RL + m_bs;
		break;
		case 1:// inter site
		m_is = s2d(m_level.GetText());
		m_bs = Rise();
		break;
		case 2:// fore site
		m_fs = 	s2d(m_level.GetText());
		m_dSumfs += m_fs;
		m_bs = Rise(FALSE);
		break;
		case 3:// collimation height
		if(!(m_level.GetText()).IsEmpty())
			m_colheight = m_RL + m_bs;
			break;
		case 4:// reduced level
		if(!(m_level.GetTextMatrix(rw, 4L)).IsEmpty())
		m_iRL = m_RL = 	s2d(m_level.GetTextMatrix(rw, 4L));
			break;
		case 5:// point id
			break;
		case 6:// remark
			break;
		}
	}

	Summing();
//	 TBS,TFS,TRISE,abs(TFALL)
//  TFS-TBS,TRISE+TFALL,WERROR
		str.Format(IDS_SUM_BS, m_dSumbs);
		m_statusText.SetAt(1, str);
		prop = new CPropertyValues();
		prop->Name =_T("Sum Backsite");
		prop->Value =str;
		prop->Description =_T("Sum of back sites");
		prop->PropType = 3;
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;

		prop = new CPropertyValues();
		str.Format(IDS_SUM_FS,m_dSumfs);
		m_statusText.SetAt(2, str);
		prop->Name =_T("Sum Foresite");
		prop->Value =str;
		prop->Description =_T("Sum of fore sites");
		prop->PropType = 3;
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;
		
		str.Format(IDS_SUM_FALLS,fabs(m_dSumFalls));
		m_statusText.SetAt(4, str);
		prop = new CPropertyValues();
		prop->Name =_T("Sum Falls");
		prop->Value =str;
		prop->Description =_T("Sum of falls");
		prop->PropType = 3;
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;
		str.Format(IDS_SUM_RISES,m_dSumRises);
		m_statusText.SetAt(4, str);

		prop = new CPropertyValues();
		prop->Name =_T("Sum Rises");
		prop->Value =str;
		prop->Description =_T("Sum of rises");
		prop->PropType = 3;
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;
		str.Format(IDS_SUM_RMF,m_dSumRises + m_dSumFalls);
		m_statusText.SetAt(6, str);

		prop = new CPropertyValues();
		prop->Name =_T("Sum Falls");
		prop->Value =str;
		prop->Description =_T("Sum of falls");
		prop->PropType = 3;
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;
		str.Format(IDS_SUM_FSMBS,m_dSumfs - m_dSumbs);
		m_statusText.SetAt(7, str);

		prop = new CPropertyValues();
		prop->Name =_T("Sum FS - BS");
		prop->Value =str;
		prop->Description =_T("Sum Fore Site minus Back Sites");
		prop->PropType = 3;
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;
		str.Format(IDS_IRLmCRL,m_iRL - m_cRL);
		m_statusText.SetAt(7, str);
		m_nParts = 8;

		prop = new CPropertyValues();
		prop->Name =_T("IRL - CRL");
		prop->Value =str;
		prop->Description =_T("Initial RL minus Computed RL");
		prop->PropType = 3;
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;

	if(m_levelType == collimation)
	{  //  +)')TBS,TIS,TFS,TCVALUE,TRLEVEL
	//	  TFS-TBS,TCVALUE-TIS-TFS-TRLEVEL,WERROR
		str.Format(IDS_SUMS_COLS,m_dSumCs);
		m_statusText.SetAt(8, str);
		prop = new CPropertyValues();
		prop->Name =_T("Sum Collimation");
		prop->Value =str;
		prop->Description =_T("Sum Collimation Heights");
		prop->PropType = 3;
//		m_pWnd->SendMessage(WM_COPYDATA, (WPARAM)this->m_hWnd, (LPARAM)&prodata);
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;

		str.Format(IDS_COLSUMS_ERR, m_dSumCs - m_dSumis - m_dSumfs - m_dSumRLs);
		m_statusText.SetAt(9, str);
		prop = new CPropertyValues();
		prop->Name =_T("COLSUMS ERROR");
		prop->Value =str;
		prop->Description =_T("Sum CS -  Sum IS - Sum FS - Sum RLs");
		prop->PropType = 3;
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;

		prop = new CPropertyValues();
		prop->Name =_T("COLSUMS ERROR");
		prop->Value =str;
		prop->Description =_T("Sum CS -  Sum IS - Sum FS - Sum RLs");
		prop->PropType = 999;
		LevelPropValues.SetAtGrow(m_pIndex, prop);
		m_pIndex++;
		if(PROPDATA::Index < m_pIndex)
			PROPDATA::Index = m_pIndex;
		m_nParts = 10;
	}
//	UpdateStatus();
	GetCellStates();
}

void CLevelView::OnSettingsSelectcolumns() 
{
	SelectColumn(m_level, m_pLevelObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();
	
}

void CLevelView::OnToolsCalculator() 
{
	CString s;
	Calculator(s, &m_level);
}

void CLevelView::OnSettingsDisplaytablecolumn() 
{
	CStringArray CaptionArray;
	CDWordArray WidthArray;
	CString str;

	int nCols = m_level.GetCols();
	CaptionArray.SetSize(nCols);
	m_pLevelObj->ColumnWidth.SetSize(nCols);

	for(int i = 0; i < nCols; i++)
	{
		str = m_level.GetTextMatrix(0L, i);
		m_pLevelObj->ColumnWidth[i] = str.GetLength();
		CaptionArray[i] = m_level.GetTextMatrix(0L, i);
	}

	CTableWidths tcw(CaptionArray, m_pLevelObj->ColumnWidth);

	if(tcw.DoModal() == IDOK)
	{
	m_level.SetRedraw(1);
	for(int i = 0; i < nCols; i++)
		m_pLevelObj->ColumnWidth[i] = tcw.m_SldWidths[i];
	m_pDoc->SetModifiedFlag();
	SetTableColWidths();
	}
	
}


void CLevelView::OnSettingsDatainputmodePredictive() 
{
	m_pDoc->m_demPredictive = predictive;
	m_bPredictive = TRUE;
	m_bNormal = FALSE;
	
}

void CLevelView::OnUpdateSettingsDatainputmodePredictive(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bPredictive);	
}

void CLevelView::OnSettingsDatainputmodeNormal() 
{
	m_pDoc->m_demPredictive = normal;	
	m_bPredictive = FALSE;
	m_bNormal = TRUE;
	
}

void CLevelView::OnUpdateSettingsDatainputmodeNormal(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bNormal);	
}

void CLevelView::OnProcessUndopick() 
{
	// TODO: Add your command handler code here
	
}

void CLevelView::OnUpdateProcessUndopick(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CLevelView::OnProcessRegister() 
{
	// TODO: Add your command handler code here
	
}

void CLevelView::OnUpdateProcessRegister(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CLevelView::OnProcessPick() 
{
	// TODO: Add your command handler code here
	
}

void CLevelView::OnUpdateProcessPick(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CLevelView::OnMakeblockfile() 
{
	// TODO: Add your command handler code here
	UINT thisOpenFlag = CFile::modeWrite | CFile::shareDenyNone | CFile::typeText;
	m_FileBlock = GetBlockFileName(thisOpenFlag);
	
}

void CLevelView::OnUpdateMakeblockfile(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CLevelView::OnLevellingRiseandfall() 
{
//	m_levelType = riseandfall;
	m_bRandF = TRUE;
	m_bCollimation = FALSE;
	InitGrid();
}

void CLevelView::OnUpdateLevellingRiseandfall(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bRandF);	
}

void CLevelView::OnLevellingHeightofinstrument() 
{
	m_bRandF = FALSE;
	m_bCollimation = TRUE;
	InitGrid();
}

void CLevelView::OnUpdateLevellingHeightofinstrument(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bCollimation);
	
}

void CLevelView::OnEditPrevious() 
{
	UpdateLevels();
	if(m_nCurrentLevel > 1)
	{
	m_nCurrentLevel--;
//	UpdateData(0);//update control
	m_level.Clear();
	SetValues();
	InitGrid();
	}
	
}

void CLevelView::OnUpdateEditPrevious(CCmdUI* pCmdUI) 
{
	if(m_nLevelsCount > 1 && m_nCurrentLevel > 0)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
	
}

void CLevelView::OnEditRedrow() 
{
	m_TP.RedRow( m_level);
	
}

void CLevelView::OnUpdateEditRedrow(CCmdUI* pCmdUI) 
{
	if(m_level.GetRows() > 1)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
	
}

void CLevelView::OnEditPaste() 
{
	// TODO: Add your command handler code here
	
}

void CLevelView::OnUpdateEditPaste(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CLevelView::OnEditNext() 
{
	UpdateLevels();
	if(m_nLevelsCount > m_nCurrentLevel + 1)
	{
	m_nCurrentLevel++;
	m_level.Clear();
	SetValues();
	InitGrid();
	}
	
}

void CLevelView::OnUpdateEditNext(CCmdUI* pCmdUI) 
{
	if(m_nCurrentLevel == m_pDoc->m_levelArray.GetSize() - 1)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
	
}

void CLevelView::OnEditNew() 
{
	UpdateLevels();
	m_pDoc->m_levelArray.Add(NULL);
	m_nCurrentLevel++;
	SetValues();
	InitGrid();
	m_pDoc->SetModifiedFlag();
	
}

void CLevelView::OnUpdateEditNew(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CLevelView::OnEditInsertrow() 
{
	// TODO: Add your command handler code here
	
}

void CLevelView::OnUpdateEditInsertrow(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CLevelView::OnEditClears() 
{
	m_level.Clear();
	
}

void CLevelView::OnUpdateEditClears(CCmdUI* pCmdUI) 
{
	if(m_level.GetRows() > 1)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
	
}

void CLevelView::OnEditAddrow() 
{
	m_TP.AddRow(m_level);
	
}

void CLevelView::OnUpdateEditAddrow(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}
void CLevelView::OnEditFind() 
{
 m_bFindDialogOnly = TRUE;
 m_lpszFindWhat = m_level.GetText();
 m_lpszReplaceWith = NULL;
 DWORD dwFlags = FR_DOWN;

  if(!m_Find)
   {
	   m_Find = new CFindReplaceDialog;
       m_Find->Create(m_bFindDialogOnly, m_level.GetText(), m_lpszReplaceWith, dwFlags, this);
   }
//	   m_Find->ShowWindow(SW_SHOW);
   
}

void CLevelView::OnUpdateEditFind(CCmdUI* pCmdUI) 
{


}
void CLevelView::OnEditFindAndReplace() 
{
 m_bFindDialogOnly = FALSE;
// m_lpszFindWhat = ;
 m_lpszReplaceWith = _T("");
 DWORD dwFlags = FR_DOWN;

  if(!m_FindReplace)
   {
	   m_FindReplace = new CFindReplaceDialog;
       m_FindReplace->Create(m_bFindDialogOnly, m_level.GetText(), m_lpszReplaceWith, dwFlags, this);
   }
//	   m_FindReplace->ShowWindow(SW_SHOW);

}

void CLevelView::OnUpdateEditFindAndReplace(CCmdUI* pCmdUI) 
{

}

LRESULT CLevelView::OnFindReplace(WPARAM wParam, LPARAM lParam)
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
	FindAndReplace(m_level, m_bFindDialogOnly ? m_Find : m_FindReplace, m_rowFind, m_bFindDialogOnly);
//	m_bRedundant = FALSE;
	GetCellStates();
	return 0;
}

double CLevelView::Rise(BOOL is)
{
	long rw = m_level.GetRow();
	CString str;
	if(is)
	{
		m_rise = m_bs - m_is;
		m_bs = m_is;
	}
	else
	m_rise = m_bs - m_fs;
	
	m_RL+=m_rise;
	str.Format(_T("%.2f"), m_rise);
	if(m_rise < 0)
	{
		m_level.SetTextMatrix(rw, 4L, str);
		m_dSumFalls += fabs(m_rise);
	}
	else
	{
		m_level.SetTextMatrix(rw, 3L, str);
		m_dSumRises += m_rise;
	}
	str.Format(_T("%.2f"), m_RL);
	m_level.SetTextMatrix(rw, 5L, str);
	m_cRL = m_RL;

	return m_bs;
}

double CLevelView::RedLevel(BOOL is)
{
	long rw = m_level.GetRow();
	CString str;
	if(is)
	{
		m_rise = m_bs - m_is;
		m_bs = m_is;
	}
	else
	m_rise = m_bs - m_fs;
	
	m_RL = m_colheight + m_rise;
	str.Format(_T("%.2f"), m_RL);
	m_level.SetTextMatrix(rw, 4L, str);
	if(m_rise < 0.0)
		m_dSumFalls += m_rise;
	else
		m_dSumRises += m_rise;
	m_cRL = m_RL;
	return m_bs;

}

void CLevelView::Summing()
{
	m_dSumbs = 0;
	m_dSumfs = 0;
	m_dSumis = 0;
	m_dSumFalls = 0;
	m_dSumRises = 0;
	m_dSumRLs = 0;


}

void CLevelView::OnCancelMode() 
{
	CFormView::OnCancelMode();
	
	// TODO: Add your message handler code here
	
}

BOOL CLevelView::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	return CFormView::PreCreateWindow(cs);
}

BOOL CLevelView::PreTranslateMessage(MSG* pMsg) 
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

LPCTSTR CLevelView::GetPrompt()
{
	long rw = m_level.GetMouseRow();
	long mc = m_level.GetMouseCol();
	m_ttText = m_level.GetTextMatrix(0L, mc);
	switch(m_levelType)
	{
	case riseandfall:
	case collimation:
		{
		if(!m_level.GetTextMatrix(rw, mc).IsEmpty())
			m_ttText+=" " + m_level.GetTextMatrix(rw, mc);
		else 
			{
			CString s;
			s.LoadString(IDS_ENTER_VALUE);
			m_ttText = s + " " + m_ttText;
			}
		}
		break;
 	}
   return (m_ttText.GetBuffer(m_ttText.GetLength()));

}

BOOL CLevelView::OnToolTipNotify(UINT id, NMHDR *pTTTStruct, LRESULT *pResult)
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

BOOL CLevelView::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	CFormView::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);
	return TRUE;
}

void CLevelView::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
}
/*
void CLevelView::OnUpdateProcessNextstatus(CCmdUI* pCmdUI) 
{
	// Update the pane to reflect the current date
	// send update message
	CMDIFrameWndEx *pFrame = 
             (CMDIFrameWndEx*)AfxGetApp()->m_pMainWnd;

// Get the active MDI child window.
//	CLevelFrame *pChild = 
//		STATIC_DOWNCAST( CLevelFrame, pFrame->MDIGetActive() );
    if(pChild)
	{
		pCmdUI->Enable(TRUE);
		int PaneIndex = pCmdUI->m_nID - ID_PROCESS_STATUS0;
		CSize size;
		{
			HGDIOBJ hOldFont = NULL;
			HFONT hFont = (HFONT)pChild->m_wndStatusBar.SendMessage(WM_GETFONT);
			CClientDC dc(NULL);
			if (hFont != NULL) 
				hOldFont = dc.SelectObject(hFont);
			size = dc.GetTextExtent(m_statusText[PaneIndex]);
			if (hOldFont != NULL) 
				dc.SelectObject(hOldFont);
		}
		pChild->m_wndStatusBar.SetPaneInfo(PaneIndex, pCmdUI->m_nID, SBPS_POPOUT, size.cx);
		pCmdUI->SetText(m_statusText[PaneIndex]);
	}
}
*/
void CLevelView::GetCellStates()
{
	long r, c;
	int rows = m_level.GetRows(),cols = m_level.GetCols();

	RemoveLevelObject();
	for(r = 0; r < rows; r++)
	{
		for(c = 0; c < cols; c++)
		{
			if(m_level.GetTextMatrix(r, c).IsEmpty())
				continue;
			m_pCellState = new CCellState();
			m_pCellState->CellRow = r;
			m_pCellState->CellCol = c;
			m_pCellState->CellText = m_level.GetTextMatrix(r, c);
			m_pLevelObj->GridTexts.Add(m_pCellState); 
		}
	}
	UpdateLevels();

}

void CLevelView::SetCellStates()
{
	for(int index = 0; index < m_pLevelObj->GridTexts.GetSize(); index++)
		{
		m_pCellState = m_pLevelObj->GridTexts[index];
		m_level.SetTextMatrix(m_pCellState->CellRow, m_pCellState->CellCol, m_pCellState->CellText);
		}

}

void CLevelView::RemoveLevelObject()
{
	int n;

	int nObjects = m_pLevelObj->GridTexts.GetSize();
	if(nObjects)
	{
		for (n = 0; n < nObjects; n++)
		{
			delete m_pLevelObj->GridTexts[n];
		}
	m_pLevelObj->GridTexts.RemoveAll();
	m_pLevelObj->GridTexts.SetSize(0);
	}

}

LRESULT CLevelView::OnSetListing(WPARAM wParam, LPARAM lParam)
{
	CString string;
	int iCurrent = int(wParam);
	if(iCurrent == m_pDoc->m_levelArray.GetSize() + 1)
	{

		string.Format(IDS_WANT_NEW);
		if(AfxMessageBox( string, MB_YESNO ) == IDNO)
			return 0;
		m_nCurrentLevel = --iCurrent;
		OnEditNew();

		ExtractList();
		m_pListTabs->SetTitle(m_wList, IDS_LEVELING0, IDS_LEVELING_NEW);

	}
	else
	{
	UpdateLevels();
	//update static control
	m_nCurrentLevel = iCurrent;
	SetValues();
	InitGrid();
	GetCellStates();
	}
	return 0;	
}

int CLevelView::ExtractList()
{
	CLevelsObj* pLevelObj;
	m_wList.SetSize(0);
	int i;
	for(i = 0; i < m_pDoc->m_levelArray.GetSize(); i++)
	{
	if((pLevelObj = m_pDoc->m_levelArray[i]) == NULL)
		continue;
	m_wList.Add(int(pLevelObj->LevelType));
	}

	i = m_wList.GetSize();
	return i;

}
void CLevelView::ListTabing()
{
	CString str;
	if(m_pListTabs == NULL)
		m_pListTabs = new CListTabs(this);
	if(!m_pListTabs->IsWindowVisible())
		m_pListTabs->ShowWindow(SW_SHOW);
	str = m_pWnd->GetTitle() + "-"+m_pDoc->GetTitle();
	m_pListTabs->SetWindowText(str);
	ExtractList();
	m_pListTabs->SetTitle(m_wList, IDS_LEVELING0, IDS_LEVELING_NEW);
}

void CLevelView::OnHelpLevelhelp() 
{
	// TODO: Add your command handler code here
	
}
void CLevelView::OnSettingsDocaccess()
{
	SetDocaccess(m_pApp->m_AllowedUsers, m_pDoc->m_ViewLock, m_pDoc->m_PrintLock, m_pDoc->m_EditLock);
	m_pDoc->SetModifiedFlag();
}

void CLevelView::OnAddtoreport()
{
	SendToReport(m_level, m_RowSel, m_ColSel, m_pWnd->m_RHandle, this);
	m_RowSel.SetSize(0);
	m_ColSel.SetSize(0);
}

void CLevelView::OnUpdateAddtoreport(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_RowSel.GetSize() > 0 && m_ColSel.GetSize());
}

void CLevelView::OnMouseDownHeightgrid(short Button, short Shift, long x, long y)
{
 	y=300+m_level.GetCaretPos().y;
 	if(Button == 1)// left button down
	{
		if(Shift == 2)//Ctrl Key + leftbutton
		{//use to pick point to plot
			m_bRedundant = TRUE;
			int sz = m_RowSel.GetSize();
			if(!sz)
				m_RowSel.Add((WORD)m_level.GetRow());
			else
				if(m_RowSel[sz-1] != m_level.GetRow())
					m_RowSel.Add((WORD)m_level.GetRow());
		}else
		if(Shift == 1)// Shift Key + leftbutton
		{
			m_bRedundant = TRUE;
			int sz = m_ColSel.GetSize();
			if(!sz)
				m_ColSel.Add((WORD)m_level.GetCol());
			else
				if(m_ColSel[sz-1] != m_level.GetCol())
					m_ColSel.Add((WORD)m_level.GetCol());
		}
	}
	else if(Button == 2)
	{
	m_menuPopup.TrackPopupMenu(TPM_RIGHTALIGN || TPM_RIGHTBUTTON, x, y,this);
	}
}

void CLevelView::OnMouseMoveHeightgrid(short Button, short Shift, long x, long y)
{
	m_ToolTips.Update();
}

void CLevelView::OnSetFocus(CWnd* pOldWnd)
{
		ViewProperties(4);
		CFormView::OnSetFocus(pOldWnd);
//	SetVoiceParent( this );
	// TODO: Add your message handler code here
}

void CLevelView::OnUpdateFilePrint(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pApp->m_Legal || !m_pDoc->m_PrintLock);
}

void CLevelView::OnProcessGrowexternaltable()
{
	GrowTable(m_pWnd->m_GridFile, m_level);
	// TODO: Add your command handler code here
}

void CLevelView::OnUpdateProcessGrowexternaltable(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_level.GetRows() > 2);
	// TODO: Add your command update UI handler code here
}
void CLevelView::OnViewProperties()
{

	ViewProperties(3);

}
void CLevelView::ViewProperties(DWORD aggregate) 
{
		EData* de = new EData();
		de->Aggregate.highword = aggregate;
		de->Aggregate.lowword = 0;

		COPYDATASTRUCT cds;
		cds.cbData = LevelPropValues.GetSize() * sizeof(CPropertyValues);
		cds.dwData = (ULONG_PTR)de;
		cds.lpData = &LevelPropValues;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (WPARAM)this->m_hWnd;
		m_pWnd->SendMessage(WM_COPYDATA, wParam, lParam);
		delete de;
}

void CLevelView::OnUpdateViewProperties(CCmdUI* pCmdUI)
{
//	pCmdUI->SetCheck(m_wndPropertiesBar.IsVisible());
}



void CLevelView::OnKillFocus(CWnd* pNewWnd)
{
	CFormView::OnKillFocus(pNewWnd);

	// TODO: Add your message handler code here
}
