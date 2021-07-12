// TravView.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "resource.hm"
#include "..\tpms\RowSelector.h"
#include "..\tpms\PropertyDetailer.h"
#include "..\tpms\tpms.h"
#include "..\TopoGraphicxGIS.h"
#include "..\TpSymbols.h"
#include "..\tpms\CellState.h"
#include "TravObj.h"
#include "travdoc.h"
#include "travview.h"
#include "TravSimulation.h"
#include "..\tpms\Utmzoning.h"
#include "..\tpms\PrintingColumns.h"
#include "..\tpms\Calculator.h"
#include "..\tpms\TableWidths.h"
#include "..\tpms\ExelDialog.h"
#include <cmath>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "..\UserDefines.h"
PROPDATA prodata;// global instance of PRODATA struct for this file
int PROPDATA::Index = 0;
CString PROPDATA::subject = _T("Trav");


////////////////////////////////////////////////////////////////////////////
// CTravView
static UINT WM_FINDREPLACE = ::RegisterWindowMessage(FINDMSGSTRING);
IMPLEMENT_DYNCREATE(CTravView, CFormView)

CTravView::CTravView()
	: CFormView(CTravView::IDD)
{
	m_ClosingPointOne = _T("");
	m_ClosingPointTwo = _T("");
	m_OpeningPointOne = _T("");
	m_OpeningPointTwo = _T("");
	m_LinearError = 0;
	m_XError = _T("");
	m_YError = _T("");
	GettingSpaceForAccuracyComputations = FALSE;
	m_LoopNumber = 1;
	m_CurrentLoop = 1;
	m_CurrentRow = 3;
	m_TotalAzimuthError = 0;
	m_AzimuthErrorPS = 0;
	m_NumberOfStations = 0;
	m_blockstring = _T("BOUNDARY");
	m_bColorTravA = vbRed;
	m_bColorTravB = vbGreen;
	m_bColorHeader = vbYellow;
	m_bColorReverse = vbWhite;
	m_bColor = m_bColorTravA;
	//{{AFX_DATA_INIT(CTravView)
	//}}AFX_DATA_INIT
	m_endRowOfTraverse = -1;
	m_RegisterFile = NULL;
	m_FileBlock = NULL;
	m_pRow = -1;
	m_prRow = 0;
	m_nControls = 3;
	m_bf = false;
	m_SettingColorsOnly = FALSE;
	m_InitialiseColWidth = FALSE;
	m_BoundaryCommand = FALSE;
	m_DistanceCommand = FALSE;
	m_AreaCommand = FALSE;
	m_TraverseSimulation = FALSE;
	m_RegisterCmd = FALSE;
	m_TravObjLock = false;
	m_ParcelCmd = FALSE;
	m_UpdatingCommand = FALSE;
	m_NoClipping = FALSE;
	m_AreaPointCount = 0;// number of point selected for area
	m_TravPointIndex = 0;
	m_RowOneForAreaPicked = FALSE;// first row picked
	m_ReCompute = FALSE;
	m_RowOneForArea = 0;// table row destination
	m_ToCalculateArea = FALSE;
    bbearing = false;

	//observeds
	m_PO = _T("PO");
	m_IB = _T("IB");
	m_ObservedAngle = _T("");
	m_ObservedDistance = _T("");
	m_ObservedBearing = _T("");

    m_ObservingPointId =_T("");
	m_ObservedPointId = _T("");
	m_GridText = _T("");
	m_pTravObj = NULL;//new CTravObj();
	m_pTravLoop = NULL;
	m_pCellState = NULL;//new CCellState();
	m_bRedundant = false;
	northing = 0.0;
	easting = 0.0;
	northing1 = 0.0;
	easting1 = 0.0;
	northing2 = 0.0;
	easting2 = 0.0;
	northing3 = 0.0;
	easting3 = 0.0;
	m_backbearingrow = 6;
	m_anglerow = 7;
	m_bearingrow = 5;
//	m_NewEandN = FALSE;
	m_closed = FALSE;

	//adjustment
	m_Bowditch = TRUE;
	m_Transit = FALSE;
	m_AdjustmentType = BOWDITCH;
	//corrections to distance, azimuth, angle default to none
	m_Slope = FALSE;
	m_MeanSeaLevel = FALSE;
	m_CombinedCorrection = FALSE;
	m_ZeroToDistance = FALSE;
	m_TmtAzimuth = FALSE;
	m_Convergence = FALSE;
	m_TmtAngle = FALSE;
	m_ZeroToAngle = FALSE;
	m_UpdatingPointPicked = FALSE;
	m_yerror = m_xerror = 10000000;
}
CTravView::~CTravView()
{
	if(m_pTravObj != NULL)
	{
		int n;
		for ( n = 0; n < m_pTravObj->GridTexts.GetSize(); n++)
		{
			delete m_pTravObj->GridTexts[n];
		}
		m_pTravObj->GridTexts.RemoveAll();

		for (n = 0; n < m_pDoc->m_travArray.GetSize(); n++)
		{
			delete m_pDoc->m_travArray[n];
		}
		m_pDoc->m_travArray.RemoveAll();
	}

	ViewProperties(2);
	for(int n = 0; n < TravPropValues.GetSize(); n++)
		delete TravPropValues[n];
	TravPropValues.RemoveAll();


}
void CTravView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTravView)
	DDX_Control(pDX, IDC_MSFLEXGRID_TRAV, m_ts);
	//}}AFX_DATA_MAP
}
BEGIN_MESSAGE_MAP(CTravView, CFormView)
	//{{AFX_MSG_MAP(CTravView)
	ON_COMMAND(ID_ADJUSTMENT_BOWDITCH, OnAdjustmentBowditch)
	ON_COMMAND(ID_ADJUSTMENT_TRANSIT, OnAdjustmentTransit)
	ON_UPDATE_COMMAND_UI(ID_CORRECTIONS_DISTANCE_SLOPE, OnUpdateCorrectionsDistanceSlope)
	ON_UPDATE_COMMAND_UI(ID_CORRECTIONS_DISTANCE_MEANSEALEVEL, OnUpdateCorrectionsDistanceMeansealevel)
	ON_UPDATE_COMMAND_UI(ID_CORRECTIONS_DISTANCE_COMBINEDCURVATURE, OnUpdateCorrectionsDistanceCombinedcurvture)
	ON_UPDATE_COMMAND_UI(ID_CORRECTIONS_AZIMUTH_TT, OnUpdateCorrectionsAzimuthTt)
	ON_UPDATE_COMMAND_UI(ID_CORRECTIONS_AZIMUTH_CONVEGENCE, OnUpdateCorrectionsAzimuthConvegence)
	ON_UPDATE_COMMAND_UI(ID_CORRECTIONS_ANGLE_ZERO, OnUpdateCorrectionsAngleZeroconstant)
	ON_UPDATE_COMMAND_UI(ID_CORRECTIONS_ANGLE_TT, OnUpdateCorrectionsAngleTt)
	ON_UPDATE_COMMAND_UI(ID_ADJUSTMENT_BOWDITCH, OnUpdateAdjustmentBowditch)
	ON_UPDATE_COMMAND_UI(ID_ADJUSTMENT_TRANSIT, OnUpdateAdjustmentTransit)
	ON_UPDATE_COMMAND_UI(ID_CORRECTIONS_DISTANCE_ZEROCONSTANT, OnUpdateCorrectionsDistanceZeroconstant)
	ON_COMMAND(ID_CORRECTIONS_DISTANCE_SLOPE, OnCorrectionsDistanceSlope)
	ON_COMMAND(ID_CORRECTIONS_DISTANCE_MEANSEALEVEL, OnCorrectionsDistanceMeansealevel)
	ON_COMMAND(ID_CORRECTIONS_DISTANCE_COMBINEDCURVATURE, OnCorrectionsDistanceCombinedcurvture)
	ON_COMMAND(ID_CORRECTIONS_AZIMUTH_TT, OnCorrectionsAzimuthTt)
	ON_COMMAND(ID_CORRECTIONS_AZIMUTH_CONVEGENCE, OnCorrectionsAzimuthConvegence)
	ON_COMMAND(ID_CORRECTIONS_ANGLE_ZERO, OnCorrectionsAngleZeroconstant)
	ON_COMMAND(ID_CORRECTIONS_ANGLE_TT, OnCorrectionsAngleTt)
	ON_COMMAND(ID_CORRECTIONS_DISTANCE_ZEROCONSTANT, OnCorrectionsDistanceZeroconstant)
	ON_COMMAND(ID_TOOLS_CALCULATOR, OnToolsCalculator)
	ON_COMMAND(ID_SETTINGS_GRID, OnSettingsProjectiongrid)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_PREDICTIVE, OnSettingsDatainputmodePredictive)
	ON_COMMAND(ID_SETTINGS_FONT_HEADING, OnSettingsFontHeading)
	ON_COMMAND(ID_SETTINGS_FONT_FORMENTRIES, OnSettingsFontFormentries)
	ON_COMMAND(ID_SETTINGS_FONT_ANNOTATIONS, OnSettingsFontAnnotations)
	ON_COMMAND(ID_SETTINGS_SELECTCOLUMNS, OnSettingsSelectcolumns)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_DATAINPUTMODE_PREDICTIVE, OnUpdateSettingsDatainputmodePredictive)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_NORMAL, OnSettingsDatainputmodeNormal)
	ON_COMMAND(ID_SETTINGS_DISPLAYTABLECOLUMN, OnSettingsDisplaytablecolumn)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_DATAINPUTMODE_NORMAL, OnUpdateSettingsDatainputmodeNormal)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_PICK, OnUpdateProcessPick)
	ON_COMMAND(ID_PROCESS_PLOT, OnProcessPlot)
	ON_COMMAND(ID_PROCESS_UNDOPICK, OnProcessUndopick)
	ON_COMMAND(ID_PROCESS_PICK, OnProcessPick)
	ON_WM_DESTROY()
	ON_COMMAND(ID_EDIT_CLEARS, OnEditClearloop)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CLEARS, OnUpdateEditClearloop)
	ON_COMMAND(ID_EDIT_NEW, OnEditNewloop)
	ON_COMMAND(ID_EDIT_NEXT, OnEditNextloop)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEXT, OnUpdateEditNextloop)
	ON_COMMAND(ID_EDIT_PREVIOUS, OnEditPreviousloop)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PREVIOUS, OnUpdateEditPreviousloop)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_COMMAND(ID_PROCESS_CONVERSIONS_DOCUMENTSTOLTM, OnProcessConversionsDocumentstoltm)
	ON_COMMAND(ID_PROCESS_CONVERSIONS_DOCUMENTTOUTM, OnProcessConversionsDocumenttoutm)
	ON_COMMAND(ID_PROCESS_CONVERSIONS_TOUTM, OnProcessConversionsToutm)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_CONVERSIONS_DOCUMENTSTOLTM, OnUpdateProcessConversionsDocumentstoltm)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_CONVERSIONS_DOCUMENTTOUTM, OnUpdateProcessConversionsDocumenttoutm)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_CONVERSIONS_TOUTM, OnUpdateProcessConversionsToutm)
	ON_COMMAND(ID_PROCESS_AREA_INVERSE, OnProcessAreaInverse)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_AREA_INVERSE, OnUpdateProcessAreaInverse)
	ON_COMMAND(ID_PROCESS_REGISTER, OnProcessRegister)
	ON_COMMAND(ID_EDIT_REDROW, OnEditRedrow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REDROW, OnUpdateEditRedrow)
	ON_COMMAND(ID_EDIT_ADDROW, OnEditAddrow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_ADDROW, OnUpdateEditAddrow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEW, OnUpdateEditNewLoop)
	ON_COMMAND(ID_MAKEBLOCKFILE, OnMakeblockfile)
	ON_UPDATE_COMMAND_UI(ID_MAKEBLOCKFILE, OnUpdateMakeblockfile)
	ON_COMMAND(ID_PROCESS_COMPUTEDISTANCE, OnProcessComputedistance)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_COMPUTEDISTANCE, OnUpdateProcessComputedistance)
	ON_COMMAND(ID_PROCESS_BOUNDARYLENGTH, OnProcessBoundarylength)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_BOUNDARYLENGTH, OnUpdateProcessBoundarylength)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_REGISTER, OnUpdateProcessRegister)
	ON_COMMAND(ID_HELP_TRAVERSEHELP, OnHelpTraversehelp)
	ON_WM_CHAR()
	ON_COMMAND(ID_VIEW_PROPERTIES, OnViewProperties)
	ON_COMMAND(ID_VIEW_BOTTOMLEFT, OnViewBottomleft)
	ON_UPDATE_COMMAND_UI(ID_VIEW_BOTTOMLEFT, OnUpdateViewBottomleft)
	ON_COMMAND(ID_VIEW_BOTTOMRIGHT, OnViewBottomright)
	ON_UPDATE_COMMAND_UI(ID_VIEW_BOTTOMRIGHT, OnUpdateViewBottomright)
	ON_COMMAND(ID_VIEW_TOPLEFT, OnViewTopleft)
	ON_UPDATE_COMMAND_UI(ID_VIEW_TOPLEFT, OnUpdateViewTopleft)
	ON_COMMAND(ID_VIEW_TOPRIGHT, OnViewTopright)
	ON_UPDATE_COMMAND_UI(ID_VIEW_TOPRIGHT, OnUpdateViewTopright)
	ON_COMMAND(ID_EDIT_REMOVEROW, OnEditRemoverow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REMOVEROW, OnUpdateEditRemoverow)
	ON_COMMAND(ID_EDIT_MOVEROWUP, OnEditMoverowup)
	ON_UPDATE_COMMAND_UI(ID_EDIT_MOVEROWUP, OnUpdateEditMoverowup)
	ON_COMMAND(ID_EDIT_MOVEROWDOWN, OnEditMoverowdown)
	ON_UPDATE_COMMAND_UI(ID_EDIT_MOVEROWDOWN, OnUpdateEditMoverowdown)
	ON_NOTIFY_EX(TTN_NEEDTEXT, 0, OnToolTipNotify)
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CFormView::OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CFormView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CFormView::OnFilePrintPreview)

	ON_REGISTERED_MESSAGE( WM_FINDREPLACE, OnFindReplace )
	ON_MESSAGE(WM_USER_TRAVPROPS, OnPropUpdate) 
	ON_MESSAGE(WM_USER_GET_RESPONSE, OnGetResponse) 
	ON_MESSAGE(WM_USER_GET_COORDS1, OnClosingPoint1) 
	ON_MESSAGE(WM_USER_GET_COORDS2, OnClosingPoint2) 
	ON_WM_COPYDATA()
	ON_COMMAND(ID_ADDTOREPORT, OnAddtoreport)
	ON_UPDATE_COMMAND_UI(ID_ADDTOREPORT, OnUpdateAddtoreport)
	ON_WM_SETFOCUS()
	ON_COMMAND(ID_PROCESS_GROWEXTERNALTABLE, OnProcessGrowexternaltable)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_GROWEXTERNALTABLE, OnUpdateProcessGrowexternaltable)
	ON_COMMAND(ID_EDIT_EXCHANGECONTROLS, &CTravView::OnEditExchangecontrols)
	ON_UPDATE_COMMAND_UI(ID_EDIT_EXCHANGECONTROLS, &CTravView::OnUpdateEditExchangecontrols)
	ON_COMMAND(ID_PROCESS_TRAVERSESIMULATION, &CTravView::OnProcessTraversesimulation)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_TRAVERSESIMULATION, &CTravView::OnUpdateProcessTraversesimulation)
	ON_COMMAND(ID_EDIT_SELECTROWS, &CTravView::OnEditSelectrows)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SELECTROWS, &CTravView::OnUpdateEditSelectrows)
	ON_COMMAND(ID_PROCESS_AREAANDINVERSEBYSELECTION, &CTravView::OnProcessAreaandinversebyselection)
	ON_COMMAND(ID_COLOUR_TRAVERSECOLOURA, &CTravView::OnColourTraversecoloura)
	ON_COMMAND(ID_COLOUR_TRAVERSECOLOURB, &CTravView::OnColourTraversecolourb)
	ON_COMMAND(ID_COLOUR_HEADERROWS, &CTravView::OnColourHeaderrows)
	ON_COMMAND(ID_COLOUR_REVERSECOMPUTATION, &CTravView::OnColourReversecomputation)
	ON_COMMAND(ID_PROCESS_LOCKTHISTRAVERSE, &CTravView::OnProcessLockthistraverse)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_LOCKTHISTRAVERSE, &CTravView::OnUpdateProcessLockthistraverse)
	ON_COMMAND(ID_EXPORT_PTIDXYZ, &CTravView::OnExportPtidxyz)
	ON_COMMAND(ID_EXPORT_PTIDYXZ, &CTravView::OnExportPtidyxz)
	ON_COMMAND(ID_EXPORT_XYZPTID, &CTravView::OnExportXyzptid)
	ON_COMMAND(ID_EXPORT_YXZPTID, &CTravView::OnExportYxzptid)
	ON_COMMAND(ID_EXPORT_PTIDXYZC, &CTravView::OnExportPtidxyzc)
	ON_COMMAND(ID_EXPORT_PTIDYXZC, &CTravView::OnExportPtidyxzc)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_PTIDXYZ, &CTravView::OnUpdateExportPtidxyz)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_PTIDYXZ, &CTravView::OnUpdateExportPtidyxz)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_XYZPTID, &CTravView::OnUpdateExportXyzptid)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_YXZPTID, &CTravView::OnUpdateExportYxzptid)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_PTIDXYZC, &CTravView::OnUpdateExportPtidxyzc)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_PTIDYXZC, &CTravView::OnUpdateExportPtidyxzc)
	ON_COMMAND(ID_EDIT_TAGASRAY, &CTravView::OnEditTagasray)
	ON_UPDATE_COMMAND_UI(ID_EDIT_TAGASRAY, &CTravView::OnUpdateEditTagasray)
	ON_COMMAND(ID_PROCESS_COMPUTEFINALTRAVERSE, &CTravView::OnProcessComputefinaltraverse)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_COMPUTEFINALTRAVERSE, &CTravView::OnUpdateProcessComputefinaltraverse)
	ON_COMMAND(ID_PROCESS_WRITECSV, &CTravView::OnProcessWritecsv)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_WRITECSV, &CTravView::OnUpdateProcessWritecsv)
	ON_COMMAND(ID_PROCESS_EXPORTTOEXCEL, &CTravView::OnProcessExporttoexcel)
	ON_WM_KILLFOCUS()
	ON_COMMAND(ID_SETTINGS_OUTPUTFORMATS, &CTravView::OnSettingsOutputformats)
	END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTravView diagnostics

#ifdef _DEBUG
void CTravView::AssertValid() const
{
	CFormView::AssertValid();
}

void CTravView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG
/////////////////////////////////////////////////////////////////////////////
// CTravView message handlers
void CTravView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	CFormView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}
void CTravView::OnInitialUpdate() 
{
	m_pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	m_pWnd = (CMainFrame*)AfxGetMainWnd();
	m_pWnd->m_travHandle = this->m_hWnd;
	m_pDoc = GetDocument();
	CFormView::OnInitialUpdate();
	m_sFixedAzim.Format(IDS_FIXED_ITEM);
	m_Ray.Format(IDS_RAY_OR_SS);
	if(!CheckOpenPermission(m_pApp->m_AllowedUsers, m_pApp->m_AllowedUsers.GetSize() > 0))
		exit(0);
	MenuPopUp(m_menuPopup);//popup menu
	if(m_pDoc->m_FirstPropertyIndex == 0)
		m_pDoc->m_FirstPropertyIndex =  PROPDATA::Index ;

	//initialise traverse loop

	int i = m_ToolTips.Create(this);
	m_ToolTips.AddTool(&m_ts, LPSTR_TEXTCALLBACK);
	m_ToolTips.SetDelayTime(100);
	m_ToolTips.SendMessage(TTM_SETDELAYTIME, TTDT_AUTOPOP, SHRT_MAX);
	
	SetValues();
	InitGrid();

//	SetTableColWidths();

}
void CTravView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo) 
{
	CFormView::OnPrepareDC(pDC, pInfo);
	if(pInfo == NULL)
		return;
	m_StartRow = CPrintingColumns::RowsPerPage * (pInfo->m_nCurPage - 1);
}
void CTravView::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{
	int nCols = m_ts.GetCols();
	for(int i = 0; i < nCols; i++)
		m_ColsToPrint[i] = m_pTravObj->ColumnWidth[i + nCols + 1];
	TablePrint(m_ts, pDC, pInfo, m_ColsToPrint, m_pDoc, m_pDoc->m_HFArray, FALSE);
	CFormView::OnPrint(pDC, pInfo);
}
void CTravView::OnAdjustmentBowditch() 
{
	m_Bowditch = !m_Bowditch;
	m_Transit = !m_Transit;
	m_AdjustmentType = m_Bowditch ? BOWDITCH : TRANSIT;

}
void CTravView::OnAdjustmentTransit() 
{
	m_Transit = !m_Transit;
	m_Bowditch = !m_Bowditch;
	m_AdjustmentType = m_Transit ? TRANSIT : BOWDITCH;
}
void CTravView::OnUpdateAdjustmentBowditch(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_Bowditch);	
}
void CTravView::OnUpdateAdjustmentTransit(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_Transit);	
	
}
void CTravView::OnCorrectionsDistanceSlope() 
{
	m_Slope = !m_Slope;	
}
void CTravView::OnUpdateCorrectionsDistanceSlope(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_Slope);	
}
void CTravView::OnCorrectionsDistanceMeansealevel() 
{
	m_MeanSeaLevel = !m_MeanSeaLevel;	
}
void CTravView::OnUpdateCorrectionsDistanceMeansealevel(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_MeanSeaLevel);	
	
}
void CTravView::OnCorrectionsDistanceCombinedcurvture() 
{
	m_CombinedCorrection = !m_CombinedCorrection;	
}
void CTravView::OnUpdateCorrectionsDistanceCombinedcurvture(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_CombinedCorrection);	
	
}
void CTravView::OnCorrectionsDistanceZeroconstant() 
{
	m_ZeroToDistance = !m_ZeroToDistance;	
}
void CTravView::OnUpdateCorrectionsDistanceZeroconstant(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_ZeroToDistance);	
}
void CTravView::OnCorrectionsAzimuthTt() 
{
	m_TmtAzimuth = !m_TmtAzimuth;	
}
void CTravView::OnUpdateCorrectionsAzimuthTt(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_TmtAzimuth);	
}
void CTravView::OnCorrectionsAzimuthConvegence() 
{
	m_Convergence = !m_Convergence;	
}
void CTravView::OnUpdateCorrectionsAzimuthConvegence(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_Convergence);	
}
void CTravView::OnCorrectionsAngleZeroconstant() 
{
	m_ZeroToAngle = !m_ZeroToAngle;	
}
void CTravView::OnUpdateCorrectionsAngleZeroconstant(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_ZeroToAngle);	
}
void CTravView::OnCorrectionsAngleTt() 
{
	m_TmtAngle = !m_TmtAngle;	
}
void CTravView::OnUpdateCorrectionsAngleTt(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_TmtAngle);	
}
BEGIN_EVENTSINK_MAP(CTravView, CFormView)
    //{{AFX_EVENTSINK_MAP(CTravView)
	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, 71 /* EnterCell */,  CTravView::OnEnterCellMsflexgridTrav, VTS_NONE)
	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, 72 /* LeaveCell */,  CTravView::OnLeaveCellMsflexgridTrav, VTS_NONE)
	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, -603 /* KeyPress */,  CTravView::OnKeyPressMsflexgridTrav, VTS_PI2)
	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, -605 /* MouseDown */,  CTravView::OnMouseDownMsflexgridTrav, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, -606 /* MouseMove */,  CTravView::OnMouseMoveMsflexgridTrav, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, -607 /* MouseUp */,  CTravView::OnMouseUpMsflexgridTrav, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, 70 /* RowColChange */,  CTravView::OnRowColChangeMsflexgridTrav, VTS_NONE)
//	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, -600 /* Click */,  CTravView::OnClickMsflexgridTrav, VTS_NONE)
	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, DISPID_DBLCLICK, CTravView::DblClickMsflexgridTrav, VTS_NONE)
	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, DISPID_CLICK, CTravView::ClickMsflexgridTrav, VTS_NONE)
	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, 69, CTravView::SelChangeMsflexgridTrav, VTS_NONE)
	ON_EVENT(CTravView, IDC_MSFLEXGRID_TRAV, DISPID_MOUSEMOVE, CTravView::MouseMoveMsflexgridTrav, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
END_EVENTSINK_MAP()
	//}}AFX_EVENTSINK_MAP

void CTravView::OnClickMsflexgridTrav() 
{
	if(m_AreaCommand)
	{
		CopyPoint();
		MovePoint();
		GetCellStates();
	}
	else if(m_ParcelCmd)
		OnPick();

	m_CurrentRow = m_ts.GetRow();

}

void CTravView::OnEnterCellMsflexgridTrav() 
{	if(m_bRedundant || m_TravObjLock)
		return;
	if(m_endRowOfTraverse != -1)
		return;
	// initialise row parameters
	SetColors();// set cell color;
	m_bearingrow = GetBearingRow();
	m_anglerow = GetAngleRow();
	m_backbearingrow = GetBackbearingRow();
	long c = m_ts.GetCol();
	long rw = m_ts.GetRow();

	if(!m_ts.GetText().IsEmpty())
	{
		m_textString = m_ts.GetText();
		return;// cell not blank
	}
				// setting or getting cell states		
				// enter predictive mode!
	m_textString.Empty();
	if(m_pDoc->m_demPredictive == normal)
		return;
		m_textString = m_TP.PredictWord(m_ts, rw);

	switch (c)
	{
	case 1:
	break;
	case 3:
	case 4:
	case 5:
	case 6:
	m_ts.SetRow(m_bearingrow);//no matter which row, distance must
								// be on bearing row
	break;
	case 11:
	case 12:
	{
		if(rw == m_bearingrow)
			SetColors();
		m_textString = m_TP.PredictWord(m_ts, 4L);
		m_ts.SetText(m_textString);
	}
	break;
	case 13:
		{
	m_textString.Empty();
	long rs;
	if(rw <= 5L)
		rs = rw;// retain at row 4 for control
	else
	//get row of distance no matter which row is clicked
	rs = m_bearingrow;

	if(m_ts.GetTextMatrix(rs, c) != _T(""))
		return;
	else
		m_ts.SetRow(rs);
	m_textString = m_TP.PredictWord(m_ts, 4L);
	m_ts.SetText(m_textString);//initialise cell
	}
	ClipRow();
	break;
	case 14:
		{
			m_textString.Empty();
			m_textString = GetPointSerialCount();
			m_ts.SetTextMatrix(GetBearingRow(), 14L, m_textString);
			ClipRow();
		}
	}
}
void CTravView::OnLeaveCellMsflexgridTrav() 
{
	if(m_bRedundant || m_TravObjLock)
		return;// prevents trav editing and redundant editing
	if(m_endRowOfTraverse != -1)
		return;

	if(m_TraverseSimulation)
		Simulate();// simulate traverse data from coordinates
	else 
	{
		Process();// prcess coordinates from field data
	}
	GetCellStates();

}
void CTravView::OnKeyPressMsflexgridTrav(short FAR* KeyAscii) 
{
	UINT nChar = *KeyAscii;
	m_TP.KeyPress(m_ts, m_textString, nChar);

	switch (nChar)
	{
	case VK_RETURN:
//	case VK_F1:
//	case VK_F10:
//		movecol();
		break;
	case VK_F12:// write a line to file
		OnPick();
		break;
	}
}
 void CTravView::movecol()
 {
 	long c = m_ts.GetCol();
	
 	switch (c)
 	{
 	case 0:
 		break;
 	case 1://backbearing, bearing and angle
 		if(m_ts.GetText()!= _T(""))
 			m_ts.SetCol(4L);
 		break;
 	case 4://distance
 		if(m_ts.GetText()!= _T(""))
 			m_ts.SetCol(1L);
 		break;
 	case 11://northing
 		if(m_ts.GetText()!= _T(""))
 			m_ts.SetCol(12L);
 		break;
 	case 12://easting
 		if(m_ts.GetText()!= _T(""))
 			m_ts.SetCol(11L);
 		break;
 	case 14:
 		break;
 	default:
 		m_ts.SetCol(c - 1L);
 		break;
 	}
 
 }
void CTravView::SetTableColWidths()
{		
	TableColumnWidths(m_ts, m_CaptionArray, m_pTravObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();
}
void CTravView::InitGrid ()
{
	m_ts.SetCellAlignment (3);
	m_ts.SetWordWrap (TRUE);
	m_ts.SetSelectionMode(0);//free
	CString str;
	m_ts.SetCols(15L);
	int nrows = GetBearingRow(m_TravPointIndex) + 1;
	m_ts.SetRows(nrows);
	m_CurrentRow = nrows;
	nrows--;

	m_ts.SetFixedRows(0);
	m_ts.SetFillStyle(1);
	if(m_pTravObj == NULL)
	{
	m_TravPointIndex = 0;
	m_pTravObj = new CTravObj();
	m_ts.Clear();// for new traverse
	m_GridText.Empty();
	str.Format(IDS_TRAV_HEADER1);
	m_GridText+=str;
	str.Format(IDS_TRAV_HEADER2);
	m_GridText+=str;
	if(m_pDoc->m_LinearUnit)
	str.Format(IDS_TRAV_HEADER3M);
	else
	str.Format(IDS_TRAV_HEADER3F);
	m_GridText+=str;
	m_ts.SetRow(0);
	m_ts.SetCol(0);
	m_ts.SetRowSel(nrows);
	m_ts.SetColSel(14L);
	m_ts.SetForeColorFixed(7);
	m_ts.SetClip(m_GridText);
	GetCellStates();// to save the current table states
//	OnViewTraverseproperties(); 
	updateTrav();
	}
	else
		SetCellStates();
		
	m_ts.SetFixedRows(3);
	m_ts.SetFillStyle(0);
	m_ts.SetCol(0L);
	m_ts.SetRow(nrows);
	m_ts.SetRowSel(nrows);
	m_ts.SetColSel(0L);
	SetTableColWidths();

}
void CTravView::Simulate() 
{		
	if(m_ts.GetText() == _T(""))
		return;
	long rw = m_ts.GetRow();
	long col = m_ts.GetCol();
//	int index;
//	double bbearing;
	m_bearingrow = GetBearingRow();
	m_backbearingrow = GetBackbearingRow();
	switch (rw)
	{
		case 0:// on 
		case 1:// heading
		case 2:// rows
		return; 
		case 3:// first row with point index = 0
		{
		if(col == 13)
		{
			CheckOpeningTag();
		}

		else if(col == 11) 
			xysuvice1(3L, 4L);
		else if(col == 12) 
			xysuvice1(3L, 4L);
		return;
		}
		case 4: //second row
		{
		m_bearingrow = 4;
		m_ts.SetTextMatrix(GetBearingRow(), 0L, m_ts.GetTextMatrix(3L, 13L));
		if(col == 13)
		{
			m_BackPointId = m_ts.GetText();
			CheckOpeningTag();
		}
		else if(col == 11L || col == 12L) 
			xysuvice1(3L, 4L);
		else if(col == 4) 
			m_ObservedDistance = m_ts.GetText();
		return;
		}
		case 5: //third row control/check point
		{
		m_ts.SetTextMatrix(5L, 0L, m_ts.GetTextMatrix(4L, 13L));
		if(col == 13)
		{
			m_ObservedPointId = m_ts.GetText();
			CheckOpeningTag();
		}
		else if(col == 11L || col == 12L) 
			xysuvice(4L, 5L);
		return;
		}
		default://rows beyond 5
		{
		if(col == 13)//column 13 
		{
			m_ObservedPointId = m_ts.GetText();
			if(GetCoordinates(m_ts.GetText()))
			{
				m_ts.SetTextMatrix(rw, 11L, m_northing);
				m_ts.SetTextMatrix(rw, 12L, m_easting);
			}
		}
		else if(col == 11L || col == 12L) 
			reversexy();

		}
	}
}
void CTravView::RunThrough(int StartIndex, int EndIndex)
{
	// Recomputes traverse 
	long ra, rb;
	CString s, str;

	for(long i = StartIndex; i <= EndIndex; i++)
	{
		
		ra = GetAngleRow(i);
		rb = GetBearingRow(i);
		m_ts.SetRow(ra); m_ts.SetCol(1L); //goto next angle row
		m_ts.SetRow(rb); m_ts.SetCol(3L);// goto distance column
		m_ts.SetCol(5L);// compute next coordinates
	}

		GetXError();// call as a process
		GetYError();// call as a proces
		for(long r = m_ts.GetRows() - 6; r < m_ts.GetRows(); r++)
			if(m_ts.GetTextMatrix(r, 11L) == " Accuracy : 1")
				return;
		m_endRowOfTraverse = m_ts.GetRows()-1;
		GettingSpaceForAccuracyComputations = TRUE;
		OnEditAddrow();
		str=_T(" Accuracy : 1");
		m_ts.SetTextMatrix(m_bearingrow, 11L, str);
		str.Format(_T("%10d"),m_LinearError);
		m_ts.SetTextMatrix(m_bearingrow, 12L, str);
		GetCellStates();
		return;
	
}
void CTravView::Process() 
{		
	if(m_ts.GetText() == _T(""))
		return;
	long rw = m_ts.GetRow();
	long col = m_ts.GetCol();
	int index;
	double bbearing;
	m_bearingrow = GetBearingRow();
	m_backbearingrow = GetBackbearingRow();
	switch (rw)
	{
		case 0:// on 
		case 1:// heading
		case 2:// rows
		return; 
		case 3:// first row with point index = 0
		{
		if(col == 0) 
		{
			m_ObservingPointId = m_ts.GetText();
		}

		else if(col == 11) 
			xysuvice1(3L, 4L);
		else if(col == 12) 
			xysuvice1(3L, 4L);
		return;
		}
		case 4: //second row
		{
		m_bearingrow = 4;
		m_ts.SetTextMatrix(GetBearingRow(), 0L, m_ts.GetTextMatrix(3L, 13L));
		if(col == 13)
		{
			m_BackPointId = m_ts.GetText();
		}
		else if(col == 0) 
			m_ObservingPointId = m_ts.GetText();	
		else if(col == 11L || col == 12L) 
			xysuvice1(3L, 4L);
		else if(col == 4) 
			m_ObservedDistance = m_ts.GetText();
		return;
		}
		case 5: //third row control/check point
		{
		m_ts.SetTextMatrix(5L, 0L, m_ts.GetTextMatrix(4L, 13L));
		if(col == 13)
		{
			m_ObservedPointId = m_ts.GetText();
		//	CheckOpeningTag();
		}
		else if(col == 0) 
		{
			m_ObservingPointId = m_ts.GetText();
		}
		else if(col == 1) 
			{
				if(m_ts.GetRow() == GetBearingRow())
				{
				m_ObservedBearing = m_ts.GetText();
				}
			}
		else if(col == 11L || col == 12L) 
			xysuvice(4L, 5L);
		return;
		}
		default://rows beyond 5
		{
			// traverse computation
			if(col == 13)//column 13 
				{
					m_ObservedPointId = m_ts.GetText();
					if(GetCoordinates(m_ts.GetText()))
						{
							m_ts.SetTextMatrix(rw, 11L, m_northing);
							m_ts.SetTextMatrix(rw, 12L, m_easting);
						}
				}
			else if(col == 0)//column 0 From Station
				{
					m_ObservingPointId = m_ts.GetText();
					if(GetCoordinates(m_ts.GetText()))
						{
						easting = fabs(s2d(m_easting));
						northing = fabs(s2d(m_northing));
						}
				}
			else if(col == 1 )//column 1 (bb, an, b)
				{

					if(rw == m_anglerow)
						{
							CString s1, s2, str = m_ts.GetText();
							if(str.Find('-') != -1)
							{
								int curPos= 0;
								s2= str.Tokenize(_T("-"),curPos);// get fore direction
								s1 = str.Tokenize(_T("-"),curPos); // get back direction
								CDms d1(s1);
								CDms d2(s2);
								d2 -= d1;
								m_ts.SetText(d2.m_sResult);
							}
							m_angle = ator(m_ts.GetText());
							if(!CorrectAngle())
								m_ts.SetText(atodms(m_ts.GetText()));
							long nr, bbr = rw -1;
							if( (nr = CheckForRay()) != 0)
								bbr = GetBackbearingRow(nr);
							// get previous back bearing
							bbearing = ator(m_ts.GetTextMatrix(bbr, 1L));
							m_bearing = bbearing + m_angle;
							if(m_bearing > 2*PI)
								m_bearing = m_bearing - 2*PI;
							m_ts.SetTextMatrix(GetBearingRow(), 1L, rtodms(m_bearing));
							index = GetIndex();
							bdsuvice(index);


						}				

					}
				else if(col == 3)//column 3 end fixed azimuth with 
					{
						GetAziError();// call as a process
						index = GetIndex();
						bdsuvice(index);//update bearing and distance
					}
				else if( col == 4)//distance column
					{
					m_ts.SetRow(GetBearingRow());// must always be on bearing row
					index = GetIndex();
					bdsuvice(index);
					}
				else if( col == 5)//total distance correctioncolumn
					{
					double d, dc;// distance in col 4, correction in col 5
					CString s;
					if(!m_ts.GetTextMatrix(GetBearingRow(), 4L).IsEmpty())
					{
						dc = s2d(m_ts.GetTextMatrix(GetBearingRow(), 5L));
						d = s2d(m_ts.GetTextMatrix(GetBearingRow(), 4L));
						s.Format(_T("%-13.4f"), d + dc);
						m_ts.SetTextMatrix(GetBearingRow(), 6L, s);
					}

					}
				BOOL cp1, cp2;
//		double br;
				if(m_ts.GetRows() <= 9)
					CheckOpeningTag();
				else if(m_ts.GetRows() > 9)
					CheckClose();

				cp1 = m_ts.GetTextMatrix(m_bearingrow - 3, 13L).CompareNoCase(m_ClosingPointOne) == 0;
				cp2 = m_ts.GetTextMatrix(m_bearingrow, 13L).CompareNoCase(m_ClosingPointTwo) == 0;
				bool nb = !m_ts.GetTextMatrix(m_bearingrow, 1L).IsEmpty();
				double x1, y1, x2, y2;
				if(nb && cp1 && cp2)
					{
					m_ReCompute = TRUE;
					x1 = s2d(m_ts.GetTextMatrix(m_bearingrow - 3, 12L));
					y1 = s2d(m_ts.GetTextMatrix(m_bearingrow - 3, 11L));
					x2 = s2d(m_ts.GetTextMatrix(m_bearingrow, 12L));
					y2 = s2d(m_ts.GetTextMatrix(m_bearingrow, 11L));
					m_ts.SetTextMatrix(GetBearingRow(), 3L, rtodms(bfrxy(x1, y1, x2, y2))+ m_sFixedAzim );

					m_startIndex = 1;
					m_endIndex = GetIndex(m_ClosingPointOne);
					GetAziError();// call as a process/adjust bearings
			
					return;
				}
			}
		}
	}
void CTravView::bdsuvice(int index)
{
// to be sure point id is entered
// are bearing and distances entered?
//		index = GetIndex(str);
    long ind, ic;
	if(m_ts.GetTextMatrix(GetBearingRow(index),13L).IsEmpty())
		return;
	ind = index - 1;
	if((ic = CheckForRay()) != 0)
		ind = ic;// return previous point index
	if(!GetCoordinates(ind-1))// previous coordinates
		return;
 	if(!Getb(index))
		return;// current bearing
	if(!Getd(index))
		return;// current distance
	

	CString string;
	if(index == 0)
	{
	string.Format(_T("%-13.4f"), northing);
	m_ts.SetTextMatrix(5L, 11L, string);
	string.Format(_T("%-13.4f"),easting);
	m_ts.SetTextMatrix(5L, 12L, string);
	}
	else 
	{
// compute current coordinates
	easting = eastings();
	northing = northings();

	string.Format(_T("%-13.4f"), northing);
	m_ts.SetTextMatrix(GetBackbearingRow(), 11L, string);
	string.Format(_T("%-13.4f"),easting);
	m_ts.SetTextMatrix(GetBackbearingRow(), 12L, string);
	}
	GetCellStates();
}
void CTravView::reversexy()
{
	//get coordinates from current backbearingrow(row2)
	// and previous backbearing row(row1)
	CString str;
	BOOL f1 = m_ts.GetTextMatrix(GetBackbearingRow() - 3L, 11L) == _T("");
	BOOL f2 = m_ts.GetTextMatrix(GetBackbearingRow() - 3L, 12L) == _T("");
	BOOL f3 = m_ts.GetText() == _T("");
	BOOL f4 = m_ts.GetText() == _T("");

	if (!f1 && !f2 && !f3 && !f4)
		{
		easting2 = s2d(m_ts.GetTextMatrix(GetBackbearingRow() - 3L, 12));
		easting3 = s2d(m_ts.GetTextMatrix(GetBackbearingRow() - 3L, 12));
		northing2 = s2d(m_ts.GetText());
		northing3 = s2d(m_ts.GetText());
// coordinate simulations
		m_YError.Format(_T("%f"),m_yerror * m_TravPointIndex);
		m_XError.Format(_T("%f"),m_xerror * m_TravPointIndex);
		m_ts.SetTextMatrix(GetAngleRow(), 11L, m_YError);
		m_ts.SetTextMatrix(GetAngleRow(), 12L, m_XError);
		str.Format(_T("%-12.4f"),northing3 - double(m_yerror * m_TravPointIndex));
		m_ts.SetTextMatrix(GetBackbearingRow(), 11L, str);
		str.Format(_T("%-12.4f"),easting3 - m_xerror * double(m_TravPointIndex));
		m_ts.SetTextMatrix(GetBackbearingRow(), 12L, str);
//		write bearing into corrected positions
// azimuth simulation
		CDms dms(bfrxy(easting2, northing2, easting3, northing3));
		m_ts.SetTextMatrix(GetBearingRow(), 3L, dms.m_sResult);//computed
		float berror = float(m_AzimuthErrorPS * m_TravPointIndex);
		double bearing = dms.radian + berror;
		str = rtodms(bearing);
		m_ts.SetTextMatrix(GetBearingRow(), 1L, str);//observed
		str.Format(_T("%06.3f\""), berror);
		m_ts.SetTextMatrix(GetBearingRow(), 2L, str);//error
// distance simulation
		m_distance = dfrxy(easting2, northing2, easting3, northing3);
		m_ObservedDistance.Format(_T("%-12.4f"),m_distance);
		str.Format(_T("%-12.4f"),m_distance - sqrt(pow(m_xerror, 2) + pow(m_yerror, 2)) );
		m_ts.SetTextMatrix(GetBearingRow(), 4L, str);//observed
		str.Format(_T("%-12.4f"),sqrt(pow(m_xerror, 2) + pow(m_yerror, 2)) );
		m_ts.SetTextMatrix(GetBearingRow(), 5L, str);// distance error
		m_ts.SetTextMatrix(GetBearingRow(), 6L, m_ObservedDistance);// computed

		m_ts.SetTextMatrix(GetBearingRow(), 0L, m_ts.GetTextMatrix(GetBearingRow() - 3, 13L));
// angle simulation
		{
			CDms pb(m_ts.GetTextMatrix(GetBearingRow() - 3 , 3L));// previous bearing
			double b = pb.radian > PI?pb.radian - PI:pb.radian + PI;
			CDms bb(b);
			dms-=bb;
			dms.normalize();
			m_ts.SetTextMatrix(GetAngleRow(), 1L, dms.m_sResult);
		}
		GetCellStates();
		
		}
	return;
}
void CTravView::xysuvice(long row1, long row2)
{
	CString str, s;
	BOOL f1 = m_ts.GetTextMatrix(row1, 11L) == _T("");
	BOOL f2 = m_ts.GetTextMatrix(row1, 12L) == _T("");
	BOOL f3 = m_ts.GetTextMatrix(row2, 11L) == _T("");
	BOOL f4 = m_ts.GetTextMatrix(row2, 12L) == _T("");

	if (!f1 && !f2 && !f3 && !f4)
		{
		easting2 = s2d(m_ts.GetTextMatrix(row1, 12));
		easting3 = s2d(m_ts.GetTextMatrix(row2, 12));
		northing2 = s2d(m_ts.GetTextMatrix(row1, 11));
		northing3 = s2d(m_ts.GetTextMatrix(row2, 11));
		m_distance = dfrxy(easting2, northing2, easting3, northing3);
		m_bearing = bfrxy(easting2, northing2, easting3, northing3);
		m_ObservedBearing = rtodms(m_bearing);
		m_ObservedBearing += m_sFixedAzim;
		m_ObservedDistance.Format(_T("%-11.4f"),m_distance);
		m_ts.SetTextMatrix(GetBearingRow(), 1L, m_ObservedBearing);
		m_ts.SetTextMatrix(GetBearingRow(), 3L, m_ObservedBearing);
		m_ts.SetTextMatrix(GetBearingRow(), 4L, m_ObservedDistance);
		m_ts.SetTextMatrix(GetBearingRow(), 0L, m_ts.GetTextMatrix(4L, 13L));
// comput angle for check		
	//	if(m_ts.GetTextMatrix(4L, 1L).IsEmpty())
		{
			s = m_ts.GetTextMatrix(4L, 3L);
			if(s.Find(str) != -1)
				s = s.Left(s.GetLength() - str.GetLength());

		double br = ator(s);
		if(br <= PI)
			br+=PI;
		else
			br-=PI;
		br = m_bearing - br;
		if(br < 0.0)
			br+=2.0 * PI;
		m_ts.SetTextMatrix(row1, 1L,"(" + rtodms(br) + ")CA");
		}
		GetCellStates();
		
		}
	return;
}
void CTravView::xysuvice1(long row1, long row2)
{
	BOOL f1 = m_ts.GetTextMatrix(row1, 11L) == _T("");
	BOOL f2 = m_ts.GetTextMatrix(row1, 12L) == _T("");
	BOOL f3 = m_ts.GetTextMatrix(row2, 11L) == _T("");
	BOOL f4 = m_ts.GetTextMatrix(row2, 12L) == _T("");

	if (!f1 && !f2 && !f3 && !f4)
		{
		easting1 = s2d(m_ts.GetTextMatrix(row1, 12));
		easting2 = s2d(m_ts.GetTextMatrix(row2, 12));
		northing1 = s2d(m_ts.GetTextMatrix(row1, 11));
		northing2 = s2d(m_ts.GetTextMatrix(row2, 11));
		m_distance = dfrxy(easting1, northing1, easting2, northing2);
		m_bearing = bfrxy(easting1, northing1, easting2, northing2);
		m_ObservedBearing = rtodms(m_bearing);
		m_ObservedDistance.Format(_T("%-11.4f"),m_distance);
		m_ts.SetTextMatrix(GetAngleRow(), 3L, m_ObservedBearing);
		m_ts.SetTextMatrix(GetAngleRow(), 4L, m_ObservedDistance);
		m_ts.SetTextMatrix(GetAngleRow(), 0L, m_ts.GetTextMatrix(3L, 13L));
		}
}
LPCTSTR CTravView::travprompt()
{
	
	UINT pID;
	CString to, string = _T("");
	long rw = m_ts.GetMouseRow();
    int mc = m_ts.GetMouseCol();
	to.LoadString(IDS_TO);

	switch(mc)
	{
	default:
		pID = IDS_PROMPT_DEFAULT;
		break;
	case 0:
	{

		if (m_TravPointIndex == 0)
			pID = IDS_PROMPT_INITPOINT;
		else if (m_TravPointIndex == 1)
			pID = IDS_PROMPT_BACKPOINT;
		else
			pID = IDS_PROMPT_OBSERVINGPOINT;
		break;
	}
	case 1:
	{		
  		if (rw == m_bearingrow)
		{
		pID = IDS_PROMPT_BEARING;
		string = GetName() + to + GetName(13L);
		}
	else if (rw == m_anglerow)
		{
		pID = IDS_PROMPT_ANGLE;
		string = GetName();
		}
	else
		{
		pID = IDS_PROMPT_BACKBEARING;
		string = GetName() + to + GetName(13L);
		}
	}
	break;
	case 4:
	{
		string = GetName() + to + GetName(13L);
		pID = IDS_PROMPT_DISTANCE;
		break;
	}
	case 5:
	{
		string = GetName() + to + GetName(13L);
		pID = IDS_PROMPT_CORRECTION;
		break;
	}
	case 11:
	{
		if(rw == 3 || rw == 4 || rw == 5)
		{
			string = m_ts.GetTextMatrix(rw, 13L);
			pID = IDS_PROMPT_NORTHING; 
		}
		else
		{
			string = GetName(13L);
			pID = IDS_NORTHING; 
		}
		break;
	}
	case 12:
	{
		if(rw == 3 || rw == 4 || rw == 5)
		{
			string = m_ts.GetTextMatrix(rw, 13L);
			pID = IDS_PROMPT_EASTING; 
		}
		else
		{
			string = GetName(13L);
			pID = IDS_EASTING; 
		}
		break;
	}
	case 13:
		if(rw == 3)
			pID = IDS_CHECKING;
		else if(rw == 4)
			pID = IDS_ENTER_OPOINT1;
		else if(rw == 5)
			pID = IDS_ENTER_OPOINT2;
		else
			pID = IDS_PROMPT_OBSERVEDPOINT;
		break;
	case 14:
	{
		string = GetName(13L);
		pID = IDS_PROMPT_SERIAL;
		break;
	}
	}
	
	switch(mc)
	{
	default:
		m_promptString.Empty();
		break;
	case 2:
	case 3:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	m_promptString.Format(pID);
		break;
	case 0:
	case 1:
	case 4:
	case 5:
	case 11:
	case 12:
	case 13:
	case 14:
	m_promptString.Format(pID, string);
	}


	CString sRow; sRow.Format(_T(" Currently Selected: Row %d"), m_CurrentRow);
	m_promptString.Append(sRow);

    return (m_promptString.GetBuffer(m_promptString.GetLength()));

}
double CTravView::ator(CString string)// string in dms
{
	CDms dms(string);
	return dms.radian;
}
double CTravView::atob(double pbearing, double angle)
{
	return m_geometry.AngleToBearing(pbearing, angle);
	
}
double CTravView::dfrxy(double X1, double Y1, double X2, double Y2)
{
	return m_geometry.DistanceFromXY(X1, Y1, X2, Y2);
}
double CTravView::bfrxy(double X1, double Y1, double X2, double Y2)
{//compute bearing from x1, y1, x2, y2
	return m_geometry.BearingFromXY(X1, Y1, X2, Y2);
}
double CTravView::afrxy(double X1, double Y1, double X2, double Y2, double X3, double Y3)
{//comput angle from x1, y1, x2, y2
	return m_geometry.AngleFromXY(X1, Y1, X2, Y2, X3, Y3);
}
double CTravView::eastings()
{
	double deltax = m_distance * sin(m_bearing);
	CString string;
	string.Format(_T("%-7.4f"),deltax);
	m_ts.SetTextMatrix(m_bearingrow, 9L, string);
	easting += deltax;// new easting
	long index = GetIndex(m_ts.GetTextMatrix(GetBearingRow(), 13L));
	string.Format(_T("%-10.4f"),PartialSumEastingToPoint(index));
	m_ts.SetTextMatrix(m_bearingrow, 10L,string);
	return easting;

}
double CTravView::northings()
{
	double deltay = m_distance * cos(m_bearing);
	CString string;
	string.Format(_T("%-7.4f"),deltay);
	m_ts.SetTextMatrix(m_bearingrow, 7L, string);
	northing += deltay;// new northing
	long index = GetIndex(m_ts.GetTextMatrix(GetBearingRow(), 13L));
	string.Format(_T("%-10.4f"),PartialSumNorthingToPoint(index));
	m_ts.SetTextMatrix(m_bearingrow, 8L, string);
	return northing;

}
CString CTravView::rtodms(double radian)
{
	// converts radians to deg min seconds
	CDms dms(radian);
//	return dms.rtodms(radian);
	return dms.m_sResult;

}
CString CTravView::atodms(CString string)
{
	CDms dms(string);
	return dms.m_sResult;
//	return dms.atodms(string);
}
void CTravView::GetAziError()// call as a process
{
// computes bearing error
	CString s = m_ts.GetTextMatrix(m_bearingrow, 3L);
	if(s.Find(m_sFixedAzim) == -1)
		return;
	s = s.Left(s.GetLength() - m_sFixedAzim.GetLength());
	CDms co(m_ts.GetTextMatrix(m_bearingrow, 1L));//computed
	CDms ob(s);//observed
	if(co == ob)
		return;
	CDms ae = ob - co;//azimuth error in dms
// common codes 
		//current bearing index
	m_eAzimuthIndex = m_bearingrow / 3 - 1;
	CString s1, s2;
// search for previously known bearing index
	long i;
	for( i = m_bearingrow - 2; i > 0; i--)
		if(m_ts.GetTextMatrix(i, 3L).Find(m_sFixedAzim) != -1)
			break;
	if(i == 0)
		return;
	m_sAzimuthIndex = i / 3 - 1;
	
	//number of azimuth interval
	m_NumberOfStations = m_eAzimuthIndex - m_sAzimuthIndex;
	m_TotalAzimuthError = ae.degree*60*60 + ae.minute*60 + ae.second;//in seconds
	m_TotalAzimuthError *=ae.neg;
	//error per station 
	m_AzimuthErrorPS = m_TotalAzimuthError / float(m_NumberOfStations);
	if(m_pTravLoop)
	{
	m_pTravLoop->m_AzimEPS.Format(_T("%8.3f"),m_AzimuthErrorPS);
	m_pTravLoop->m_AzimError.Format(_T("%8.3f"),m_TotalAzimuthError);
	m_pTravLoop->m_nStations = m_NumberOfStations;
	}

	OnChangeAzierrorPs();
}
void CTravView::GetXError()// call as a process
{
	long row = GetBearingRow(m_endIndex+1) - 3L;
	m_xerror = s2d(m_ts.GetTextMatrix(row, 12L)) - s2d(m_ts.GetTextMatrix(row - 2, 12L));
	m_XError.Format(_T("%f"),m_xerror);
	if(m_pTravLoop)
		m_pTravLoop->m_xError = m_XError;
	OnChangeXerror();
	if(m_yerror != 10000000)
	{
	m_LinearError = int(1.0 / sqrt(pow(m_xerror,2.0) + pow(m_yerror,2.0)));
	m_LinearError*=TotalDistanceToPoint(m_eAzimuthIndex);
	if(m_pTravLoop)
		m_pTravLoop->m_LinearError = m_LinearError;
	}
}
void CTravView::GetYError()// call as a proces
{
	long row = GetBearingRow(m_endIndex+1) - 3L;
	m_yerror = s2d(m_ts.GetTextMatrix(row, 11L)) - s2d(m_ts.GetTextMatrix(row - 2, 11L));
	m_YError.Format(_T("%f"),m_yerror);
	if(m_pTravLoop)
		m_pTravLoop->m_yError = m_YError;

	OnChangeYerror();
	if(m_xerror != 10000000)
	{
	m_LinearError = int(1.0 / sqrt(pow(m_xerror,2.0) + pow(m_yerror,2.0)));
	m_LinearError*=TotalDistanceToPoint(m_eAzimuthIndex);
	if(m_pTravLoop)
		m_pTravLoop->m_LinearError = m_LinearError;
	}

}
void CTravView::OnChangeXerror() 
{
// adjust all eastings
	for(long i = m_startIndex; i <= m_endIndex; i++)
	{
		//put error on form
	m_ts.SetTextMatrix(GetAngleRow(i), 12L, AdjustX(i));
		// get computed easting
	double x = s2d(m_ts.GetTextMatrix(GetBackbearingRow(i), 12L));
	double e = s2d(AdjustX(i));
	x+=e;//computed easting + error
	// set final easting to position
	CString string;
	string.Format(_T("%-13.4f"),x);
	m_ts.SetTextMatrix(GetBearingRow(i), 12L, string);
	}

}

void CTravView::OnChangeYerror() 
{
// adjust all northings
	for(long i = m_startIndex; i <= m_endIndex; i++)
	{
		//put error on form
	m_ts.SetTextMatrix(GetAngleRow(i), 11L, AdjustY(i));
		// get computed easting
	double y = s2d(m_ts.GetTextMatrix(GetBackbearingRow(i), 11L));
	double e = s2d(AdjustY(i));
	y+=e;//computed easting + error
	// set final easting to position
	CString string;
	string.Format(_T("%-13.4f"),y);
	m_ts.SetTextMatrix(GetBearingRow(i), 11L,string);
	}

}

CString CTravView::AdjustX(long index)//point easting error
{
	CString string;
	if(m_Bowditch)
	{	double d = TotalDistanceToPoint(index, TRUE);
		double de = d / TotalDistanceToPoint(m_TravPointIndex, TRUE) * s2d(m_XError);
		string.Format(_T("%-7.4f"),de);
	}
	else
	{
		string;
		double deltax = PartialSumEastingToPoint(index);
		double de = deltax / PartialSumEastingToPoint(m_TravPointIndex) * s2d(m_XError);
		string.Format(_T("%-7.4f"),de);
	}
		return string;
}

CString CTravView::AdjustY(long index)// northing error at a point
{
	CString string;
	if(m_Bowditch)
	{
		double d = TotalDistanceToPoint(index, TRUE);
		double de = d / TotalDistanceToPoint(m_TravPointIndex, TRUE) * s2d(m_YError);
		string.Format(_T("%-7.4f"),de);
	}
	else
	{
		string;
		double deltay = PartialSumNorthingToPoint(index);
		double de = deltay / PartialSumNorthingToPoint(m_TravPointIndex) * s2d(m_YError);
		string.Format(_T("%-7.4f"),de);
	}
		return string;

}

void CTravView::OnChangeAzierrorPs()
{
	//adjust bearing here
	CString str;
	int nRays = 0;

	for(long i = m_sAzimuthIndex + 1; i <= m_eAzimuthIndex; i++)
	{
	if(m_ts.GetTextMatrix(GetBearingRow(i), 13L).CompareNoCase(m_Ray) == 0)
		nRays++;
 	//put error on form
	m_ts.SetTextMatrix(GetBearingRow(i), 2L, AdjAzi(i - m_sAzimuthIndex));
		// get computed bearing
	CDms cb(m_ts.GetTextMatrix(GetBearingRow(i), 1L));

	str = m_ts.GetTextMatrix(GetBearingRow(i), 2L);// get bearing error
	str.Replace(_T("\""), _T(" "));str.Trim();
	CDms be(s2d(str) * SECOND_TO_RADIAN);// get bearing error
	cb+=be;//computed bearing + error
	// set final bearing to position
	m_ts.SetTextMatrix(GetBearingRow(i), 3L, cb.m_sResult);
//	bdsuvice(i);
	}
}

CString CTravView::AdjAzi(long index)// point one azimuth
{
	int  me = 0, de = 0;
	double se = 0.0;
	BOOL neg = FALSE;
	CString string;
	
	se = double(m_AzimuthErrorPS * float(index));// azimuth error at index
	CDms azer;
	return azer.rtos(se * SECOND_TO_RADIAN );
}

double CTravView::GetY(CString string)
{
	long i;
	if((i = GetIndex(string, 3L, true)) == -1)
	{
		return s2d(m_pWnd->m_InputBox->m_Responses[0]);
	}

	return s2d(m_ts.GetTextMatrix(i, 11L));
}

double CTravView::GetX(CString string)
{
	long i;// index of string
	if((i = GetIndex(string, 3L, true)) == -1)
	{
		return s2d(m_pWnd->m_InputBox->m_Responses[1]);
	}

	return s2d(m_ts.GetTextMatrix(i, 12L));
}

void CTravView::CorrectDistance()
{//correct distance for errors
	if(!m_Slope && !m_MeanSeaLevel && !m_CombinedCorrection && !m_ZeroToDistance)
		return;
//	CTravView ts;
	CCorrections cor(m_pDoc->m_CombinedCurvatureFactor);
	float tc = 0.0; 
	if(m_Slope)
		 tc += float(cor.slope(m_distance, m_slope));
	if(m_MeanSeaLevel)
		tc += float(cor.msl(m_start, m_end));
	if(m_CombinedCorrection)
		tc += float(cor.combinedcurvature(m_distance));
	if(m_ZeroToDistance)
		tc += float(cor.zeroTodistance(m_dzero));

	CString string;
	string.Format(_T("%-7.4f"),tc);//put total corrections on form
	m_ts.SetTextMatrix(m_bearingrow,5L,string);
	m_distance += tc;
	string.Format(_T("%-11.4f"),m_distance);
	m_ts.SetText(string);

}

BOOL CTravView::CorrectAngle()
{
	if(!m_TmtAngle && !m_ZeroToAngle)
		return false;
	//CTravView ts;
	CCorrections cor(m_pDoc->m_CombinedCurvatureFactor);
	if(m_TmtAngle)
		m_angle += cor.TtAngle(m_start, m_end, m_next);
	if(m_ZeroToAngle)
		m_angle += cor.zeroToangle(m_azero);
	
	m_ts.SetText(rtodms(m_angle));
	return true;

}

void CTravView::CorrectAzimuth()
{
	if(!m_TmtAzimuth && !m_Convergence)
		return;
	//CTravView ts;
	CCorrections cor(m_pDoc->m_CombinedCurvatureFactor);
	if(m_TmtAzimuth)
		m_azimuth += cor.TtAngle(m_start, m_end, m_next);
	if(m_Convergence)
		m_azimuth += cor.convergence(m_Latitude, m_Longitude);
	CDms az;
	m_ts.SetText(az.rtodms(m_azimuth));

}

long CTravView::GetBearingRow(long index)
{
	return 3 * index  + 5;
}
long CTravView::GetBearingRow()
{
	long cr = m_ts.GetRow();//get current row
	if(cr % 3 == 2)
		return cr;
	return cr = cr % 3 == 0 ? 2L + cr : 1L + cr;
}

long CTravView::GetAngleRow(long index)
{
	return index * 3 + 4;

}
long CTravView::GetAngleRow()
{
	long cr = m_ts.GetRow();//get current row
	if(cr % 3 == 1)
		return cr;
	return cr = cr % 3 == 0 ? cr + 1L :cr - 1L;
}
long CTravView::GetBackbearingRow(long index)
{
	return index * 3 + 3;
}
long CTravView::GetBackbearingRow()
{
	long cr = m_ts.GetRow();//get current row
	if(cr % 3 == 0)
		return cr;
	return cr = cr % 3 == 1 ? cr - 1L :cr - 2L;
}
void CTravView::OnSettingsProjectiongrid() 
{
	CString str;
	str.Format(IDS_GRID);
	CPropertySheet pg(str);
	
	CLtmgrids ltm;
	CNtmgrid ntm;
	CUtmzoning utm;
/*	ltm.SetSF(m_pDoc->m_LtmScaleFactor);
	ltm.SetFE(m_pDoc->m_LtmFalseEasting);
	ltm.SetFN(m_pDoc->m_LtmFalseNorthing);
	ltm.SetCM(m_pDoc->m_LtmCentralMeridian);
	ltm.SetGrid(m_pDoc->m_LtmName);

	ntm.SetSF(m_pDoc->m_LtmScaleFactor);
	ntm.SetFE(m_pDoc->m_LtmFalseEasting);
	ntm.SetFN(m_pDoc->m_LtmFalseNorthing);
	ntm.SetCM(m_pDoc->m_LtmCentralMeridian);
	ntm.SetGrid(m_pDoc->m_LtmName);

//	utm.SetZone(m_pDoc->m_UtmZone);
*/
	pg.AddPage(&ltm);
	pg.AddPage(&utm);
	pg.AddPage(&ntm);

	if (pg.DoModal () == IDOK)
	{
//local grid
		if(ltm.m_local)
		{
	m_pDoc->m_LtmScaleFactor = ltm.GetSF();
	m_pDoc->m_LtmFalseEasting = ltm.GetFE();
	m_pDoc->m_LtmFalseNorthing = ltm.GetFN();
	CDms cm = ltm.GetCM();
	m_pDoc->m_LtmCentralMeridian = cm.degree * DEGREE_TO_RADIAN + cm.minute * SECOND_TO_RADIAN;
	m_pDoc->m_LtmName = ltm.GetGrid();
		}
		else
		{
	m_pDoc->m_LtmScaleFactor = ntm.GetSF();
	m_pDoc->m_LtmFalseEasting = ntm.GetFE();
	m_pDoc->m_LtmFalseNorthing = ntm.GetFN();
	CDms ncm = ntm.GetCM();
	m_pDoc->m_LtmCentralMeridian = ncm.degree * DEGREE_TO_RADIAN + ncm.minute * SECOND_TO_RADIAN;
	m_pDoc->m_LtmName = ntm.GetBelt();
		}
//utm
	m_pDoc->m_UtmScaleFactor = utm.GetSF();
	m_pDoc->m_UtmFalseEasting = utm.GetFE();
	m_pDoc->m_UtmFalseNorthing = utm.GetFN();
	CDms ucm = utm.GetCM();
	m_pDoc->m_UtmCentralMeridian = ucm.degree * DEGREE_TO_RADIAN + ucm.minute * SECOND_TO_RADIAN;
	m_pDoc->m_UtmName = utm.GetZone();
	}
// to save these changes to document
		m_pDoc->SetModifiedFlag();
}
void CTravView::OnPick() // start block writing
{
	if(!m_FileBlock)
	{
		UINT thisOpenFlag = CFile::modeCreate | CFile::modeWrite | CFile::modeNoTruncate | CFile::shareDenyNone | CFile::typeText;
		m_FileBlock = GetBlockFileName(thisOpenFlag);
	}
	m_pRow = PickPoint(m_FileBlock,m_ts, m_blockstring, 0L, m_pRow);
}
void CTravView::OnProcessPlot() 
{
	SendToDrawing(m_ts, m_pWnd->m_DWHandle, this);
}
void CTravView::OnProcessPick() 
{
	if(m_AreaCommand || m_RegisterCmd)
		return;// more than 1 active commands not allowed
	if(m_TravPointIndex > 3)
		m_ParcelCmd = !m_ParcelCmd;	
}
void CTravView::OnUpdateProcessPick(CCmdUI* pCmdUI) 
{	
	pCmdUI->Enable(m_TravPointIndex);
	pCmdUI->SetCheck(m_ParcelCmd);
}
void CTravView::OnUpdateProcessRegister(CCmdUI* pCmdUI) 
{	
		pCmdUI->Enable(m_TravPointIndex);
		pCmdUI->SetCheck(m_RegisterCmd);
	
}
void CTravView::OnProcessUndopick() 
{
}
CTravDoc* CTravView::GetDocument()
{
	return (CTravDoc*)m_pDocument;
}
void CTravView::OnMouseDownMsflexgridTrav(short Button, short Shift, long x , long  y ) 
{
 	if(Button == 1)// left button down
	{
		if(Shift == 2)//Ctrl Key + leftbutton
		{//use to pick point to plot
			m_bRedundant = TRUE;
			int sz = m_RowSel.GetSize();
			if(!sz)
				m_RowSel.Add((WORD)m_ts.GetRow());
			else
				if(m_RowSel[sz-1] != m_ts.GetRow())
					m_RowSel.Add((WORD)m_ts.GetRow());
		}else
		if(Shift == 1)// Shift Key + leftbutton
		{
			m_bRedundant = TRUE;
			int sz = m_ColSel.GetSize();
			if(!sz)
				m_ColSel.Add((WORD)m_ts.GetCol());
			else
				if(m_ColSel[sz-1] != m_ts.GetCol())
					m_ColSel.Add((WORD)m_ts.GetCol());
		}
	}
	else if(Button == 2)
	{
 	y=300+m_ts.GetCaretPos().y;
	m_menuPopup.TrackPopupMenu(TPM_RIGHTALIGN || TPM_RIGHTBUTTON, x, y,this);
	return;
	}

}
void CTravView::OnMouseMoveMsflexgridTrav(short Button, short Shift, long x, long y) 
{
	m_CurrentRow = m_ts.GetRow();
	m_ToolTips.Update();

}
void CTravView::OnMouseUpMsflexgridTrav(short Button, short Shift, long x, long y) 
{
	m_bRedundant = FALSE;
}
long CTravView::GetIndex(CString pointId, int start, BOOL full)
{// get the index of a traverse station given the pointId
// for which coordinates are non-zero
	// full is true returns absolute index
	// full is false to return the index of traverse stations

	BOOL f1, f2;
	LONG end = m_ts.GetRows();
//	if((end = GetBearingRow(m_TravPointIndex)) <= 5)
//		return -1;

	for(long i = start; i < end; i++)
	{
		if(pointId.CompareNoCase(m_ts.GetTextMatrix(i, 13L)) == 0)
		{
		if(full)
		{
			f1 = m_ts.GetTextMatrix(GetBearingRow(i), 11L) != _T("");
			f2 = m_ts.GetTextMatrix(GetBearingRow(i), 12L) != _T("");
		// coordinates columns not empty
			if( f1 && f2)
				return i;// return row for x and y search
		}
		else
			return i / 3 -1; // and index for all others
		}
	}
	return -1;

}
long CTravView::GetIndex()
{// get the index of a traverse station by row

		return m_ts.GetRow() / 3 -1; //first index is 0
}
void CTravView::OnToolsCalculator() 
{
	CString s;
	Calculator(s, &m_ts);
}
void CTravView::OnSettingsDatainputmodePredictive() 
{
	m_pDoc->m_demPredictive = predictive;	
}
void CTravView::OnUpdateSettingsDatainputmodePredictive(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_pDoc->m_demPredictive == predictive ? 1 : 0);	
	
}
void CTravView::OnSettingsDatainputmodeNormal() 
{
	m_pDoc->m_demPredictive = normal;	
}
void CTravView::OnUpdateSettingsDatainputmodeNormal(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_pDoc->m_demPredictive == normal ? 1 : 0);	
}
void CTravView::ClipRow()
{
// This function must be called as response to Enter or 
// Leave Cell Events
	long r = m_ts.GetRow();
	long c = m_ts.GetCol();
	int index = r * m_ts.GetCols() + c;
	if(m_pTravObj->GridTexts.GetSize() > index)
	{
		m_pCellState = m_pTravObj->GridTexts[index];
		m_pCellState->CellRow = r;
		m_pCellState->CellCol = c;
		m_pCellState->CellText = m_ts.GetTextMatrix(r, c);
		// save updated state
		m_pTravObj->GridTexts.SetAt(index, m_pCellState);
	}
	else
	{
		m_pCellState = new CCellState();
		m_pCellState->CellRow = r;
		m_pCellState->CellCol = c;
		m_pCellState->CellText = m_ts.GetTextMatrix(r, c);
		// add to array
		m_pTravObj->GridTexts.Add(m_pCellState);
	}
	m_pDoc->m_travArray.SetAtGrow(m_CurrentLoop - 1, m_pTravObj);
	m_pDoc->SetModifiedFlag();

}
double CTravView::GetBackbearing()
{
	long ib = m_TravPointIndex - 1; // first
	if(ib >= 0)						// previous bearing
		Getb(ib);				// as m_bearing

	if (m_bearing >= PI)
		return m_bearing - PI;
	else
		return m_bearing + PI;

}
BOOL CTravView::GetCoordinates(long Index)
{
	CString s, se, sn;
	long j;
	if(Index < 1)// get control point used
	{
		for( j = 3; j <= 5; j++)
		{
			s = m_ts.GetTextMatrix(j,13L);
		    if(s == m_ts.GetTextMatrix(8L, 0L))
				break;
		}
		se = m_ts.GetTextMatrix(j, 12L);
		sn = m_ts.GetTextMatrix(j, 11L);
		if(se.IsEmpty() || sn.IsEmpty())
			return FALSE;
		easting = s2d(se);
		northing = s2d(sn);
	}
	else
	{
		se = m_ts.GetTextMatrix(GetBackbearingRow(Index), 12L);
		sn = m_ts.GetTextMatrix(GetBackbearingRow(Index), 11L);
		if(se.IsEmpty() || sn.IsEmpty())
			return FALSE;
		easting = s2d(se);
		northing = s2d(sn);
	}
	return TRUE;

}
BOOL CTravView::GetCoordinates(CString str)
{
	if(str.IsEmpty())
		return FALSE;
	m_northing = m_easting = _T("0");
	CString st, s;
	CTravObj* pTravObj;
	CCellState* cs;
	int j, nObj, index;
	for(int i = m_CurrentLoop - 1; i >= 0; i--)
	{
	pTravObj = m_pDoc->m_travArray[i];
	nObj = pTravObj->GridTexts.GetSize();
//	for(index = nObj - 1; index >= 0; index--)
	for(index = 45; index < nObj; index++)
		{
			cs = pTravObj->GridTexts[index];
			st = cs->CellText;st.Trim();s=st.Right(1);
			if(index >= 45 && index < 91)
			{
				j = s.FindOneOf(_T("IiBb#@$*"));
				if(j >= 0)//i-station or b-station tag present
					st=st.Left(st.GetLength()-1);//remove
			}
			if(str == st)
			{
			cs = pTravObj->GridTexts[index - 2];
			m_northing = cs->CellText;
			cs = pTravObj->GridTexts[index - 1];
			m_easting = cs->CellText;
			return TRUE;
			}
		}
	}
	return FALSE;
}
void CTravView::SetValues()
{

	if((m_pTravObj = m_pDoc->m_travArray[m_CurrentLoop - 1]) == NULL)
	{
	m_NumberOfStations = m_TravPointIndex = 0;
	m_OpeningPointOne.Empty();
	m_OpeningPointTwo.Empty();
	m_ClosingPointOne.Empty();
	m_ClosingPointTwo.Empty();
	m_blockstring.Empty();
	m_Ceast1 = 0.0;
	m_Cnorth1 = 0.0;
	m_Ceast2 = 0.0;
	m_Cnorth2 = 0.0;
	}
	else
	{
	m_NumberOfStations = m_TravPointIndex = m_pTravObj->nPoints;
	m_OpeningPointOne = m_pTravObj->OPOne;
	m_OpeningPointTwo = m_pTravObj->OPTwo;
	m_ClosingPointOne = m_pTravObj->CPOne;
	m_ClosingPointTwo = m_pTravObj->CPTwo;
	m_Ceast1 = m_pTravObj->Ceasting1;
	m_Cnorth1 = m_pTravObj->Cnorthing1;
	m_Ceast2 = m_pTravObj->Ceasting2;
	m_Cnorth2 = m_pTravObj->Cnorthing2;
	m_blockstring = m_pTravObj->BlockString;
	}

	// initialise row parameters
	m_bearingrow = GetBearingRow(m_TravPointIndex);
	m_anglerow = GetAngleRow(m_TravPointIndex);
	m_backbearingrow = GetBackbearingRow(m_TravPointIndex);

}
long CTravView::CheckForRay()
{
	CString str = m_ts.GetTextMatrix(GetBearingRow(),13L);
	if(m_Ray.CompareNoCase(str) != 0)
		return m_ts.GetRow() / 3 - 1;// current point not ray, return its index

// if point is a ray,
// get the previous traverse point index
	for(long i = m_ts.GetRow() - 3; i != 0; i-=3)
	{
		str = m_ts.GetTextMatrix(i, 13L);
		if(m_Ray.CompareNoCase(str) != 0)
			return i / 3 - 1;// return point index
	}

	return 0L;// not likely

}
void CTravView::updateTrav()
{
	m_pTravObj->nPoints = m_TravPointIndex;
	m_pTravObj->Ceasting1 = m_Ceast1;
	m_pTravObj->Cnorthing1 = m_Cnorth1;
	m_pTravObj->Ceasting2 = m_Ceast2;
	m_pTravObj->Cnorthing2 = m_Cnorth2;
	m_pTravObj->CPOne = m_ClosingPointOne;
	m_pTravObj->CPTwo = m_ClosingPointTwo;
	m_pTravObj->OPOne = m_OpeningPointOne;
	m_pTravObj->OPTwo = m_OpeningPointTwo;
	m_pTravObj->BlockString = m_blockstring;

	m_pDoc->m_travArray.SetAtGrow(m_CurrentLoop - 1, m_pTravObj);
	m_pDoc->SetModifiedFlag();
}
void CTravView::OnDestroy() 
{
	
	CFormView::OnDestroy();
	
}
void CTravView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
	BeginPrinting(pDC, pInfo, m_ts);
	CFormView::OnBeginPrinting(pDC, pInfo);
}
void CTravView::GetDocExtent(CDC* pDC)
{
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	int charHeight = tm.tmHeight + tm.tmExternalLeading;
	WIDTH = 80 * tm.tmAveCharWidth;
	HEIGHT = (6 + m_TravPointIndex) * charHeight;
}
void CTravView::OnEditClearloop() 
{
	int nObjects = m_pTravObj->GridTexts.GetSize();
	if(nObjects)
	{
		for (int n = 0; n < nObjects; n++)
		{
			delete m_pTravObj->GridTexts[n];
		}
		m_pTravObj->GridTexts.RemoveAll();
	}
	m_ts.Clear();
	m_pDoc->m_travArray[m_CurrentLoop - 1] = NULL;
	SetValues();
	InitGrid ();
}
void CTravView::OnUpdateEditClearloop(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_LoopNumber > 0 && m_ts.GetRows() > 3);
}
void CTravView::OnEditNewloop() 
{
	updateTrav();
	m_CurrentLoop =	++m_LoopNumber;
	m_pDoc->m_travArray.Add(NULL);
	m_ts.Clear();
	SetValues();
	InitGrid();
}
void CTravView::OnEditNextloop() 
{
	updateTrav();
	m_CurrentLoop++;
	m_ts.Clear();
	SetValues();
	InitGrid();
}
void CTravView::OnUpdateEditNextloop(CCmdUI* pCmdUI) 
{
	if(m_LoopNumber > 0 && m_CurrentLoop < m_LoopNumber)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
}
void CTravView::OnEditPreviousloop() 
{
	updateTrav();
	m_CurrentLoop--;
	m_ts.Clear();
	SetValues();
	InitGrid();
}
void CTravView::OnUpdateEditPreviousloop(CCmdUI* pCmdUI) 
{
	if(m_LoopNumber > 1 && m_CurrentLoop >= 2)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
}
void CTravView::OnEditCopy() 
{
	if (!OpenClipboard())
	{
		AfxMessageBox(IDS_CLIPBOARD_OPENFAIL);
		return;
	}

	if(!::EmptyClipboard())
	{
		AfxMessageBox(IDS_CLIPBOARD_EMPTYFAIL);
		::CloseClipboard();
		return;
	}

	// copy the current contents to the clipboard as text
	HGLOBAL hTextData = ::GetClipData(m_GridText);
	if (hTextData == NULL ||
	#ifndef _UNICODE
		    ::SetClipboardData(CF_TEXT, hTextData) == NULL)
	#else
		    ::SetClipboardData(CF_UNICODETEXT, hTextData) == NULL)
	#endif
		{
			AfxMessageBox(IDS_CLIPBOARD_SETFAIL);
			::CloseClipboard();
			return;
		}
	if(!::CloseClipboard())
		AfxMessageBox(IDS_CLIPBOARD_CLOSEFAIL);

}
void CTravView::OnUpdateEditCopy(CCmdUI* pCmdUI) 
{
	if(m_pTravObj->GridTexts.GetSize() == 0)
		pCmdUI->Enable(FALSE);
	else
		pCmdUI->Enable();
}
void CTravView::OnEditCut() 
{
	OnEditCopy();
	OnEditClearloop();
		
}
void CTravView::OnUpdateEditCut(CCmdUI* pCmdUI)
{ 

	if(m_pTravObj->GridTexts.GetSize() == 0)
		pCmdUI->Enable(FALSE);
	else
		pCmdUI->Enable();
	
}
void CTravView::OnEditPaste() 
{
	CString str;
	PasteFromClipBoard(str);
	m_ts.SetText(str);
}
void CTravView::OnUpdateEditPaste(CCmdUI* pCmdUI)
{ 

	pCmdUI->Enable(::IsClipboardFormatAvailable(CF_TEXT));
	
}
BOOL CTravView::OnPreparePrinting(CPrintInfo *pInfo)
{
	return DoPreparePrinting(pInfo);
}
void CTravView::OnSettingsFontHeading() 
{
	CFontDialog fontdlg;
	fontdlg.m_cf.lpLogFont = &m_pDoc->m_HeaderFont;
	if(fontdlg.DoModal() == IDOK)
	{
		fontdlg.GetCurrentFont(&m_pDoc->m_HeaderFont);
	}	
	
}
void CTravView::OnSettingsFontFormentries() 
{
	CFontDialog fontdlg;
	fontdlg.m_cf.lpLogFont = &m_pDoc->m_TravFont;
	if(fontdlg.DoModal() == IDOK)
	{
		fontdlg.GetCurrentFont(&m_pDoc->m_TravFont);
	}	
	
}
void CTravView::OnSettingsFontAnnotations() 
{
	CFontDialog fontdlg;
	fontdlg.m_cf.lpLogFont = &m_pDoc->m_AnnotFont;
	if(fontdlg.DoModal() == IDOK)
	{
		fontdlg.GetCurrentFont(&m_pDoc->m_AnnotFont);
	}	
	
}
void CTravView::OnSettingsSelectcolumns() 
{
	SelectColumn(m_ts, m_pTravObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();
}
void CTravView::OnEndPrinting(CDC *pDC, CPrintInfo* pInfo)
{
	UNREFERENCED_PARAMETER(pInfo);
	pDC->SelectObject(m_oldfont);
}
void CTravView::OnProcessConversionsDocumentstoltm() 
{
	// TODO: Add your command handler code here
	
}
void CTravView::OnProcessConversionsDocumenttoutm() 
{
}
void CTravView::OnProcessConversionsToutm() 
{
	CString str, strCap;
	double cm, sf, fe, fn;
	long row;
	if(m_ts.GetTextMatrix((row = GetBackbearingRow()), 11L).IsEmpty())
		row = GetBearingRow();

	CUGNconversions ugnc;
	cm = m_pDoc->m_LtmCentralMeridian;
	sf = m_pDoc->m_LtmScaleFactor;
	fe = m_pDoc->m_LtmFalseEasting;
	fn = m_pDoc->m_LtmFalseNorthing;
	ugnc.SetpConstants(sf,cm,fn,fe);


	if(m_pDoc->m_PrimaryGrid == 1)
	{
	ugnc.m_UtmEasting = s2d(m_ts.GetTextMatrix(row, 12L));
	ugnc.m_UtmNorthing = s2d(m_ts.GetTextMatrix(row, 11L));
	ugnc.UtmToLtm();// convert
	str.Format(_T("%12.4f %12.4f"),ugnc.m_UtmNorthing, ugnc.m_UtmEasting);
	strCap = _T("LTM COORDINATES OF ") + m_ts.GetTextMatrix(GetBackbearingRow(), 13L);
	}
	else if(m_pDoc->m_PrimaryGrid == 2)
	{
	ugnc.m_LtmEasting = s2d(m_ts.GetTextMatrix(row, 12L));
	ugnc.m_LtmNorthing = s2d(m_ts.GetTextMatrix(row, 11L));
	ugnc.LtmToUtm();// convert
	str.Format(_T("%12.4f %12.4f"),ugnc.m_LtmNorthing, ugnc.m_LtmEasting);
	strCap = _T("UTM COORDINATES OF ") + m_ts.GetTextMatrix(GetBackbearingRow(), 13L);
	}
	else if(m_pDoc->m_PrimaryGrid == 3)
	{
	str = _T("Your computation is in a local grid system");
	strCap = _T("CONVERSION NOT POSSIBLE");
	}

	MessageBox(str, strCap);
}
void CTravView::OnUpdateProcessConversionsDocumentstoltm(CCmdUI* pCmdUI) 
{
	if(m_pDoc->m_PrimaryGrid == 1)
		pCmdUI->Enable();
	else
	pCmdUI->Enable(0);
	
}
void CTravView::OnUpdateProcessConversionsDocumenttoutm(CCmdUI* pCmdUI) 
{
	if(m_pDoc->m_PrimaryGrid == 2)
		pCmdUI->Enable();
	else
	pCmdUI->Enable(0);

}
void CTravView::OnUpdateProcessConversionsToutm(CCmdUI* pCmdUI) 
{
	if(m_pDoc->m_PrimaryGrid == 1 || m_pDoc->m_PrimaryGrid == 2 )
		pCmdUI->Enable();
	else
	pCmdUI->Enable(0);
}
void CTravView::OnSettingsDisplaytablecolumn() 
{
	CString str;
// m_CaptionArray and ColumnWidths already initialised in SetTableColWodths()
	CTableWidths tcw(m_CaptionArray, m_pTravObj->ColumnWidth, this);
	int i;
	if(tcw.DoModal() == IDOK)
	{
	m_ts.SetRedraw(1);
	for( i = 0; i < 15; i++)
		m_pTravObj->ColumnWidth[i] = tcw.m_SldWidths[i];
	updateTrav();

	for(i = 0; i < 15; i++)
		m_ts.SetColWidth (i,m_pTravObj->ColumnWidth[i]);
	}
	CRect rect;
	m_ts.GetWindowRect(rect);
	ScreenToClient (&rect);
	rect.InflateRect(2, 2);
	CFormView::MoveWindow(rect);
}
void CTravView::OnProcessAreaInverse() 
{
	if(m_ParcelCmd || m_RegisterCmd)
		return;// more than 1 active commands not allowed
	m_AreaCommand = !m_AreaCommand;
	if(m_AreaCommand)
	{
	m_RowOneForArea = m_ts.GetRows()+2;
	m_ts.SetRows(m_RowOneForArea + 2);
	//	if(m_AreaPointCount = 0)
		{
			m_ts.SetTextMatrix(m_RowOneForArea - 1, 11L, _T("Reverse"));
			m_ts.SetTextMatrix(m_RowOneForArea - 1, 12L, _T("Computations"));
			m_ts.SetTextMatrix(m_RowOneForArea, 13L, _T("To Point"));
			m_ts.SetTextMatrix(m_RowOneForArea, 12L, _T("Easting"));
			m_ts.SetTextMatrix(m_RowOneForArea, 11L, _T("Northing"));
			m_ts.SetTextMatrix(m_RowOneForArea, 6L, _T("Distance"));
			m_ts.SetTextMatrix(m_RowOneForArea, 4L, _T("Bearing"));
			m_ts.SetTextMatrix(m_RowOneForArea, 1L, _T("Angle"));
			m_ts.SetTextMatrix(m_RowOneForArea, 0L, _T("From Point"));
			m_ts.SetRow(m_RowOneForArea - 1);
			// write header
		}
	}
	GetCellStates();
	m_AreaPointCount = 0;
	m_AreaCommand = !m_AreaCommand;
}
void CTravView::OnUpdateProcessAreaInverse(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_TravPointIndex > 3);
	pCmdUI->SetCheck(m_AreaCommand);
}
void CTravView::OnProcessAreaandinversebyselection()
{
	if(m_RowSel.GetSize() < 3)
	{
		AfxMessageBox(_T("Not enough points for Inverse Computations"));
		return;
	}
	CalculateInverse();
	GetCellStates();
	m_RowSel.RemoveAll();
}
void CTravView::OnProcessRegister() 
{
	SendToDatabase(m_ts, m_pWnd->m_DbHandle, this);
}
double CTravView::TotalDistanceToPoint(long index, BOOL raw)
{
	if(raw)// field distance sum
		return CalculateColumnSum(index, 4L);
	else// corrected distance sum
		return CalculateColumnSum(index, 6L);
}
double CTravView::PartialSumEastingToPoint(long index)
{
	double ps = 0.0;
	for(long i = 1; i <= index; i++)
	{
	ps+=fabs(s2d(m_ts.GetTextMatrix(GetBearingRow(i), 9L)));
	}
	return ps;
}
double CTravView::PartialSumNorthingToPoint(long index)
{
	double ps = 0.0;
	for(long i = 1; i <= index; i++)
	{
	ps+=fabs(s2d(m_ts.GetTextMatrix(GetBearingRow(i), 7L)));
	}
	return ps;

}
double CTravView::CalculateColumnSum(long index, long col)
{
	double ps = 0.0;
	for(long i = 1; i <= index; i++)
	{
	ps+=s2d(m_ts.GetTextMatrix(GetBearingRow(i), col));
	}
	return ps;

}
void CTravView::OnEditRedrow() 
{
	m_ts.SetRows( m_ts.GetRows() - 3L);
	m_CurrentRow = m_ts.GetRows() - 3L;
	
}
void CTravView::OnUpdateEditRedrow(CCmdUI* pCmdUI) 
{
	// traverse rows must be preserved
	pCmdUI->Enable( m_ts.GetRow() > m_endRowOfTraverse );
}
void CTravView::OnEditAddrow() 
{
	if(m_AreaCommand)
	{
		m_ts.SetRows( m_ts.GetRows() + 3L);
		m_CurrentRow = m_ts.GetRows() + 3L;
	}
	else
	{
		m_pDoc->m_travArray[m_CurrentLoop - 1]->nPoints = ++m_TravPointIndex;
		int rows = m_ts.GetRows();
		int nRows = GetBearingRow(m_TravPointIndex);
		m_ts.SetRows( nRows + 1);
		m_CurrentRow = nRows + 1;
	//assign rows for next elements
		long pbr = m_bearingrow;
		m_bearingrow = GetBearingRow(m_TravPointIndex);
		m_anglerow = GetAngleRow(m_TravPointIndex);
		m_backbearingrow = GetBackbearingRow(m_TravPointIndex);
		if(GettingSpaceForAccuracyComputations)
		{
			GettingSpaceForAccuracyComputations = FALSE;
			return;
		}
		if( m_TravPointIndex == 1)
			CheckOpeningTag();
		else
		{
		m_ts.SetTextMatrix(m_bearingrow, 0L, m_ts.GetTextMatrix(pbr, 13L));
		m_ts.SetTextMatrix(m_backbearingrow, 1L, rtodms(GetBackbearing()));
		}

		m_bRedundant = true;//disable on EnterCell
		m_ts.SetFillStyle(0);

		m_bColor = (bool)(rows % 3) ? m_bColorTravA : m_bColorTravB;// change Colour
		for(long r = rows; r < m_ts.GetRows(); r++)
		{
			for(long c = 0; c < m_ts.GetCols(); c++)
			{
				m_ts.SetRow(r);
				m_ts.SetCol(c);
				m_ts.SetCellBackColor(m_bColor);
			}
		}
}
	GetCellStates();
	m_pDoc->SetModifiedFlag();
	m_bRedundant = false;//enable on EnterCell
}
void CTravView::OnUpdateEditAddrow(CCmdUI* pCmdUI) 
{
	BOOL f = m_ts.GetRows()-1 == m_ts.GetRow();
	pCmdUI->Enable(f);

}
void CTravView::OnUpdateEditNewLoop(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_TravPointIndex);
	
}
void CTravView::OnEditFind() 
{
 m_bFindDialogOnly = TRUE;
 m_lpszFindWhat = m_ts.GetText();
 m_lpszReplaceWith = NULL;
 DWORD dwFlags = FR_DOWN;

  if(!m_Find)
   {
	   m_Find = new CFindReplaceDialog;
       m_Find->Create(m_bFindDialogOnly, m_ts.GetText(), m_lpszReplaceWith, dwFlags, this);
   }
//	   m_Find->ShowWindow(SW_SHOW);
   
}
void CTravView::OnUpdateEditFind(CCmdUI* pCmdUI) 
{


}
void CTravView::OnEditFindAndReplace() 
{
 m_bFindDialogOnly = FALSE;
// m_lpszFindWhat = ;
 m_lpszReplaceWith = _T("");
 DWORD dwFlags = FR_DOWN;

  if(!m_FindReplace)
   {
	   m_FindReplace = new CFindReplaceDialog;
       m_FindReplace->Create(m_bFindDialogOnly, m_ts.GetText(), m_lpszReplaceWith, dwFlags, this);
   }
//	   m_FindReplace->ShowWindow(SW_SHOW);

}
void CTravView::OnUpdateEditFindAndReplace(CCmdUI* pCmdUI) 
{

}
LRESULT CTravView::OnFindReplace(WPARAM wParam, LPARAM lParam)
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
	FindAndReplace(m_ts, m_bFindDialogOnly ? m_Find : m_FindReplace, m_rowFind, m_bFindDialogOnly);
//	m_bRedundant = FALSE;
	GetCellStates();
	return 0;
}
void CTravView::OnMakeblockfile() 
{
	
}
void CTravView::OnUpdateMakeblockfile(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(m_TravPointIndex);
	pCmdUI->SetCheck(m_RegisterCmd);
	
}
void CTravView::OnProcessComputedistance() 
{
	m_DistanceCommand = !m_DistanceCommand;	
}
void CTravView::OnUpdateProcessComputedistance(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_TravPointIndex > 2);
	pCmdUI->SetCheck(m_DistanceCommand);
}
void CTravView::OnProcessBoundarylength() 
{
	m_BoundaryCommand = !m_BoundaryCommand;	
}
void CTravView::OnUpdateProcessBoundarylength(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_TravPointIndex > 2);
	pCmdUI->SetCheck(m_BoundaryCommand);
}
BOOL CTravView::PreTranslateMessage(MSG* pMsg) 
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
BOOL CTravView::OnToolTipNotify(UINT id, NMHDR *pTTTStruct, LRESULT *pResult)
{
	TOOLTIPTEXT* pTTT = (TOOLTIPTEXT*)pTTTStruct;

	UINT nID = pTTTStruct->idFrom;
	if((pTTT->uFlags & TTF_IDISHWND))
	{
		pTTT->lpszText = (LPTSTR)travprompt();
		return (TRUE);
	}
return (FALSE);
}
CString CTravView::GetName(long col)
{
//long rw = GetBearingRow();
long rw = m_ts.GetMouseRow();
CString str, st = _T(" A ");
	if(col)
		st = _T(" B ");

//for(int i = 0; i < 3; i++) 
//{ 
	rw = 3 * (rw / 3) + 2;
    str = m_ts.GetTextMatrix(rw, col);
	if(!str.IsEmpty())
		return str;
//	rw--;
//}
return st;
}
void CTravView::OnHelpTraversehelp() 
{
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s.Append(_T("::/afx_traverse.htm"));
	::HtmlHelp(NULL, s,	HH_DISPLAY_TOPIC,0);
	
}
void CTravView::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	
	CFormView::OnChar(nChar, nRepCnt, nFlags);
}
void CTravView::OnStartingPoint1() 
{
		long row = GetBearingRow();
//	long row = GetBearingRow(Index);
	if(m_NumberOfStations < 3)
	{
	//	m_ts.SetTextMatrix(m_anglerow, 13L, m_OpeningPointOne);
		m_ts.SetTextMatrix(row-1, 13L, m_OpeningPointOne);
		return;
	}
	m_Oeast1 = GetX(m_OpeningPointOne);
	m_Onorth1 = GetY(m_OpeningPointOne);

	if(!m_OpeningPointTwo.IsEmpty())
	{
	m_openingbearing = bfrxy(m_Oeast1,m_Onorth1,m_Oeast2,m_Onorth2);
	m_ts.SetTextMatrix(row, 3L, rtodms(m_openingbearing));
	}
	
}
void CTravView::OnStartingPoint2() 
{
		long row = GetBearingRow();
//	long row = GetBearingRow(Index);
	if(m_NumberOfStations < 3)
	{
		m_ts.SetTextMatrix(row, 13L, m_OpeningPointTwo);
		return;
	}
	m_Oeast2 = GetX(m_OpeningPointTwo);
	m_Onorth2 = GetY(m_OpeningPointTwo);
	m_startIndex = GetIndex(m_OpeningPointTwo);

	if(!m_OpeningPointOne.IsEmpty())
	{
	m_openingbearing = bfrxy(m_Oeast1,m_Onorth1,m_Oeast2,m_Onorth2);
	m_ts.SetTextMatrix(row, 3L, rtodms(m_openingbearing));
	}
	
}
LRESULT CTravView::OnClosingPoint1(WPARAM wParam, LPARAM lParam) 
{
	CString prompts;
	m_ClosingPointOne = m_pTravLoop->m_CPOne;
	prompts.Format(IDS_COORDINATES_OF,m_ClosingPointOne);
	m_pWnd->m_InputBox->SetPrompt(prompts, IDC_CLOSING_POINT1, WM_USER_GET_RESPONSE, this);
	m_pWnd->m_InputBox->SendMessage(WM_USER_SET_RESPONSE);
	m_pDoc->SetModifiedFlag();
	return 0;
	
}
LRESULT CTravView::OnClosingPoint2(WPARAM wParam, LPARAM lParam) 
{
	CString prompts;
	m_ClosingPointTwo = m_pTravLoop->m_CPTwo;
	prompts.Format(IDS_COORDINATES_OF,m_ClosingPointTwo);
	m_pWnd->m_InputBox->SetPrompt(prompts, IDC_CLOSING_POINT2, WM_USER_GET_RESPONSE, this);
	m_pWnd->m_InputBox->SendMessage(WM_USER_SET_RESPONSE);
	m_pDoc->SetModifiedFlag();
	return 0;
}
LRESULT CTravView::OnPropUpdate(WPARAM wParam, LPARAM lParam)
{
	m_ClosingPointOne = m_pTravLoop->m_CPOne;
	m_ClosingPointTwo = m_pTravLoop->m_CPTwo;
	m_OpeningPointOne = m_pTravLoop->m_SPOne;
	m_OpeningPointTwo = m_pTravLoop->m_SPTwo;

	m_LinearError = m_pTravLoop->m_LinearError;
	m_XError = m_pTravLoop->m_xError;
	m_YError = m_pTravLoop->m_yError;
	m_LoopNumber = m_pTravLoop->m_nLoop;
	m_CurrentLoop = m_pTravLoop->m_CurrentLoop;
	m_TotalAzimuthError = s2d(m_pTravLoop->m_AzimError);
	m_AzimuthErrorPS = s2d(m_pTravLoop->m_AzimEPS);
	m_NumberOfStations = m_pTravLoop->m_nStations;

	if(m_OpeningPointOne.CompareNoCase(m_pTravLoop->m_SPOne) != 0)
	{// changed
	m_OpeningPointOne = m_pTravLoop->m_SPOne;
	OnStartingPoint1();
	}

	if(m_OpeningPointTwo.CompareNoCase(m_pTravLoop->m_SPTwo) != 0)
	{// changed
	m_OpeningPointTwo = m_pTravLoop->m_SPTwo;
	OnStartingPoint2();
	}

	if(m_blockstring.CompareNoCase(m_pTravLoop->m_BlockString) != 0)
	{
	m_blockstring = m_pTravLoop->m_BlockString;
	m_pRow = -1;
	}

	m_pDoc->SetModifiedFlag();
	return 0;
	
}
LRESULT CTravView::OnGetResponse(WPARAM wParam, LPARAM lParam)
{	
	UINT nID = UINT(wParam);
	switch(nID)
	{
		case IDC_STARTING_POINT1:
		m_Oeast1 = GetX(m_OpeningPointOne);
		m_Onorth1 = GetY(m_OpeningPointOne);
		if(!m_OpeningPointTwo.IsEmpty())
		{
		m_openingbearing = bfrxy(m_Oeast1,m_Onorth1,m_Oeast2,m_Onorth2);
		m_ts.SetTextMatrix(m_bearingrow, 3L, rtodms(m_openingbearing));
		}
			break;
		case IDC_STARTING_POINT2:
		m_Oeast2 = GetX(m_OpeningPointTwo);
		m_Onorth2 = GetY(m_OpeningPointTwo);
		if(!m_OpeningPointOne.IsEmpty())
		{
		m_openingbearing = bfrxy(m_Oeast1,m_Onorth1,m_Oeast2,m_Onorth2);
		m_ts.SetTextMatrix(m_bearingrow, 3L, rtodms(m_openingbearing));
		}
			break;
		case IDC_CLOSING_POINT1:
		m_pDoc->m_Ceasting1 = m_Ceast1 = GetX(m_ClosingPointOne);
		m_pDoc->m_Cnorthing1 = m_Cnorth1 = GetY(m_ClosingPointOne);

			break;
		case IDC_CLOSING_POINT2:
		m_pDoc->m_Ceasting2 = m_Ceast2 = GetX(m_ClosingPointTwo);
		m_pDoc->m_Cnorthing2 = m_Cnorth2 = GetY(m_ClosingPointTwo);
			break;
		case IDC_EDIT_BLOCKSTRING:
			break;
	}
	m_pDoc->SetModifiedFlag();

	return 0;
}
void CTravView::PopulateBox()
{

}
CString CTravView::GetPointSerialCount()
{
	CString str = _T("");
	BOOL f1, f2, f3;
	long r, pcount = 0, nRows = m_ts.GetRow();
	//no need to put serial number on empty line
	f1 = m_ts.GetTextMatrix(nRows, 11L).IsEmpty();
	f2 = m_ts.GetTextMatrix(nRows, 12L).IsEmpty();
	f3 = m_ts.GetTextMatrix(nRows, 13L).IsEmpty();
//	if(f1 && f2 & f3)
//		return str;

	for(r = nRows - 1; r > 3; r--)
		{
			str = m_ts.GetTextMatrix(r, 14L);
			if(!str.IsEmpty())
				break;
		}

	pcount = f3 ? -1 : s2d(str);
	pcount++;
		
	char buffer[10];
	_itoa(pcount, buffer, 10);//update serial number
	str = buffer;str.TrimLeft();str.TrimRight();
	return str;
}
void CTravView::GetCellStates()
{
	long r, c;
	int n, rows = m_ts.GetRows();
	int cols = m_ts.GetCols();
	int nObjects = m_pTravObj->GridTexts.GetSize();
	if(nObjects)
	{
		for (n = 0; n < nObjects; n++)
		{
			delete m_pTravObj->GridTexts[n];
		}
		m_pTravObj->GridTexts.RemoveAll();
	m_pTravObj->GridTexts.SetSize(0);
	}

	for(r = 0; r < rows; r++)
	{
		for(c = 0; c < cols; c++)
		{
			m_pCellState = new CCellState();
			m_pCellState->CellRow = r;
			m_pCellState->CellCol = c;
			m_pCellState->CellForeCol = m_ts.GetCellForeColor();
			m_pCellState->CellBackCol = m_ts.GetCellBackColor();
			if(m_ts.GetTextMatrix(r, c).IsEmpty())
				m_pCellState->CellText = _T("");
			else
				m_pCellState->CellText = m_ts.GetTextMatrix(r, c);
			m_pTravObj->GridTexts.Add(m_pCellState); 
		}
	}
	m_pDoc->m_travArray.SetAtGrow(m_CurrentLoop - 1, m_pTravObj);
	m_pDoc->SetModifiedFlag();
}
void CTravView::SetCellStates()
{
	m_ts.SetFillStyle(0);
	m_bRedundant = true;
	int nObjects = m_pTravObj->GridTexts.GetSize();
	for(int index = 0; index < nObjects; index++)
		{
			m_pCellState = m_pTravObj->GridTexts[index];
			m_ts.SetRow(m_pCellState->CellRow);
			m_ts.SetCol(m_pCellState->CellCol);
			m_ts.SetCellBackColor(m_pCellState->CellBackCol);
			m_ts.SetCellForeColor(m_pCellState->CellForeCol);
			m_ts.SetText(m_pCellState->CellText);
		}
	m_bRedundant = false;

}
void CTravView::OnViewProperties() 
{
	ViewProperties(3);
	/*
// create propert box
	if(!m_pTravLoop)
	{
		m_pTravLoop = new CLoopProperty(this);
		CString str;
		str.Format(IDS_TRAVPROP_TITLE, m_pDoc->GetPathName());
		m_pTravLoop->SetWindowText(str);
	}
	m_pTravLoop->m_CPOne = m_ClosingPointOne;
	m_pTravLoop->m_CPTwo = m_ClosingPointTwo;
	m_pTravLoop->m_SPOne = m_OpeningPointOne;
	m_pTravLoop->m_SPTwo = m_OpeningPointTwo;
	double te, d, xe, ye;
	long r = GetAngleRow(m_TravPointIndex - 1);
	xe = s2d(m_ts.GetTextMatrix(r, 12L));
	ye = s2d(m_ts.GetTextMatrix(r, 11L));
	te = sqrt(xe*xe + ye*ye);
	if(te > 0.0)
		d = TotalDistanceToPoint(m_TravPointIndex)/te;
	else
		d = 0.0;
	m_pTravLoop->m_LinearError = m_LinearError = int(d);
	m_XError.Format("%8.4f", xe);
	m_YError.Format("%8.4f", ye);
	m_pTravLoop->m_xError = m_XError;
	m_pTravLoop->m_yError = m_YError;
	m_pTravLoop->m_nLoop = m_LoopNumber;
	m_pTravLoop->m_CurrentLoop = m_CurrentLoop;
	r = GetBearingRow(m_TravPointIndex);
	CDms dms(m_ts.GetTextMatrix(r, 2L));
	m_TotalAzimuthError = dms.seconds;
	CString str;
	str.Format(_T("%f"),m_TotalAzimuthError);
	m_pTravLoop->m_AzimError = str;
//	m_AzimuthErrorPS = 0;
//	if(m_AzimuthErrorPS > 0)
//		m_AzimuthErrorPS = m_TotalAzimuthError/m_TravPointIndex;
	str.Format(_T("%f"),m_AzimuthErrorPS);
	m_pTravLoop->m_AzimEPS = str;
	m_pTravLoop->m_nStations = m_TravPointIndex;
	m_pTravLoop->m_BlockString = m_blockstring;
	m_pTravLoop->UpdateCtrl();

//	m_TravLoopCheck = !m_TravLoopCheck;
	if(!m_pTravLoop->IsWindowVisible())
		m_pTravLoop->ShowWindow(SW_SHOW);	
	*/
}
void CTravView::ViewProperties(DWORD aggregate) 
{
		PropertyUpdate();
		COPYDATASTRUCT cds;
		cds.cbData = aggregate;
		cds.dwData = TravPropValues.GetSize() * sizeof(CPropertyValues);
		cds.lpData = &TravPropValues;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (WPARAM)this->m_hWnd;
		m_pWnd->SendMessage(WM_COPYDATA, wParam, lParam);
}
BOOL CTravView::Getd(long Index)
{
	long row = GetBearingRow(Index);
	BOOL corrected = m_ts.GetTextMatrix(row, 6L).IsEmpty();
	BOOL raw = m_ts.GetTextMatrix(row, 4L).IsEmpty();
	if(!corrected)
	{//read from corrected distance columns
		m_distance = s2d(m_ts.GetTextMatrix(row, 6L));
		return !corrected;
	}
	else //if(!raw)
	{// read from raw distance columns
		m_distance = s2d(m_ts.GetTextMatrix(row, 4L));
		CorrectDistance();
		return !raw;
	}
	return 0;
}

BOOL CTravView::Getb(long Index)
{
//	long row = GetBearingRow();
	long row = GetBearingRow(Index);

	BOOL corrected = m_ts.GetTextMatrix(row, 3L).IsEmpty();
	BOOL raw = m_ts.GetTextMatrix(row, 1L).IsEmpty();
	if(!corrected)
	{
	//read corrected bearing column
		CString s =m_ts.GetTextMatrix(row, 3L);
		if(s.CompareNoCase(m_sFixedAzim) == 0)
			s = s.Left(s.GetLength() - m_sFixedAzim.GetLength());
		m_bearing = ator(s);
	}
	else// if(!raw)
	// read raw bearing columns
		m_bearing = ator(m_ts.GetTextMatrix(row, 1L));
	return !corrected || !raw;

}

void CTravView::OnRowColChangeMsflexgridTrav() 
{
//	Process();
	
}

void CTravView::SetColors(long row, long col)
{
	BOOL f = TRUE;
	int r = row, c = col;
	if(row == -1 || col == -1)
	{
		r = m_ts.GetRow();
		c = m_ts.GetCol();
		f = FALSE;
	}
	m_ts.SetFillStyle(0);

	long bColor = m_ts.GetCellBackColor();
	long fColor = m_ts.GetCellForeColor();
	switch(r)
	{
	case 0://headers
	case 1:
	case 2:
		m_ts.SetCellForeColor(m_bColorHeader);
		return;
	case 3:
	case 4:
	case 5:
		m_ts.SetCellForeColor(bColor == vbRed? !bColor:vbRed);
		return;
	case 6:
		if(c == 2)
		m_ts.SetCellForeColor(bColor == vbRed? !bColor:vbRed);
		else
			m_ts.SetCellForeColor(bColor == vbBlack? !bColor:vbBlack);
		return;
	default:
		{
	if(r == GetBackbearingRow())
			{
			m_ts.SetCellForeColor(bColor == vbBlack? !bColor:vbBlack);
			return;
			}
	else if(r == GetAngleRow())
			{
			m_ts.SetCellForeColor(bColor == vbBlack? !bColor:vbBlack);
			return;
			}
	else if(r == GetBearingRow())
			{
				switch(m_ts.GetCol())
				{
				case 11:
				case 12:
					{
					m_ts.SetCellForeColor(vbRed);
					return;
					}
				default:
					m_ts.SetCellForeColor(bColor == vbBlack? !bColor:vbBlack);
					return;
				}
			}
		}

	}
}
/*
void CTravView::Coloring(const unsigned fcolor, const unsigned bcolor, BOOL f)
{
		if(f)
		{
		//	m_ts.SetBackColor(bcolor);
			m_ts.SetForeColor(fcolor);

		}
		else
		{
		//	m_ts.SetCellBackColor(bcolor);
			m_ts.SetCellForeColor(fcolor);
		}

}

*/
void CTravView::MovePoint()
{
	if(!m_bf)
		return;
	static long lrow = m_RowOneForArea + m_AreaPointCount;
	if(m_AreaCommand)
	{
		m_AreaPointCount++;

		CString strStart;
		double x1, y1, x2, y2;
		bool f;
		long row = m_RowOneForArea + m_AreaPointCount;
		m_ts.SetRows(m_ts.GetRows() + 1);
		m_ts.SetTextMatrix(row, 11L, m_northing);// northing
		m_ts.SetTextMatrix(row, 12L, m_easting);// easting
		m_ts.SetTextMatrix(row, 13L, m_ToPointId);// to point
		
		if(m_AreaPointCount > 1)
		{
			m_ts.SetTextMatrix(lrow, 0L, m_BackPointId);// to point
			lrow = row;
			x1 = s2d(m_ts.GetTextMatrix(row - 1, 12L));
			y1 = s2d(m_ts.GetTextMatrix(row - 1, 11L));
			x2 = s2d(m_easting);
			y2 = s2d(m_northing);
			CDms dms(bfrxy(x1, y1, x2, y2));
			strStart.Format(_T("%-12.4f"), dfrxy(x1, y1, x2, y2));
			m_ts.SetTextMatrix(row, 3L, dms.m_sResult);
			if(m_AreaPointCount > 2)
			{
			CDms pb(m_ts.GetTextMatrix(row - 1, 3L));
			double b = pb.radian > PI?pb.radian - PI:pb.radian + PI;
			CDms bb(b);
			dms-=bb;
			dms.normalize();
			m_ts.SetTextMatrix(row, 1L, dms.m_sResult);
			}
			m_ts.SetTextMatrix(row, 6L, strStart);
		}

		f = m_ts.GetTextMatrix(m_RowOneForArea + 1, 13L) == m_ToPointId;
		if( f && m_AreaPointCount > 1)
		{
		m_ts.SetRows(row+6);// add two rows for area result
		strStart.Format(IDS_AREA_M);
		m_ts.SetTextMatrix(++row, 5L, strStart);
		strStart.Format(_T("%20.3f"),m_geometry.Area(&m_ts,m_RowOneForArea, row,11L, 12L));
		m_ts.SetTextMatrix(++row, 6L, strStart);
		strStart.Format(IDS_AREA_HA);
		m_ts.SetTextMatrix(++row, 5L, strStart);
		strStart.Format(_T("%20.5f"), m_geometry.Area(&m_ts,m_RowOneForArea, row,11L, 12L) / 10000.0);
		m_ts.SetTextMatrix(++row, 6L, strStart);
		m_AreaPointCount = 0;
		m_AreaCommand = !m_AreaCommand;
		}
	}

}

void CTravView::CopyPoint()
{
	if(m_AreaCommand)
	{
		long cr = m_ts.GetRow();
		bool f1 = (m_BackPointId = m_ts.GetTextMatrix(cr, 0)) != _T("");// from point
		bool f2 = (m_easting = m_ts.GetTextMatrix(cr, 12)) != _T("");// easting
		bool f3 = (m_northing = m_ts.GetTextMatrix(cr, 11)) != _T("");// northing
		bool f4 = (m_ToPointId = m_ts.GetTextMatrix(cr, 13)) != _T("");// to point
		m_bf = f1 && f2 && f3 && f4;
	}

}

void CTravView::OnViewBottomleft() 
{
	m_ts.SetLeftCol(0L);
	m_ts.SetTopRow(GetBackbearingRow(m_TravPointIndex));
	
}

void CTravView::OnUpdateViewBottomleft(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ts.GetColIsVisible(0L) || m_ts.GetRowIsVisible(1L));
}

void CTravView::OnViewBottomright() 
{
	m_ts.SetLeftCol(13L);
	m_ts.SetTopRow(GetBackbearingRow(m_TravPointIndex));
}

void CTravView::OnUpdateViewBottomright(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ts.GetColIsVisible(0L) || m_ts.GetRowIsVisible(1L));
	
}

void CTravView::OnViewTopleft() 
{
	m_ts.SetLeftCol(13L);
	m_ts.SetTopRow(GetBackbearingRow(2L));
	
}

void CTravView::OnUpdateViewTopleft(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ts.GetColIsVisible(13L) || m_ts.GetRowIsVisible(m_ts.GetRows() - 1L));
}

void CTravView::OnViewTopright() 
{
	m_ts.SetLeftCol(0L);
	m_ts.SetTopRow(GetBackbearingRow(2L));
	
}

void CTravView::OnUpdateViewTopright(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ts.GetColIsVisible(0L) || m_ts.GetRowIsVisible(m_ts.GetRows() - 1L));
	
}

void CTravView::OnEditRemoverow() 
{
	m_ts.RemoveItem(m_ts.GetRow());
	
}

void CTravView::OnUpdateEditRemoverow(CCmdUI* pCmdUI) 
{
	BOOL f = m_ts.GetRow() > GetBearingRow(m_TravPointIndex);
	pCmdUI->Enable(m_AreaCommand && m_AreaPointCount && f);	
}

void CTravView::OnEditMoverowup() 
{
	m_ts.SetRowPosition(m_ts.GetRow(), m_ts.GetRow() - 1);
	
}

void CTravView::OnUpdateEditMoverowup(CCmdUI* pCmdUI) 
{
	BOOL f = m_ts.GetRow() > GetBearingRow(m_TravPointIndex) +2L;
	pCmdUI->Enable(m_AreaCommand && m_AreaPointCount && f);	
	
}

void CTravView::OnEditMoverowdown() 
{
	m_ts.SetRowPosition(m_ts.GetRow(), m_ts.GetRow() + 1);
	
}

void CTravView::OnUpdateEditMoverowdown(CCmdUI* pCmdUI) 
{
	BOOL f = m_ts.GetRow() > GetBearingRow(m_TravPointIndex);
	BOOL g = m_ts.GetRow() < m_ts.GetRows() - 1;
	pCmdUI->Enable(m_AreaCommand && m_AreaPointCount && f && g);	
	
}

BOOL CTravView::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
{

	// TODO: Add your message handler code here and/or call default
	int nPoints = pCopyDataStruct->dwData;
	CPoint3d* userData = (CPoint3d*)pCopyDataStruct->lpData;
	CString s;
	if(pWnd->m_hWnd == m_pWnd->m_asHandle)// from astro
		{
			;
		}
	else if (pWnd->m_hWnd == m_pWnd->m_DbHandle ||
			 pWnd->m_hWnd == m_pWnd->m_transHandle ||
			 pWnd->m_hWnd == m_pWnd->m_travHandle ||
			 pWnd->m_hWnd == m_pWnd->m_DWHandle)
		{
	// get the user coordinate value
		long row = m_ts.GetRow();
		for(int i = 0; i < nPoints; i++)
			{
			s.Format(_T("%-.4f"), userData[i].yy);
			m_ts.SetTextMatrix(row + i, 11L, s);
			s.Format(_T("%-.4f"), userData[i].xx);
			m_ts.SetTextMatrix(row + i, 12L, s);
			m_ts.SetTextMatrix(row + i, 13L, userData[i].pointId);
			}
		}
	else if(pWnd->m_hWnd ==  m_pWnd->m_leHandle)// from level
		{
			;
		}
	else if(pWnd->m_hWnd == m_pWnd->m_feHandle)// from fees
		{
			;
		}
	return TRUE;
//	return CFormView::OnCopyData(pWnd, pCopyDataStruct);
}
void CTravView::OnSettingsDocaccess()
{
	SetDocaccess(m_pApp->m_AllowedUsers, m_pDoc->m_ViewLock, m_pDoc->m_PrintLock, m_pDoc->m_EditLock);
	m_pDoc->SetModifiedFlag();
}

void CTravView::OnAddtoreport()
{
	SendToReport(m_ts, m_RowSel, m_ColSel, m_pWnd->m_RHandle, this);
	m_RowSel.SetSize(0);
	m_ColSel.SetSize(0);
}

void CTravView::OnUpdateAddtoreport(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_RowSel.GetSize() > 0 && m_ColSel.GetSize() > 0);
}

void CTravView::OnSetFocus(CWnd* pOldWnd)
{
	ViewProperties(4);
	CFormView::OnSetFocus(pOldWnd);
//	SetVoiceParent( this );
	// TODO: Add your message handler code here
}

void CTravView::OnUpdateFilePrint(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pApp->m_Legal || !m_pDoc->m_PrintLock);
}

void CTravView::OnProcessGrowexternaltable()
{
	GrowTable(m_pWnd->m_GridFile, m_ts, true);
	// TODO: Add your command handler code here
}

void CTravView::OnUpdateProcessGrowexternaltable(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_ts.GetRows() > 6);
	// TODO: Add your command update UI handler code here
}

void CTravView::DblClickMsflexgridTrav()
{
	m_bearingrow = GetBearingRow();
	m_anglerow = GetAngleRow();
	m_backbearingrow = GetBackbearingRow();
	long c = m_ts.GetCol();
	long rw = m_ts.GetRow();

				// setting or getting cell states		
				// enter predictive mode!
	m_textString.Empty();

	switch (c)
	{
	case 1:
	if(rw == m_backbearingrow )
	{
//		if(m_ts.GetText().IsEmpty())
		{
			m_textString = m_ts.GetTextMatrix(rw-1, 1L);
			if(m_textString.IsEmpty())
				return;
			m_ts.SetText(m_textString);
			bbearing = true;

		}

	}
	break;
	case 4:
	case 11:
	case 12:
	case 13:
	case 14:
		break;
	}
}

void CTravView::ClickMsflexgridTrav()
{
	m_bearingrow = GetBearingRow();
	m_anglerow = GetAngleRow();
	m_backbearingrow = GetBackbearingRow();
	long c = m_ts.GetCol();
	long rw = m_ts.GetRow();

				// setting or getting cell states		
				// enter predictive mode!

	switch (c)
	{
	case 1:
	m_textString.Empty();
	if(rw == m_backbearingrow )
	{
		{
			m_textString = m_ts.GetTextMatrix(rw-1, 1L);
			if(m_textString.IsEmpty())
				return;
			CDms dms(m_textString);
			double radian = dms.radian < PI ? dms.radian + PI : dms.radian - PI;
			m_ts.SetText(dms.rtodms(radian));

		}

	}
	break;
	case 4:
	case 11:
	case 12:
	case 13:
	case 14:
		break;
	}
}

void CTravView::OnEditExchangecontrols()
{
	CString sns, ses, snt, set,ps,pt;
	long t, r = m_ts.GetRow();
	long c = m_ts.GetCol();
	bool f = false;
	if(r == 3)
	{
		sns = m_ts.GetTextMatrix(3L, 11L);
		ses = m_ts.GetTextMatrix(3L, 12L);
		snt = m_ts.GetTextMatrix(4L, 11L);
		set = m_ts.GetTextMatrix(4L, 12L);
		ps = m_ts.GetTextMatrix(3L, 13L);
		pt = m_ts.GetTextMatrix(4L, 13L);
		t = 4;
	}
	else
	{// exchange between row 5 and row 4
		sns = m_ts.GetTextMatrix(5L, 11L);
		ses = m_ts.GetTextMatrix(5L, 12L);
		snt = m_ts.GetTextMatrix(4L, 11L);
		set = m_ts.GetTextMatrix(4L, 12L);
		ps = m_ts.GetTextMatrix(5L, 13L);
		pt = m_ts.GetTextMatrix(4L, 13L);
		f = true;
		t = 5;// assume r = 4
		if(r == 5)t = 4;
	}
	m_ts.SetRow(t);m_ts.SetCol(11L);
	m_northing = sns;
	m_easting = ses;
	m_ts.SetText(sns); m_ts.SetTextMatrix(t, 12L, ses);
	m_ts.SetTextMatrix(t, 13L, ps);
	m_northing = snt;
	m_easting = set;
	m_ts.SetRow(r);m_ts.SetCol(11L);
	m_ts.SetText(snt); m_ts.SetTextMatrix(r, 12L, set);
	m_ts.SetTextMatrix(r, 13L, pt);
	m_ts.SetRow(r);m_ts.SetCol(11L);
	if(m_ts.GetRows() > 6)
	{
		m_ts.SetRow(6);
		if(f)
		{
			Getb(0L);
			double br = m_bearing > PI? m_bearing - PI : m_bearing + PI;
			m_ts.SetTextMatrix(6L, 1L, rtodms(br));
			ps = m_ts.GetTextMatrix(5L, 13L);
			m_ts.SetTextMatrix(8L, 0L, ps);
		}
	}

	m_ts.SetCol(c);
	// TODO: Add your command handler code here
}

void CTravView::OnUpdateEditExchangecontrols(CCmdUI *pCmdUI)
{
	long r = m_ts.GetRow();
	bool b = r >= 3 || r <= 5;
	pCmdUI->Enable(b);
	// TODO: Add your command update UI handler code here
}


BOOL CTravView::CheckClose() 
{
	// input pointid row before current point
	long row1 = 0,row2 = 0, i, r = m_ts.GetRow();
	CString s1, s2;
	for(i = 3; i < 6; i++)
	{
	s1 = m_ts.GetTextMatrix(i, 13L);
	if(s1.FindOneOf(_T("IiBb@#$*")) != -1)
	{
		s1.Trim();
		s1=s1.Left(s1.GetLength() -1);
	}
	else if(s1 == m_ts.GetTextMatrix(r-3, 13L))
		s1 == m_ts.GetTextMatrix(i, 13L);

		if(s1 == m_ts.GetTextMatrix(r-3, 13L))
		{
			m_pTravObj->CPOne = m_ClosingPointOne = m_ts.GetTextMatrix(r-3, 13L);
			row1 = i;
		}
	}

	for(i = 3; i < 6; i++)
	{
	s1 = m_ts.GetTextMatrix(i, 13L);
	if(s1.FindOneOf(_T("IiBb@#$*")) != -1)
	{
		s1.Trim();
		s1=s1.Left(s1.GetLength() -1);
	}
	else if(s1 == m_ts.GetTextMatrix(r-3, 13L))
		s1 == m_ts.GetTextMatrix(i, 13L);

		if(s1 == m_ts.GetTextMatrix(r, 13L))
		{
			m_pTravObj->CPTwo = m_ClosingPointTwo = m_ts.GetTextMatrix(r, 13L);
			row2 = i;
		}
	}
	if(!row1)
	{
		row1 = row2 == 4? 5:4;
	}
	else if(!row2)
	{
		row2 = row1 == 4? 5:4;
	}
	
	if(m_ClosingPointOne != m_ClosingPointTwo)
		{
			if(m_pTravObj)
			{
			m_pTravObj->Ceasting1 = s2d(m_ts.GetTextMatrix(row1, 12L));
			m_pTravObj->Cnorthing1 = s2d(m_ts.GetTextMatrix(row1, 11L));
			m_pTravObj->Ceasting2 = s2d(m_ts.GetTextMatrix(row2, 12L));
			m_pTravObj->Cnorthing2 = s2d(m_ts.GetTextMatrix(row2, 11L));
			}
			m_pDoc->SetModifiedFlag();
		}
		else
			return false;
	return true;
	
}


BOOL CTravView::CheckOpeningTag() 
{
	long row1 = 0,row2 = 0, i;
	double br,x1,y1,x2,y2;
    BOOL f1, f2;
	CString s;
	for(i = 3; i < 6; i++)
	{
		s = m_ts.GetTextMatrix(i, 13L).Right(1);
		f2 = s.FindOneOf(_T("Ii*$"));
		if(f2 != -1)
		{
			m_pTravObj->OPTwo = m_OpeningPointTwo = m_ts.GetTextMatrix(i, 13L);
			row2 = i;
			break;
		}
	}

	for(i = 3; i < 6; i++)
	{
		s = m_ts.GetTextMatrix(i, 13L).Right(1);
		f1 = s.FindOneOf(_T("Bb#@"));
		if(f1 != -1)
		{
			m_pTravObj->OPOne = m_OpeningPointOne = m_ts.GetTextMatrix(i, 13L);
			row1 = i;
			break;
		}
	}
	
	if(f1 != -1 && f2 != -1)
		{
			x1 = s2d(m_ts.GetTextMatrix(row1, 12L));
			y1 = s2d(m_ts.GetTextMatrix(row1, 11L));
			easting = x2 = s2d(m_ts.GetTextMatrix(row2, 12L));
			northing = y2 = s2d(m_ts.GetTextMatrix(row2, 11L));
			br = bfrxy(x1, y1,x2, y2);
			br = br > PI? br - PI : br + PI;
			m_ts.SetTextMatrix(6L, 1L, rtodms(br));
			m_ts.SetTextMatrix(8L, 0L, m_OpeningPointTwo);

			m_pDoc->SetModifiedFlag();
			return true;
		}
		else
			return false;
	return true;
	
}


void CTravView::SelChangeMsflexgridTrav()
{
	long lngRow;
	m_ts.SetRedraw(false);
	m_ts.SetCol(0);
	for(long row = 0; row < m_ts.GetRows(); row++)
	{
		m_ts.SetRow(row);
		if(m_ts.GetCellBackColor() == m_ts.GetBackColorSel())
			;
	}
	int row = m_ts.GetRowSel();

	// TODO: Add your message handler code here
}
void CTravView::CalculateInverse()
{
	double x1, y1, x2, y2;
	CString ds; long r, row = m_RowOneForArea;
//	m_ts.SetTextMatrix(row, 6L, "Reverse And Area Computations");// position point
	m_ts.SetRows(++row + m_RowSel.GetSize());

	for(r = 0; r < m_RowSel.GetSize(); r++)
	{
		m_ts.SetTextMatrix(r + row, 13L, m_ts.GetTextMatrix(m_RowSel[r], 13L));// position point
		m_ts.SetTextMatrix(r + row, 12L, m_ts.GetTextMatrix(m_RowSel[r], 12L));// position easting
		m_ts.SetTextMatrix(r + row, 11L, m_ts.GetTextMatrix(m_RowSel[r], 11L));// position northing
		if(r > 0)
		{
			m_ts.SetTextMatrix(r + row, 0L, m_ts.GetTextMatrix(r + row - 1, 13L));// position northing
			x1 = s2d(m_ts.GetTextMatrix(m_RowSel[r - 1], 12L));
			y1 = s2d(m_ts.GetTextMatrix(m_RowSel[r - 1], 11L));
			x2 = s2d(m_ts.GetTextMatrix(m_RowSel[r], 12L));
			y2 = s2d(m_ts.GetTextMatrix(m_RowSel[r], 11L));
		// compute bearing
			m_ts.SetTextMatrix(r + row, 4L, rtodms(bfrxy(x1, y1, x2, y2)));// position point
			ds.Format(_T("%12.4f"), dfrxy(x1, y1, x2, y2));ds.Trim();
			m_ts.SetTextMatrix(r + row, 6L, ds);// position distance
		//	m_ts.SetRows(m_ts.GetRows() + 1);
		}
	}
		m_ts.SetRows(m_ts.GetRows() + 5);
		ds.Format(_T("%20.4f"), Area(m_ts, row, row + r - 1, 11L, 12L));ds.Trim();
		m_ts.SetTextMatrix(r + row + 1, 11L, _T("Area(sq.m) = ") );// position distance
		m_ts.SetTextMatrix(r + row + 1, 12L, ds );// position distance
		ds.Format(_T("%12.4f"), Area(m_ts, row, row + r - 1, 11L, 12L) / 10000.);ds.Trim();
		m_ts.SetTextMatrix(r + row + 2, 11L, _T("Area(Ha) = ") );// position distance
		m_ts.SetTextMatrix(r + row + 2, 12L, ds );// position distance


}

void CTravView::OnProcessTraversesimulation()
{
	m_TraverseSimulation = !m_TraverseSimulation;
	if(m_TraverseSimulation)
	{
		CTravSimulation ts;
		if(ts.DoModal() == IDOK)
		{
			m_yerror = ts.m_yeps;
			m_xerror = ts.m_xeps;
			m_AzimuthErrorPS = ts.m_aeps;
		}

	}
}

void CTravView::OnUpdateProcessTraversesimulation(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_TraverseSimulation);
	// TODO: Add your command update UI handler code here
}

void CTravView::OnEditSelectrows()
{

	CRowSelector rs;
	long r;
	m_RowSel.RemoveAll();
	if(rs.DoModal() == IDOK)
	{
		if(rs.m_RowSel.GetSize() > 3)
			m_RowSel.Append(rs.m_RowSel);

		if(!rs.m_IdSel.IsEmpty())
		{
			if(rs.m_IdSel[0].IsEmpty())
			{
				for(r = 3; r < m_ts.GetRows() - 3; r=+3)
				{
					if(m_ts.GetTextMatrix(r, 13L).Find(rs.m_IdSel[0]) != -1)
						m_RowSel.Add(r);
					if(m_ts.GetTextMatrix(r+3, 13L).Find(rs.m_IdSel[1]) >= 0)
						break;
				}
			}

		}
	}
	// TODO: Add your command handler code here
}

void CTravView::OnUpdateEditSelectrows(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}

void CTravView::MouseMoveMsflexgridTrav(short Button, short Shift, long x, long y)
{
	// TODO: Add your message handler code here
}

void CTravView::OnColourTraversecoloura()
{
	CColorDialog cd;
	if(cd.DoModal() == IDOK)
	{
		m_bColorTravA = cd.GetColor();
	}
}

void CTravView::OnColourTraversecolourb()
{
	CColorDialog cd;
	if(cd.DoModal() == IDOK)
	{
		m_bColorTravB = cd.GetColor();
	}
}

void CTravView::OnColourHeaderrows()
{
	CColorDialog cd;
	if(cd.DoModal() == IDOK)
	{
		m_bColorHeader = cd.GetColor();
	}
	
	// TODO: Add your command handler code here
}

void CTravView::OnColourReversecomputation()
{
	CColorDialog cd;
	if(cd.DoModal() == IDOK)
	{
		m_bColorReverse = cd.GetColor();
	}
}

void CTravView::OnProcessLockthistraverse()
{
	m_TravObjLock = !m_TravObjLock;
	// TODO: Add your command handler code here
}

void CTravView::OnUpdateProcessLockthistraverse(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_TravObjLock);
	// TODO: Add your command update UI handler code here
}

void CTravView::OnExportPtidxyz()
{
	TWriteFile(m_ts, m_RowSel, 0, 1);
	// TODO: Add your command handler code here
}

void CTravView::OnExportPtidyxz()
{
	TWriteFile(m_ts, m_RowSel, 1, 1);
	// TODO: Add your command handler code here
}

void CTravView::OnExportXyzptid()
{
	TWriteFile(m_ts, m_RowSel, 2, 1);
	// TODO: Add your command handler code here
}

void CTravView::OnExportYxzptid()
{
	TWriteFile(m_ts, m_RowSel, 3, 1);
	// TODO: Add your command handler code here
}

void CTravView::OnExportPtidxyzc()
{
	TWriteFile(m_ts, m_RowSel, 4, 1);
	// TODO: Add your command handler code here
}

void CTravView::OnExportPtidyxzc()
{
		TWriteFile(m_ts, m_RowSel, 5, 1);
	// TODO: Add your command handler code here
}

void CTravView::OnUpdateExportPtidxyz(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pApp->m_Legal);
	// TODO: Add your command update UI handler code here
}

void CTravView::OnUpdateExportPtidyxz(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pApp->m_Legal);
	// TODO: Add your command update UI handler code here
}

void CTravView::OnUpdateExportXyzptid(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pApp->m_Legal);
	// TODO: Add your command update UI handler code here
}

void CTravView::OnUpdateExportYxzptid(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pApp->m_Legal);
	// TODO: Add your command update UI handler code here
}

void CTravView::OnUpdateExportPtidxyzc(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pApp->m_Legal);
	// TODO: Add your command update UI handler code here
}

void CTravView::OnUpdateExportPtidyxzc(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pApp->m_Legal);
	// TODO: Add your command update UI handler code here
}

void CTravView::OnEditTagasray()
{
	CString s = m_ts.GetText();
	s.Trim();
	s+=m_Ray;
	m_ts.SetText(s);
	// TODO: Add your command handler code here
}

void CTravView::OnUpdateEditTagasray(CCmdUI *pCmdUI)
{
	bool f1 = m_ts.GetCol() == 13L;
	bool f2 = m_ts.GetRow() == GetBearingRow();
	pCmdUI->Enable(f1 && f2);
// TODO: Add your command update UI handler code here
}


void CTravView::OnProcessComputefinaltraverse()
{
	RunThrough(1, m_endIndex);
	GetCellStates();
	// TODO: Add your command handler code here
}

void CTravView::OnUpdateProcessComputefinaltraverse(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_ReCompute);
	// TODO: Add your command update UI handler code here
}


void CTravView::OnProcessWritecsv()
{
	// TODO: Add your command handler code here
	// write a extended csv file with the coordinates
	// to export to a shapefile processor
	WriteCSV(m_ts, 1L, m_ts.GetRows(), m_ColSel, 1L);


}


void CTravView::OnUpdateProcessWritecsv(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_ts.GetRows() > 3);
	// TODO: Add your command update UI handler code here
}


void CTravView::OnProcessExporttoexcel()
{
	/*
	CExelDialog* exd = new CExelDialog(this);
	if(exd)
	{
		exd->ShowWindow(SW_NORMAL);
		exd->RunExcel(m_RowSel,&m_ts, 3);
	}
	*/
	ExportTableToExcel(m_ColSel, &m_ts);
	// TODO: Add your command handler code here
}
void  CTravView::PropertyUpdate()
{
	m_FirstPropertyIndex = m_pDoc->m_FirstPropertyIndex;

	CPropertyValues* prop = new CPropertyValues();
	prop->Name =_T("Traverse");
	prop->Value =_T("");
	prop->Description =_T("");
	prop->PropType = 0;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Adjustment Type");
	prop->Value = m_Transit ? _T("Transit") : _T("Bowditch");
	prop->Description =m_Transit ? _T("Adjustment is computed by transit method") : _T("Adjustment is computed by bowditch metgod");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Opening Line");
	prop->Value = _T("");
	prop->Description = _T("");
	prop->PropType = 999;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Opening Line");
	prop->Value = _T("");
	prop->Description = _T("");
	prop->PropType = 0;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Fro PointId");
	prop->Value = m_OpeningPointOne;
	prop->Description = _T("First point");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	GetCoordinates(m_OpeningPointOne);
	prop = new CPropertyValues();
	prop->Value = m_easting;
	prop->Description = _T("Easting or X coordinate of first point");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Northing");
	prop->Value = m_northing;
	prop->Description = _T("Northing or Y coordinate of first point");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("To PointId");
	prop->Value = m_OpeningPointTwo;
	prop->Description = _T("Second point");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	GetCoordinates(m_OpeningPointTwo);
	prop = new CPropertyValues();
	prop->Name =_T("Easting");
	prop->Value = m_easting;
	prop->Description = _T("Easting or X coordinate of second point");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Northing");
	prop->Value = m_northing;
	prop->Description = _T("Northing or Y coordinate of second point");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Northing");
	prop->Value = m_northing;
	prop->Description = _T("Northing or Y coordinate of second point");
	prop->PropType = 999;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Closing Line");
	prop->Value = _T("");
	prop->Description = _T("");
	prop->PropType = 0;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Fro PointId");
	prop->Value = m_ClosingPointOne;
	prop->Description = _T("Starting Point");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	GetCoordinates(m_ClosingPointOne);
	prop = new CPropertyValues();
	prop->Name =_T("Easting");
	prop->Value = m_easting;
	prop->Description = _T("Easting or X coordinate of first point");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Northing");
	prop->Value = m_northing;
	prop->Description = _T("Northing or Y coordinate of second point");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("To PointId");
	prop->Value = m_ClosingPointTwo;
	prop->Description = _T("Starting Point");
	prop->PropType =3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	GetCoordinates(m_ClosingPointTwo);
	prop = new CPropertyValues();
	prop->Name =_T("Easting");
	prop->Value = m_easting;
	prop->Description = _T("Easting or X coordinate of first point");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Northing");
	prop->Value = m_northing;
	prop->Description = _T("Northing or Y coordinate of second point");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Closing Error");
	prop->Value = _T("");
	prop->Description = _T("");
	prop->PropType = 999;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Closing Error");
	prop->Value = _T("");
	prop->Description = _T("");
	prop->PropType = 0;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
//	GetYError();
//	GetXError();
	prop = new CPropertyValues();
	prop->Name =_T("Northing Error");
	prop->Value = m_YError;
	prop->Description = _T("Total Error in Northing");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Easting Error");
	prop->Value = m_XError;
	prop->Description = _T("Total error in Easting");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	CString str;
	str.Format(_T("1:%12d"), m_LinearError == 0 ? 1: 1/m_LinearError);
	prop = new CPropertyValues();
	prop->Name =_T("Linear Error");
	prop->Value = str;
	prop->Description = _T("Total Error of traverse");
	prop->PropType = 3;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);

	m_FirstPropertyIndex++;
	prop = new CPropertyValues();
	prop->Name =_T("Linear Error");
	prop->Value = str;
	prop->Description = _T("Total Error of traverse");
	prop->PropType = 999;
	TravPropValues.SetAtGrow(m_FirstPropertyIndex, prop);
	m_FirstPropertyIndex++;

	if(PROPDATA::Index < m_FirstPropertyIndex)
		PROPDATA::Index = m_FirstPropertyIndex;
}


void CTravView::OnKillFocus(CWnd* pNewWnd)
{
	ViewProperties(2);
	CFormView::OnKillFocus(pNewWnd);

	// TODO: Add your message handler code here
}


void CTravView::OnSettingsOutputformats()
{
	SetOutputFormats();
// TODO: Add your command handler code here
}
