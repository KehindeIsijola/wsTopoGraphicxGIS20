// ListViews.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "comResource.h"
#include "TpSymbols.h"
#include "tpms\tpms.h"
#include "tpms\csvfile.h"
#include "Theodolite.h"
#include "listDoc.h"
#include "ListViews.h"
#include "ListProperty.h"
#include "ListTypes.h"
#include "CorDialog.h"
#include "AlineAdjust.h"
#include "tpms\utmzoning.h"
#include "tpms\PrintingColumns.h"
#include "tpms\Calculator.h"
#include "tpms\TableWidths.h"
#include "tpms\BlockPlot.h"
#include "tpms\NumberSystem.h"
#include "tpms\password.h"
#include "tpms\ExelDialog.h"
#include "tpms\AngleReduction.h"
#include "XYZCollector.h"
#include "TravSimulation.h"
#include <cmath>
#include <htmlhelp.h>
#include "RepDataFormat.h"

#include <string>
 
using namespace std;

#define FILENAME(FileName, n ) "fileName##n\0"
#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */
#pragma warning(disable : 6031) 


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "UserDefines.h"
//PROPDATA prodata;// global instance of PRODATA struct for this file
//int PROPDATA::Index = 0;

/////////////////////////////////////////////////////////////////////////////
// CListViews
bool headeradded = false;

static UINT WM_FINDREPLACE = ::RegisterWindowMessage(FINDMSGSTRING);
IMPLEMENT_DYNCREATE(CListViews, CFormView)

BEGIN_MESSAGE_MAP(CListViews, CFormView)
	//{{AFX_MSG_MAP(CListViews)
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
	ON_WM_DESTROY()
	ON_WM_SETFOCUS()
	ON_WM_SIZE()
	ON_COMMAND(ID_TRANS_GRID, &CListViews::OnTransGrid)
	ON_UPDATE_COMMAND_UI(ID_TRANS_GRID, &CListViews::OnUpdateTransGrid)
	ON_COMMAND(ID_TRANS_GRIDANGLE, &CListViews::OnTransGridangle)
	ON_UPDATE_COMMAND_UI(ID_TRANS_GRIDANGLE, &CListViews::OnUpdateTransGridangle)
	ON_COMMAND(ID_TRANS_UTMNTMGEO, &CListViews::OnTransUtmntmgeo)
	ON_COMMAND(ID_TRANS_DATUM_7P, &CListViews::On7parametertransformations)
	ON_UPDATE_COMMAND_UI(ID_TRANS_DATUM_7P, &CListViews::OnUpdate7parmtransformations)

	ON_UPDATE_COMMAND_UI(ID_TRANS_UTMNTMGEO, &CListViews::OnUpdateTransUtmntmgeo)
	ON_COMMAND(ID_EDIT_CLEARS, &CListViews::OnEditClearlist)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CLEARS, &CListViews::OnUpdateEditClearlist)
	ON_COMMAND(ID_EDIT_ADDROW, &CListViews::OnEditAddrow)
	ON_COMMAND(ID_EDIT_INSERTROW, &CListViews::OnEditInsertrow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_INSERTROW, &CListViews::OnUpdateEditInsertrow)
	ON_COMMAND(ID_EDIT_NEW, &CListViews::OnEditNewlist)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEW, &CListViews::OnUpdateEditNewlist)
	ON_COMMAND(ID_EDIT_NEXT, &CListViews::OnEditNextlist)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEXT, &CListViews::OnUpdateEditNextlist)
	ON_COMMAND(ID_EDIT_PREVIOUS, &CListViews::OnEditPrevlist)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PREVIOUS, &CListViews::OnUpdateEditPrevlist)
	ON_COMMAND(ID_EDIT_REMOVELIST, &CListViews::OnEditRemovelist)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REMOVELIST, &CListViews::OnUpdateEditRemovelist)
	ON_COMMAND(ID_EDIT_REDROW, &CListViews::OnEditRedrow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REDROW, &CListViews::OnUpdateEditRedrow)
	ON_COMMAND(ID_EDIT_MOVEROW, &CListViews::OnEditMoverow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_MOVEROW, &CListViews::OnUpdateEditMoverow)
	ON_COMMAND(ID_SETTINGS_LISTING, &CListViews::OnSettingsListing)
	ON_COMMAND(ID_SETTINGS_PERCELATION, &CListViews::OnSettingsPercelation)
	ON_COMMAND(ID_SETTINGS_ALIGNMENT, &CListViews::OnSettingsAlignment)
	ON_COMMAND(ID_SETTINGS_3DTACHY, &CListViews::OnSettings3dtachy)
	ON_COMMAND(ID_SETTINGS_REGLISTING, &CListViews::OnSettingsRegListing)
	ON_COMMAND(ID_SETTINGS_TRAVERSE, &CListViews::OnSettingsTraverse)
	ON_COMMAND(ID_SETTINGS_OGUNLISTING, &CListViews::OnSettingsOgunListing)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_NORMAL, &CListViews::OnSettingsDatainputmodeNormal)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_DATAINPUTMODE_NORMAL, &CListViews::OnUpdateSettingsDatainputmodeNormal)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_PREDICTIVE, &CListViews::OnSettingsDatainputmodePredictive)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_DATAINPUTMODE_PREDICTIVE, &CListViews::OnUpdateSettingsDatainputmodePredictive)
	ON_COMMAND(ID_SETTINGS_SETHEADERSTRING, &CListViews::OnSettingsSetHeaderString)
	ON_COMMAND(ID_SETTINGS_SETFOOTERSTRING, &CListViews::OnSettingsSetFooterString)
	ON_COMMAND(ID_SETTINGS_GRID, &CListViews::OnSettingsProjectionGrid)
	ON_COMMAND(ID_SETTINGS_REFERENCEELLIPSOID, &CListViews::OnSettingsReferenceellipsoid)
	ON_COMMAND(ID_SETTINGS_FONT_HEADING, &CListViews::OnSettingsFontHeading)
	ON_COMMAND(ID_SETTINGS_FONT_FORMENTRIES, &CListViews::OnSettingsFontFormentries)
	ON_COMMAND(ID_SETTINGS_FONT_ANNOTATIONS, &CListViews::OnSettingsFontAnnotations)
	ON_COMMAND(ID_SETTINGS_SELECTCOLUMNS, &CListViews::OnSettingsSelectcolumns)
	ON_COMMAND(ID_SETTINGS_DISPLAYTABLECOLUMN, &CListViews::OnSettingsDisplaytablecolumn)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_DISPLAYTABLECOLUMN, &CListViews::OnUpdateSettingsDisplaytablecolumn)
	ON_COMMAND(ID_SETTINGS_BLOCKANDPLOTNUMBER_SELECTBLOCKNUMBERTYPE, &CListViews::OnSettingsBlockNumberSystem)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_BLOCKANDPLOTNUMBER_SELECTBLOCKNUMBERTYPE, &CListViews::OnUpdateSettingsBlockNumberSystem)
	ON_COMMAND(ID_SETTINGS_BLOCKANDPLOTNUMBER_SELECTPLOTNUMBERTYPE, &CListViews::OnSettingsBlockNumberSystem)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_BLOCKANDPLOTNUMBER_SELECTPLOTNUMBERTYPE, &CListViews::OnUpdateSettingsPlotNumberSystem)
	ON_COMMAND(ID_TOOLS_CALCULATOR,  &CListViews::OnToolsCalculator)
	ON_COMMAND(ID_PROCESS_PICK,  &CListViews::OnProcessPick)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_PICK,  &CListViews::OnUpdateProcessPick)
	ON_COMMAND(ID_PROCESS_UNDOPICK,  &CListViews::OnProcessUndopick)
	ON_COMMAND(ID_PROCESS_PLOT,  &CListViews::OnProcessPlot)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_PLOT, OnUpdateProcessPlot)
	ON_COMMAND(ID_PROCESS_REGISTER,  &CListViews::OnProcessRegister)
	ON_COMMAND(ID_PROCESS_CONVERSIONS_TOUTM, &CListViews::OnProcessConversionsToutm)
	ON_COMMAND(ID_PROCESS_COMPUTEDISTANCE, &CListViews::OnProcessComputedistance)
	ON_COMMAND(ID_PROCESS_BOUNDARYLENGTH, &CListViews::OnProcessBoundarylength)
	ON_COMMAND(ID_EDIT_FIND,  &CListViews::OnEditFind)
	ON_UPDATE_COMMAND_UI(ID_EDIT_FIND, &CListViews::OnUpdateEditFind)
	ON_COMMAND(ID_EDIT_FINDANDREPLACE, &CListViews::OnEditFindAndReplace)
	ON_UPDATE_COMMAND_UI(ID_EDIT_FINDANDREPLACE, &CListViews::OnUpdateEditFindAndReplace)
	ON_COMMAND(ID_MAKEBLOCKFILE, &CListViews::OnMakeblockfile)
	ON_COMMAND(ID_HELP_LISTINGHELP, &CListViews::OnHelpListhelp)
	ON_UPDATE_COMMAND_UI(ID_MAKEBLOCKFILE, &CListViews::OnUpdateMakeblockfile)
	ON_COMMAND(ID_PROCESS_AREA, &CListViews::OnProcessArea)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_AREA, &CListViews::OnUpdateProcessArea)
	ON_COMMAND(ID_EDIT_NEWALIGNMENT, &CListViews::OnEditNewAlign)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEWALIGNMENT, &CListViews::OnUpdateEditNewAlign)
	ON_COMMAND(ID_EDIT_NEWBLOCK, &CListViews::OnEditNewblock)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEWBLOCK, &CListViews::OnUpdateEditNewblock)
	ON_COMMAND(ID_EDIT_RECOMPUTE, &CListViews::OnEditRecompute)
	ON_UPDATE_COMMAND_UI(ID_EDIT_RECOMPUTE, &CListViews::OnUpdateEditRecompute)
	ON_COMMAND(ID_EDIT_NEWPLOT, &CListViews::OnEditNewplot)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEWPLOT, &CListViews::OnUpdateEditNewplot)
	ON_COMMAND(ID_EDIT_COPY, &CListViews::OnEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, &CListViews::OnEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, &CListViews::OnUpdateEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, &CListViews::OnUpdateEditCopy)
	ON_COMMAND(ID_EDIT_DUPCHECK, &CListViews::OnEditDupCheck)
	ON_COMMAND(ID_EDIT_DUPSCHECK, &CListViews::OnEditDupsCheck)
	ON_COMMAND(ID_EDIT_DUPSCHECKREPORT, &CListViews::OnEditDupsCheckReport)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DUPCHECK, &CListViews::OnUpdateEditDupCheck)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DUPSCHECK, &CListViews::OnUpdateEditDupsCheck)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DUPSCHECKREPORT, &CListViews::OnUpdateEditDupsCheckReport)
	ON_COMMAND(ID_SETTINGS_OPERATION_TRILATERATION, &CListViews::OnSettingsOperationTrilateration)
	ON_COMMAND(ID_SETTINGS_CONSTANTS, &CListViews::OnSettingsConstants)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_CONSTANTS, &CListViews::OnUpdateSettingsConstants)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_DOCACCESS, &CListViews::OnUpdateSettingsDocaccess)
	ON_COMMAND(ID_SETTINGS_DOCACCESS, &CListViews::OnSettingsDocaccess)
	ON_COMMAND(ID_VIEW_PROPERTIES,  &CListViews::OnViewProperties)
	ON_NOTIFY_EX(TTN_NEEDTEXT, 0, OnToolTipNotify)
	ON_COMMAND(ID_FILE_PRINT, &CFormView::OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, &CListViews::OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CFormView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CFormView::OnFilePrintPreview)
	ON_REGISTERED_MESSAGE( WM_FINDREPLACE, &CListViews::OnFindReplace )
	ON_MESSAGE(WM_USER_SET_LISTING, &CListViews::OnSetListing) 
	ON_MESSAGE(WM_USER_GET_COORDINATES, &CListViews::OnGetCoordinates) 
	ON_MESSAGE(WM_USER_GET_RESPONSE, &CListViews::OnGetResponse) 
	ON_MESSAGE(WM_USER_TABLEPROCESS, &CListViews::OnTableProcess) 
	ON_COMMAND(ID_ADDTOREPORT, &CListViews::OnAddtoreport)
	ON_UPDATE_COMMAND_UI(ID_ADDTOREPORT, &CListViews::OnUpdateAddtoreport)
	ON_COMMAND(ID_PROCESS_GROWEXTERNALTABLE, &CListViews::OnProcessGrowexternaltable)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_GROWEXTERNALTABLE, &CListViews::OnUpdateProcessGrowexternaltable)
	ON_COMMAND(ID_PROCESS_WRITECSV, &CListViews::OnProcessWritecsv)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_WRITECSV, &CListViews::OnUpdateProcessWritecsv)
	ON_COMMAND(ID_PROCESS_EXPORTTOEXCEL, &CListViews::OnProcessExporttoexcel)
	ON_WM_KILLFOCUS()
	ON_WM_LBUTTONDBLCLK()
	ON_COMMAND(ID_ROWNUMBER_ADD, &CListViews::OnRownumberAdd)
	ON_COMMAND(ID_ROWNUMBER_REMOVE, &CListViews::OnRownumberRemove)
	ON_COMMAND(ID_LISTING_HELP, &CListViews::OnListingHelp)
	ON_COMMAND(ID_HELP_KEYBOARDMAP, &CListViews::OnHelpKeyboardmap)
	ON_COMMAND(ID_PROCESS_EXPORTTODXF, &CListViews::OnProcessExporttodxf)
	ON_COMMAND(ID_LSTVIEW_INPUTBOX, &CListViews::OnLstviewInputbox)
	ON_COMMAND(ID_SETTINGS_DRAWINGPARAMETERS, &CListViews::OnSettingsDrawingparameters)
	ON_COMMAND(ID_BLOCKPLOTHEADER_ADD, &CListViews::OnBlockplotheaderAdd)
	ON_COMMAND(ID_BLOCKPLOTHEADER_REMOVE, &CListViews::OnBlockplotheaderRemove)
	ON_UPDATE_COMMAND_UI(ID_BLOCKPLOTHEADER_ADD, &CListViews::OnUpdateBlockplotheaderAdd)
	ON_UPDATE_COMMAND_UI(ID_BLOCKPLOTHEADER_REMOVE, &CListViews::OnUpdateBlockplotheaderRemove)
	ON_COMMAND(ID_SETTINGS_OUTPUTFORMATS, &CListViews::OnSettingsOutputformats)
	ON_COMMAND(ID_PROCESS_LINEPLOT, &CListViews::OnProcessLineplot)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_LINEPLOT, &CListViews::OnUpdateProcessLineplot)
	ON_COMMAND(ID_PROCESS_POINTPLOT, &CListViews::OnProcessPointplot)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_POINTPLOT, &CListViews::OnUpdateProcessPointplot)
	ON_COMMAND(ID_PROCESS_TRANSLATELIST, &CListViews::OnProcessTranslatelist)
	ON_UPDATE_COMMAND_UI(ID_PROCESS_TRANSLATELIST, &CListViews::OnUpdateProcessTranslatelist)
	ON_COMMAND(ID_VIEW_BOTTOMLEFT, &CListViews::OnViewBottomleft)
	ON_UPDATE_COMMAND_UI(ID_VIEW_BOTTOMLEFT, &CListViews::OnUpdateViewBottomleft)
	ON_COMMAND(ID_VIEW_BOTTOMRIGHT, &CListViews::OnViewBottomright)
	ON_UPDATE_COMMAND_UI(ID_VIEW_BOTTOMRIGHT, &CListViews::OnUpdateViewBottomright)
	ON_COMMAND(ID_VIEW_TOPLEFT, &CListViews::OnViewTopleft)
	ON_UPDATE_COMMAND_UI(ID_VIEW_TOPLEFT, &CListViews::OnUpdateViewTopleft)
	ON_COMMAND(ID_VIEW_TOPRIGHT, &CListViews::OnViewTopright)
	ON_UPDATE_COMMAND_UI(ID_VIEW_TOPRIGHT, &CListViews::OnUpdateViewTopright)
	ON_COMMAND(ID_IMPORT_FROMCSV, &CListViews::OnImportFromcsv)
	ON_COMMAND(ID_IMPORT_FROMEXCEL, &CListViews::OnImportFromexcel)
	ON_UPDATE_COMMAND_UI(ID_IMPORT_FROMEXCEL, &CListViews::OnUpdateImportFromexcel)
	ON_UPDATE_COMMAND_UI(ID_IMPORT_FROMCSV, &CListViews::OnUpdateImportFromcsv)
	ON_COMMAND(ID_EXPORT_PARCELTODXF, &CListViews::OnExportParceltodxf)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_PARCELTODXF, &CListViews::OnUpdateExportParceltodxf)
	ON_COMMAND(ID_EXPORT_PARCELTOCSV, &CListViews::OnExportParceltocsv)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_PARCELTOCSV, &CListViews::OnUpdateExportParceltocsv)
	ON_COMMAND(ID_EXPORT_TABLETOEXCELWORKBOOK, &CListViews::OnExportTabletoexcelworkbook)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_TABLETOEXCELWORKBOOK, &CListViews::OnUpdateExportTabletoexcelworkbook)
	ON_COMMAND(ID_EXPORT_TOCSVFORSHAPEFILEPLOT, &CListViews::OnExportTocsvforshapefileplot)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_TOCSVFORSHAPEFILEPLOT, &CListViews::OnUpdateExportTocsvforshapefileplot)
	ON_COMMAND(ID_EDIT_INSERTDATA, &CListViews::OnEditInsertdata)
	ON_UPDATE_COMMAND_UI(ID_EDIT_INSERTDATA, &CListViews::OnUpdateEditInsertdata)
	ON_COMMAND(ID_EDIT_TRANSLATECOORDINATES, &CListViews::OnEditTranslatecoordinates)
	ON_UPDATE_COMMAND_UI(ID_EDIT_TRANSLATECOORDINATES, &CListViews::OnUpdateEditTranslatecoordinates)
    ON_COMMAND(ID_EDIT_CORRECTTABLEDATA, &CListViews::OnEditCorrecttabledata)
    ON_UPDATE_COMMAND_UI(ID_EDIT_CORRECTTABLEDATA, &CListViews::OnUpdateEditCorrecttabledata)
	ON_COMMAND(ID_MAKE_SHAPEFILE, &CListViews::OnMakeShapefile)
	ON_UPDATE_COMMAND_UI(ID_MAKE_SHAPEFILE, &CListViews::OnUpdateMakeShapefile)
		ON_WM_TIMER()
		ON_COMMAND(ID_PROCESS_PREDICTIVE, &CListViews::OnProcessPredictive)
		ON_UPDATE_COMMAND_UI(ID_PROCESS_PREDICTIVE, &CListViews::OnUpdateProcessPredictive)

		ON_COMMAND_RANGE(ID_BTN_COMPUTE_COLUMN, ID_BTN_COMPUTE_COLUMN_LAST, &CListViews::OnComputeColumns)// Tiles Provider
		ON_UPDATE_COMMAND_UI_RANGE(ID_BTN_COMPUTE_COLUMN, ID_BTN_COMPUTE_COLUMN_LAST, &CListViews::OnUpdateComputeColumns)
		ON_WM_CHAR()
		ON_COMMAND(ID_BTN_CELLTEXT, &CListViews::OnBtnCelltext)
		ON_UPDATE_COMMAND_UI(ID_BTN_CELLTEXT, &CListViews::OnUpdateBtnCelltext)
		END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListViews construction/destruction
#pragma region CListViewsConstructor
	CListViews::CListViews() : CFormView(CListViews::IDD)
	, m_NumberOfStations(0)
	, m_NumberOfUniqueStations(0)
	, m_NumberOfColumns(0)
	, m_SelStartRow(0)
	, m_NumRows(0)
	, m_SelStartY(0)
	, m_SelStopY(0)
	, m_SelRows(0)
	, m_SelEndRow(0)
	, m_CurRow(0)// current row
	, m_pRow(0)
	, m_prRow(0)
	, m_selection(FALSE)
	, m_StartRow(1)
	, m_sIndex(0)
	, m_RowCount(0)
    , m_livingCellRow(0)
	, m_BlockCount(1)
	, m_PlotCount(1)
	, m_rowFind(-1)
	, m_colFind(-1)
	, m_LinearError(0)// accuracy parameters
	, m_LastClip(1)
	, m_bCorrectTableEntry(0)
	, m_nCurrentList(1)
	, m_HeaderRows(1)
	, m_iNumberOfList(0)
	, m_AreaPointCount(1)// number of point selected for area
	, m_RowOneForArea(1)// table row destination
	, HEIGHT(0)
	, WIDTH(0)
	, m_PageWidth(0)
	, m_PageHeight(0)
	, m_cxCaps(0)
	, m_cyChar(0)
	, m_cxChar(0)
	, m_NumCols(0)
	, m_TravPointIndex(0)//point index
	, m_endRowOfTraverse(-1)
	, m_anglerow(0), m_bearingrow(0), m_backbearingrow(0), m_nControls(0)
	, rawxyrow(0)
    , m_lRayRow(0)
	, m_PrintingStart(0)// starting line for printing
	, m_LoopNumber(0)// traverse loop count
	, m_CurrentLoop(0)// current loop number
	, m_endIndex(0)
	, m_startIndex(0)
	, m_sAzimuthIndex(0)
	, m_eAzimuthIndex(0)
	, m_TotalAzimuthError(0.0)
	, m_AzimuthErrorPS(0.0)
	, m_dTotal(0.0)
	, m_x0(0.0), m_y0(0.0), m_z0(0.0)
	, m_x1(0.0), m_y1(0.0), m_z1(0.0)
	, m_x2(0.0), m_y2(0.0), m_z2(0.0)
	, m_x3(0.0), m_y3(0.0), m_z3(0.0)
	, m_x5(0.0), m_y5(0.0), m_z5(0.0)
	, m_B(0.0), m_G9(0.0), m_B9(0.0), m_G(0.0)
	, m_dref2(0.0)
	, m_dref1(0.0)
	, m_elevationAngle(0.0)// from zenith
	, m_Angle(0.0)// from triangle solution
	, m_ZenithAngle(0.0)
	, m_HeightOfInst1(0.0), m_h1(0.0)
	, m_HeightOfInst2(0.0), m_h2(0.0)
	, m_InstrumentHeight(0.0)
	, m_VerticalHeightDifference(0.0)
	, m_SlopeDistance(0.0)
	, m_distance(0.0)
	, m_bearing(0.0)
	, m_Lower(0.0)
	, m_Mid(0.0)
	, m_Upper(0.0)
	, m_LoopRowStart(1)
	, m_northing2(0.0)
	, m_easting2(0.0)
	, m_northing1(0.0)
	, m_easting1(0.0)
	, m_EditAllowed(FALSE)
	, m_ReCompute(FALSE)
	, m_Slope(FALSE), m_MeanSeaLevel(FALSE), m_CombinedCorrection(FALSE), m_ZeroToDistance(FALSE)
	, m_TmtAzimuth(FALSE), m_Convergence(FALSE)
	, m_TmtAngle(FALSE), m_ZeroToAngle(FALSE)
	, m_Bowditch(FALSE), m_Transit(FALSE)
	, m_closed(FALSE), m_UpdatingPointPicked(FALSE)
	, m_Longitude(0.0)
	, m_Latitude(0.0)
	, m_lpszFindWhat(NULL)
	, m_lpszReplaceWith(NULL)
	, m_Find(NULL)
	, m_FindReplace(NULL)
	, m_bFindDialogOnly(NULL)
	, m_TraverseSimulation(NULL)
	, m_BoundaryCommand(NULL)
	, m_DistanceCommand(NULL)
	, m_ToCalculateArea(TRUE)
	, m_RegisterCmd(NULL)
	, m_ParcelCmd(NULL)
	, m_UpdatingCommand(NULL)
	, m_AreaPointPicked(NULL)
	, m_AreaCommand(NULL)
	, m_pListTabs(NULL)
	, m_pCellState(NULL)
	, m_pWnd(NULL)
	, m_pApp(NULL)
	, m_FileBlock(NULL)
	, m_RegisterFile(NULL)
	, m_RowOneForAreaPicked(NULL)// first row picked
	, m_pConversions(NULL)
	, m_Counted(FALSE)
	, m_bRecompute(FALSE)
	, m_bParcelation(FALSE)
	, m_bIsLeavingCell(FALSE)
	, m_ComputeNewBlock(FALSE)
	, m_bListing(FALSE)
	, m_bAlignment(FALSE)
	, m_bTrilateration(FALSE)
	, m_bTachyometry(FALSE)
	, m_bComputeArea(FALSE)
	, m_bMsgFromAddRow(FALSE)
	, m_bLockELEvents(FALSE)
	, m_bLineBearingComputed(FALSE)
	, GettingSpaceForAccuracyComputations(FALSE)
	, m_bPlottingCommand(FALSE)
	, m_bPlotting(FALSE)
	, m_bPlottingPointPicked(FALSE)
	, m_bUpdating(FALSE)
	, m_ttText(_T(""))
	, m_BlockString(_T(""))
	, m_CurBlock(_T(""))
	, m_OnEnterCellText(_T(""))
	, m_OnLeaveCellText(_T(""))
	, m_sFixedAzim(_T(""))
	, m_RecomputedBlock(_T(""))
	, m_PO(_T(""))
	, m_IB(_T(""))
	, m_ClosingPointOne(_T(""))// end point coordinates
	, m_ClosingPointTwo(_T(""))
	, m_OpeningPointOne(_T(""))
	, m_OpeningPointTwo(_T(""))
	, m_XError(_T(""))
	, m_YError(_T(""))
	, m_APoint1(_T(""))
	, m_APoint2(_T(""))
	, m_GridText(_T(""))
	, m_textString(_T(""))
	, m_easting(_T(""))
	, m_northing(_T(""))
	, m_eastingC(_T(""))
	, m_northingC(_T(""))
	, m_BackPointId(_T(""))
	, m_FirstPointId(_T(""))
	, m_LastPointId(_T(""))
	, m_ObservingPointId(_T(""))
	, m_ObservedPointId(_T(""))
	, m_ObservedDistance(_T(""))
	, m_ObservedAngle(_T(""))
	, m_ObservedBearing(_T(""))
	, m_ToPointId(_T(""))
	, m_BearingFromLastPoint(_T(""))// ending
	, m_LastPointEasting(_T(""))
	, m_LastPointNorthing(_T(""))
	, m_LastForeNorthing(_T(""))
	, m_LastForeEasting(_T(""))
	, m_blockstring(_T(""))
	, m_TravLoopCheck(FALSE)
	, ListName(_T("traverse"))
	, m_Ray(_T("RAY"))// contains "RAY"
	, m_ListType(traversing)
{
	//{{AFX_DATA_INIT(CListViews)
	//}}AFX_DATA_INIT
	//	if (!CheckOpenPermission(m_pApp->m_AllowedUsers, m_pApp->m_AllowedUsers.GetSize() > 0))
	//		exit(0);

	CString str;
	for (UINT i = IDS_LISTING0; i < IDS_LISTING_NEW; i++)
	{
		str.LoadString(i);
		ListNames.Add(str);
	}
	ListName = ListNames[m_nCurrentList - 1];
}
#pragma endregion
CListViews::~CListViews()
{
	
	m_pCellState = NULL;

    ViewProperties(2);
	delete m_pConversions;
//	KillTimer(m_nWindowTimer);
}

void CListViews::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CListViews)
	DDX_Control(pDX, IDC_COORDINATE_SHEET, m_lg);
	//}}AFX_DATA_MAP
}
BOOL CListViews::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CFormView::PreCreateWindow(cs);
}
void CListViews::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
    CString s;
	m_pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	m_pWnd = (CMainFrame*)AfxGetMainWnd();
	m_pDoc = (CListDoc*)GetDocument();
	m_sFixedAzim.Format(IDS_FIXED_ITEM);
	m_Ray.Format(IDS_RAY_OR_SS);
	m_pWnd->MakeCategoryActive(8);

	if (m_pDoc->m_FirstPropertyIndex == 0)
		m_pDoc->m_FirstPropertyIndex = PROPDATA::Index;
	if(!CheckOpenPermission(m_pApp->m_AllowedUsers, m_pApp->m_AllowedUsers.GetSize() > 0))
		exit(0);
	MenuPopUp(m_menuPopup);//popup menu

	SetValues();
//	s = m_pApp->getn + " "+m_pDoc->GetPathName();
	s = m_pDoc->GetPathName();
		m_pWnd->SetWindowText(AfxGetAppName());
	if(m_pDoc->m_FirstPropertyIndex == 0)
		m_pDoc->m_FirstPropertyIndex =  PROPDATA::Index ;
#pragma region ToolTips
	CMFCToolTipInfo* params = new CMFCToolTipInfo();
    params->m_bBoldLabel = TRUE;
    params->m_bDrawDescription = TRUE;
    params->m_bDrawIcon = FALSE;
    params->m_bRoundedCorners = TRUE;
    params->m_bDrawSeparator = TRUE;
    params->m_clrFill = RGB (255, 255, 255);
    params->m_clrFillGradient = RGB (228, 228, 240);
    params->m_clrText = RGB (61, 83, 80);
    params->m_clrBorder = RGB (144, 149, 168);
	m_ToolTips.Create(this);
	m_ToolTips.EnableToolTips();
	m_ToolTips.SetFixedWidth(100,150);
	//m_ToolTips.SetDelayTime(100);
//	m_ToolTips.SetTitle(TTI_INFO, _T("Cell Info"));
	m_ToolTips.SetDescription(_T("Cell Tip Info"));
	m_ToolTips.SendMessage(TTM_SETDELAYTIME, TTDT_AUTOPOP, SHRT_MAX);
	m_ToolTips.AddTool(&m_lg, LPSTR_TEXTCALLBACK);
#pragma endregion

	m_nWindowTimer = SetTimer(5, 60000, NULL);
	if (m_ListType == LISTTYPES::traversing)
	{
		//ID_BTN_COMPUTE_COLUMN

		CMFCRibbonBaseElement* pElement = m_pWnd->m_wndRibbonBar.FindByID(ID_BTN_COMPUTE_COLUMN);

		if (pElement->GetRuntimeClass() == RUNTIME_CLASS(CMFCRibbonButton))
		{
			m_NumberOfColumns = m_pListObj->NumberOfColumns;
			CString Numbers(_T("0123456789"));
			CMFCRibbonButton* pBtnCompute = DYNAMIC_DOWNCAST(CMFCRibbonButton, m_pWnd->m_wndRibbonBar.FindByID(ID_BTN_COMPUTE_COLUMN));
			pBtnCompute->RemoveAllSubItems();
			pBtnCompute->AddSubItem(new CMFCRibbonLabel(_T("Compute On Columns")));
			CString str(_T("")), ss(_T(""));
			for (int i = 0; i < m_NumberOfColumns; i++)
			{
				str = _T("Compute Column &");
				ss.Format(_T("%d"), i);
				str.Append(ss);

				pBtnCompute->AddSubItem(new CMFCRibbonButton(ID_BTN_COMPUTE_COLUMN + i, str, -1, -1, TRUE));
			}

		}

	}

}

/////////////////////////////////////////////////////////////////////////////
// CListViews printing

void CListViews::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo)
{
	CFormView::OnPrepareDC(pDC, pInfo);
	if (pInfo == NULL)
		return;
	m_StartRow = CPrintingColumns::RowsPerPage * (pInfo->m_nCurPage - 1);
}
BOOL CListViews::OnPreparePrinting(CPrintInfo* pInfo)
{
	pInfo->m_nNumPreviewPages = 2;

	if (!CView::DoPreparePrinting(pInfo))
		return FALSE;
	

	return TRUE;
}
void CListViews::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	
	BeginPrinting(pDC, pInfo, m_lg,m_ListType);
	CFormView::OnBeginPrinting(pDC, pInfo);
}
void CListViews::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}
void CListViews::DrawTable(CDC* pDC, CPrintInfo* pInfo)
{
	int pEnd, pStart = CPrintingColumns::StartRow + 1;
	CPrintingColumns::RowsToPrint = GetPlotBound(m_lg, pStart, pEnd, m_ListType);
	m_NumberOfColumns = m_pListObj->NumberOfColumns;
	
	for(int i = 0; i < m_NumberOfColumns; i++)
		m_ColsToPrint[i] = m_pListObj->ColumnWidth[i + m_NumberOfColumns + 1];
	TablePrint(m_lg,pDC,pInfo, m_ColsToPrint, m_pDoc, m_pDoc->m_HFArray, m_ListType == parcelation || m_ListType == plottingpage);
	CPrintingColumns::StartRow = pEnd;
}
void CListViews::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{

//	OnDraw(pDC, pInfo);
	int nCols = m_lg.GetCols();
	for (int i = 0; i < nCols; i++)
		m_ColsToPrint[i] = m_pListObj->ColumnWidth[i + nCols + 1];
	TablePrint(m_lg, pDC, pInfo, m_ColsToPrint, m_pDoc, m_pDoc->m_HFArray, FALSE);
	CFormView::OnPrint(pDC, pInfo);
}
void CListViews::OnDestroy()
{
	// Deactivate the item on destruction; this is important
	// when a splitter view is being used.
   CFormView::OnDestroy();

}
void CListViews::OnDraw(CDC* pDC, CPrintInfo* pInfo)
{
	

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
	if (!brush.CreateSolidBrush( RGB(255, 255, 255) ))
		return;

	brush.UnrealizeObject();
	pDrawDC->FillRect(client, &brush);


	DrawTable(pDrawDC, pInfo);


	if (pDrawDC != pDC)
	{
		pDC->SetViewportOrg(0, 0);
		pDC->SetWindowOrg(0,0);
		pDC->SetMapMode(MM_TEXT);
		dc.SetViewportOrg(0, 0);
		dc.SetWindowOrg(0,0);
		dc.SetMapMode(MM_TEXT);
		pDC->BitBlt(rect.left, rect.top, rect.Width(), rect.Height(),
			&dc, 0, 0, SRCCOPY);
		dc.SelectObject(pOldBitmap);
	}
}

// Special handling of OnSetFocus and OnSize are required for a container
//  when an object is being edited in-place.
void CListViews::OnSetFocus(CWnd* pOldWnd)
{
	m_pWnd->MakeCategoryActive(8);
	CFormView::OnSetFocus(pOldWnd);
}
void CListViews::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
}
void CListViews::OnKillFocus(CWnd* pNewWnd)
{
	CFormView::OnKillFocus(pNewWnd);

	// TODO: Add your message handler code here
}
void CListViews::OnLButtonDblClk(UINT nFlags, CPoint point)
	{
		// TODO: Add your message handler code here and/or call default

		CFormView::OnLButtonDblClk(nFlags, point);
	}

void CListViews::DocToClient(CRect& rect)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.LPtoDP(rect);
	rect.NormalizeRect();
}

void CListViews::OnLstviewInputbox()
{
	m_pWnd->SendMessage(WM_USER_VIEWINPUTBOX);
	// TODO: Add your command handler code here
}
/////////////////////////////////////////////////////////////////////////////
// CListViews diagnostics

#ifdef _DEBUG
void CListViews::AssertValid() const
{
	CFormView::AssertValid();
}

void CListViews::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CListDoc* CListViews::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CListDoc)));
	return (CListDoc*)m_pDocument;
}
#endif //_DEBUG

#pragma region GridHeadingsandInitialisers
/////////////////////////////////////////////////////////////////////////////
// CListViews message handlers
void CListViews::InitObj(LISTTYPES ListType)
{

		m_pListObj->ListType = ListType;
		m_pListObj->ListName = ListNames[(int)ListType];
		m_pListObj->NumberOfColumns = m_NumberOfColumns;

}
int CListViews::NameIndex(CString name)
{
	for (int i = 0; i < ListNames.GetCount(); i++)
		if (ListNames[i] == name)
			return i++;
	return 0;
}

void CListViews::SetTableColWidths()
{
	TableColumnWidths(m_lg, m_pDoc->m_CaptionArray, m_pListObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();
}

void CListViews::AddRow()
{
	m_TP.AddRow(m_lg);
	m_CurRow = m_lg.GetRows()-1;
	m_lg.SetRow(m_CurRow);
	m_lg.SetCol(COLUMNS::TOPID/*0L*/);
	SetBackColors(m_lg.GetRow(), COLUMNS::ANGLES/* 1L*/);
	m_RowCount++;

}

void CListViews::SetValues()
{
    if(!(m_pListObj = m_pDoc->m_ListArray[m_nCurrentList - 1]))
	{
		CListTypes lt;
		if(lt.DoModal() == IDOK)
			m_ListType = (LISTTYPES)lt.m_selection;
		m_BlockCount = 0;
		m_PlotCount = 0;
		m_RowCount = 0;
		m_pListObj = new CListDataObj();
		m_pListObj->ListType = m_ListType;
		m_pListObj->ListName = ListNames[(int)m_ListType];
		m_pListObj->TotalRows = m_ListType == traversing ? 6L : 2L;
		m_lg.SetRows(m_pListObj->TotalRows);
		SetHeaderText();
		m_pListObj->NumberOfColumns = m_lg.GetCols();
		m_pListObj->HeaderRows = m_ListType == traversing? 3 : 1;
		UpdateList();
	}
	else
	{
		m_NumberOfColumns = m_pListObj->NumberOfColumns;
		m_RowCount = m_pListObj->TotalRows;
		m_ListType = m_pListObj->ListType;
		m_BlockCount = m_pListObj->BlockCount;
		m_PlotCount = m_pListObj->PlotCount;
		m_HeaderRows = m_pListObj->FixedRows;

		SetCellStates();
	}

//	if (m_ListType == utmntmgeo)
//           SetProjectGrid();

	PopulateCombo();
//	ListTabing();// add and initialise list tab
    Initialise();
	m_pDoc->SetModifiedFlag();
}

void CListViews::PopulateCombo()
{
	if (m_ListType == plottingpage || m_ListType == parcelation || m_ListType == alignment || m_ListType == traversing)
	{// populate combo in input box
		CListDataObj* pListObj;
		INPUTMSG inputmsg;
		inputmsg.PMsg = 0;// prompting window message
		inputmsg.RMsg = 0;// Replying window message
		inputmsg.SendingWnd = NULL;// window sending pMsg
		inputmsg.flag = 0;// flag to interprete message
		int n, j;
		for (n = 0; n < m_nCurrentList - 1; n++)
		{
			pListObj = m_pDoc->m_ListArray[n];
			j = pListObj->NumberOfColumns;
			for (int index = j; index < m_pListObj->GridTexts.GetSize(); index += j)
			{
				inputmsg.prompt = (pListObj->GridTexts[index])->CellText;
				m_pWnd->SendMessage(WM_USER_ADDSTRINT2COMBO, 0, (LPARAM)&inputmsg);
			}
		}
	}

}
void CListViews::InitGrid()
{
	m_lg.SetWordWrap(TRUE);

    if(!m_pListObj)
	{
		m_pListObj = new CListDataObj();
		m_pListObj->ListType = m_ListType;
		m_pListObj->ListName = 	ListNames[(int)m_ListType];

		SetHeaderText();
		m_pListObj->NumberOfColumns = m_lg.GetCols();
		m_pListObj->HeaderRows = m_HeaderRows;
		UpdateList();
	}
	else
	{
		SetCellStates();
	}

	m_CurRow = m_lg.GetRows() - 1;
	m_bLockELEvents = true;
	m_lg.SetRow(m_CurRow); m_lg.SetCol(0);
	m_bLockELEvents = false;
	m_pDoc->SetModifiedFlag();

}
void CListViews::ClipRow()
{
// This function must be called as response to Enter or 
	int r = m_lg.GetRow();
	int c = m_lg.GetCol();
	int index = r * m_lg.GetCols() + c;
	if(m_pListObj->GridTexts.GetSize() > index)
	{
		m_pCellState = m_pListObj->GridTexts[index];
		m_pCellState->CellRow = r;
		m_pCellState->CellCol = c;
		m_pCellState->CellText = m_lg.GetTextMatrix(r, c);
		// save updated state
		m_pListObj->GridTexts.SetAt(index, m_pCellState);
	}
	else
	{
		m_pCellState = new CCellState();
		m_pCellState->CellRow = r;
		m_pCellState->CellCol = c;
		m_pCellState->CellText = m_lg.GetTextMatrix(r, c);
		// add to array
		m_pListObj->GridTexts.Add(m_pCellState);
	}
	m_pDoc->m_ListArray.SetAtGrow(m_nCurrentList - 1, m_pListObj);
	m_pDoc->SetModifiedFlag();

}
void CListViews::UpdateList()
{
	m_pListObj->TotalRows = m_lg.GetRows();
	m_pListObj->PointCount = m_lg.GetRows()-1;
	m_pListObj->ListType = m_ListType;
	m_pListObj->NumberOfColumns = m_lg.GetCols();
	m_pListObj->ListName = ListName;
	m_pListObj->HeaderRows = m_HeaderRows;

	if(m_ListType == traversing)
		updateTrav();
	m_pListObj->BlockCount = m_BlockCount;
	m_pListObj->PlotCount = m_PlotCount;
	
	m_pDoc->m_ListArray.SetAt(m_nCurrentList - 1, m_pListObj);
	m_pDoc->SetModifiedFlag();

}
void CListViews::updateTrav()
{
	m_pListObj->PointCount = (m_lg.GetRows()-3L)/3L;
	m_pListObj->nPoints = m_TravPointIndex;
	m_pListObj->Ceasting1 = m_Ceast1;
	m_pListObj->Cnorthing1 = m_Cnorth1;
	m_pListObj->Ceasting2 = m_Ceast2;
	m_pListObj->Cnorthing2 = m_Cnorth2;
	m_pListObj->CPOne = m_ClosingPointOne;
	m_pListObj->CPTwo = m_ClosingPointTwo;
	m_pListObj->OPOne = m_OpeningPointOne;
	m_pListObj->OPTwo = m_OpeningPointTwo;
	m_pListObj->BlockString = m_blockstring;

}
void CListViews::SetHeaderText()
{
	m_lg.SetFixedRows(0);
	m_lg.SetFixedCols(0);
	if(m_RowCount == 0)
		m_lg.Clear();// for new listing
//	m_HeaderRows = 1;
	m_GridText.Empty();
	CString str;
	m_RowCount = m_HeaderRows + 1;
	m_lg.SetRows(m_RowCount);
	for (long i = 0; i < m_lg.GetCols(); i++)
		m_lg.SetCellAlignment(5);// center bottom
	m_lg.SetTextStyle(1);

	switch(m_ListType)
	{
		case utmntmgeo:// utm/ntm/geo conversions
		{
			m_lg.SetCols(10L);
			if (m_pListObj->PointCount == 0)
			{
				m_GridText.Format(IDS_TRANS_HEADER1);
				m_TP.AddItemToTable(m_lg, m_GridText);
			}
		}
		break;
		case grid:// grid to grid transformations
		case pointandangle:
		{
			m_lg.SetCols(9L);
			if(m_pListObj->PointCount == 0)
			{
				m_GridText.Format(IDS_TRANS_HEADER2);
				m_TP.AddItemToTable(m_lg, m_GridText);
			}
		}
		break;
        case sdtfcorrection:
		{
			m_lg.SetCols(7L);
			if(m_pListObj->PointCount == 0)
			{
				m_GridText.Format(IDS_SDTF_HEADER);
				m_TP.AddItemToTable(m_lg, m_GridText);
			}
		}
            
        break;
		case datumtransformation:
		{
			m_lg.SetCols(16L);
			if (m_pListObj->PointCount == 0)
			{
				m_GridText.Format(IDS_TRANS_HEADER4);
				m_TP.AddItemToTable(m_lg, m_GridText);
			}
		}
		break;
		case traversing:
		{
			str.Format(IDS_TRAV_HEADER1);
			m_GridText += str;
			str.Format(IDS_TRAV_HEADER2);
			m_GridText += str;
			if (m_pDoc->m_LinearUnit)
				str.Format(IDS_TRAV_HEADER3M);
			else
				str.Format(IDS_TRAV_HEADER3F);
			m_GridText += str;
			m_HeaderRows = 3;
			m_RowCount = m_HeaderRows + 3;
			m_lg.SetRows(m_RowCount);

			m_bLockELEvents = TRUE;
			m_lg.SetCols(14L);
			m_lg.SetColSel(13L);
			m_lg.SetRowSel(2);
			m_lg.SetClip(m_GridText);
			m_lg.SetRow(m_RowCount - 1);
			m_lg.SetFixedRows(m_HeaderRows);
		}
		break;
		case tachyometry:
		m_GridText.Format(IDS_TACHY_HEADER);
		m_lg.SetCols(10L);
//		if (m_pListObj->PointCount == 1)
//		{
			m_TP.AddItemToTable(m_lg, m_GridText);
//		}
		break;
		case trilateration:
			m_lg.SetCols(10L);
			m_GridText.Format(IDS_TRIL_HEADER);
			m_TP.AddItemToTable(m_lg, m_GridText);
			break;
		case alignment:
			if(m_RowCount == 0)
				m_lg.SetCols(7L);
			m_GridText.Format(IDS_LIST_HEADER);
			m_TP.AddItemToTable(m_lg, m_GridText);
		break;
		case listing:
		case parcelation:
		case plottingpage:
			m_lg.SetCols(7L);
			m_GridText.Format(IDS_LIST_HEADER);
			m_TP.AddItemToTable(m_lg, m_GridText);
		break;
		case beaconextracts:
			m_lg.SetCols(5L);
			m_GridText.Format(IDS_BEACONLIST_HEADER);
			m_TP.AddItemToTable(m_lg, m_GridText);
		break;
		case registerlisting:
			m_lg.SetCols(11L);
			m_GridText.Format(IDS_OGUN_HEADER);
			m_TP.AddItemToTable(m_lg, m_GridText);
		break;
	}

	Heading();
}

void CListViews::Heading()
{

	m_bLockELEvents = FALSE;
	m_LoopRowStart = m_lg.GetRow();
	if (m_ListType == plottingpage)
	{
		m_lg.SetRows(m_SelEndRow + 1);

		if (m_selection)
		{
			if (m_pDoc->m_ListArray.GetCount() < 1)
				return;
			PopList(m_pDoc->m_ListArray[m_nCurrentList - 1]->ListType, m_SelStartRow, m_SelEndRow);
		}

	}
}

void CListViews::PopList(LISTTYPES listType, int StartRow, int EndRow)
{
	if (m_wList.GetCount() == 1)
		return;
	CListDataObj* pListObj;
	CCellState* cs;
	int nObj, index, i;

	for (i = 0; i < m_wList.GetSize(); i++)
	{

		pListObj = m_pDoc->m_ListArray[i];// coordinates can only
		if (pListObj->ListType != listType)// be selected from
			continue;				 // listType
		nObj = pListObj->GridTexts.GetSize() * EndRow;
		for (index = pListObj->NumberOfColumns * (StartRow -1); index <= nObj; index += pListObj->NumberOfColumns)
		{
			cs = pListObj->GridTexts[index];
			for (long rw = 1; rw < m_lg.GetRows(); rw++)
			{
				for (long col = 0; col < pListObj->NumberOfColumns; col++)
					m_lg.SetTextMatrix(rw, col, cs->CellText);
			}

		}

	}

}
void CListViews::ListTabing()
    {
	    CString string;

	    if(m_pListTabs == NULL)
		    m_pListTabs = new CListTabs(this);// create ListTabs
	    if(!m_pListTabs->IsWindowVisible())
		    m_pListTabs->ShowWindow(SW_SHOW);// make visible
	    string = m_pWnd->GetTitle() + "-"+m_pDoc->GetTitle();
	    m_pListTabs->SetWindowText(string);
	    ExtractList();
	    m_pListTabs->SetTitle(m_wList, IDS_LISTING0, IDS_LISTING_NEW);
    }
#pragma endregion


#pragma region TableEvents
BEGIN_EVENTSINK_MAP(CListViews, CFormView)
    //{{AFX_EVENTSINK_MAP(CListViews)
	ON_EVENT(CListViews, IDC_COORDINATE_SHEET, DISPID_KEYPRESS/*OnKeyPress*/, OnKeyPressCoordinateSheet, VTS_PI2)
	ON_EVENT(CListViews, IDC_COORDINATE_SHEET, 71 /* EnterCell */, OnEnterCellCoordinateSheet, VTS_NONE)
	ON_EVENT(CListViews, IDC_COORDINATE_SHEET, 72 /* LeaveCell */, OnLeaveCellCoordinateSheet, VTS_NONE)
	ON_EVENT(CListViews, IDC_COORDINATE_SHEET, DISPID_DBLCLICK /* DblClick */, OnDblClickCoordinateSheet, VTS_NONE)
	ON_EVENT(CListViews, IDC_COORDINATE_SHEET, DISPID_MOUSEMOVE /*MouseMove */, OnMouseMoveCoordinateSheet, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CListViews, IDC_COORDINATE_SHEET, DISPID_MOUSEUP /*MouseUp */, OnMouseUpCoordinateSheet, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CListViews, IDC_COORDINATE_SHEET, DISPID_MOUSEDOWN /* MouseDown */, OnMouseDownCoordinateSheet, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
    ON_EVENT(CListViews, IDC_COORDINATE_SHEET, DISPID_CLICK, CListViews::ClickCoordinateSheet, VTS_NONE)
	ON_EVENT(CListViews, IDC_COORDINATE_SHEET, DISPID_KEYDOWN, CListViews::KeyDownCoordinateSheet, VTS_PI2 VTS_I2)
	ON_EVENT(CListViews, IDC_COORDINATE_SHEET, DISPID_KEYUP, CListViews::KeyUpCoordinateSheet, VTS_PI2 VTS_I2)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CListViews::KeyDownCoordinateSheet(short* KeyCode, short Shift)
{
	int nChar = *KeyCode;
	int lButton = 1, rButton = 2;

	if (m_ListType == traversing)
	{
		if (Shift == lButton && nChar == 0x7B)// Shift + F12 to remove last row
		{
			if (m_lg.GetRow() == m_lg.GetRows() - 1)
			{
				m_lg.RemoveItem(m_lg.GetRow());
				m_CurRow = m_lg.GetRows() - 1;
				m_lg.SetRow(m_CurRow);
				m_lg.SetCol(0L);
				m_RowCount--;
				return;

			}
		}

		if (nChar == 0x7B) // F12 to add one row to the end
		{
			if (m_lg.GetRow() == m_lg.GetRows() - 1)
			{
				AddRow();
				return;
			}
		}

		long rw = m_lg.GetRow();
		if (m_ListType == traversing)
		{
			// add ** to pID col 13
			if (nChar == VK_F10)// F10
			{
				CString s = m_lg.GetTextMatrix(rw, COLUMNS::TOPID/*13L*/);
				if (s.Find(_T("**")) == -1)// not found
				{
					s.Append(_T("**"));
					m_lg.SetTextMatrix(rw, COLUMNS::TOPID/*13L*/, s);
				}
				return;
			}

			// remove ** from pID col 13, if present
			if (Shift == lButton && nChar == VK_F10)// Shift + F10
			{
				CString s = m_lg.GetTextMatrix(rw, COLUMNS::TOPID/*13L*/);
				if (s.Find(_T("**")) == 0)// found
				{
						s.Remove('*');
						m_lg.SetTextMatrix(rw, COLUMNS::TOPID/*13L*/, s);
				}
				return;
			}

		}

		if (nChar == VK_F9)// mark row as selected by appending >>
		{
			CString s;
			if((s = m_lg.GetTextMatrix(rw, COLUMNS::FROPID/*0L*/)).Find(_T(">>")) == -1)
			{
				s.Append(_T(">>"));
				m_lg.SetTextMatrix(rw, COLUMNS::FROPID/*0L*/, s);
			}
			return;

		}

		if (Shift == lButton && nChar == VK_F10)// Shift + F9 to remove keyboard mark<<
		{
			int r, i = 0;
			CString s;
			while ((s = m_lg.GetTextMatrix((r = GetBearingRow(i)), COLUMNS::TOPID/*0L*/)).Find(_T(">>")) == 0)
			{
				s.Remove('>');
				m_lg.SetTextMatrix(r, COLUMNS::TOPID/*0L*/, s);
				i++;
				if (i >= m_endIndex)
					return;
			}

		}
		if (Shift == lButton && nChar == VK_F3)// Calculate Area And Inverse
		{
			CalculateInverse();
		}

		if (nChar == VK_F3)
		{
			if (m_ToCalculateArea)
			{
				if (m_RowSel.GetSize() == 0)
				{
					MessageBox(_T("No Selection, Use CTRL+LB to select Rows And SHIFT+LB to select Columns"), _T("Area Computation"), MB_ICONASTERISK || MB_ICONERROR);
					return;
				}
				ProcesssArea();
				return;

			}

		}

		if (nChar == VK_F2) // F2
		{
			OnToolsCalculator();
			return;

		}
	}


	// TODO: Add your message handler code here
}
void CListViews::KeyUpCoordinateSheet(short* KeyCode, short Shift)
{
	int nChar = *KeyCode;
	// TODO: Add your message handler code here
}
void CListViews::OnKeyPressCoordinateSheet(short FAR* KeyAscii) 
{
//	if(m_lg.GetText() == m_lg.GetTextMatrix(0L, m_lg.GetCol()))
//		return;
	int nChar = *KeyAscii;

	m_TP.KeyPress(m_lg, m_textString, nChar);

    switch (nChar)
	{
        case VK_DOWN:
            {
			if (m_lg.GetRow() < m_lg.GetRows())
				m_lg.SetRow(m_lg.GetRow() + 1);
			m_SelEndRow++;
				break;
            }
		case VK_RIGHT:
		case VK_LEFT:
			break;
        case VK_UP:
            {
			if (m_lg.GetRow() > 3L)
				m_lg.SetRow(m_lg.GetRow() - 1);

            if(m_SelEndRow > m_SelStartRow)
                m_SelEndRow--;
			break;
            }
		case VK_F11:
		{
			if (m_ListType != LISTTYPES::traversing)
				return;
			CAngleReduction ar;
			if (ar.DoModal() == IDOK)
			{
				if ( (m_lg.GetRow() == GetAngleRow()) && (!m_textString.IsEmpty()) )
					    m_textString = ar.m_strMeasured;
			}
		}
	default:
		{
        if (nChar >= 32)
			{

		    if(::GetKeyState(VK_CONTROL) & 0x8000)
			{
				return;// interprete somewhere
			}
		}
	}

        }
}
void CListViews::OnUpdateMakeblockfile(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(int(m_FileBlock));
//	pCmdUI->Enable(m_ListType == plottingpage);

}
void CListViews::OnDblClickCoordinateSheet() 
{
	CString prompts, s;
	CString strBlock, strPlot;
	int n1, n2;
	long col = m_lg.GetCol();
	m_CurRow = m_lg.GetRow();

	INPUTMSG inputmsg;
	inputmsg.prompt = "";
	inputmsg.PMsg = 0;// prompting window message
	inputmsg.RMsg = 0;// Replying window message
	inputmsg.SendingWnd = NULL;// window sending pMsg
	inputmsg.flag = 0;// flag to interprete message

	switch(col)
	{
	case 0:
	if(m_ListType == parcelation)
	{
		m_sIndex = m_lg.GetRow()  * m_pListObj->NumberOfColumns - 1;
		if(GetBPNumbers(strBlock, strPlot, m_pListObj))
		{
		m_LoopRowStart = m_CurRow;
		m_pWnd->SendMessage(WM_USER_SETCOMBOVISIBLE, (WPARAM)TRUE);
		prompts.Format(IDS_BEACON_FROMLIST,strBlock,strPlot);
		int i = 0;
		s =_T(">")+ m_lg.GetTextMatrix(m_CurRow, 0L);
		while(!s.IsEmpty())
		{
			inputmsg.prompt = s;
			m_pWnd->SendMessage(WM_USER_ADD2DEFAULT, 0, (LPARAM)&inputmsg);
			s = m_lg.GetTextMatrix(++i + m_CurRow, 0L);
		}
		inputmsg.prompt = prompts;
		inputmsg.PMsg = IDC_STARTING_POINT1;// prompting window message
		inputmsg.RMsg = WM_USER_GET_RESPONSE;// Replying window message
		inputmsg.SendingWnd = this;// window sending pMsg
		inputmsg.flag = 0;// flag to interprete message
		m_pWnd->SendMessage(WM_USER_GETINPUT, 0, (LPARAM)&inputmsg);
		}
	}
	break;
	case 6:
	s = m_lg.GetTextMatrix(m_CurRow, 6L);
	if(s.Find(':') == -1)
		return;
	n1 = s.Find('.');
	n2 = s.Find(')');
	m_RecomputedBlock = s.Mid(n1+1,n2-n1);
	m_RecomputedBlock.TrimLeft();
	m_LoopRowStart = m_CurRow;
	m_bRecompute = TRUE;
	prompts.Format(IDS_ALIGNMENT_POINT1, s2i(m_RecomputedBlock));
	inputmsg.prompt = prompts;
	inputmsg.PMsg = IDC_STARTING_POINT1;// prompting window message
	inputmsg.RMsg = WM_USER_GET_RESPONSE;// Replying window message
	inputmsg.SendingWnd = this;// window sending pMsg
	inputmsg.flag = 0;// flag to interprete message
	m_pWnd->SendMessage(WM_USER_GETINPUT, 0, (LPARAM)&inputmsg);
	break;
	}
	if(m_ListType == beaconextracts)
		BeaconListing();
}
void CListViews::ClickCoordinateSheet()
{
	// TODO: Add your message handler code here
}
void CListViews::OnMouseUpCoordinateSheet(short Button, short Shift, long x, long y)
 {
	 m_bLockELEvents = FALSE;
     if(Button == 1) // left botton up
         {
         m_selection = true;
         }
 }
void CListViews::OnMouseDownCoordinateSheet(short Button, short Shift, long x, long y) 
 {
	if(Button == 1)// left button down
	{
        m_selection = false;
		if(Shift == 2)//Ctrl Key + leftbutton
		{//use to pick rows in RowSel array
			m_bLockELEvents = TRUE;
			int sz = m_RowSel.GetSize();
			if(!sz)
				m_RowSel.Add((WORD)m_lg.GetRow());
			else
				if(m_RowSel[sz-1] != m_lg.GetRow())
					m_RowSel.Add((WORD)m_lg.GetRow());
		}else
		if(Shift == 1)// Shift Key + leftbutton
		{//use to select columns
			m_bLockELEvents = TRUE;
			int sz = m_ColSel.GetSize();
			if(!sz)
				m_ColSel.Add((WORD)m_lg.GetCol());
			else
				if(m_ColSel[sz-1] != m_lg.GetCol())
					m_ColSel.Add((WORD)m_lg.GetCol());
		}
        else// click left button for selection start
            {
            m_selection = true;
            m_SelStartY = y;
            m_SelStartRow = m_lg.GetRow();
            }
	}
	else if(Button == 2)// right button
	{
 	y=300+m_lg.GetCaretPos().y;
	m_menuPopup.TrackPopupMenu(TPM_RIGHTALIGN || TPM_RIGHTBUTTON, x, y,this);
	}

 }

void CListViews::OnMouseMoveCoordinateSheet(short Button, short Shift, long x, long y) 
{
	m_ToolTips.Update();
     if(Button == 1) // left botton down
         {
         if(!m_selection)
             return;
         m_SelEndRow = m_lg.GetMouseRow();
         }
	
}
void CListViews::OnEnterCellCoordinateSheet() 
{
	if(m_bLockELEvents)
		return;
//	m_ToolTips.Update();
	m_CurRow = m_lg.GetRow();
	m_OnEnterCellText = m_lg.GetText();

	if (ForbidenRows(0L, 1L, 2L))
		return;

//	if (m_OnEnterCellText == m_lg.GetTextMatrix(0L, m_lg.GetCol()))
//		return;

	INPUTMSG inputmsg;
	inputmsg.prompt = "";
	inputmsg.PMsg = 0;// prompting window message
	inputmsg.RMsg = 0;// Replying window message
	inputmsg.SendingWnd = NULL;// window sending pMsg
	inputmsg.flag = 0;// flag to interprete message
	CString prompts = _T("");
	long rw = m_lg.GetRow();
	long col = m_lg.GetCol();

	m_textString.Empty();
			// enter predictive mode!
	if(m_pDoc->m_demPredictive == predictive && m_lg.GetText().IsEmpty())
		m_lg.SetText((m_textString = m_TP.PredictWord(m_lg, m_ListType == traversing ? 6 : 2)));

	switch(m_ListType)
	{
	case utmntmgeo:// utm/ntm/geo conversions
		{
			switch (col)
			{
			case 4:
			case 7:
				if (m_lg.GetTextMatrix(rw, 4L).IsEmpty())
					m_lg.SetTextMatrix(rw, 4L, m_pListObj->m_Parameters[_T("UTMZone")]);
				if (m_lg.GetTextMatrix(rw, 7L).IsEmpty())
					m_lg.SetTextMatrix(rw, 7L, m_pListObj->m_Parameters[_T("NTMBelt")]);
			}
		}
		break;
	case traversing:
		{
			if (m_endRowOfTraverse != -1)
				return;
			// initialise row parameters
			m_bearingrow = GetBearingRow();
			m_anglerow = GetAngleRow();
			m_backbearingrow = GetBackbearingRow();
			if (rw == m_backbearingrow && !m_lg.GetTextMatrix(rw-1, col).IsEmpty())
			{		
			// this cell is on backbearingrow and upper bearingrow cell is not empty
			// check if a new bearing has been computed
				CString s = m_lg.GetText();
				CDms dr(m_lg.GetText());
				// find backbearing of upper row
				CDms ur(m_lg.GetTextMatrix(rw-1, col));
				ur.radian = ur.radian < PI ? ur.radian + PI : ur.radian - PI;
				ur = CDms(ur.radian);// upper row converted to back bearing
	// if dr not equal to this backbearing(ur) then change to backbearing of upper row 
				if( dr < ur || dr > ur)
					m_lg.SetText(ur.m_sResult);
			}
    	}
		break;
	case alignment:
//	case listing:
	{
		switch(col)
		{
		case 0:
			{
				if(m_bLineBearingComputed)
					return;
				GetALine(m_BlockCount, m_APoint1, m_APoint2);
				m_BlockCount++;// required to allow from EditNewAlign
				prompts.Format(IDS_ALIGNMENT_POINT1, m_BlockCount);
				inputmsg.prompt = prompts;
				inputmsg.PMsg = IDC_STARTING_POINT1;// prompting window message
				inputmsg.RMsg = WM_USER_GET_RESPONSE;// Replying window message
				inputmsg.SendingWnd = this;// window sending pMsg
				inputmsg.flag = 0;// flag to interprete message
				m_pWnd->SendMessage(WM_USER_GETINPUT, 0, (LPARAM)&inputmsg);
			}
			break;
		case 1:
		case 2:
			break;
		default:
			break;
	    }
	}
	break;
	case parcelation:
	case plottingpage:
	{
		switch(col)
		{
		case 0:
		m_sIndex = m_lg.GetRow()*m_pListObj->NumberOfColumns - 1;
		break;
		default:
			break;
		}
	}
		break;
	default:
		break;
	}
	
}
void CListViews::OnLeaveCellCoordinateSheet() 
{
	if (m_bLockELEvents)
		return;// prevents editing and redundant editing

//	if(m_lg.GetText() == m_lg.GetTextMatrix(0L, m_lg.GetCol()))
//		return;
//	if (ForbidenRows(0L, 1L, 2L))
//		return;
	long c = m_lg .GetCol();
	long rw = m_livingCellRow = m_lg.GetRow();

	switch (m_ListType)
	{
	case utmntmgeo:// utm/ntm/geo conversions
		Utmntm(rw, c);
		break;
	case grid:// grid to grid transformations
		Grid(rw, c);
		break;
	case pointandangle:
		GridAngle(rw, c);
		break;
	case datumtransformation:
		Datum(rw, c);
		break;
    case sdtfcorrection:
        TableParms();
        break;
	default:
	Process(m_ListType);
	}

	//if (m_OnEnterCellText != m_lg.GetText())
		//	GetCellStates();
}
#pragma endregion

#pragma region TableEditing
BOOL CListViews::ForbidenRows(long r1, long r2, long r3)
{
	if (m_lg.GetRow() == r1 || m_lg.GetRow() == r2 || m_lg.GetRow() == r3)
		return TRUE;
	return FALSE;

}
long CListViews::FindColumn()
{
	switch (m_ListType)
	{
	case traversing:
		return 11L;// northing column is 11
	case listing:
	case registerlisting:
		return 3L;// northing column is 3
	case alignment:
		return 2L;// distance column  is 2
	case tachyometry:
	case trilateration:
		return 6L;// northing column is 6
	case parcelation:
	case plottingpage:// northing column is 4
		return 4L;
	default:
		return 0L;
	}
}
int CListViews::SetColumnNumbers()
{
	switch (m_ListType)
	{
	case traversing:
		m_NumberOfColumns = 14;
		break;
	case listing:
	case alignment:
	case parcelation:
	case plottingpage:
		m_NumberOfColumns = 7;
		break;
	case tachyometry:
	case trilateration:
		m_NumberOfColumns = 10;
		break;
	case beaconextracts:
		m_NumberOfColumns = 5;
		break;
	case registerlisting:
		m_NumberOfColumns = 11;
		break;

	}
	return m_NumberOfColumns;
}
long CListViews::FindNextRow()
{
	long i;
	for (i = m_lg.GetRows() - 1; i > 0; i--)
	{
		if (!m_lg.GetTextMatrix(i, 0L).IsEmpty())
			break;
	}

	switch (m_ListType)
	{
	case traversing:
	case registerlisting:
	case listing:
	case alignment:
	case parcelation:
	case plottingpage:
		if (i > 4)
			return i + 1;
		else
			return 1L;
	case tachyometry:
	case trilateration:
		if (i > 3)
			return i;
		else
			return 1L;
	default:
		return 1L;
	}
}
void CListViews::OnViewBottomleft()
{
	m_lg.SetLeftCol(0L);
	m_lg.SetTopRow(m_lg.GetRows() - 1);

}
void CListViews::OnUpdateViewBottomleft(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_lg.GetColIsVisible(0L) || m_lg.GetRowIsVisible(1L));
}
void CListViews::OnViewBottomright()
{
	m_lg.SetLeftCol(m_lg.GetCols() - 1);
	m_lg.SetTopRow(m_lg.GetRows() - 1);
}
void CListViews::OnUpdateViewBottomright(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_lg.GetColIsVisible(0L) || m_lg.GetRowIsVisible(1L));

}
void CListViews::OnViewTopleft()
{
	m_lg.SetLeftCol(m_lg.GetCols()-1);
	m_lg.SetTopRow(m_pListObj->HeaderRows);

}
void CListViews::OnUpdateViewTopleft(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_lg.GetColIsVisible(m_lg.GetCols() - 1) || m_lg.GetRowIsVisible(m_lg.GetRows() - 1L));
}
void CListViews::OnViewTopright()
{
	if (m_ListType == traversing)
	{
		m_lg.SetLeftCol(0L);
		m_lg.SetTopRow(GetBackbearingRow(1));
	}

}
void CListViews::OnUpdateViewTopright(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_lg.GetColIsVisible(0L) || m_lg.GetRowIsVisible(m_lg.GetRows() - 1L));

}
BOOL CListViews::RowIsEmpty(long row, LISTTYPES lt)
{
	BOOL f0 = m_lg.GetTextMatrix(row, 0L) != _T("");// point id
	BOOL f1 = m_lg.GetTextMatrix(row, 3L) != _T("");// northing
	BOOL f2 = m_lg.GetTextMatrix(row, 4L) != _T("");// easting
	if(lt == registerlisting)
		{
		BOOL f3 = m_lg.GetTextMatrix(row, 10L) != _T("");
		return (f0 && f1 && f2 && f3);// ? 0 : 1;
	}

	return (f0 && f1 && f2);// ? 0 : 1;

}
double CListViews::ator(CString string)// string in dms
{
	if (!string.IsEmpty())
	{
		CDms dms(string);
		return dms.radian;
	}
	return 0.0;
}
double CListViews::atob(double pbearing, double angle)
{
	return m_geometry.AngleToBearing(pbearing, angle);

}
double CListViews::dfrxy(double X1, double Y1, double X2, double Y2)
{
	return m_geometry.DistanceFromXY(X1, Y1, X2, Y2);
}
double CListViews::bfrxy(double X1, double Y1, double X2, double Y2)
{//compute bearing from x1, y1, x2, y2
	return m_geometry.BearingFromXY(X1, Y1, X2, Y2);
}
double CListViews::afrxy(double X1, double Y1, double X2, double Y2, double X3, double Y3)
{//comput angle from x1, y1, x2, y2
	return m_geometry.AngleFromXY(X1, Y1, X2, Y2, X3, Y3);
}
double CListViews::eastings()
{
	CString string;
	long index = m_livingCellRow / 3 - 1;// GetIndex();// m_lg.GetTextMatrix(bearingrow, 13L));
	long bearingrow = GetBearingRow(index);
	double deltax = m_distance * sin(m_bearing);
	string.Format(_T("%-7.4f"), deltax);
	m_lg.SetTextMatrix(bearingrow, (long)COLUMNS::DELTAX/*9L*/, string);
	easting += deltax;// new easting
	string.Format(_T("%-10.4f"), PartialSumEastingToPoint(index));
	m_lg.SetTextMatrix(bearingrow, (long)COLUMNS::SUMDELTAX/*10L*/, string);
	return easting;

}
double CListViews::northings()
{
	CString string;
	long index = m_livingCellRow / 3 - 1;// GetIndex();// m_lg.GetTextMatrix(bearingrow, 13L));
	long bearingrow = GetBearingRow(index);
	double deltay = m_distance * cos(m_bearing);
	string.Format(_T("%-7.4f"), deltay);
	m_lg.SetTextMatrix(bearingrow, (long)COLUMNS::DELTAY/*7L*/, string);
	northing += deltay;// new northing
	string.Format(_T("%-10.4f"), PartialSumNorthingToPoint(index));
	m_lg.SetTextMatrix(bearingrow, (long)COLUMNS::SUMDELTAY/*8L*/, string);
	return northing;

}
CString CListViews::rtodms(double radian)
{
	// converts radians to deg min seconds
	CDms dms(radian);
	//	return dms.rtodms(radian);
	return dms.m_sResult;

}
CString CListViews::atodms(CString string)
{
	CDms dms(string);
	return dms.m_sResult;
	//	return dms.atodms(string);
}
double CListViews::GetY(CString string)
{
	long i;
	if ((i = GetIndex(string, COLUMNS::BEARING/*3L*/, true)) == -1)
	{
		return s2d(m_pWnd->m_Response[0]);
	}

	return s2d(m_lg.GetTextMatrix(i, COLUMNS::NORTHING/*11L*/));
}
double CListViews::GetX(CString string)
{
	long i;// index of string
	if ((i = GetIndex(string, COLUMNS::BEARING/*3L*/, true)) == -1)
	{
		return s2d(m_pWnd->m_Response[1]);
	}

	return s2d(m_lg.GetTextMatrix(i, COLUMNS::EASTING/*12L*/));
}

void CListViews::movecol()
{
	long c = m_lg.GetCol();

	switch (c)
	{
	case 0:
		break;
	case 1://backbearing, bearing and angle
		if (m_lg.GetText() != _T(""))
			m_lg.SetCol(4L);
		break;
	case 4://distance
		if (m_lg.GetText() != _T(""))
			m_lg.SetCol(1L);
		break;
	case 11://northing
		if (m_lg.GetText() != _T(""))
			m_lg.SetCol(COLUMNS::EASTING/*12L*/);
		break;
	case 12://easting
		if (m_lg.GetText() != _T(""))
			m_lg.SetCol(COLUMNS::NORTHING/*11L*/);
		break;
	case 14:
		break;
	default:
		m_lg.SetCol(c - 1L);
		break;
	}

}
void CListViews::SetBackColors(long cr, int inc)
{
	m_bLockELEvents = true;

	for (long i = 0; i < inc; i++)
	{
		// back color for even row index = blue
		//            for odd row index = cyan
		if (cr + i >= m_lg.GetRows())
			continue;

		m_lg.SetRow(cr + i);
		const unsigned long bc = GetIndex() % 2 == 0 ? vbBlue : vbCyan;
		for (long c = 0; c < m_lg.GetCols(); c++)
		{
			m_lg.SetCol(c);
			m_lg.SetCellBackColor(bc);

		}
	}
	m_lg.SetRow(cr);
	m_bLockELEvents = false;
}

void CListViews::SetColors(long row, long col)
{
	BOOL f = TRUE;
	int r = row, c = col;
	if (row == -1 || col == -1)
	{
		r = m_lg.GetRow();
		c = m_lg.GetCol();
		f = FALSE;
	}
	m_lg.SetFillStyle(0);

	long bColor = m_lg.GetCellBackColor();
	long fColor = m_lg.GetCellForeColor();
	switch (r)
	{
	case 0://headers
	case 1:
	case 2:
		m_lg.SetCellForeColor(m_bColorHeader);
		return;
	case 3:
	case 4:
	case 5:
		m_lg.SetCellForeColor(bColor == vbRed ? !bColor : vbRed);
		return;
	case 6:
		if (c == 2)
			m_lg.SetCellForeColor(bColor == vbRed ? !bColor : vbRed);
		else
			m_lg.SetCellForeColor(bColor == vbBlack ? !bColor : vbBlack);
		return;
	default:
	{
		if (r == GetBackbearingRow())
		{
			m_lg.SetCellForeColor(bColor == vbBlack ? !bColor : vbBlack);
			return;
		}
		else if (r == GetAngleRow())
		{
			m_lg.SetCellForeColor(bColor == vbBlack ? !bColor : vbBlack);
			return;
		}
		else if (r == GetBearingRow())
		{
			switch (m_lg.GetCol())
			{
			case 11:
			case 12:
			{
				m_lg.SetCellForeColor(vbRed);
				return;
			}
			default:
				m_lg.SetCellForeColor(bColor == vbBlack ? !bColor : vbBlack);
				return;
			}
		}
	}

	}
}
void CListViews::MovePoint()
{
	if (!m_bf)
		return;
	static long lrow = m_RowOneForArea + m_AreaPointCount;
	if (m_AreaCommand)
	{
		m_AreaPointCount++;

		CString strStart;
		double x1, y1, x2, y2;
		bool f;
		long row = m_RowOneForArea + m_AreaPointCount;
		m_lg.SetRows(m_lg.GetRows() + 1);
		m_lg.SetTextMatrix(row, 11L, m_northing);// northing
		m_lg.SetTextMatrix(row, 12L, m_easting);// easting
		m_lg.SetTextMatrix(row, 13L, m_ToPointId);// to point

		if (m_AreaPointCount > 1)
		{
			m_lg.SetTextMatrix(lrow, 0L, m_BackPointId);// to point
			lrow = row;
			x1 = s2d(m_lg.GetTextMatrix(row - 1, COLUMNS::EASTING/*12L*/));
			y1 = s2d(m_lg.GetTextMatrix(row - 1, COLUMNS::NORTHING/*11L*/));
			x2 = s2d(m_easting);
			y2 = s2d(m_northing);
			CDms dms(bfrxy(x1, y1, x2, y2));
			strStart.Format(_T("%-12.4f"), dfrxy(x1, y1, x2, y2));
			m_lg.SetTextMatrix(row, 3L, dms.m_sResult);
			if (m_AreaPointCount > 2)
			{
				CDms pb(m_lg.GetTextMatrix(row - 1, 3L));
				double b = pb.radian > PI ? pb.radian - PI : pb.radian + PI;
				CDms bb(b);
				dms -= bb;
				dms.normalize();
				m_lg.SetTextMatrix(row, 1L, dms.m_sResult);
			}
			m_lg.SetTextMatrix(row, 6L, strStart);
		}

		f = m_lg.GetTextMatrix(m_RowOneForArea + 1, 13L) == m_ToPointId;
		if (f && m_AreaPointCount > 1)
		{
			m_lg.SetRows(row + 6);// add two rows for area result
			strStart.Format(IDS_AREA_M);
			m_lg.SetTextMatrix(++row, 5L, strStart);
			strStart.Format(_T("%20.3f"), m_geometry.Area(&m_lg, m_RowOneForArea, row, 11L, 12L));
			m_lg.SetTextMatrix(++row, 6L, strStart);
			strStart.Format(IDS_AREA_HA);
			m_lg.SetTextMatrix(++row, 5L, strStart);
			strStart.Format(_T("%20.5f"), m_geometry.Area(&m_lg, m_RowOneForArea, row, 11L, 12L) / 10000.0);
			m_lg.SetTextMatrix(++row, 6L, strStart);
			m_AreaPointCount = 0;
			m_AreaCommand = !m_AreaCommand;
		}
	}

}
void CListViews::CopyPoint()
{
	if (m_AreaCommand)
	{
		long cr = m_lg.GetRow();
		bool f1 = (m_BackPointId = m_lg.GetTextMatrix(cr, 0)) != _T("");// from point
		bool f2 = (m_easting = m_lg.GetTextMatrix(cr, 12)) != _T("");// easting
		bool f3 = (m_northing = m_lg.GetTextMatrix(cr, 11)) != _T("");// northing
		bool f4 = (m_ToPointId = m_lg.GetTextMatrix(cr, 13)) != _T("");// to point
		m_bf = f1 && f2 && f3 && f4;
	}

}
void CListViews::OnEditNewblock()
{
	switch(m_ListType)
	{
	case registerlisting:
		break;
	case listing:
		m_StartRow = m_lg.GetRow();
		m_ComputeNewBlock = true;
		break;
	case alignment:
		break;
	case parcelation:
	case plottingpage:
		{
			m_BlockCount++;
			m_PlotCount = 1;
			CBlockPlot bp;
			CString str;
			str.LoadString(IDS_CHANGEBP);
			bp.SetWindowText(str);
			if(bp.DoModal() == IDOK)
			{
				if(!bp.m_EditBlock.IsEmpty())
					m_BlockCount = s2i(bp.m_EditBlock);
					if(!bp.m_EdliPlot.IsEmpty())
						m_PlotCount = s2i(bp.m_EdliPlot);
				m_bLockELEvents = TRUE;
				m_lg.SetCol(0L);
				m_bLockELEvents = FALSE;
			}
			break;
		}
	}
}
void CListViews::OnUpdateEditNewblock(CCmdUI* pCmdUI) 
{
	BOOL f = m_ListType == parcelation;
	pCmdUI->Enable(f);

}
void CListViews::OnEditRecompute() 
{
	m_bRecompute = !m_bRecompute;
	if(m_ListType == parcelation)
	{
		CString str;
		CBlockPlot bp;
		bp.m_EditBlock.Format(_T("%d"), m_lg.GetRow());
		bp.m_EdliPlot.Format(_T("%d"), m_lg.GetCol());
		if(bp.DoModal() == IDOK)
		{
			m_bLockELEvents = TRUE;
			m_lg.SetCol(0L);
			m_lg.SetRow(s2i(bp.m_EditBlock));
			m_bLockELEvents = FALSE;
			OnDblClickCoordinateSheet();
		}
	}

}
void CListViews::OnUpdateEditRecompute(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ListType != listing);
}
void CListViews::OnEditNewplot() 
{
	SetHeaderText();
	m_LoopRowStart = m_lg.GetRow();
	m_bComputeArea = FALSE;
	
}
void CListViews::OnUpdateEditNewplot(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ListType == parcelation);
	
}
void CListViews::CopyFromPreviousEntry(CString str, long row, long nCol)
{
	BOOL bResult;
	if((bResult = GetCoordinates(str)))
	{
		WriteTable(m_lg, row, nCol, m_northing, m_pDoc->m_EditLock);
		WriteTable(m_lg, row, nCol+1, m_easting, m_pDoc->m_EditLock);
		if(row == m_lg.GetRows() - 1)
			OnEditAddrow();
	}
}
void CListViews::GotoRow(long row)
	{
		GotoRowNumber(m_lg, row);
	}
void CListViews::CheckDuplicates(long row, BOOL pOnly/* = true*/)
{
//	pOnly = theApp.GetInt (_T("OutputWindowPointsOnly"), FALSE);

	CString  str, s= _T("Duplicated Points ") + m_lg.GetTextMatrix(row, 0L);
		m_gsa.Add(s); 
	for(long r = row+1; r < m_lg.GetRows(); r++)
	{
		str.Empty();
		if(m_lg.GetTextMatrix(row, 0L) == m_lg.GetTextMatrix(r, 0L))
		{
			s.Format(_T("row %d : "), r);
			str.Append(s);
			str.Append(m_lg.GetTextMatrix(r, 0L)); 
			str.Append(_T("\t"));
			if(pOnly)
			{
				if(!m_lg.GetTextMatrix(r, 1L).IsEmpty())
					str.Append(m_lg.GetTextMatrix(r, 1L)); 
				str.Append(_T("\t"));
				if(!m_lg.GetTextMatrix(r, 2L).IsEmpty())
					str.Append(m_lg.GetTextMatrix(r, 2L)); 
				str.Append(_T("\t"));
				if(!m_lg.GetTextMatrix(r, 3L).IsEmpty())
					str.Append(m_lg.GetTextMatrix(r, 3L)); 
				str.Append(_T("\t"));
				if(!m_lg.GetTextMatrix(r, 4L).IsEmpty())
					str.Append(m_lg.GetTextMatrix(r, 4L)); 
			}
			m_gsa.Add(str);
		}
	}
	return; 
}
void CListViews::OnEditDupCheck()
{

		m_gsa.SetSize(0);
		CheckDuplicates(m_lg.GetRow());

		EData *ed = new EData;
		ed->DInteger.low = 0;
		ed->DInteger.high = 0;
		ed->DInteger.res = 30;

		COPYDATASTRUCT cds;
		cds.cbData = m_gsa.GetSize() * sizeof(CStringArray);
		cds.dwData = (ULONG_PTR)ed;// filling output window
		cds.lpData = &m_gsa;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (WPARAM)this->m_hWnd;
		m_pWnd->SendMessage(WM_COPYDATA, wParam, lParam);
		delete ed;
}
void CListViews::OnEditDupsCheck()
	{
		m_gsa.SetSize(0);

		// TODO: Add your command handler code here
		for(long i = 0; i < m_lg.GetRows(); i++)
		{
			CheckDuplicates(i);
		}
        EData *ed = new EData;
		ed->DInteger.low = 0;
		ed->DInteger.high = 0;
		ed->DInteger.res = 30;

		COPYDATASTRUCT cds;
		cds.cbData = m_gsa.GetSize() * sizeof(CStringArray);
		cds.dwData = (ULONG_PTR)ed; // filling output window
		cds.lpData = &m_gsa;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (WPARAM)this->m_hWnd;
		m_pWnd->SendMessage(WM_COPYDATA, wParam, lParam);

        delete ed;
	}
void CListViews::OnEditDupsCheckReport()
	{
		m_gsa.SetSize(0);
		// TODO: Add your command handler code here
		for(long i = 0; i < m_lg.GetRows(); i++)
		{
			CheckDuplicates(i);
		}
		
        EData* de = new EData;
		de->DInteger.high = 0;
		de->DInteger.low = 0;
		de->DInteger.res = 30;

		COPYDATASTRUCT cds;
		cds.cbData = m_gsa.GetSize() * sizeof(CStringArray);
		cds.dwData = (ULONG_PTR)de;// filling output window
		cds.lpData = &m_gsa;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (WPARAM)this->m_hWnd;
		m_pWnd->SendMessage(WM_COPYDATA, wParam, lParam);
        delete de;

	//	SendToReportStr(gstr, m_pWnd->m_RHandle, this);
// TODO: Add your command handler code here
	}
void CListViews::OnUpdateEditDupCheck(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
void CListViews::OnUpdateEditDupsCheck(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
void CListViews::OnUpdateEditDupsCheckReport(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
void CListViews::OnRownumberAdd()
	{
		AddRowNumber(m_lg);
		// TODO: Add your command handler code here
	}
void CListViews::OnRownumberRemove()
	{
		RemoveRowNumber(m_lg);
		// TODO: Add your command handler code here
	}
void CListViews::OnEditRemoverow()
{
	if (m_ListType == traversing)
	{

		m_lg.RemoveItem(GetBackbearingRow());
		m_lg.RemoveItem(GetAngleRow());
		m_lg.RemoveItem(GetBearingRow());

	}
	else
	{

		m_lg.RemoveItem(m_lg.GetRow());
	}

}

void CListViews::OnUpdateEditRemoverow(CCmdUI* pCmdUI)
{
	int inc = m_ListType != traversing ? 3 : 1;
	pCmdUI->Enable(m_lg.GetRow() >= inc);
}

void CListViews::OnEditMoverowup()
{
	m_lg.SetRowPosition(m_lg.GetRow(), m_lg.GetRow() - 1);

}

void CListViews::OnUpdateEditMoverowup(CCmdUI* pCmdUI)
{
//	BOOL f = m_lg.GetRow() > GetBearingRow(m_TravPointIndex) + 2L;
//	pCmdUI->Enable(m_AreaCommand && m_AreaPointCount && f);
	BOOL f = m_lg.GetRow() > 1;
	pCmdUI->Enable(m_ListType != traversing && f);

}

void CListViews::OnEditMoverowdown()
{
	m_lg.SetRowPosition(m_lg.GetRow(), m_lg.GetRow() + 1);

}

void CListViews::OnUpdateEditMoverowdown(CCmdUI* pCmdUI)
{
//	BOOL f = m_lg.GetRow() > GetBearingRow(m_TravPointIndex);
//	BOOL g = m_lg.GetRow() < m_lg.GetRows() - 1;
//	pCmdUI->Enable(m_AreaCommand && m_AreaPointCount && f && g);
	BOOL f = m_lg.GetRow() > 1;
	pCmdUI->Enable(m_ListType != traversing && f);

}
void CListViews::OnComputeColumns(UINT index)
{
	long c = m_lg.GetCol();
	long rw = m_lg.GetRow();
	switch (index)
	{
	case 0:// column 0
	{
		m_lg.SetCol(0L);
		break;
	}
	case 1:
	{

		break;
	}
	case 2:
	case 3:
	{

		break;
	}
	case 4:
	{

		break;
	}
	case 5:
	{

		break;
	}
	case 6:
	{

		break;
	}
	case 7:
	{

		break;
	}
	case 8:
	{

		break;
	}
	case 9:
	{

		break;
	}
	case 10:
	{

		break;
	}
	case 11:
	case 12:
	{

		break;
	}
	case 13:
	{
		m_lg.SetCol(13L);
		m_lg.SetCol(0L);

		break;
	}
	default:
		break;
	}

}
void CListViews::OnUpdateComputeColumns(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_ListType == LISTTYPES::traversing);
}

#pragma endregion

#pragma region Traverse

void CListViews::OnAdjustmentBowditch()
{
	CMFCRibbonBaseElement* pElement = m_pWnd->m_wndRibbonBar.FindByID(ID_ADJUSTMENT_BOWDITCH);

	if (pElement->GetRuntimeClass() == RUNTIME_CLASS(CMFCRibbonCheckBox))
	{
		CMFCRibbonCheckBox* pCheckBox = DYNAMIC_DOWNCAST(CMFCRibbonCheckBox, m_pWnd->m_wndRibbonBar.FindByID(ID_ADJUSTMENT_BOWDITCH));
		m_Bowditch = !pCheckBox->IsChecked();
	}
	//m_Bowditch = !m_Bowditch;
	m_Transit = !m_Transit;
	m_AdjustmentType = m_Bowditch ? BOWDITCH : TRANSIT;
	//m_pWnd->

}
void CListViews::OnAdjustmentTransit()
{
	CMFCRibbonBaseElement* pElement = m_pWnd->m_wndRibbonBar.FindByID(ID_ADJUSTMENT_TRANSIT);

	if (pElement->GetRuntimeClass() == RUNTIME_CLASS(CMFCRibbonCheckBox))
	{
		CMFCRibbonCheckBox* pCheckBox = DYNAMIC_DOWNCAST(CMFCRibbonCheckBox, m_pWnd->m_wndRibbonBar.FindByID(ID_ADJUSTMENT_TRANSIT));
		m_Transit = !pCheckBox->IsChecked();
	}
//	m_Transit = !m_Transit;
	m_Bowditch = !m_Bowditch;
	m_AdjustmentType = m_Transit ? TRANSIT : BOWDITCH;
}
void CListViews::OnUpdateAdjustmentBowditch(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_Bowditch);
}
void CListViews::OnUpdateAdjustmentTransit(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_Transit);

}
void CListViews::OnCorrectionsDistanceSlope()
{
	m_Slope = !m_Slope;
}
void CListViews::OnUpdateCorrectionsDistanceSlope(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_Slope);
}
void CListViews::OnCorrectionsDistanceMeansealevel()
{
	m_MeanSeaLevel = !m_MeanSeaLevel;
}
void CListViews::OnUpdateCorrectionsDistanceMeansealevel(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_MeanSeaLevel);

}
void CListViews::OnCorrectionsDistanceCombinedcurvture()
{
	m_CombinedCorrection = !m_CombinedCorrection;
}
void CListViews::OnUpdateCorrectionsDistanceCombinedcurvture(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_CombinedCorrection);

}
void CListViews::OnCorrectionsDistanceZeroconstant()
{
	m_ZeroToDistance = !m_ZeroToDistance;
}
void CListViews::OnUpdateCorrectionsDistanceZeroconstant(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_ZeroToDistance);
}
void CListViews::OnCorrectionsAzimuthTt()
{
	m_TmtAzimuth = !m_TmtAzimuth;
}
void CListViews::OnUpdateCorrectionsAzimuthTt(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_TmtAzimuth);
}
void CListViews::OnCorrectionsAzimuthConvegence()
{
	m_Convergence = !m_Convergence;
}
void CListViews::OnUpdateCorrectionsAzimuthConvegence(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_Convergence);
}
void CListViews::OnCorrectionsAngleZeroconstant()
{
	m_ZeroToAngle = !m_ZeroToAngle;
}
void CListViews::OnUpdateCorrectionsAngleZeroconstant(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_ZeroToAngle);
}
void CListViews::OnCorrectionsAngleTt()
{
	m_TmtAngle = !m_TmtAngle;
}
void CListViews::OnUpdateCorrectionsAngleTt(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_TmtAngle);
}
BOOL CListViews::Getd(long Index)
{
	if (m_ListType == traversing)
	{
		long row = GetBearingRow(Index);
		BOOL corrected = m_lg.GetTextMatrix(row, COLUMNS::DISTCORTED/*6L*/).IsEmpty();
		BOOL raw = m_lg.GetTextMatrix(row, COLUMNS::DISTRAW/*4L*/).IsEmpty();
		if (!corrected)
		{//read from corrected distance columns
			m_distance = s2d(m_lg.GetTextMatrix(row, COLUMNS::DISTCORTED/*6L*/));
			return !corrected;
		}
		else //if(!raw)
		{// read from raw distance columns
			m_distance = s2d(m_lg.GetTextMatrix(row, COLUMNS::DISTRAW/*4L*/));
			CorrectDistance();
			return !raw;
		}
		return 0;
	}
	return 0;
}
BOOL CListViews::Getb(long Index)
{
	if (m_ListType == traversing)
	{
		//	long row = GetBearingRow();
		long row = GetBearingRow(Index);

		BOOL corrected = m_lg.GetTextMatrix(row, COLUMNS::BEARING/*3L*/).IsEmpty();
		BOOL raw = m_lg.GetTextMatrix(row, 1L).IsEmpty();
		if (!corrected)
		{
			//read corrected bearing column
			CString s = m_lg.GetTextMatrix(row, COLUMNS::BEARING/*3L*/);
		//	if (s.CompareNoCase(m_sFixedAzim) != 0)
		//		s = s.Left(s.GetLength() - m_sFixedAzim.GetLength());
			m_bearing = ator(s);
		}
		else// if(!raw)
			// read raw bearing columns
			m_bearing = ator(m_lg.GetTextMatrix(row, COLUMNS::ANGLES/*1L*/));
		return !corrected || !raw;
	}
	return 0;
}
void CListViews::GetAziError()// call as a process
{
	if (m_ListType == traversing)
	{

		// computes bearing error
	//	CString s1, s2 = m_lg.GetTextMatrix(m_bearingrow, 1L);
	//	CString s = m_lg.GetTextMatrix(m_bearingrow, 3L);
		CDms co(m_lg.GetTextMatrix(m_bearingrow, COLUMNS::ANGLES/*1L*/));//computed
		CDms ob(m_lg.GetTextMatrix(m_bearingrow, COLUMNS::BEARING/*3L*/));//observed
		if (co == ob)
			return;
		//m_startIndex = m_sAzimuthIndex = 0;// i / 3 - 1;
	//	int r = (int)m_lg.GetRow();
		TravIndexes(GetBearingRow(), m_sAzimuthIndex, m_eAzimuthIndex);

		//number of azimuth interval
		m_NumberOfStations = m_eAzimuthIndex - m_sAzimuthIndex + 1;
		// get m_NumberOfUniqueStations
		GetUniqueRayStations(m_sAzimuthIndex);

		m_strTotalAzimuthError = ob.diffs(co, m_TotalAzimuthError);// ae.radian;// ae.degree * 60 * 60 + ae.minute * 60 + ae.second;//in seconds
		//error per station 
		m_AzimuthErrorPS = m_TotalAzimuthError / float(m_NumberOfStations - m_NumberOfUniqueStations);
		/*		if (m_pTravLoop)
		{
			m_pTravLoop->m_AzimEPS.Format(_T("%8.3f"), m_AzimuthErrorPS);
			m_pTravLoop->m_AzimError.Format(_T("%8.3f"), m_TotalAzimuthError);
			m_pTravLoop->m_nStations = m_NumberOfStations;
		}
*/
		
		OnChangeAzierrorPs();
	}
}
void CListViews::GetXError()// call as a process
{
	if (m_ListType == traversing)
	{

		//m_endIndex = m_lg.GetRows() / 3 - 2;
		//m_startIndex = 0;
//		int r = (int)m_lg.GetRow();
		int ind = GetIndex();
		TravIndexes(ind, m_startIndex, m_endIndex, FALSE);
		//long row = GetBearingRow(m_endIndex);
		m_xerror = s2d(m_lg.GetTextMatrix(GetBearingRow(m_endIndex), (long)COLUMNS::EASTING/*12L*/)) - s2d(m_lg.GetTextMatrix(GetBackbearingRow(m_endIndex), (long)COLUMNS::EASTING/*12L*/));
		m_XError.Format(_T("%f"), m_xerror);
		m_lg.SetTextMatrix(GetAngleRow(m_endIndex), (long)COLUMNS::EASTING/*12L*/, m_XError);

	//	if (m_pTravLoop)
	//		m_pTravLoop->m_xError = m_XError;
		OnChangeXerror();
		if (m_yerror != 10000000)
		{
		//	m_LinearError = int(1.0 / sqrt(pow(m_xerror, 2.0) + pow(m_yerror, 2.0)));
		//	m_LinearError *= (int)TotalDistanceToPoint(m_eAzimuthIndex);
		//	if (m_pTravLoop)
		//		m_pTravLoop->m_LinearError = m_LinearError;
		}
	}
}
void CListViews::GetYError()// call as a proces
{
	if (m_ListType == traversing)
	{
		m_yerror = s2d(m_lg.GetTextMatrix(GetBearingRow(m_endIndex), (long)COLUMNS::NORTHING/*11L*/)) - s2d(m_lg.GetTextMatrix(GetBackbearingRow(m_endIndex), (long)COLUMNS::NORTHING/*11L*/));
		m_YError.Format(_T("%f"), m_yerror);
		m_lg.SetTextMatrix(GetAngleRow(m_endIndex), (long)COLUMNS::NORTHING/*11L*/, m_XError);
		//	if (m_pTravLoop)
	//		m_pTravLoop->m_yError = m_YError;

		OnChangeYerror();
		if (m_xerror != 10000000)
		{
		//	m_LinearError = int(1.0 / sqrt(pow(m_xerror, 2.0) + pow(m_yerror, 2.0)));
		//	m_LinearError *= (int)TotalDistanceToPoint(m_eAzimuthIndex);
	//		if (m_pTravLoop)
	//			m_pTravLoop->m_LinearError = m_LinearError;
		}
	}
}
void CListViews::Simulate()
{
	if (m_ListType == traversing)
	{
		if (m_lg.GetText() == _T(""))
			return;
		long rw = m_lg.GetRow();
		long col = m_lg.GetCol();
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
		//	if (col == 13)
		//	{
		//		CheckOpeningTag();
		//	}

			//else 
				if (col == 11)
				xysuvice1(3L, 4L);
			else if (col == 12)
				xysuvice1(3L, 4L);
			return;
		}
		case 4: //second row
		{
			m_bearingrow = 4;
			m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::FROPID/*0L*/, m_lg.GetTextMatrix(3L, COLUMNS::TOPID/*13L*/));
			if (col == 13)
			{
				m_BackPointId = m_lg.GetText();
				CheckOpeningTag();
			}
			else if (col == 11L || col == 12L)
				xysuvice1(3L, 4L);
			else if (col == 4)
				m_ObservedDistance = m_lg.GetText();
			return;
		}
		case 5: //third row control/check point
		{
			m_lg.SetTextMatrix(5L, COLUMNS::FROPID/*0L*/, m_lg.GetTextMatrix(4L, COLUMNS::TOPID/*13L*/));
			if (col == 13)
			{
				m_ObservedPointId = m_lg.GetText();
				CheckOpeningTag();
			}
			else if (col == 11L || col == 12L)
				xysuvice(4L, 5L);
			return;
		}
		default://rows beyond 5
		{
			if (col == 13)//column 13 
			{
				m_ObservedPointId = m_lg.GetText();
				if (GetCoordinates(m_lg.GetText()))
				{
					m_lg.SetTextMatrix(rw, COLUMNS::NORTHING/*11L*/, m_northing);
					m_lg.SetTextMatrix(rw, COLUMNS::EASTING/*12L*/, m_easting);
				}
			}
			else if (col == 11L || col == 12L)
				reversexy();

	    }
	}
	}
}
void CListViews::bdsuvice(int index)
{
	// to be sure point id is entered
	// are bearing and distances entered?
	//		index = GetIndex(str);
	long ind;
	if (m_lg.GetTextMatrix(GetBearingRow(index), COLUMNS::TOPID/*13L*/).IsEmpty())
	{
		AfxMessageBox(_T("Enter To Station ID, cannot be empty "));
		return;
	}
	CString str = m_lg.GetTextMatrix(GetBearingRow(index), COLUMNS::FROPID/*0L*/);

	ind = index - 1;
	if (CheckForRay())
	{
		ind = m_lRayRow;// return previous point index
		if(!GetCoordinates(m_rayStations[0]))
			return;
	}
	else 
	{
		int in = index <= 1 ? CheckForBack() : GetBackbearingRow(index-1);
		if (!GetCoordinatesFT(in))// previous coordinates
			return;

	}
	//easting = s2d(m_easting);
	//northing = s2d(m_northing);
	if (!Getb(index))
		return;// current bearing
	if (!Getd(index))
		return;// current distance


	CString string;
	if (index == 0 && m_EditAllowed)
	{
		string.Format(_T("%-13.4f"), northing);
		if(m_lg.GetTextMatrix(5L, COLUMNS::NORTHING/* 11L*/).IsEmpty())
			m_lg.SetTextMatrix(5L, COLUMNS::NORTHING/* 11L*/, string);
		string.Format(_T("%-13.4f"), easting);
		if (m_lg.GetTextMatrix(5L, COLUMNS::EASTING/*12L*/).IsEmpty())
			m_lg.SetTextMatrix(5L, COLUMNS::EASTING/*12L*/, string);
	}
	else
	{
		// compute current coordinates

		string.Format(_T("%-13.4f"), northings());
		m_lg.SetTextMatrix(GetBackbearingRow(), COLUMNS::NORTHING/* 11L*/, string);
		string.Format(_T("%-13.4f"), eastings());
		m_lg.SetTextMatrix(GetBackbearingRow(), COLUMNS::EASTING/*12L*/, string);
	}
}
void CListViews::reversexy()
{
	//get coordinates from current backbearingrow(row2)
	// and previous backbearing row(row1)
	CString str;
	BOOL f1 = m_lg.GetTextMatrix(GetBackbearingRow() - 3L, COLUMNS::NORTHING/* 11L*/) == _T("");
	BOOL f2 = m_lg.GetTextMatrix(GetBackbearingRow() - 3L, COLUMNS::EASTING/* 12L*/) == _T("");
	BOOL f3 = m_lg.GetText() == _T("");
	BOOL f4 = m_lg.GetText() == _T("");

	if (!f1 && !f2 && !f3 && !f4)
	{
		easting2 = s2d(m_lg.GetTextMatrix(GetBackbearingRow() - 3L, COLUMNS::EASTING/* 12L*/));
		easting3 = s2d(m_lg.GetTextMatrix(GetBackbearingRow() - 3L, COLUMNS::EASTING/* 12L*/));
		northing2 = s2d(m_lg.GetText());
		northing3 = s2d(m_lg.GetText());
        if(m_TraverseSimulation)
            {
		    // coordinate simulations
		    m_YError.Format(_T("%f"), m_yerror * m_TravPointIndex);
		    m_XError.Format(_T("%f"), m_xerror * m_TravPointIndex);
		    m_lg.SetTextMatrix(GetAngleRow(), COLUMNS::NORTHING/* 11L*/, m_YError);
		    m_lg.SetTextMatrix(GetAngleRow(), COLUMNS::EASTING/* 12L*/, m_XError);
		    str.Format(_T("%-12.4f"), northing3 - double(m_yerror * m_TravPointIndex));
		    m_lg.SetTextMatrix(GetBackbearingRow(), COLUMNS::NORTHING/* 11L*/, str);
		    str.Format(_T("%-12.4f"), easting3 - m_xerror * double(m_TravPointIndex));
		    m_lg.SetTextMatrix(GetBackbearingRow(), COLUMNS::EASTING/* 12L*/, str);
            }
		//		write bearing into corrected positions
		// azimuth simulation
		CDms dms(bfrxy(easting2, northing2, easting3, northing3));
		m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::BEARING/*3L*/, dms.m_sResult);//computed
		float berror = float(m_AzimuthErrorPS * m_TravPointIndex);
		double bearing = dms.radian + berror;
		str = rtodms(bearing);
		m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::ANGLES/*1L*/, str);//observed
		str.Format(_T("%06.3f\""), berror);
		m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::CORRNS/*2L*/, str);//error
													 // distance simulation
		m_distance = dfrxy(easting2, northing2, easting3, northing3);
		m_ObservedDistance.Format(_T("%-12.4f"), m_distance);
		str.Format(_T("%-12.4f"), m_distance - sqrt(pow(m_xerror, 2) + pow(m_yerror, 2)));
		m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::DISTRAW/*4L*/, str);//observed
		str.Format(_T("%-12.4f"), sqrt(pow(m_xerror, 2) + pow(m_yerror, 2)));
		m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::DISTCORS/*5L*/, str);// distance error
		m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::DISTCORTED/*6L*/, m_ObservedDistance);// computed

		m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::FROPID/*0L*/, m_lg.GetTextMatrix(GetBearingRow() - 3, COLUMNS::TOPID/*13L*/));
		// angle simulation
		{
			CDms pb(m_lg.GetTextMatrix(GetBearingRow() - 3, COLUMNS::BEARING/*3L*/));// previous bearing
			double b = pb.radian > PI ? pb.radian - PI : pb.radian + PI;
			CDms bb(b);
			dms -= bb;
			dms.normalize();
			m_lg.SetTextMatrix(GetAngleRow(), COLUMNS::ANGLES/*1L*/, dms.m_sResult);
		}
		//GetCellStates();

	}
	return;
}
void CListViews::xysuvice(long row1, long row2)
{
	if(!m_EditAllowed)
		return;

	CString str, s;
	BOOL f1 = m_lg.GetTextMatrix(row1, COLUMNS::NORTHING/*11L*/).IsEmpty();
	BOOL f2 = m_lg.GetTextMatrix(row1, COLUMNS::EASTING/*12L*/).IsEmpty();
	if (f1 || f2)
		return;
	BOOL f3 = m_lg.GetTextMatrix(row2, COLUMNS::NORTHING/*11L*/).IsEmpty();
	BOOL f4 = m_lg.GetTextMatrix(row2, COLUMNS::EASTING/*12L*/).IsEmpty();
	if (f3 || f4)
		return;

	if (!f1 && !f2 && !f3 && !f4)
	{
		easting2 = s2d(m_lg.GetTextMatrix(row1, COLUMNS::EASTING/*1L2*/));
		easting3 = s2d(m_lg.GetTextMatrix(row2, COLUMNS::EASTING/*12L*/));
		northing2 = s2d(m_lg.GetTextMatrix(row1, COLUMNS::NORTHING/*11L*/));
		northing3 = s2d(m_lg.GetTextMatrix(row2, COLUMNS::NORTHING/*11L*/));
		m_distance = dfrxy(easting2, northing2, easting3, northing3);
		m_bearing = bfrxy(easting2, northing2, easting3, northing3);
		m_ObservedBearing = rtodms(m_bearing);
		m_ObservedBearing += m_sFixedAzim;
		m_ObservedDistance.Format(_T("%-11.4f"), m_distance);
		m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::ANGLES/*1L*/, m_ObservedBearing);
		m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::BEARING/*3L*/, m_ObservedBearing);
		m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::DISTRAW/*4L*/, m_ObservedDistance);
		// comput angle for check		
		{
			s = m_lg.GetTextMatrix(4L, 3L);

			double br = ator(s);
			if (br <= PI)
				br += PI;
			else
				br -= PI;
			br = m_bearing - br;
			if (br < 0.0)
				br += 2.0 * PI;
			m_lg.SetTextMatrix(row1, 1L, _T("(") + rtodms(br) + _T(")CA"));
		}

	}
	return;
}
void CListViews::xysuvice1(long row1, long row2)
{
	if (!m_EditAllowed)
		return;

	BOOL f1 = m_lg.GetTextMatrix(row1, COLUMNS::NORTHING/*11L*/).IsEmpty();
	BOOL f2 = m_lg.GetTextMatrix(row1, COLUMNS::EASTING/*12L*/).IsEmpty();;
	if (f1 || f2)
		return;
	BOOL f3 = m_lg.GetTextMatrix(row2, COLUMNS::NORTHING/*11L*/).IsEmpty();;
	BOOL f4 = m_lg.GetTextMatrix(row2, COLUMNS::EASTING/*12L*/).IsEmpty();;
	if (f3 || f4)
		return;

	if (!f1 && !f2 && !f3 && !f4)
	{
		easting1 = s2d(m_lg.GetTextMatrix(row1, COLUMNS::EASTING/*12L*/));
		easting2 = s2d(m_lg.GetTextMatrix(row2, COLUMNS::EASTING/*12L*/));
		northing1 = s2d(m_lg.GetTextMatrix(row1, COLUMNS::NORTHING/*11L*/));
		northing2 = s2d(m_lg.GetTextMatrix(row2, COLUMNS::NORTHING/*11L*/));
		m_distance = dfrxy(easting1, northing1, easting2, northing2);
		m_bearing = bfrxy(easting1, northing1, easting2, northing2);
		m_ObservedBearing = rtodms(m_bearing);
		m_ObservedDistance.Format(_T("%-11.4f"), m_distance);
		m_lg.SetTextMatrix(GetAngleRow(), 3L, m_ObservedBearing);
		m_lg.SetTextMatrix(GetAngleRow(), 4L, m_ObservedDistance);
	}
}
long CListViews::GetIndex(CString pointId, int start, BOOL full)
{// get the index of a traverse station given the pointId
 // for which coordinates are non-zero
 // full is true returns absolute index
 // full is false to return the index of traverse stations

	BOOL f1, f2;
	LONG end = m_lg.GetRows();
	//	if((end = GetBearingRow(m_TravPointIndex)) <= 5)
	//		return -1;

	for (long i = start; i < end; i++)
	{
		if (pointId.CompareNoCase(m_lg.GetTextMatrix(i, COLUMNS::TOPID/*13L*/)) == 0)
		{
			if (full)
			{
				f1 = m_lg.GetTextMatrix(GetBearingRow(i), COLUMNS::NORTHING/*11L*/) != _T("");
				f2 = m_lg.GetTextMatrix(GetBearingRow(i), COLUMNS::EASTING/*12L*/) != _T("");
				// coordinates columns not empty
				if (f1 && f2)
					return i;// return row for x and y search
			}
			else
				return i / 3 - 1; // and index for all others
		}
	}
	return -1;

}
long CListViews::GetIndex()
{// get the index of a traverse station by row

	return m_lg.GetRow() / 3 - 1; //first index is 0
}
CString CListViews::GetRayStations(long i)
{
	int curPos = 0;
	m_rayStations.RemoveAll();
	CString str;
	if((str = m_lg.GetTextMatrix(i, 0L)).IsEmpty())
		return _T("");

	CString s = str.Tokenize(_T(" "), curPos);// get ray point in m_rayStations[0]
	while (!s.IsEmpty())
	{
		m_rayStations.Add(s);
		s = str.Tokenize(_T(" "), curPos); // get base point in m_rayStations[1]
	}
	if (m_rayStations.GetCount() == 2)
	{
		s = m_rayStations[0]; 
		s.Append(m_rayStations[1]);
	}
	else
		s = m_rayStations[0];

	return s;
}
void CListViews::OnChangeXerror()
{
	if (m_ListType == traversing)
	{
		m_NumberOfStations = m_endIndex - m_startIndex + 1;

		CString str, s;
		int l = 0, kk = 0, k = 0;
		GetUniqueRayStations(m_startIndex);
		int ext = m_NumberOfStations - m_NumberOfUniqueStations;
		k = m_startIndex + 1;
		do
		{
			//put error on form
			s = AdjustX(k);
			kk = (int)GetAngleRow(k); 
			m_lg.SetTextMatrix(kk, COLUMNS::EASTING/*12L*/, s);
			l = k+1;
			str = m_lg.GetTextMatrix(kk, 0L);
			do
			{
				GetRayStations(l);
				if (str.Find(m_Ray) != -1)
				{
					if (str.Find(m_rayStations[0]) != -1)
						m_lg.SetTextMatrix(GetAngleRow(l), COLUMNS::EASTING/*12L*/, s);
				}
				l++;
			} while (l <= ext);
			k++;
		} while (k <= ext);

		// adjust all eastings
		for (int i = m_startIndex+1; i <= m_endIndex; i++)
		{
			// get computed easting
			double x = s2d(m_lg.GetTextMatrix(GetBackbearingRow(i), COLUMNS::EASTING/*12L*/));
			double e = s2d(m_lg.GetTextMatrix(GetAngleRow(i), COLUMNS::EASTING/*12L*/));
			//double e = s2d(AdjustX(i));
			x += e;//computed easting + error
				   // set final easting to position
			CString string;
			string.Format(_T("%-13.4f"), x);
			m_lg.SetTextMatrix(GetBearingRow(i), COLUMNS::EASTING/*12L*/, string);
		}
	}
}
void CListViews::OnChangeYerror()
{
	if (m_ListType == traversing)
	{
		m_NumberOfStations = m_endIndex - m_startIndex + 1;

		CString str, s;
		int l = 0, kk = 0, k = 0;
		GetUniqueRayStations(m_startIndex);
		int ext = m_NumberOfStations - m_NumberOfUniqueStations;
		k = m_startIndex + 1;
		do
		{
			//put error on form
			s = AdjustY(k);
			kk = (int)GetAngleRow(k);
			m_lg.SetTextMatrix(kk, COLUMNS::NORTHING/*11L*/, s);
			l = k + 1;
			str = m_lg.GetTextMatrix(kk, 0L);
			//int ll;
			do
			{
				GetRayStations(l);
				if (str.Find(m_Ray) != -1)
				{
					if (str.Find(m_rayStations[0]) != -1)
						m_lg.SetTextMatrix(GetAngleRow(l), COLUMNS::NORTHING/*11L*/, s);
				}
				l++;
			} while (l <= ext);
			k++;
		} while (k <= ext);

		// adjust all eastings
		for (int i = m_startIndex + 1; i < m_endIndex; i++)
		{
			// get computed easting
			double y = s2d(m_lg.GetTextMatrix(GetBackbearingRow(i), COLUMNS::NORTHING/*11L*/));
			double e = s2d(m_lg.GetTextMatrix(GetAngleRow(i), COLUMNS::NORTHING/*11L*/));
		//	double e = s2d(AdjustY(i));
			y += e;//computed easting + error
				   // set final easting to position
			CString string;
			string.Format(_T("%-13.4f"), y);
			m_lg.SetTextMatrix(GetBearingRow(i), COLUMNS::NORTHING/*11L*/, string);
		}
	}
}
CString CListViews::AdjustX(long index)//point easting error
{
	CString string;
	if (m_Bowditch)
	{
		double d = TotalDistanceToPoint(index, TRUE);
		double de = d / TotalDistanceToPoint(m_endIndex, TRUE) * m_xerror;
		string.Format(_T("%-7.4f"), de);
	}
	else
	{
		double deltax = s2d(m_lg.GetTextMatrix(GetBearingRow(index), SUMDELTAX/* 10L*/)); /*PartialSumEastingToPoint(index)*/;
		double de = deltax / s2d(m_lg.GetTextMatrix(GetBearingRow(m_endIndex), SUMDELTAX/* 10L*/)) * m_xerror;
		string.Format(_T("%-7.4f"), de);
	}
	return string;
}

CString CListViews::AdjustY(long index)// northing error at a point
{
	CString string;
	if (m_Bowditch)
	{
		double d = TotalDistanceToPoint(index, TRUE);
		double de = d / TotalDistanceToPoint(m_endIndex, TRUE) * m_yerror/*s2d(m_YError)*/;
		string.Format(_T("%-7.4f"), de);
	}
	else
	{
		double deltay = s2d( m_lg.GetTextMatrix(GetBearingRow(index), SUMDELTAY/* 8L*/)); /*PartialSumNorthingToPoint(index)*/
		double de = deltay / s2d(m_lg.GetTextMatrix(GetBearingRow(m_endIndex-1), SUMDELTAY/* 8L*/)) * m_yerror;
		string.Format(_T("%-7.4f"), de);
	}
	return string;

}
void CListViews::OnChangeAzierrorPs()
{
	//adjust bearing here
	CString str, ss, st;
	GetUniqueRayStations();
	int nRays = 0;
	for (long k = m_sAzimuthIndex + 1; k <= m_NumberOfStations - m_NumberOfUniqueStations; k++)
	{
		//put error on form

		m_lg.SetTextMatrix(GetBearingRow(k), CORRNS/*2L*/, (ss=AdjAzi(k)));
		str = m_lg.GetTextMatrix(GetBearingRow(k), FROPID/*0L*/);
		long l = k + 1;
		do
		{
			if(str.CompareNoCase(m_lg.GetTextMatrix(GetBearingRow(l), FROPID/*0L*/)) == 0)
				m_lg.SetTextMatrix(GetBearingRow(l), CORRNS/*2L*/, ss);
		l++;
		} while (l < m_NumberOfStations);

	}

	for (long i = m_sAzimuthIndex + 1; i <= m_NumberOfStations; i++)
	{
		//put error on form
		//m_lg.SetTextMatrix(GetBearingRow(i), 2L, AdjAzi(i - m_sAzimuthIndex));
		// get computed bearing
		CDms cb(m_lg.GetTextMatrix(GetBearingRow(i), ANGLES/*1L*/));

		int be = s2i(m_lg.GetTextMatrix(GetBearingRow(i), CORRNS/*2L*/));
		m_lg.SetTextMatrix(GetBearingRow(i), BEARING/*3L*/, cb.adds(be));
	}
}
CString CListViews::AdjAzi(long index)// point one azimuth
{
	int  me = 0, de = 0;
	double se = 0.0;
	BOOL neg = FALSE;
	CString string;

	se = double(m_AzimuthErrorPS * float(index));// azimuth error at index
	CString secs;
	secs.Format(COutputSpecs::m_sFormat, se);
	//CDms azer(se);
	return secs;// azer.m_sResult;
}
void CListViews::GetUniqueRayStations(int nStart)
{
	// get number of ray stations in column 0
	int m_NumberOfUniqueStations = 0;
	long l = nStart;
	do
	{
		if (m_lg.GetTextMatrix(l, 0L).Find(m_Ray) != -1)
		{
			m_NumberOfUniqueStations++; 
		}
		l++;
	} while (l < m_lg.GetRows());

}

double CListViews::TotalDistanceToPoint(long index, BOOL raw)
{
	if (m_ListType == traversing)
	{
		if (raw)// field distance sum
			return CalculateColumnSum(index, COLUMNS::DISTRAW/* 4L*/);
		else// corrected distance sum
			return CalculateColumnSum(index, COLUMNS::DISTCORTED/*6L*/);
	}
	return 0.0;
}
double CListViews::PartialSumEastingToPoint(long index)
{
	if (m_ListType == traversing)
	{
		return CalculateColumnSum(index, COLUMNS::DELTAX/*9L*/, true);
	}
	return 0.0;
}
double CListViews::PartialSumNorthingToPoint(long index)
{
	if (m_ListType == traversing)
	{
		
		//double ps = 0.0;
		return CalculateColumnSum(index, COLUMNS::DELTAY/*7L*/, true);
    }
	return 0.0;
}
double CListViews::CalculateColumnSum(long index, long col, bool positiveSum)
{// comptes column sum to index
	if (m_ListType == traversing)
	{
		double ps = 0.0;
		int i = index;
		CString ss, s, stn;
		stn = m_lg.GetTextMatrix(GetBearingRow(i), 0L);
		do
		{
			double dAt = s2d((s=m_lg.GetTextMatrix(GetBearingRow(i--), col)));
			ps += positiveSum ? abs(dAt) : dAt;
			long nr = GetBearingRow(i);
			s = GetRayStations(nr);
			while ( stn == m_rayStations[0]/*.Find(stn) != -1 */)
			{
					i--;
			}
		} while (i != 0);

		return ps;
	}
	return 0.0;
}
void CListViews::CalculateInverse()
{
	double x1, y1, x2, y2;
	if (m_RowSel.GetSize() == 0)
	{
		MessageBox(_T("Selection is empty, Use CTRL+LB to select Points"), _T("Area Computation"));
		return;
	}
	CString ds; long r, row = m_RowOneForArea = m_lg.GetRows();
	//	m_lg.SetTextMatrix(row, 6L, "Reverse And Area Computations");// position point
	m_lg.SetRows(++row + m_RowSel.GetSize());

	for (r = 0; r < m_RowSel.GetSize(); r++)
	{
		m_lg.SetTextMatrix(r + row, COLUMNS::TOPID/*13L*/, m_lg.GetTextMatrix(m_RowSel[r], COLUMNS::TOPID/*13L*/));// position point
		m_lg.SetTextMatrix(r + row, COLUMNS::EASTING/*12L*/, m_lg.GetTextMatrix(m_RowSel[r], COLUMNS::EASTING/*12L*/));// position easting
		m_lg.SetTextMatrix(r + row, COLUMNS::NORTHING/*11L*/, m_lg.GetTextMatrix(m_RowSel[r], COLUMNS::NORTHING/*11L*/));// position northing
		if (r > 0)
		{
			m_lg.SetTextMatrix(r + row, 0L, m_lg.GetTextMatrix(r + row - 1, COLUMNS::TOPID/*13L*/));// position northing
			x1 = s2d(m_lg.GetTextMatrix(m_RowSel[r - 1], COLUMNS::EASTING/*12L*/));
			y1 = s2d(m_lg.GetTextMatrix(m_RowSel[r - 1], COLUMNS::NORTHING/*11L*/));
			x2 = s2d(m_lg.GetTextMatrix(m_RowSel[r], COLUMNS::EASTING/*12L*/));
			y2 = s2d(m_lg.GetTextMatrix(m_RowSel[r], COLUMNS::NORTHING/*11L*/));
			// compute bearing
			m_lg.SetTextMatrix(r + row, 4L, rtodms(bfrxy(x1, y1, x2, y2)));// position point
			ds.Format(_T("%12.4f"), dfrxy(x1, y1, x2, y2)); ds.Trim();
			m_lg.SetTextMatrix(r + row, 6L, ds);// position distance
												//	m_lg.SetRows(m_lg.GetRows() + 1);
		}
	}
	m_lg.SetRows(m_lg.GetRows() + 5);
	ds.Format(_T("%20.4f"), Area(m_lg, row, row + r - 1, COLUMNS::NORTHING/*11L*/, COLUMNS::EASTING/*12L*/)); ds.Trim();
	m_lg.SetTextMatrix(r + row + 1, 11L, _T("Area(sq.m) = "));// position distance
	m_lg.SetTextMatrix(r + row + 1, 12L, ds);// position distance
	ds.Format(_T("%12.4f"), Area(m_lg, row, row + r - 1, 11L, COLUMNS::EASTING/*12L*/) / 10000.); ds.Trim();
	m_lg.SetTextMatrix(r + row + 2, 11L, _T("Area(Ha) = "));// position distance
	m_lg.SetTextMatrix(r + row + 2, 12L, ds);// position distance


}
BOOL CListViews::ProcesssArea()
	{
	   m_bLockELEvents = true;

	   if(m_ListType == traversing)
		   {
			if (m_lg.GetText() == _T("AREA"))
			{
					if (m_RowSel.GetSize() == 0)
					{
						MessageBox(_T("Selection is empty, Use CTRL+LB to select Points"), _T("Area Computation"));
							return FALSE;
					}
					if (m_ColSel.GetSize() == 0)
					{
						for (int k = 0; k < m_lg.GetCols(); k++)
							m_ColSel.Add(k);
					}
					int COL = m_ColSel[m_ColSel.GetSize() - 3];
					int r=0, c=0, nr=0;
					m_bLockELEvents = true;
					for (int i = 0; i < m_RowSel.GetSize(); i++)
					{
						for (int j = 0; j < m_ColSel.GetSize(); j++)
						{
							nr = WriteCell( (r = m_RowSel[i]), (c = m_ColSel[j]), m_lg.GetTextMatrix(r, c), m_pDoc->m_EditLock);
						}
					}
					CString str;
					double area = m_geometry.Area(&m_lg, m_RowSel, 11L, 12L);
					str.Format(_T("Area = %12.4f sq. m."), area);// DSTFormat
					nr = WriteCell(nr, COL, str, m_pDoc->m_EditLock);
					str.Format(_T("Area = %12.4f Ha"), area / 10000.0);
					nr = WriteCell(nr, COL, str, m_pDoc->m_EditLock);
					return TRUE;
			}
		   }
	   else
	   {
			CString str;
			double area = m_geometry.Area(&m_lg, FindStartRow(m_lg.GetRow()), m_CurRow, 3L, 4L);
			str.Format(_T("Area = %12.4f sq. m."),area);
			WriteTable(m_lg, m_CurRow, 6L,str, m_pDoc->m_EditLock);
			str.Format(_T("Area = %12.4f Ha"),area / 10000.0);
			WriteTable(m_lg, m_CurRow - 1, 6L,str, m_pDoc->m_EditLock);
			AnnotateParcel(m_CurRow - 2);
			if(!m_bRecompute)
					SetHeaderText();
			return TRUE;
	   }
	   
	    m_bLockELEvents = false;
		return FALSE;

	}

BOOL CListViews::CheckCloseBearing()
{
	long rw = GetBearingRow();

	CString st1, st2, se1, se2, sn1, sn2;

//	st1 = m_lg.GetTextMatrix(rw, 0L);
	if (!IsControl((st1 = m_lg.GetTextMatrix(rw, FROPID/*0L*/))))
		return FALSE;
//	st2 = m_lg.GetTextMatrix(rw, 13L);
	if (!IsControl((st2 = m_lg.GetTextMatrix(rw, TOPID/*13L*/))))
		return FALSE;

	if (st1.IsEmpty() || st2.IsEmpty())
		return FALSE;

	if (GetCoordinates(st1))
	{
		se1 = m_easting;
		sn1 = m_northing;
	}

	if (GetCoordinates(st2))
	{
		se2 = m_easting;
		sn2 = m_northing;
	}
	//double brg =  bfrxy(s2d(se1), s2d(sn1), s2d(se2), s2d(sn2));
	// compute correceted bearing into column 3
	double brg = bfrxy(s2d(se1), s2d(sn1), s2d(se2), s2d(sn2));
	CString an(rtodms(brg));
	m_lg.SetTextMatrix(rw, BEARING/*3L*/, an/*rtodms(bfrxy(s2d(se1), s2d(sn1), s2d(se2), s2d(sn2)))*/);

	return TRUE;


}
void CListViews::BackDistances()
{
	double x1, y1, x2, y2;
	CString ds;
	int i = 0;
	do
	{

		int r0 = GetBearingRow(i);
		int r1 = GetBearingRow(i + 1);
		if (m_lg.GetTextMatrix(r1, 6L).IsEmpty())
		{

			x1 = s2d(m_lg.GetTextMatrix(r0, COLUMNS::EASTING/*12L*/));
			y1 = s2d(m_lg.GetTextMatrix(r0, COLUMNS::NORTHING/*11L*/));
			x2 = s2d(m_lg.GetTextMatrix(r1, COLUMNS::EASTING/*12L*/));
			y2 = s2d(m_lg.GetTextMatrix(r1, COLUMNS::NORTHING/*11L*/));
			// compute bearing
			//m_lg.SetTextMatrix(r1, 4L, rtodms(bfrxy(x1, y1, x2, y2)));// position point

			ds.Format(_T("%12.4f"), dfrxy(x1, y1, x2, y2)); ds.Trim();
			m_lg.SetTextMatrix(r1, 6L, ds);// put distance
        }

		i++;
	} while (i < m_endIndex);
}

BOOL CListViews::CheckClose()
{

	CString st1;

	long rw = GetBearingRow();
	if (!IsControl((st1 = m_lg.GetTextMatrix(rw, TOPID/*13L*/)))/* || st1.IsEmpty()*/)
		return FALSE;


//	st1 = m_lg.GetTextMatrix(rw, 13L);
//	if (st1.IsEmpty())
//		return FALSE;

	if (GetCoordinates(st1))
	{
		m_lg.SetTextMatrix(rw, NORTHING/*11L*/, m_northing);
		m_lg.SetTextMatrix(rw, EASTING/*12L*/, m_easting);
	}

	return TRUE;

}
long CListViews::GetBearingRow(long index)
{
	return 3 * index + 5;
}
long CListViews::GetBearingRow()
{
	long cr = m_lg.GetRow();//get current row
	if (cr % 3 == 2)
		return cr;
	return cr = cr % 3 == 0 ? 2L + cr : 1L + cr;
}
void CListViews::CorrectDistance()
{//correct distance for errors
	if (!m_Slope && !m_MeanSeaLevel && !m_CombinedCorrection && !m_ZeroToDistance)
		return;
	//	CTravView ts;
	CCorrections cor(m_pDoc->m_CombinedCurvatureFactor);
	float tc = 0.0;
	if (m_Slope)
		tc += float(cor.slope(m_distance, m_slope));
	if (m_MeanSeaLevel)
		tc += float(cor.msl(m_start, m_end));
	if (m_CombinedCorrection)
		tc += float(cor.combinedcurvature(m_distance));
	if (m_ZeroToDistance)
		tc += float(cor.zeroTodistance(m_dzero));

	CString string;
	string.Format(_T("%-7.4f"), tc);//put total corrections on form
	m_lg.SetTextMatrix(m_bearingrow, 5L, string);
	m_distance += tc;
	string.Format(_T("%-11.4f"), m_distance);
	m_lg.SetText(string);

}
void CListViews::RunThrough(int StartIndex, int EndIndex)
{
	if (m_ListType == traversing)
	{// Recomputes traverse 
		long ra, rb;
		CString s, str;

		for (long i = StartIndex; i <= EndIndex; i++)
		{

			ra = GetAngleRow(i);
			rb = GetBearingRow(i);
			m_lg.SetRow(ra); m_lg.SetCol(1L); //goto next angle row
			m_lg.SetRow(rb); m_lg.SetCol(3L);// goto distance column
			m_lg.SetCol(5L);// compute next coordinates
		}

		GetXError();// call as a process
		GetYError();// call as a proces
		for (long r = m_lg.GetRows() - 6; r < m_lg.GetRows(); r++)
			if (m_lg.GetTextMatrix(r, COLUMNS::NORTHING/*11L*/) == " Accuracy : 1")
				return;
		m_endRowOfTraverse = m_lg.GetRows() - 1;
		GettingSpaceForAccuracyComputations = TRUE;
		OnEditAddrow();
		str = _T(" Accuracy : 1");
		m_lg.SetTextMatrix(m_bearingrow, COLUMNS::NORTHING/*11L*/, str);
		str.Format(_T("%10d"), m_LinearError);
		m_lg.SetTextMatrix(m_bearingrow, COLUMNS::EASTING/*12L*/, str);
		//GetCellStates();
	}
	return;

}
BOOL CListViews::CorrectAngle()
{
	if (!m_TmtAngle && !m_ZeroToAngle)
		return false;
	//CListViews ts;
	CCorrections cor(m_pDoc->m_CombinedCurvatureFactor);
	if (m_TmtAngle)
		m_angle += cor.TtAngle(m_start, m_end, m_next);
	if (m_ZeroToAngle)
		m_angle += cor.zeroToangle(m_azero);

	m_lg.SetText(rtodms(m_angle));
	return true;

}
void CListViews::CorrectAzimuth()
{
	if (!m_TmtAzimuth && !m_Convergence)
		return;
	//CListViews ts;
	CCorrections cor(m_pDoc->m_CombinedCurvatureFactor);
	if (m_TmtAzimuth)
		m_azimuth += cor.TtAngle(m_start, m_end, m_next);
	if (m_Convergence)
		m_azimuth += cor.convergence(m_Latitude, m_Longitude);
	CDms az;
	m_lg.SetText(az.rtodms(m_azimuth));

}
long CListViews::GetAngleRow(long index)
{
	return index * 3 + 4;

}
long CListViews::GetAngleRow()
{
	long cr = m_lg.GetRow();//get current row
	if (cr % 3 == 1)
		return cr;
	return cr = cr % 3 == 0 ? cr + 1L : cr - 1L;
}
long CListViews::GetBackbearingRow(long index)
{
	return index * 3 + 3;
}
long CListViews::GetBackbearingRow()
{
	long cr = m_lg.GetRow();//get current row
	if (cr % 3 == 0)
		return cr;
	return cr = cr % 3 == 1 ? cr - 1L : cr - 2L;
}
void CListViews::OnStartingPoint1()
{
	long row = GetBearingRow();
	//	long row = GetBearingRow(Index);
	if (m_NumberOfStations < 3)
	{
		//	m_lg.SetTextMatrix(m_anglerow, 13L, m_OpeningPointOne);
		m_lg.SetTextMatrix(row - 1, 13L, m_OpeningPointOne);
		return;
	}
	m_Oeast1 = GetX(m_OpeningPointOne);
	m_Onorth1 = GetY(m_OpeningPointOne);

	if (!m_OpeningPointTwo.IsEmpty())
	{
		m_openingbearing = bfrxy(m_Oeast1, m_Onorth1, m_Oeast2, m_Onorth2);
		m_lg.SetTextMatrix(row, 3L, rtodms(m_openingbearing));
	}

}
void CListViews::OnStartingPoint2()
{
	long row = GetBearingRow();
	//	long row = GetBearingRow(Index);
	if (m_NumberOfStations < 3)
	{
		m_lg.SetTextMatrix(row, 13L, m_OpeningPointTwo);
		return;
	}
	m_Oeast2 = GetX(m_OpeningPointTwo);
	m_Onorth2 = GetY(m_OpeningPointTwo);
	m_startIndex = GetIndex(m_OpeningPointTwo);

	if (!m_OpeningPointOne.IsEmpty())
	{
		m_openingbearing = bfrxy(m_Oeast1, m_Onorth1, m_Oeast2, m_Onorth2);
		m_lg.SetTextMatrix(row, 3L, rtodms(m_openingbearing));
	}

}
LRESULT CListViews::OnClosingPoint1(WPARAM wParam, LPARAM lParam)
{
	CString prompts;
	m_ClosingPointOne = m_pTravLoop->m_CPOne;
	INPUTMSG inputmsg;
	inputmsg.PMsg = WM_USER_GET_RESPONSE;// prompting window message
	inputmsg.RMsg = IDC_CLOSING_POINT1;// Replying window message
	inputmsg.SendingWnd = NULL;// window sending pMsg
	inputmsg.flag = 0;// flag to interprete message
	prompts.Format(IDS_COORDINATES_OF, m_ClosingPointOne);
	inputmsg.prompt = prompts;
	m_pWnd->SendMessage(WM_USER_GETINPUT, 0, (LPARAM)&inputmsg);
//	GetCellStates();
	m_pDoc->SetModifiedFlag();
	return 0;

}
LRESULT CListViews::OnClosingPoint2(WPARAM wParam, LPARAM lParam)
{
	CString prompts;
	m_ClosingPointTwo = m_pTravLoop->m_CPTwo;
	prompts.Format(IDS_COORDINATES_OF, m_ClosingPointTwo);
	INPUTMSG inputmsg;
	inputmsg.PMsg = WM_USER_GET_RESPONSE;// prompting window message
	inputmsg.RMsg = IDC_CLOSING_POINT2;// Replying window message
	inputmsg.SendingWnd = NULL;// window sending pMsg
	inputmsg.flag = 0;// flag to interprete message
	prompts.Format(IDS_COORDINATES_OF, m_ClosingPointOne);
	inputmsg.prompt = prompts;
	m_pWnd->SendMessage(WM_USER_GETINPUT, 0, (LPARAM)&inputmsg);
	m_pDoc->SetModifiedFlag();
	return 0;
}
BOOL CListViews::CheckOpeningTag()
{
	long row1 = 0, row2 = 0, i;
	double br, x1, y1, x2, y2;
	BOOL f1, f2;
	CString s;
	for (i = 3; i < 6; i++)
	{
		s = m_lg.GetTextMatrix(i, 13L).Right(1);
		f2 = s.FindOneOf(_T("Ii*$"));
		if (f2 != -1)
		{
			m_pListObj->OPTwo = m_OpeningPointTwo = m_lg.GetTextMatrix(i, 13L);
			row2 = i;
			break;
		}
	}

	for (i = 3; i < 6; i++)
	{
		s = m_lg.GetTextMatrix(i, 13L).Right(1);
		f1 = s.FindOneOf(_T("Bb#@"));
		if (f1 != -1)
		{
			m_pListObj->OPOne = m_OpeningPointOne = m_lg.GetTextMatrix(i, 13L);
			row1 = i;
			break;
		}
	}

	if (f1 != -1 && f2 != -1)
	{
		x1 = s2d(m_lg.GetTextMatrix(row1, COLUMNS::EASTING/*12L*/));
		y1 = s2d(m_lg.GetTextMatrix(row1, COLUMNS::NORTHING/*11L*/));
		easting = x2 = s2d(m_lg.GetTextMatrix(row2, COLUMNS::EASTING/*12L*/));
		northing = y2 = s2d(m_lg.GetTextMatrix(row2, COLUMNS::NORTHING/*11L*/));
		br = bfrxy(x1, y1, x2, y2);
		br = br > PI ? br - PI : br + PI;
		m_lg.SetTextMatrix(6L, 1L, rtodms(br));
		m_lg.SetTextMatrix(8L, 0L, m_OpeningPointTwo);

		m_pDoc->SetModifiedFlag();
		return true;
	}
	else
		return false;
	return true;

}
void CListViews::OnProcessTraversesimulation()
{
	m_TraverseSimulation = !m_TraverseSimulation;
	if (m_TraverseSimulation)
	{
		CTravSimulation ts;
		if (ts.DoModal() == IDOK)
		{
			m_yerror = ts.m_yeps;
			m_xerror = ts.m_xeps;
			m_AzimuthErrorPS = ts.m_aeps;
		}

	}
}
void CListViews::OnUpdateProcessTraversesimulation(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_TraverseSimulation);
	// TODO: Add your command update UI handler code here
}
BOOL CListViews::LoopEnd(long StartRow, long row)
{
	CString s1 = m_lg.GetTextMatrix(StartRow, 0);
	CString s2 = m_lg.GetTextMatrix(row, 0);
	s1.TrimLeft();
	s2.TrimLeft();

	return (s1 == s2);

}
BOOL CListViews::CheckForRay(long RayCol)
{
	CString ss, str = m_lg.GetTextMatrix(GetBearingRow(), RayCol);
	str.MakeUpper();
	m_Ray.MakeUpper();
	if (str.Find(m_Ray) == -1)
	{
		m_lRayRow = m_CurrentRow;
		return FALSE;// current point not ray, return its index
	}

	int nToStn = 0,  ray = str.Replace(m_Ray, _T(""));
	CStringArray sp;
		int curPos = 0;
		m_rayStations.RemoveAll();
		CString s = str.Tokenize(_T(" "), curPos);// get ray point in m_rayStations[0]
		while ( !s.IsEmpty())
		{   
			m_rayStations.Add(s);
			s = str.Tokenize(_T(" "), curPos); // get base point in m_rayStations[1]
		}

	CString es, ys;
	double e1 = 0, y1=0, e2=0, y2=0;
	int nrun = 0;
	for (long i = m_lg.GetRow() - 3; i != 0; i--)
	{
		ss = m_lg.GetTextMatrix(i, TOPID/*13L*/);
		if (ss.Find(m_rayStations[0]) != -1)// get raystation coordinates
		{

			es = m_lg.GetTextMatrix(i, EASTING/*12L*/);
			ys = m_lg.GetTextMatrix(i, NORTHING/*11L*/);
			e1 = _wtof(es);
			y1 = _wtof(ys);
			nrun = 1;
			m_lRayRow = i;

		}
		if (ss.Find(m_rayStations[1]) != -1)// get raystation coordinates
		{

			es = m_lg.GetTextMatrix(i, EASTING/*12L*/);
			ys = m_lg.GetTextMatrix(i, NORTHING/*11L*/);
			e2 = _wtof(es);
			y2 = _wtof(ys);
			nrun = 2;
			m_lRayRow = i;
			rawxyrow = m_lRayRow - 2;
		}
		
		if (nrun == 2)
		{
			m_lg.SetTextMatrix(m_backbearingrow, ANGLES/*1L*/, rtodms(bfrxy(e2, y2, e1, y1)));
			break;
		}
	}

	return TRUE;// not likely

}
int CListViews::TravIndexes(int index, int& iStartIndex, int& iEndIndex, BOOL IsBearing)
{
	// method to get traverse index of bearing closure or coordinates closure
	// bearing is closed when:
	//1.  if ststion pID and next station pID are control points, 
	//2.  if bearing is prefixed or surfixed with Azm, bearing is closed
	// Coordinates are closed when:
	// the fore point is a control or
	// when pID is prefied or surfied with double **

	int LastIndex = iEndIndex;
	CString pID;
	long nRow = GetBearingRow(index);
	if (IsBearing)
	{
		if ( !(pID = m_lg.GetTextMatrix(nRow, FROPID/*0L*/)).IsEmpty() && IsControl(pID))
		{
			if (!(pID = m_lg.GetTextMatrix(nRow, TOPID/*13L*/)).IsEmpty() && IsControl(pID))
			{
				iStartIndex = iEndIndex;
				iEndIndex = index;// GetIndex(pID, nRow);
				return LastIndex;
			}

		}

		if ( (!(pID = m_lg.GetTextMatrix(nRow, BEARING/*3L*/)).IsEmpty()) &&	(pID.MakeLower()).Find(_T("asm")) == 0)
		{
			iStartIndex = iEndIndex;
			iEndIndex = GetIndex(m_lg.GetTextMatrix(nRow, FROPID/*0L*/));
			return LastIndex;

		}
	}
	else
	{
		if (!(pID = m_lg.GetTextMatrix(nRow, TOPID/*13L*/)).IsEmpty() && IsControl(pID))
		{
			iStartIndex = iEndIndex;
			iEndIndex = index;// GetIndex(pID, nRow);
			return LastIndex;

		}

		if (!(pID = m_lg.GetTextMatrix(nRow, TOPID/*13L*/)).IsEmpty() && pID.Find(_T("**")) == 0)
		{
			iStartIndex = iEndIndex;
			iEndIndex = index;// GetIndex(m_lg.GetTextMatrix(nRow, FROPID/*0L*/), nRow);
			return LastIndex;

		}
	}
	return LastIndex;
}

BOOL CListViews::IsControl(CString str)
{
	CString pID;
	for (int i = 3; i <= 5; i++)
		if (m_lg.GetTextMatrix(i, TOPID/*13L*/).CompareNoCase(str) == 0)
			return TRUE;

	if (!str.IsEmpty() && str.Find(_T("**")) == 0)
		return TRUE;

		return FALSE;
}

long CListViews::CheckForBack(int RayCol)
{
	for (int i = 3; i <= 5; i++)
	{
		if(m_lg.GetTextMatrix(i, TOPID/*13L*/).FindOneOf(_T("*$@")) >=0 )
			return i;
	}
	return 5;
}

void CListViews::AdjustPoint(long StartRow, long EndRow)
{
	m_bLockELEvents = true;// lock EnterCell or LeaveCell Events
	CString str;
	double d, x1, y1, x, y, td = 0.0;
	int j, i, nPoints = EndRow - StartRow;
	CDms br;
	if(nPoints == 0)
		return;
	for(i = 1; i <= nPoints; i++)
		td += s2d(m_lg.GetTextMatrix(StartRow + i, 2L));

	double errory = (s2d(m_northingC) - s2d(m_lg.GetTextMatrix(EndRow, 3L))) / td;
	double errorx = (s2d(m_eastingC) - s2d(m_lg.GetTextMatrix(EndRow, 4L))) / td;
	bool bFinal = true;

	for(i = 1; i <= nPoints; i++)
	{
		d = 0.0;
		for(j = 1; j <= i; j++)
			d+= s2d(m_lg.GetTextMatrix(StartRow + j, 2L));
		x = s2d(m_lg.GetTextMatrix(StartRow + i, 4L));
		y = s2d(m_lg.GetTextMatrix(StartRow + i, 3L));
		x += errorx * d;
		y += errory * d;
		str.Format(_T("%-12.4f"), x);
		WriteTable(m_lg, StartRow + i, 4L, str, m_pDoc->m_EditLock, bFinal);
		str.Format(_T("%-12.4f"), y);
		WriteTable(m_lg, StartRow + i, 3L, str, m_pDoc->m_EditLock, bFinal);

		x1 = s2d(m_lg.GetTextMatrix(StartRow + i - 1, 4L));
		y1 = s2d(m_lg.GetTextMatrix(StartRow + i - 1, 3L));
		x = s2d(m_lg.GetTextMatrix(StartRow + i, 4L));
		y = s2d(m_lg.GetTextMatrix(StartRow + i, 3L));
		d = m_geometry.DistanceFromXY(x1, y1, x, y);
		str.Format(_T("%-12.4f"), d);
		WriteTable(m_lg, StartRow + i, 2L, str, m_pDoc->m_EditLock, bFinal);
		d = m_geometry.BearingFromXY(x1, y1, x, y);
		WriteTable(m_lg, m_CurRow, 1L, br.rtodms(d), m_pDoc->m_EditLock, bFinal);
		m_bLockELEvents = false;
	}
	
}
double CListViews::GetBackbearing()
{
	long ib = m_TravPointIndex - 1; // first
	if (ib >= 0)						// previous bearing
		Getb(ib);				// as m_bearing

	if (m_bearing >= PI)
		return m_bearing - PI;
	else
		return m_bearing + PI;

}
#pragma endregion


#pragma region Editing
void CListViews::OnEditClearlist()
{
	int nObjects = m_pListObj->GridTexts.GetSize();
	if(nObjects)
	{
		for (int n = 0; n < nObjects; n++)
		{
			delete m_pListObj->GridTexts[n];
		}
		m_pListObj->GridTexts.RemoveAll();
	}
	m_pListObj->GridTexts.SetSize(0);
	m_RowCount = 0;
	m_BlockCount = 0;
	m_PlotCount = 0;
	m_CurRow = m_RowCount > 1? m_RowCount - 1 : 1;
	m_nCurrentList = 1;
	SetColumnNumbers();
	InitGrid();	

	
}
void CListViews::OnUpdateEditClearlist(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!m_pDoc->m_EditLock);
	
}
void CListViews::OnAddTravrow()
{
	{

		m_pDoc->m_ListArray[m_nCurrentList - 1]->nPoints = ++m_TravPointIndex;
		m_lg.SetRows(m_lg.GetRows() + 3);
		m_CurrentRow = m_lg.GetRows() - 1;
		//assign rows for next elements
		long pbr = m_bearingrow;
		m_bearingrow = GetBearingRow(m_TravPointIndex);
		m_anglerow = GetAngleRow(m_TravPointIndex);
		m_backbearingrow = GetBackbearingRow(m_TravPointIndex);
		if (GettingSpaceForAccuracyComputations)
		{
			GettingSpaceForAccuracyComputations = FALSE;
			return;
		}
		if ( (m_TravPointIndex == 1) && CheckOpeningTag())
			return;

		m_lg.SetTextMatrix(m_bearingrow, 0L, m_lg.GetTextMatrix(m_bearingrow - 3, 13L));
		m_lg.SetTextMatrix(m_backbearingrow, 1L, rtodms(GetBackbearing()));

		m_lg.SetFillStyle(0);
	}

}

void CListViews::OnEditAddrow()
{
	if (m_lg.GetRow() < m_lg.GetRows() - 1)
		return;// return if not on the last row
	long cr = m_lg.GetRow();
	long inc = 1;// general increament by 1
	switch(m_ListType)
	{
	case traversing:
		OnAddTravrow();
		cr++; inc = 3;
		break;
	case tachyometry:
	case trilateration:
	case alignment:
		if(RowIsEmpty(m_lg.GetRows() - 1))
			return;// do not add if id, northing and eating are empty
	m_TP.AddRow(m_lg, inc);
	}
	m_RowCount=+inc;
	SetBackColors(cr, inc);
}
void CListViews::OnEditInsertrow() 
{
// insert a row at currentrow
	int inc = 1;
	if (m_ListType == traversing)
		inc = 3;
	CString str = _T("");
	for(int i = 0; i < inc; i++)
    	m_TP.AddItemToTable(m_lg, str, m_lg.GetRow());	
}
void CListViews::OnUpdateEditInsertrow(CCmdUI* pCmdUI) 
{
//	pCmdUI->Enable(m_ListType == listing);

}
void CListViews::OnEditNewAlign() 
{
	GetALine(m_BlockCount, m_APoint1, m_APoint2);
	m_BlockCount++;
	m_PlotCount = 0;
	m_getPreviousbrg = true; 
	m_bLineBearingComputed = FALSE;
	m_bLockELEvents = TRUE;
	m_lg.SetCol(1L);
	m_bLockELEvents = FALSE;
	m_lg.SetCol(0L);
}
void CListViews::OnUpdateEditNewAlign(CCmdUI* pCmdUI) 
{
	BOOL f = m_CurRow == m_lg.GetRows() - 1;
	BOOL g = m_ListType == alignment;	
	pCmdUI->Enable(/*f &&*/ g);	
}
void CListViews::OnEditNewlist() 
{
	m_nCurrentList++;// = m_pDoc->m_ListArray.GetSize();
	m_pDoc->m_ListArray.Add(NULL);
	SetValues();
	m_bLockELEvents = TRUE;
	m_lg.SetCol(1L);
	m_bLockELEvents = FALSE;
}
void CListViews::OnUpdateEditNewlist(CCmdUI* pCmdUI) 
{
//pCmdUI->Enable(m_nCurrentList == m_pDoc->m_ListArray.GetSize());	
}
void CListViews::OnEditNextlist() 
{
	UpdateList();
	m_nCurrentList++;
	m_bLineBearingComputed = FALSE;
	SetValues();
}
void CListViews::OnUpdateEditNextlist(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_nCurrentList < m_pDoc->m_ListArray.GetSize());
	
}
void CListViews::OnEditPrevlist() 
{
	UpdateList();
	m_nCurrentList--;

	SetValues();
	//GetCellStates();
	GetALine(m_BlockCount, m_APoint1, m_APoint2);
	
}
void CListViews::OnUpdateEditPrevlist(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_nCurrentList > 1);
	
}
void CListViews::OnEditRemovelist() 
{
	CString str, s;
	s.LoadString(IDS_LISTING0 + int(m_ListType));
	str.Format(IDS_REMOVE_LIST, s);
	if(AfxMessageBox(str, MB_YESNO) == IDYES)
	{
	RemoveListObject();
	if(m_nCurrentList > 1)
		m_nCurrentList--;
	m_pDoc->m_ListArray.RemoveAt(m_nCurrentList);
	m_pDoc->m_ListArray.FreeExtra();
	SetValues();
	//GetCellStates();
	}

}
void CListViews::OnUpdateEditRemovelist(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable( m_nCurrentList <= m_pDoc->m_ListArray.GetSize());
}
void CListViews::OnEditRedrow() 
{
//	if(m_ListType == traversing)
	m_lg.RemoveItem(m_lg.GetRow());
	m_CurRow = m_lg.GetRow();
	m_RowCount--;
	
}
void CListViews::OnUpdateEditRedrow(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_lg.GetRows() > 1);
	
}
void CListViews::OnEditMoverow() 
{
	MoveTableItem(m_lg, m_RowSel);
	m_RowCount = m_lg.GetRows() - 1;
	//GetCellStates();
	m_RowSel.SetSize(0);
	
}
void CListViews::OnUpdateEditMoverow(CCmdUI* pCmdUI) 
{
	BOOL e = m_RowSel.GetSize() > 0;
	BOOL f = m_lg.GetRows() > 1;
	pCmdUI->Enable(e || f);
	
}
void CListViews::OnEditClearloop()
{
/*
	int nObjects = m_pTravObj->GridTexts.GetSize();
	if (nObjects)
	{
		for (int n = 0; n < nObjects; n++)
		{
			delete m_pListObj->GridTexts[n];
		}
		m_pListObj->GridTexts.RemoveAll();
	}
*/
	m_lg.Clear();
//    CListDataObj* dObj;
    m_pDoc->m_ListArray.SetAt(m_nCurrentList--, NULL);
	SetValues();
	InitGrid();
}
void CListViews::OnUpdateEditClearloop(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_nCurrentList > 0 && m_lg.GetRows() > 3);
}
void CListViews::OnEditNewloop()
{
	UpdateList();
	m_nCurrentList++;
//    CListDataObj* dObj;
	m_pDoc->m_ListArray.Add(NULL);
	m_lg.Clear();
	SetValues();
	InitGrid();
}
void CListViews::OnEditNextloop()
{
	UpdateList();
	m_nCurrentList++;
	m_lg.Clear();
	SetValues();
	InitGrid();
}
void CListViews::OnUpdateEditNextloop(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_nCurrentList < m_pDoc->m_ListArray.GetSize());
}
void CListViews::OnEditPreviousloop()
{
	UpdateList();
	m_nCurrentList--;
	m_lg.Clear();
	SetValues();
	InitGrid();
}
void CListViews::OnUpdateEditPreviousloop(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_nCurrentList > 1 && m_nCurrentList >= 2);
}
void CListViews::OnEditFind() 
{
 m_bFindDialogOnly = TRUE;
 m_lpszFindWhat = m_lg.GetText();
 m_lpszReplaceWith = NULL;
 DWORD dwFlags = FR_DOWN;

  if(!m_Find)
   {
	   m_Find = new CFindReplaceDialog;
       m_Find->Create(m_bFindDialogOnly, m_lg.GetText(), m_lpszReplaceWith, dwFlags, this);
   }
   
}
void CListViews::OnUpdateEditFind(CCmdUI* pCmdUI) 
{


}
void CListViews::OnEditFindAndReplace() 
{
 m_bFindDialogOnly = FALSE;
 m_lpszReplaceWith = _T("");
 DWORD dwFlags = FR_DOWN;

  if(!m_FindReplace)
   {
	   m_FindReplace = new CFindReplaceDialog;
       m_FindReplace->Create(m_bFindDialogOnly, m_lg.GetText(), m_lpszReplaceWith, dwFlags, this);
   }

}
void CListViews::OnUpdateEditFindAndReplace(CCmdUI* pCmdUI) 
{

}
LRESULT CListViews::OnFindReplace(WPARAM wParam, LPARAM lParam)
{
	if(m_bFindDialogOnly)
	{
		if(m_Find->IsTerminating())
		{
		//	m_Find->DestroyWindow();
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

	m_bLockELEvents = TRUE;
	FindAndReplace(m_lg, m_bFindDialogOnly ? m_Find : m_FindReplace, m_rowFind, m_bFindDialogOnly);
	m_bLockELEvents = FALSE;
	//if(!m_bFindDialogOnly)
	//	GetCellStates();
	return 0;
}
void CListViews::OnEditCopy()
{
	CopyToClipBoard();
}
void CListViews::OnEditCut()
{
	long iStart;
	long iEnd;

	if (m_selection)
	{
		iStart = m_SelStartRow;
		iEnd = m_SelEndRow;

	}
	else
	{
		iStart = 1;
		iEnd = m_lg.GetRows();
		if (m_RowSel.GetSize() == 2)
		{
			iStart = m_RowSel[0];
			iEnd = m_RowSel[1];
			m_RowSel.SetSize(0);
		}
	}
	CopyToClipBoard();

	//	long r1, r3 = m_lg.GetRow();
	//	long r2, r4 = m_lg.GetRowSel();
	//	r1 = __min(r3, r4);
	//	r2 = __max(r3, r4);
	for (long r = iStart; r <= iEnd; r++)
		m_lg.RemoveItem(r);

}
void CListViews::OnEditPaste()
{
	// Paste Clipboard data, over-riding data with imported data
	PastingFromClipBoard();
}
void CListViews::OnUpdateEditPaste(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_selection);
	// TODO: Add your command update UI handler code here
}
void CListViews::OnUpdateEditCut(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_selection);

}
void CListViews::OnUpdateEditCopy(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}
void CListViews::OnEditInsertdata()
{
	// Insert Clipboard data, making space for imported data
	CopyFromClipBoard();
}
void CListViews::OnUpdateEditInsertdata(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_selection);
}
void CListViews::OnProcessTranslatelist()
{
	CString str = m_lg.GetTextMatrix(m_lg.GetRow(), 0);
	if(str.IsEmpty())
	{
		AfxMessageBox(_T("Select a point having ID, Northing and Easting"));
		return;
	}
	GetCoordinates(str, false);
	CCorDialog cd;
	cd.m_PIDEdit = str;
	cd.m_cvNEdit = m_northing;
	cd.m_cvEEdit = m_easting;
	if(cd.DoModal() == IDOK)
	{
			
		CListDataObj* pListObj;
		CCellState* cs;
		str.Trim();
		int nObj, index, i;
		for(i = 0; i < m_wList.GetSize(); i++)
		{

		pListObj = m_pDoc->m_ListArray[i];// coordinates can only
		nObj = pListObj->GridTexts.GetSize();
		for(index = 0; index < nObj; index+= pListObj->NumberOfColumns)
			{
				cs = pListObj->GridTexts[index + 3];// column 3 (Northing)
				if(!cs->CellText.IsEmpty())
					if(!cs->CellText.CompareNoCase(m_lg.GetTextMatrix(0L, 3L)) == 0)
						cs->CellText = d2s(s2d(cs->CellText) + cd.m_dNEdit);

				cs = pListObj->GridTexts[index + 4];// column 4 (Easting)
				if(!cs->CellText.IsEmpty())
					if(!cs->CellText.CompareNoCase(m_lg.GetTextMatrix(0L, 4L)) == 0)
						cs->CellText = d2s(s2d(cs->CellText) + cd.m_dEEdit);

			}
			m_pDoc->m_ListArray.SetAt(i, pListObj);// return modified object

		}

		SetCellStates();// Write corrected values to table current page
		m_pDoc->SetModifiedFlag();
	}

}
void CListViews::OnUpdateProcessTranslatelist(CCmdUI *pCmdUI)
{
//	pCmdUI->Enable(m_ListType == parcelation || m_ListType == listing);
	// TODO: Add your command update UI handler code here
}
void CListViews::OnBlockplotheaderAdd()
{
	CString s;
	long rs = 1, rw = 1;
// insert a row at 1	
	CString str = _T("");
	m_TP.AddItemToTable(m_lg, str, 1L);	
	m_RowCount++;
	while (rs < m_lg.GetRows() - 1)
	{
		while ((s = m_lg.GetTextMatrix(rs, 0)).IsEmpty() || s != _T("Point Id") )
				rs++;
		{
			rs++;
			CString block = m_lg.GetTextMatrix(rs-7, 6L);block.Trim();
			CString plot = m_lg.GetTextMatrix(rs-6, 6L);plot.Trim();
			CString area = m_lg.GetTextMatrix(rs-3, 6L);plot.Trim();
			CString bp = block +_T(" ")+ plot;
			m_lg.SetTextMatrix(rw, 0L, bp);
			m_lg.SetTextMatrix(rw, 1L, area);
			rw = rs - 2;
		//	m_lg.SetTextMatrix(rs-2, 0L, block);
		//	m_lg.SetTextMatrix(rs-2, 1L, plot);
		}
		rs++;
	}
headeradded = true;
	//GetCellStates();
	// TODO: Add your command handler code here
}
void CListViews::OnBlockplotheaderRemove()
{
	CString s;
	long rs = 1, rw = 1;
	while (rs < m_lg.GetRows() - 1)
	{
		while ((s = m_lg.GetTextMatrix(rs, 0)).IsEmpty() || s == _T("Point Id") )
				rs++;
		{
			rs++;
			m_lg.SetTextMatrix(rw, 0L, _T(""));
			m_lg.SetTextMatrix(rw, 1L, _T(""));
			rw = rs - 3;
		//	m_lg.SetTextMatrix(rs-1, 0L, _T(""));
		//	m_lg.SetTextMatrix(rs-1, 1L, _T(""));
		}
		rs++;
	m_lg.RemoveItem(1L);
	m_RowCount--;
	//GetCellStates();
	}
headeradded = false;
	// TODO: Add your command handler code here
}
void CListViews::OnUpdateBlockplotheaderAdd(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_ListType == parcelation && !headeradded);
	// TODO: Add your command update UI handler code here
}
void CListViews::OnUpdateBlockplotheaderRemove(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_ListType == parcelation && headeradded);
	// TODO: Add your command update UI handler code here
}
#pragma endregion

#pragma region settings menu
void CListViews::OnSettingsListing()
{
	m_NumberOfColumns = 7;
}
void CListViews::OnSettingsPercelation() 
{
	m_NumberOfColumns = 7;

}
void CListViews::OnSettingsTraverse()
{
	m_NumberOfColumns = 14;

}
void CListViews::OnSettingsAlignment()
{
	m_NumberOfColumns = 7;

}
void CListViews::OnSettings3dtachy()
{
	m_NumberOfColumns = 10;
	
}
void CListViews::OnSettingsOgunListing()
{
	m_NumberOfColumns = 11;
}
void CListViews::OnSettingsRegListing()
{
	m_NumberOfColumns = 11;
}
void CListViews::OnSettingsOperationTrilateration() 
{
	m_NumberOfColumns = 10;
	
}
void CListViews::OnSettingsDatainputmodeNormal() 
{
	m_pDoc->m_demPredictive = normal;	
	
}
void CListViews::OnUpdateSettingsDatainputmodeNormal(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_pDoc->m_demPredictive == normal ? 1 : 0);	
	
}
void CListViews::OnSettingsDatainputmodePredictive() 
{
	m_pDoc->m_demPredictive = predictive;	
	
}
void CListViews::OnUpdateSettingsDatainputmodePredictive(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_pDoc->m_demPredictive == predictive ? 1 : 0);	
	
}
void CListViews::OnSettingsProjectionGrid() 
{
	CString s;
	s.LoadString(IDS_GRID_SETTING);
	CPropertySheet pg(s);
	
	CLtmgrids ltm;
	CNtmgrid ntm;
	CUtmzoning utm;

	pg.AddPage(&utm);
	pg.AddPage(&ntm);
	pg.AddPage(&ltm);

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
void CListViews::OnSettingsReferenceellipsoid() 
{
	m_pDoc->OnSettingsReferenceellipsoid();	
}
void CListViews::OnSettingsFontHeading() 
{
	CFontDialog fontdlg;
	fontdlg.m_cf.lpLogFont = &m_pDoc->m_HeaderFont;
	if(fontdlg.DoModal() == IDOK)
	{
		fontdlg.GetCurrentFont(&m_pDoc->m_HeaderFont);
	}	
	
}
void CListViews::OnSettingsFontFormentries() 
{
	CFontDialog fontdlg;
	fontdlg.m_cf.lpLogFont = &m_pDoc->m_ListFont;
	if(fontdlg.DoModal() == IDOK)
	{
		fontdlg.GetCurrentFont(&m_pDoc->m_ListFont);
	}	
	
}
void CListViews::OnSettingsFontAnnotations() 
{
	CFontDialog fontdlg;
	fontdlg.m_cf.lpLogFont = &m_pDoc->m_AnnotFont;
	if(fontdlg.DoModal() == IDOK)
	{
		fontdlg.GetCurrentFont(&m_pDoc->m_AnnotFont);
	}	
	
}
void CListViews::OnSettingsSelectcolumns() 
{
	SelectColumn(m_lg, m_pListObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();
}
void CListViews::OnSettingsDisplaytablecolumn() 
{
	int nCols = m_lg.GetCols();
	m_pDoc->m_CaptionArray.SetSize(nCols);
	for(int i = 0; i < nCols; i++)
		m_pDoc->m_CaptionArray[i] = m_lg.GetTextMatrix(0L, i);


	CTableWidths tcw(m_pDoc->m_CaptionArray, m_pListObj->ColumnWidth, this);

	if(tcw.DoModal() == IDOK)
	{
	m_lg.SetRedraw(1);
	for(int i = 0; i < nCols; i++)
		m_pListObj->ColumnWidth[i] = tcw.m_SldWidths[i];
	TableColumnWidths(m_lg, m_pDoc->m_CaptionArray, m_pListObj->ColumnWidth);
//	SetTableColWidths();
	m_pDoc->SetModifiedFlag();
	}
}
void CListViews::OnUpdateSettingsDisplaytablecolumn(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_ListType == LISTTYPES::traversing);
}
void CListViews::OnSettingsDrawingparameters()
{
	SetAutoCADParams();
	// TODO: Add your command handler code here
}
void CListViews::OnSettingsOutputformats()
{
	SetOutputFormats();
	// TODO: Add your command handler code here
}
void CListViews::OnSettingsConstants() 
{
	CString str, s = _T("");
	str.LoadString(IDS_SET_CONSTANTS);
	CPropertySheet ps(str);
	CTheodolite tl;
	if(m_lg.GetRows() >= 4L)
		s = m_lg.GetTextMatrix(3L, 0);
	else
		s.LoadString(IDS_POINT);
	s.TrimRight();
	
	str.Format(IDS_HEIGHT_OFTHEO, s);
	tl.m_Ht= str;
	tl.m_Ht.TrimLeft();
	str.Format(_T("%f"), m_pDoc->m_HeightOfInstrument);
	tl.m_HofT = str;
	str.Format(_T("%f"),m_pDoc->m_TheodoliteConstantC);
	tl.m_Tcc = str;
	str.TrimLeft();
	str.Format(_T("%f"),m_pDoc->m_TheodoliteConstantK);
	tl.m_Tck = str;
	str.TrimLeft();
	ps.AddPage(&tl);
	if(ps.DoModal() == IDOK)
	{
	m_pDoc->m_TheodoliteConstantC = (float)s2d(tl.m_Tcc);
	m_pDoc->m_TheodoliteConstantK = (float)s2d(tl.m_Tck);
	m_pDoc->m_HeightOfInstrument = (float)s2d(tl.m_Ht);
	m_pDoc->SetModifiedFlag();
	}
	
}
void CListViews::OnUpdateSettingsConstants(CCmdUI* pCmdUI) 
{
	BOOL f1 = m_ListType == tachyometry;
	BOOL f2 = m_ListType == trilateration;
	pCmdUI->Enable(f1 || f2);	
}
void CListViews::OnSettingsSetHeaderString() 
{
	HeaderStrings(m_pDoc->m_HFArray);
}
void CListViews::OnSettingsSetFooterString() 
{
	HeaderStrings(m_pDoc->m_HFArray, 0);
}
void CListViews::OnSettingsPlotNumberSystem()
{
	CNumberSystem ns;
	if(ns.DoModal() == IDOK)
	{
		m_pDoc->m_PlotNotation = NUMTYPES(ns.m_NumberType);
	}

}
void CListViews::OnUpdateSettingsPlotNumberSystem(CCmdUI* pCmdUI)
{
		pCmdUI->Enable(m_ListType == parcelation);

}
void CListViews::OnSettingsDocaccess()
{
	SetDocaccess(m_pApp->m_AllowedUsers, m_pDoc->m_ViewLock, m_pDoc->m_PrintLock, m_pDoc->m_EditLock);
	m_pDoc->SetModifiedFlag();
}
void CListViews::OnUpdateSettingsDocaccess(CCmdUI* pCmdUI)
{
		pCmdUI->Enable(TRUE);

}
void CListViews::OnSettingsBlockNumberSystem()
{
	CNumberSystem ns;
	if (ns.DoModal() == IDOK)
	{
		m_pDoc->m_BlockNotation = NUMTYPES(ns.m_NumberType);
	}
}
void CListViews::OnUpdateSettingsBlockNumberSystem(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_ListType == parcelation);
}
#pragma endregion 

#pragma region HelpCommands
void CListViews::OnHelpListhelp()
{
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s.Append(_T("/afx_listings.htm"));
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC, 0);

}

void CListViews::OnListingHelp()
{
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s.Append(_T("::/afx_listing.htm"));
	::HtmlHelp(NULL, s,	HH_DISPLAY_TOPIC,0);
}
void CListViews::OnHelpKeyboardmap()
{
	m_pWnd->SendMessage(WM_USER_KEYBOARDMAP);

	// TODO: Add your command handler code here
}
#pragma endregion


#pragma region Process
	void CListViews::OnProcessPredictive()
	{
		CMFCRibbonBaseElement* pElement = m_pWnd->m_wndRibbonBar.FindByID(ID_PROCESS_PREDICTIVE);

		if (pElement->GetRuntimeClass() == RUNTIME_CLASS(CMFCRibbonCheckBox))
		{
			CMFCRibbonCheckBox* pCheckBox = DYNAMIC_DOWNCAST(CMFCRibbonCheckBox, m_pWnd->m_wndRibbonBar.FindByID(ID_PROCESS_PREDICTIVE));
			m_pDoc->m_demPredictive = (DATAENTRYMODE)!pCheckBox->IsChecked();
		}
	}
	void CListViews::OnUpdateProcessPredictive(CCmdUI *pCmdUI)
	{
		pCmdUI->SetCheck((BOOL)m_pDoc->m_demPredictive);
		// TODO: Add your command update UI handler code here
	}

    void CListViews::OnToolsCalculator()
    {
	    CString s(m_lg.GetText());

	    Calculator(s, &m_lg);
		m_EditAllowed = !s.IsEmpty();
    }
    void CListViews::OnProcessPlot() 
    {
	    m_bLockELEvents = !m_bLockELEvents;
	    SendToDrawingA(m_lg, m_pWnd->m_DWHandle, this, 2, true);
	    m_bLockELEvents = !m_bLockELEvents;
    }
    void CListViews::OnUpdateProcessPlot(CCmdUI* pCmdUI) 
    {
		pCmdUI->Enable(m_ListType != utmntmgeo);
	}
    void CListViews::OnProcessLineplot()
    {
	    SendToDrawing(m_lg, m_pWnd->m_DWHandle, this, 1);
    }
    void CListViews::OnUpdateProcessLineplot(CCmdUI *pCmdUI)
    {
	    // TODO: Add your command update UI handler code here
    }
    void CListViews::OnProcessPointplot()
    {
	    SendToDrawing(m_lg, m_pWnd->m_DWHandle, this, 0);
	    m_RowSel.SetSize(0);
    }
    void CListViews::OnUpdateProcessPointplot(CCmdUI *pCmdUI)
    {
	    // TODO: Add your command update UI handler code here
    }
    void CListViews::OnProcessPick() 
    {
	    if(!m_FileBlock)
	    {
		    UINT thisOpenFlag = CFile::modeWrite | CFile::shareDenyNone | CFile::typeText;
		    m_FileBlock = GetBlockFileName(thisOpenFlag);
	    }
	    m_pRow = PickPoint(m_FileBlock,m_lg, m_BlockString, 0L, m_pRow);
	
    }
    void CListViews::OnUpdateProcessPick(CCmdUI* pCmdUI) 
    {
	    pCmdUI->Enable(int(m_FileBlock));
    }
    void CListViews::OnProcessUndopick() 
    {
	
    }
    void CListViews::OnProcessRegister() 
    {
	    CString str = _T("");
	    if(!m_RegisterFile)
	    {
		    UINT thisOpenFlag = CFile::modeWrite | CFile::shareDenyNone | CFile::typeText;
		    m_RegisterFile = GetBlockFileName(thisOpenFlag);
	    }
	    m_prRow = AddPointToRegister(m_RegisterFile, m_lg, 0L, m_prRow); 	
    }
    void CListViews::OnUpdateProcessRegister(CCmdUI* pCmdUI) 
    {	
	    pCmdUI->Enable(int(m_RegisterFile));
	
    }
    void CListViews::OnProcessConversionsToutm() 
    {
	    CString str, strCap;
	    CUGNconversions ugnc;
	    double cm, sf, fe, fn;
	    cm = m_pDoc->m_LtmCentralMeridian;
	    sf = m_pDoc->m_LtmScaleFactor;
	    fe = m_pDoc->m_LtmFalseEasting;
	    fn = m_pDoc->m_LtmFalseNorthing;
	    ugnc.SetpConstants(sf, cm, fn, fe);

	    long row = m_lg.GetRow();

	    if(m_pDoc->m_PrimaryGrid == 1)
	    {
	    ugnc.m_UtmEasting = s2d(m_lg.GetTextMatrix(row, 4L));
	    ugnc.m_UtmNorthing = s2d(m_lg.GetTextMatrix(row, 3L));
	    ugnc.UtmToLtm();// convert
	    str.Format(_T("%12.4f %12.4f"),ugnc.m_UtmNorthing, ugnc.m_UtmEasting);
	    strCap = _T("LTM COORDINATES OF ") + m_lg.GetTextMatrix(row, 0L);
	    }
	    else if(m_pDoc->m_PrimaryGrid == 2)
	    {
	    ugnc.m_LtmEasting = s2d(m_lg.GetTextMatrix(row, 4L));
	    ugnc.m_LtmNorthing = s2d(m_lg.GetTextMatrix(row, 3L));
	    ugnc.LtmToUtm();// convert
	    str.Format(_T("%12.4f %12.4f"),ugnc.m_LtmNorthing, ugnc.m_LtmEasting);
	    strCap = _T("UTM COORDINATES OF ") + m_lg.GetTextMatrix(row, 0L);
	    }
	    else if(m_pDoc->m_PrimaryGrid == 3)
	    {
	    str = _T("Your computation is in a local grid system");
	    strCap = _T("CONVERSION NOT POSSIBLE");
	    }

	    MessageBox(str, strCap);
	
    }
    void CListViews::OnProcessComputedistance() 
    {
	    // TODO: Add your command handler code here
	
    }
    void CListViews::OnProcessBoundarylength() 
    {
	    // TODO: Add your command handler code here
	
    }
	int CListViews::WriteCell(long r, long c, CString s, BOOL editlock)
	{
		if (!editlock)
		{
			while (m_lg.GetRows() - 1 < r)
				AddRow();
			m_lg.SetRow(r);
			m_lg.SetCol(c);
			m_lg.SetText(s);
		}
		return r+1;// return next row
	}

	void CListViews::OnProcessArea()
    {
		if (m_ListType == traversing)
		{
			long rw;
			if (m_lg.GetRow() != (rw = m_lg.GetRows() - 1))
			{
				m_lg.SetRow(rw);
				AddRow();
				m_lg.SetRow(m_lg.GetRows() - 1); m_lg.SetCol(0L);
				m_lg.SetText(_T("AREA"));
				if (m_RowSel.GetSize() == 0)
				{
					MessageBox(_T("Selection is empty, Use CTRL+LB to select Points"), _T("Area Computation"), MB_ICONASTERISK || MB_ICONINFORMATION);
					return;
				}

			}
		}
			//ProcesssArea();
		m_ToCalculateArea = !m_ToCalculateArea;
    }
    void CListViews::OnUpdateProcessArea(CCmdUI* pCmdUI) 
    {
		 // pCmdUI->Enable(m_bComputeArea);
	
    }
    void CListViews::Process(LISTTYPES ListType)
    {
	    long col = m_lg.GetCol();
	    long pr = m_CurRow - 1;
	    CString prompts,str, s1 = _T(""), s2 = _T("");
	    BOOL f1 = FALSE, f2 = FALSE;
	    double x1, y1, x2, y2, d, angle;
	    INPUTMSG inputmsg;
	    inputmsg.prompt = "";
	    inputmsg.PMsg = 0;// prompting window message
	    inputmsg.RMsg = 0;// Replying window message
	    inputmsg.SendingWnd = NULL;// window sending pMsg
	    inputmsg.flag = 0;// flag to interprete message

	    switch(m_ListType)
	    {
		    case traversing:
		    {
			    if (m_endRowOfTraverse != -1)
				    return;

			    if (m_TraverseSimulation)
				    Simulate();// simulate traverse data from coordinates
			    else
			    {
				    TravProcess();// prcess coordinates from field data
			    }
			    break;
		    }
		    case registerlisting:
		    {
			    if(m_CurRow == 1)
				    return;
			    str = m_lg.GetTextMatrix(m_CurRow, 3L);
			    if(str.Find('<') != -1)
			    {
				    int curPos= 0;
				    s1= str.Tokenize(_T("<"),curPos);// get distance if
				    if (s1 != _T(""))
				    {
					    s2 = str.Tokenize(_T("<"),curPos); // get bearing
					    m_distance = s2d(s1);
					    CDms br(s2);
					    m_bearing = br.radian;
					    m_easting1 = s2d(m_lg.GetTextMatrix(m_CurRow - 1, 4L));// previous easting
					    m_northing1 = s2d(m_lg.GetTextMatrix(m_CurRow - 1, 3L));// previous northing
					    m_northing2 = m_northing1 + cos(m_bearing)*m_distance;// current northing
					    m_northing.Format(_T("%-12.4f"), m_northing2);
					    WriteTable(m_lg, m_CurRow, 3L, m_northing, m_pDoc->m_EditLock);
					    m_easting2 = m_easting1 + sin(m_bearing) * m_distance;// current easting
					    m_easting.Format(_T("%-12.4f"), m_easting2);
					    WriteTable(m_lg, m_CurRow, 4L, m_easting, m_pDoc->m_EditLock);
				    }
			    };
			    if(!RowIsEmpty(m_CurRow, registerlisting))
					    OnEditAddrow();
		    }
		    break;
		    case listing:
		    {
			    if(m_CurRow == 1)
				    return;

			    switch(col)
			    {
			    case 0:// point id
				    if(m_lg.GetTextMatrix(m_StartRow, 0L) == m_lg.GetTextMatrix(m_CurRow, 0L))
				    {
					    m_StartRow = m_lg.GetRow() + 1;
					    m_ComputeNewBlock = true;
				    }
				    break;
			    case 1:// bearing
			    {
				    m_bLockELEvents = true;
				    if (m_lg.GetTextMatrix(m_CurRow, 1L).IsEmpty())
					    return;
				    CDms br(m_lg.GetTextMatrix(m_CurRow, 1L));
				    WriteTable(m_lg, m_CurRow, 1L, br.m_sResult, m_pDoc->m_EditLock);
			    }
			    case 2:// distance
				    {
				    if(m_lg.GetTextMatrix(m_CurRow, 2L).IsEmpty())
					    return;
				    Coordinating(false);// bearing and distance available, get coordinates
				    m_bLineBearingComputed = true;
				    }
				    m_bLockELEvents = false;
				    break;
			    case 3:
			    case 4:// coordinates available, get bearing and distance
				    {
				    if(!m_bLineBearingComputed)
				    {
					    if (m_CurRow < 2)return;
					    if(m_lg.GetTextMatrix(m_CurRow-1, 3L).IsEmpty() |
					       m_lg.GetTextMatrix(m_CurRow-1, 4L).IsEmpty() |
					       m_lg.GetTextMatrix(m_CurRow, 3L).IsEmpty() |
					       m_lg.GetTextMatrix(m_CurRow, 4L).IsEmpty()
						    )return;

					    x1 = s2d(m_lg.GetTextMatrix(m_CurRow - 1, 4L));
					    y1 = s2d(m_lg.GetTextMatrix(m_CurRow - 1, 3L));
					    x2 = s2d(m_lg.GetTextMatrix(m_CurRow, 4L));
					    y2 = s2d(m_lg.GetTextMatrix(m_CurRow, 3L));
					    m_bLockELEvents = true;
					    d = m_geometry.DistanceFromXY(x1, y1, x2, y2);
					    str.Format(_T("%-12.4f"), d);
					    WriteTable(m_lg, m_CurRow, 2L, str, m_pDoc->m_EditLock);
					    d = m_geometry.BearingFromXY(x1, y1, x2, y2);
					    CDms br(d);
					    WriteTable(m_lg, m_CurRow, 1L, br.m_sResult, m_pDoc->m_EditLock);
					    m_bLockELEvents = false;
				    }
				    }
			    }
		    //	if(m_ComputeNewBlock)
		    //		OnProcessArea();
				    m_ComputeNewBlock = false;

			    if (!m_lg.GetTextMatrix(m_CurRow, 1L).IsEmpty() &&
				    !m_lg.GetTextMatrix(m_CurRow, 2L).IsEmpty() &&
				    !m_lg.GetTextMatrix(m_CurRow, 3L).IsEmpty() &&
				    !m_lg.GetTextMatrix(m_CurRow, 4L).IsEmpty()
				    )OnEditAddrow();

			    break;
		    }
		    case alignment:
		    {
			    switch (col)
			    {
			    case 0:// point id
			    {
				    if (m_lg.GetTextMatrix(m_CurRow, 0L).IsEmpty() || m_APoint2.IsEmpty())
					    break;
				    m_bLineBearingComputed = !(m_lg.GetTextMatrix(m_CurRow, 0L) == m_APoint2);
				    break;
			    }
			    case 1:// bearing
				    break;
			    case 2:// distance
			    {
				    if (m_lg.GetTextMatrix(m_CurRow, 2L).IsEmpty())
					    return;
				    Coordinating();
				    if (m_lg.GetTextMatrix(m_CurRow, 0L).CompareNoCase(m_APoint2) == 0)
				    {
					    m_bLockELEvents = true;
					    m_LoopRowStart = GetALine(m_BlockCount, m_APoint1, m_APoint2);
					    CAlineAdjust al;
					    d = s2d(m_lg.GetTextMatrix(m_LoopRowStart, 2L));
					    d -= SumColumn(m_LoopRowStart + 1, m_lg.GetRow());
					    str.Format(IDS_ALIGN_LINE, m_BlockCount, m_APoint1, m_APoint2);
					    al.m_Misclosure = str;
					    s1.Format(IDS_MISCLOSURE, d);
					    al.m_Misclosure = s1;
					    if (al.DoModal() == IDOK)
					    {
						    if (al.m_Distribute)
							    AdjustPoint(m_LoopRowStart, m_CurRow);
						    else
						    {

							    double distance = s2d(m_lg.GetTextMatrix(m_CurRow, 2L));
							    distance += d;
							    str.Format(_T("%-12.4f"), distance);
							    WriteTable(m_lg, m_CurRow, 2L, str, m_pDoc->m_EditLock);
							    Coordinating();
						    }
						    if (m_bRecompute)
						    {
							    m_bRecompute = FALSE;
							    return;
						    }
					    }
					    if (!m_bRecompute)
					    {
						    OnEditNewAlign();
					    }
					    m_bLineBearingComputed = FALSE;
					    m_dTotal = 0.0;
				    }
				    if (!m_bRecompute)
				    {
					    OnEditAddrow();
					    m_lg.SetCol(0);
					    m_bLockELEvents = false;
				    }
				    break;
			    }
			    case 3:// northing
			    case 4:// easting
			    case 5:// height
				    break;
			    case 6:// comments
				    BOOL f3 = m_lg.GetRows() - 1 == m_lg.GetRow();
				    if (!m_bRecompute && !f3)// to recompute an alignment
				    {						// with new distances
					    s1 = m_APoint1;
					    s2 = m_APoint2;
					    m_CurRow = GetALine(m_BlockCount, m_APoint1, m_APoint2);
					    f1 = s1.CompareNoCase(m_APoint1) != 0;
					    f2 = s2.CompareNoCase(m_APoint2) != 0;
					    if (f1 && f2)
					    {
						    m_bRecompute = TRUE;
						    m_bLineBearingComputed = TRUE;
					    }
				    }
			    }
			    break;
		    }
		    case parcelation:
		    case plottingpage:
		    {
			    switch (col)
			    {
			    case 0:
				    if (m_bLockELEvents)
				    {
					    m_bLockELEvents = false;
					    return;
				    }
				    m_LoopRowStart = FindStartRow(m_CurRow);
				    //find coordinates of entered beacon and a row
				    CopyFromPreviousEntry(m_lg.GetText(), m_CurRow, 3L);
				    if (m_CurRow > m_LoopRowStart)
				    {
					    if (m_lg.GetText().IsEmpty())
						    return;
					    m_easting1 = s2d(m_lg.GetTextMatrix(pr, 4L));
					    m_northing1 = s2d(m_lg.GetTextMatrix(pr, 3L));
					    m_easting2 = s2d(m_lg.GetTextMatrix(m_CurRow, 4L));
					    m_northing2 = s2d(m_lg.GetTextMatrix(m_CurRow, 3L));
					    m_bearing = m_geometry.BearingFromXY(m_easting1, m_northing1, m_easting2, m_northing2);
					    m_distance = m_geometry.DistanceFromXY(m_easting1, m_northing1, m_easting2, m_northing2);
					    CDms br(m_bearing);
					    WriteTable(m_lg, m_CurRow, 1L, br.m_sResult, m_pDoc->m_EditLock);
					    str.Format(_T("%-12.4f"), m_distance);
					    WriteTable(m_lg, m_CurRow, 2L, str, m_pDoc->m_EditLock);
					    if (m_lg.GetText() == m_lg.GetTextMatrix(m_LoopRowStart, 0L))
					    {
						    m_bRecompute = m_CurRow < m_lg.GetRows() - 2;
						    OnProcessArea();
					    }
				    }
				    break;
			    case 3:
			    case 4:
			    {
				    BOOL f3 = m_lg.GetRows() - 1 > m_lg.GetRow();
				    BOOL f4 = m_lg.GetText().IsEmpty();
				    if (!m_bRecompute && !f3 && !f4)
					    m_bRecompute = TRUE;
			    }
			    break;
			    default:
				    break;
			    }
			    break;
		    }
		    case beaconextracts:
			    break;
		    case tachyometry:
		    case trilateration:
		    {
			    BOOL k1, k2, k3,
		    //* 3-D computations
		    //      H0=P1=P7=0.0
			    m_InstrumentHeight = 0;
			    switch(col)
			    {
			    case 0:// point Id
				    break;
			    case 1:// zenith distance
			    case 2:// uml
				    s1 = m_lg.GetTextMatrix(m_CurRow, 1L);
				    s2 = m_lg.GetTextMatrix(m_CurRow, 2L);
				    if(s1.IsEmpty() || s2.IsEmpty())
					    return;
				    if(m_CurRow == 1L)
				    {
				    m_Instrument.zz = 0.0;//m_z1;
				    rsd();
				    m_h1 = m_dref1 = (float)m_distance;
				    m_HeightOfInst1 = m_VerticalHeightDifference;
				    }
				    else if(m_CurRow == 2L)
				    {
				    m_Instrument.zz = 0.0;//m_z2;
				    rsd();
				    m_h2 = m_dref2 = (float)m_distance;
				    m_HeightOfInst2 = m_VerticalHeightDifference;
				    }
				    else if(m_CurRow == 3)
				    {
				    k1 = !m_lg.GetTextMatrix(3L, 6L).IsEmpty();
				    k2 = !m_lg.GetTextMatrix(3L, 7L).IsEmpty();
				    k3 = !m_lg.GetTextMatrix(3L, 8L).IsEmpty();
				    if(k1 && k2 && k3)// known?
				    {
				    m_y0 = s2d(m_lg.GetTextMatrix(3L, 6L));	
				    m_x0 = s2d(m_lg.GetTextMatrix(3L, 7L));
				    m_z0 = s2d(m_lg.GetTextMatrix(3L, 8L));
				    }
				    else// unknown?
				    {
				    m_B = ComputeBaseLine();
		    // solve triangle with sides B,h1,h2
				    Triangle();
				    inputmsg.PMsg = IDC_STARTING_POINT1;// prompting window message
				    inputmsg.RMsg = WM_USER_GET_RESPONSE;// Replying window message
				    inputmsg.SendingWnd = this;// window sending pMsg
				    inputmsg.flag = 0;// flag to interprete message
				    if(m_Reference2.xx == m_Reference1.xx)
				    {
				    prompts.Format(IDS_BASELINE_WE);
				    inputmsg.prompt = prompts;
				    m_pWnd->SendMessage(WM_USER_GETINPUT, 0, (LPARAM)&inputmsg);
				    }
			      else
			      {
				    prompts.Format(IDS_BASELINE_NS);
				    m_pWnd->SendMessage(WM_USER_GETINPUT, 0, (LPARAM)&inputmsg);

			    }
			    }
				    }// unknown m_x0, m_y0, m_z0 computed
			        else
				    {
			    //	break;
			    //	default:
			    // horizontal angle reading	from current row  
				    str = m_lg.GetTextMatrix(m_CurRow, 3L);
				    angle = m_dms.ator(str);
				    angle = angle-m_Angle;// m_Angle from triangle solution
				    if(angle < 0.0)
					    angle+=2*PI;

			    // get upper, middle, lower stadia readings or
			    // slope distance and target height
				    GetUML();// get uml or slope distance and m
				    // compute bearing using gradient
				    angle +=m_G9;
				    do//loop
					    {
					    angle-=2.0*PI;
					    }while(angle > 2.0*PI);
				    WriteTable(m_lg, m_CurRow, 4L, m_dms.rtodms(angle), m_pDoc->m_EditLock);
	
				    m_elevationAngle = m_ZenithAngle - PI/2.0;
			    //    double DL=m_distance;
				    if(m_elevationAngle < 0.0)
					    {
					    m_elevationAngle=-1*m_elevationAngle;
					    Tachy();
					    m_tachyPoint.zz = m_Instrument.zz + m_VerticalHeightDifference-m_Mid;
					    }
					    else
					    {
					    Tachy();
					    m_tachyPoint.zz = m_Instrument.zz-m_VerticalHeightDifference-m_Mid;
					    }

			    // compute coordinate of points
				    m_tachyPoint.xx = m_x0+m_distance * sin(angle);
				    m_tachyPoint.yy = m_y0+m_distance * cos(angle);

				    str.Format(_T("%-12.4f"),m_tachyPoint.yy);
				    WriteTable(m_lg, m_CurRow, 6L, str, m_pDoc->m_EditLock);
				    str.Format(_T("%-12.4f"),m_tachyPoint.xx);
				    WriteTable(m_lg, m_CurRow, 7L, str, m_pDoc->m_EditLock);
				    str.Format(_T("%-12.4f"),m_tachyPoint.zz);
				    WriteTable(m_lg, m_CurRow, 8L, str, m_pDoc->m_EditLock);
				    }
			    }
				break;
		    }
	    }
		GetCellStates();
}

    void CListViews::TravProcess()
    {
	    if (m_lg.GetText() == _T(""))
		    return;
	    long rw = m_lg.GetRow();
	    long col = m_lg.GetCol();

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
		    if (col == 0)
		    {
			    m_ObservingPointId = m_lg.GetText();
		    }
			else if (col == 11L || col == 12L)
				xysuvice1(3L, 4L);
		    return;
	    }
	    case 4: //second row
	    {
		    m_bearingrow = 4;

			if (col == 13)
		    {
				if(m_lg.GetTextMatrix(GetBearingRow(), FROPID/* 0L*/).IsEmpty())
					m_lg.SetTextMatrix(GetBearingRow(), FROPID/* 0L*/, m_lg.GetTextMatrix(GetBearingRow()-1l, TOPID/*13L*/));
			    m_BackPointId = m_lg.GetText();
		    }
			else if (col == 0)
			{
				m_ObservingPointId = m_lg.GetText();

			}
			else if (col == 11L || col == 12L)
			{
			    xysuvice1(3L, 4L);
			}
		    else if (col == 4)
			    m_ObservedDistance = m_lg.GetText();

		    return;
	    }
	    case 5: //third row control/check point
	    {
		    if (col == 13)
		    {
				if(m_lg.GetTextMatrix(GetBearingRow(), COLUMNS::FROPID/*0L*/).IsEmpty())
					m_lg.SetTextMatrix(GetBearingRow(), COLUMNS::FROPID/*0L*/, m_lg.GetTextMatrix(GetBearingRow()-1, COLUMNS::TOPID/* 13L*/));
			    m_ObservedPointId = m_lg.GetText();
		    }
		    else if (col == 0)
		    {
			    m_ObservingPointId = m_lg.GetText();
		    }
		    else if (col == 1)
		    {
			    if (m_lg.GetRow() == GetBearingRow())
			    {
				    m_ObservedBearing = m_lg.GetText();
			    }
		    }
		    else if (col == 11L || col == 12L)
			    xysuvice(4L, 5L);

		    return;
	    }
		default://rows beyond 5
		{
			// traverse computation
			if (col == 13)//column 13 
			{
				m_ObservedPointId = m_lg.GetText();
				if (CheckForRay(0L))
				{
					if (GetCoordinates(m_rayStations[0]))
					{
						m_lg.SetTextMatrix(rw, 11L, m_northing);
						m_lg.SetTextMatrix(rw, 12L, m_easting);
					}

				}
				else
				{
					if (GetCoordinates(m_lg.GetText()))
					{
						m_lg.SetTextMatrix(rw, 11L, m_northing);
						m_lg.SetTextMatrix(rw, 12L, m_easting);
					}

				}
			}
			else if (col == 0)//column 0 From Station
			{
				if (!CheckForRay(0L))
				{
					;
					// move back bearing to position
					//m_lg.SetTextMatrix(m_backbearingrow, 1L, m_lg.GetTextMatrix(m_backbearingrow, 1L));
				}
				m_ObservingPointId = m_lg.GetText();
				if (GetCoordinates(m_lg.GetText()))
				{
					easting = fabs(s2d(m_easting));
					northing = fabs(s2d(m_northing));
				}
			}
			else if (col == 1)//column 1 (bb, an, b)
			{

				if (rw == m_anglerow)
				{
					CString s1, s2, str = m_lg.GetText();
					if (str.Find('-') != -1)
					{
						int curPos = 0;
						s2 = str.Tokenize(_T("-"), curPos);// get fore direction
						s1 = str.Tokenize(_T("-"), curPos); // get back direction
						CDms d1(s1);
						CDms d2(s2);
						d2 -= d1;
						m_lg.SetText(d2.m_sResult);
					}
					m_angle = ator(m_lg.GetText());
					if (!CorrectAngle())
						m_lg.SetText(atodms(m_lg.GetText()));
					long bbr = rw - 1;
					if (CheckForRay())
						bbr = GetBackbearingRow(m_lRayRow);
					// get previous back bearing
					bbearing = ator(m_lg.GetTextMatrix(bbr, 1L));
					m_bearing = bbearing + m_angle;
					if (m_bearing > 2 * PI)
						m_bearing -= /*m_bearing - */2 * PI;
					m_lg.SetTextMatrix(GetBearingRow(), 1L, rtodms(m_bearing));
					index = GetIndex();
					bdsuvice(index);
					if (CheckCloseBearing())
					{
						GetAziError();// call as a process

					}
				}

			}
			else if (col == 3)//column 3 end fixed azimuth with 
			{
				//	GetAziError();// call as a process
				//	index = GetIndex();
				//	bdsuvice(index);//update bearing and distance
			}
			else if (col == 4 || col == 6)//distance column, raw distance
			{
				bdsuvice (m_livingCellRow / 3 - 1);
				if (CheckClose())
				{
					GetXError();
					GetYError();
					BackDistances();
				}
			}
			else if (col == 5)//total distance correction column
			{
				double d, dc;// distance in col 4, correction in col 5
				CString s;
				if (!m_lg.GetTextMatrix(GetBearingRow(), 4L).IsEmpty())
				{
					dc = s2d(m_lg.GetTextMatrix(GetBearingRow(), 5L));
					d = s2d(m_lg.GetTextMatrix(GetBearingRow(), 4L));
					s.Format(_T("%-13.4f"), d + dc);
					m_lg.SetTextMatrix(GetBearingRow(), 6L, s);
				}

			}
				/*
				BOOL cp1, cp2;
				//		double br;
				if (m_lg.GetRows() <= 9)
					CheckOpeningTag();
				else if (m_lg.GetRows() > 9)
					CheckClose();

				cp1 = m_lg.GetTextMatrix(m_bearingrow - 3, 13L).CompareNoCase(m_ClosingPointOne) == 0;
				cp2 = m_lg.GetTextMatrix(m_bearingrow, 13L).CompareNoCase(m_ClosingPointTwo) == 0;
				bool nb = !m_lg.GetTextMatrix(m_bearingrow, 1L).IsEmpty();
				double x1, y1, x2, y2;
				if (nb && cp1 && cp2)
				{
					m_ReCompute = TRUE;
					x1 = s2d(m_lg.GetTextMatrix(m_bearingrow - 3, 12L));
					y1 = s2d(m_lg.GetTextMatrix(m_bearingrow - 3, 11L));
					x2 = s2d(m_lg.GetTextMatrix(m_bearingrow, 12L));
					y2 = s2d(m_lg.GetTextMatrix(m_bearingrow, 11L));
					m_lg.SetTextMatrix(GetBearingRow(), 3L, rtodms(bfrxy(x1, y1, x2, y2)) + m_sFixedAzim);

					m_startIndex = 1;
					m_endIndex = GetIndex(m_ClosingPointOne);
					GetAziError();// call as a process/adjust bearings
	*/

				//return;
		}
		}
		//GetCellStates();
    }

    void CListViews::OnMakeblockfile() 
    {
	    // TODO: Add your command handler code here
	    UINT thisOpenFlag = CFile::modeWrite | CFile::shareDenyNone | CFile::typeText;
	    m_FileBlock = GetBlockFileName(thisOpenFlag);
	
    }
    void CListViews::GetDocExtent(CDC *pDC)
    {
	    TEXTMETRIC tm;
	    pDC->GetTextMetrics(&tm);
	    int charHeight = tm.tmHeight + tm.tmExternalLeading;
	    WIDTH = 80 * tm.tmAveCharWidth;
	    HEIGHT = (1 + m_lg.GetRows()) * charHeight;

    }
    void CListViews::AnnotateParcel(long row)
    {

	    CString strBlock, strPlot;
	    BOOL inc = FALSE;
	    m_LoopRowStart = FindStartRow(m_CurRow);
	    long j = m_LoopRowStart == 1? m_CurRow : m_LoopRowStart - 2;
	    m_sIndex = j  * m_pListObj->NumberOfColumns - 1;

	    if(GetBPNumbers(strBlock, strPlot, m_pListObj, true))
	    {
		    WriteTable(m_lg, row - 1, 6L, strPlot, m_pDoc->m_EditLock);
		    WriteTable(m_lg, row - 2, 6L, strBlock, m_pDoc->m_EditLock);
	    }
    }
    void CListViews::PostProcess(long row)
    {
	    switch(m_ListType)// for necessary adjustment
	    {
	    case listing:
	    break;
	    case alignment:
	    AdjustPoint(m_LoopRowStart, row);
	    break;
	    }

    }
    void CListViews::GetUML()
    {
	    CString s, str;
	    int p;
    // get zenith angle
	    str = m_lg.GetTextMatrix(m_CurRow, 1L);
	    CDms dms;
	    m_ZenithAngle = dms.ator(str);
        if(m_ZenithAngle > PI)
		      m_ZenithAngle = 2.0 * PI - m_ZenithAngle;

    // get stadia values - u, m, l or slope distance and m
	    str = m_lg.GetTextMatrix(m_CurRow, 3L);
	    if(str.IsEmpty())
		    return;
	    switch(m_ListType)
	    {
	    case tachyometry:
	    {
		    str.TrimLeft();
		    for(p = 0; p <= str.GetLength(); p++)
		    {	
			    if(str.GetAt(p) == ' ')
				    break;
		    s+=str.GetAt(p);
		    }
	    m_Upper = (float)s2d(s);
	    s.Empty();

		    for(p = ++p; p <= str.GetLength(); p++)
		    {	
			    if(str.GetAt(p) == ' ')
				    break;
		    s+=str.GetAt(p);
		    }
	    m_Mid = (float)s2d(s);
	    s.Empty();

		    for(p = ++p; p <= str.GetLength(); p++)
		    {	
			    if(str.GetAt(p) == ' ')
				    break;
		    s+=str.GetAt(p);
		    }
	    m_Lower = (float)s2d(s);
        auml();
	    break;
	    }
	    case trilateration:
	    {
		    str.TrimLeft();
		    for(p = 0; p <= str.GetLength(); p++)
		    {	
			    if(str.GetAt(p) == ' ')
				    break;
		    s+=str.GetAt(p);
		    }
	    m_SlopeDistance = (float)s2d(s);
	    s.Empty();

		    for(p = ++p; p <= str.GetLength(); p++)
		    {	
			    if(str.GetAt(p) == ' ')
				    break;
		    s+=str.GetAt(p);
		    }
	    m_Mid = (float)s2d(s);
		    break;

	    }
	    }

    }
    void CListViews::GetCellStates()
    {
		// store table objects into this memory
	    m_bLockELEvents = true;
		long r, c;
	    int rows = m_lg.GetRows(),cols = m_lg.GetCols();
	    m_lg.SetFixedRows(0);
		long CurRow = m_lg.GetRow();
		long CurCol = m_lg.GetCol();
	    RemoveListObject();

	    for(r = 0; r < rows; r++)
	    {
		    for(c = 0; c < cols; c++)
		    {
			    if (m_lg.GetTextMatrix(r, c).IsEmpty())
				    continue;
				m_pCellState = new CCellState();
				m_pCellState->CellBackCol = m_lg.GetCellBackColor();
				m_pCellState->CellForeCol = m_lg.GetCellForeColor();
				m_pCellState->CellRow = r;
				m_pCellState->CellCol = c;
				m_pCellState->CellText = m_lg.GetTextMatrix(r, c);
				m_pListObj->GridTexts.Add(m_pCellState);
		    }
	    }
	    m_lg.SetFixedRows(m_pListObj->HeaderRows);
	    UpdateList();
	    m_lg.SetRow(CurRow);
		m_lg.SetCol(CurCol);
	    m_bLockELEvents = false;

    }

    void CListViews::SetCellStates()
    {
		// Read object from memory into this table
	    m_bLockELEvents = TRUE;
	    m_lg.Clear();
	    m_lg.SetRows(m_pListObj->TotalRows);
	    m_lg.SetCols(m_pListObj->NumberOfColumns);
	    m_lg.SetFixedRows(0);

	    int nObj = m_pListObj->GridTexts.GetSize();
		for (int index = 0; index < nObj; index++)
		{
			if(!WriteTableWO(m_lg, m_pListObj->GridTexts[index], FALSE/*no editlock*/))
				break;
		}
	    m_lg.SetCol(0);
	    m_lg.SetRow(m_pListObj->TotalRows - 1);
		long inc = 1;
		if (m_ListType == LISTTYPES::traversing)
		{
			inc = 3;
			m_TravPointIndex = m_lg.GetRows()  / 3 - 2;// index of last traverse point, first = 0;
		}

		for(long cr = 3; cr < m_lg.GetRows()-1; cr++)
			SetBackColors(cr, inc);
		m_lg.SetFixedRows(inc/*m_pListObj->FixedRows*/);
//		m_lg.SetRows(m_lg.GetRows() - 1);
	    m_bLockELEvents = FALSE;

    }
    int CListViews::GetCoordinates(CString PointID, bool cfsPoint)
    {
	    if(PointID.IsEmpty())
		    return FALSE;
	    BOOL IsOnCurrentRow = m_CurRow == m_lg.GetRow();
	    BOOL IsAlignment = m_ListType == alignment;

	    if(cfsPoint)
	    {
		    BOOL IsSamePoint = PointID.CompareNoCase(m_lg.GetTextMatrix(m_lg.GetRow(), 0L)) == 0;
			    if( IsSamePoint && IsOnCurrentRow && !RowIsEmpty(m_lg.GetRow())/* && IsAlignment */)
			    return 3;
	    }
	    CListDataObj* pListObj;
	    CCellState* cs;
	    PointID.Trim();
	    int nObj, index, i;
	    CStringArray sa;
	    CString s;
	    m_PointArray.SetSize(0);

	    for(i = 0; i < m_pDoc->m_ListArray.GetSize()/*m_wList.GetSize()*/; i++)
	    {

	    pListObj = m_pDoc->m_ListArray[i];// coordinates can only

	    nObj = pListObj->GridTexts.GetSize();
		int iStart = m_ListType != LISTTYPES::traversing ? 3 * pListObj->NumberOfColumns : pListObj->NumberOfColumns;
		
		for(index = iStart; index < nObj; index++)
		    {
			    cs = pListObj->GridTexts[index];
			    cs->CellText.TrimLeft();
			    cs->CellText.TrimRight();

			    if(PointID.CompareNoCase(cs->CellText) == 0)
			    {

				    CPointDataObj* po = new CPointDataObj();

				    cs = pListObj->GridTexts[index + 3];
					if (cs->CellText.IsEmpty())
						continue;
				    m_northing = cs->CellText;
				    cs = pListObj->GridTexts[index + 4];
					if (cs->CellText.IsEmpty())
						continue;
					m_easting = cs->CellText;
				    cs = pListObj->GridTexts[index];

				    po->ListNo = i;
				    po->Data = index;
				    po->PointId = PointID;
				    po->Northing = m_northing;
				    po->Easting = m_easting;
				    po->Height = _T("");
				    if(pListObj->ListType == alignment)
					    po->Location.Format(_T("Point in Alignment Row %d"), cs->CellRow);
				    else if(pListObj->ListType == listing)
					    po->Location.Format(_T("Point in Listing Row %d"), cs->CellRow);

				    m_PointArray.Add(po);
			    }

		    }
	    }

		    if(m_PointArray.GetSize() == 0)
		    {
			    s = _T("Point ") + PointID + _T(" is incorrect or not available, Press Ok to continue");
			    AfxMessageBox(s);
			    return FALSE;
		    }
		    else 
			    if(m_PointArray.GetSize() == 1)
			    return TRUE;
		    else
		    {
			    CXYZCollector xyzs(m_PointArray, 0, this);
			    if(xyzs.DoModal() == IDOK)
			    {
				    m_northing = xyzs.m_Northing;
				    m_easting = xyzs.m_Easting;
				    return TRUE;
				
			    }

		    }
	    return FALSE;

    }
    BOOL CListViews::GetCoordinates(long Index)
    {
	    CString s, se, sn;
	    long j;
	    if (Index < 1)// get control point used
	    {
		    for (j = 3; j <= 5; j++)
		    {
			    s = m_lg.GetTextMatrix(j, 13L);
			    if (s == m_lg.GetTextMatrix(8L, 0L))
				    break;
		    }
		    se = m_lg.GetTextMatrix(j, COLUMNS::EASTING/*12L*/);
		    sn = m_lg.GetTextMatrix(j, COLUMNS::NORTHING/*11L*/);
		    if (se.IsEmpty() || sn.IsEmpty())
			    return FALSE;
		    easting = s2d(se);
		    northing = s2d(sn);
	    }
	    else
	    {
		    se = m_lg.GetTextMatrix(GetBackbearingRow(Index), COLUMNS::EASTING/*12L*/);
		    sn = m_lg.GetTextMatrix(GetBackbearingRow(Index), COLUMNS::NORTHING/*11L*/);
		    if (se.IsEmpty() || sn.IsEmpty())
			    return FALSE;
		    easting = s2d(se);
		    northing = s2d(sn);
	    }
	    return TRUE;

    }
    BOOL CListViews::GetCoordinates(CString str)
    {
	    if (str.IsEmpty())
		    return FALSE;

	    m_northing = m_easting = _T("0");
	    CString st, s;
	    CListDataObj* pTravObj;
	    CCellState* cs;
	    int nObj, index;

	    for (int i = 0; i < m_pDoc->m_ListArray.GetSize() /*m_wList.GetSize()*/; i++/*int i = m_nCurrentList - 1; i >= 0; i--*/)
	    {
		    pTravObj = m_pDoc->m_ListArray[i];
		    nObj = pTravObj->GridTexts.GetSize();
			if(m_ListType == LISTTYPES::traversing )
			{
				index = 3 * pTravObj->NumberOfColumns;
				do
				{
					cs = pTravObj->GridTexts[index];
					st = cs->CellText; st.Trim(); s = st.Right(1);
					if (cs->CellCol == 13L && str == st)
					{
						if (pTravObj->GridTexts[index - 2]->CellText.IsEmpty())// for controls
						{
							index-=3 * pTravObj->NumberOfColumns - 1;
							if (pTravObj->GridTexts[index - 2]->CellText.IsEmpty())// for traverse points
							{
								return FALSE;
							}
						}

						cs = pTravObj->GridTexts[index - 2];
						m_northing = cs->CellText;
						cs = pTravObj->GridTexts[index - 1];
						if (pTravObj->GridTexts[index - 1]->CellText.IsEmpty())
							return FALSE;
						m_easting = cs->CellText;
						return TRUE;
					}
					index += 1;
				} while (index < nObj);

			}
			else
			{
				for (index = 0; index < nObj; index++)
				{
					cs = pTravObj->GridTexts[index];
					st = cs->CellText; st.Trim(); s = st.Right(1);
				//	if (index >= 45 && index < 91)
				//	{
				//		j = s.FindOneOf(_T("IiBb#@$*"));
				//		if (j >= 0)//i-station or b-station tag present
				//			st = st.Left(st.GetLength() - 1);//remove
				//	}
	
			  		if (str == st)
					{
						if (pTravObj->GridTexts[index + 3]->CellText.IsEmpty())
							return FALSE;
						cs = pTravObj->GridTexts[index + 3];
						m_northing = cs->CellText;
						cs = pTravObj->GridTexts[index + 4];
						if (pTravObj->GridTexts[index + 4]->CellText.IsEmpty())
							return FALSE;
						m_easting = cs->CellText;
						return TRUE;
					}
				}

			}

	    }
	    return FALSE;
    }

	BOOL CListViews::GetCoordinatesFT(long index)
	{
		CString se, sn;

		se = m_lg.GetTextMatrix(index, COLUMNS::EASTING/*12L*/);
		sn = m_lg.GetTextMatrix(index, COLUMNS::NORTHING/*11L*/);
//		if (index <= 5)
		{
			if (!se.IsEmpty() || !sn.IsEmpty())
			{
				easting = s2d(se);
				northing = s2d(sn);
				return TRUE;

			}

		}
/*		else
		{
			if (!(se = m_lg.GetTextMatrix(index-2, 12L)).IsEmpty() || !(sn = m_lg.GetTextMatrix(index-2, 11L)).IsEmpty())
			{
				easting = s2d(se);
				northing = s2d(sn);
				return TRUE;

			}

		}
*/
		return FALSE;

	}

    double CListViews::ComputeBaseLine()
    {
	    CString s1, s2;
	    // swapping
	    s1 = m_lg.GetTextMatrix(1L, 6L);//northing and
	    s2 = m_lg.GetTextMatrix(2L, 7L);// easting
	    if(s1.IsEmpty() || s2.IsEmpty())
		    return -1.0;
	    m_Reference1.xx = s2d(m_lg.GetTextMatrix(1L, 4L));
	    m_Reference2.xx = s2d(m_lg.GetTextMatrix(2L, 4L));	
	    m_Reference1.yy = s2d(m_lg.GetTextMatrix(1L, 3L));	
	    m_Reference2.yy = s2d(m_lg.GetTextMatrix(2L, 3L));
	
        if(m_Reference1.xx == m_Reference2.xx)
	    {
	    m_Reference.yy = __min(m_Reference1.yy, m_Reference2.yy);

        if(m_Reference.yy != m_Reference1.yy)
	     {
	      CPoint3d tp = m_Reference2;
	      m_Reference2 = m_Reference1;
          m_Reference1 = tp;
          }
	    }
	    else if(m_Reference.yy == m_Reference1.yy)
	    {
	    m_Reference.xx = __min(m_Reference1.xx, m_Reference2.xx);
        if(m_Reference.xx != m_Reference1.xx)
	    {
	    CPoint3d tp = m_Reference1;
	    m_Reference1 = m_Reference2;
        m_Reference2 = tp;
	    }
	    }
	      WriteTable(m_lg, 1L,0L,m_Reference1.pointId, m_pDoc->m_EditLock);
          WriteTable(m_lg, 2L,0L,m_Reference2.pointId, m_pDoc->m_EditLock);
	      s1.Format(_T("%12.3f"),m_Reference1.yy);
	      WriteTable(m_lg, 1L, 3L,s1, m_pDoc->m_EditLock);
	      s1.Format(_T("%12.3f"),m_Reference1.xx);
          WriteTable(m_lg, 1L, 4L,s1, m_pDoc->m_EditLock);
	      s1.Format(_T("%12.3f"),m_Reference2.yy);
	      WriteTable(m_lg, 2L, 3L,s1, m_pDoc->m_EditLock);
	      s1.Format(_T("%12.3f"),m_Reference2.xx);
	      WriteTable(m_lg, 2L, 4L,s1, m_pDoc->m_EditLock);
	    double m_x1, m_x2, m_y1, m_y2;
	    m_y1 = s2d(m_lg.GetTextMatrix(1L, 6L));	
	    m_y2 = s2d(m_lg.GetTextMatrix(2L, 6L));
	    m_x1 = s2d(m_lg.GetTextMatrix(1L, 7L));
	    m_x2 = s2d(m_lg.GetTextMatrix(2L, 7L));	
	    m_z1 = s2d(m_lg.GetTextMatrix(1L, 8L));	
	    m_z2 = s2d(m_lg.GetTextMatrix(2L, 8L));	

	    return ((m_x2 - m_x1) * (m_x2 - m_x1)+(m_y2-m_y1)*(m_y2-m_y1));
    }
    void CListViews::rsd()
    {
	    CString str;
    // get zenith angle, stadia values and compute distance
	    GetUML();

	    switch(m_ListType)
	    {
	    case tachyometry:
	    {
		    Tachy();
	    }
	    case trilateration:
	    {
        m_elevationAngle = m_ZenithAngle - PI / 2.0;

        if(m_elevationAngle < 0.0)
	      {
	      m_elevationAngle = -1.0 * m_elevationAngle;
          Tachy();
	      }
          else
	      {
          Tachy();
	      }
	    }
	    }
    }
    void CListViews::Tachy()
    {
	    switch(m_ListType)
	    {
	    case tachyometry:
	    {
        float Ic = m_Upper - m_Lower;
	    float K = m_pDoc->m_TheodoliteConstantK;
	    float CK = m_pDoc->m_TheodoliteConstantC;
        m_distance = K * Ic * pow(cos(m_elevationAngle), 2.0) + CK * cos(m_elevationAngle);
	    m_VerticalHeightDifference = float( 0.5 * K * Ic * sin(2.0 * m_elevationAngle) + CK * sin(m_elevationAngle));
	    }
	    break;
	    case trilateration:
		    {
        m_distance = m_SlopeDistance * cos(m_elevationAngle);
        m_VerticalHeightDifference = float(m_SlopeDistance * sin(m_elevationAngle));
		    }
		    break;
	    }
    }
    void CListViews::Triangle()
    {
          double A = (m_B*m_B + m_dref1*m_dref1 - m_dref2*m_dref2) / (2.0*m_dref1*m_B);
          A = PI / 2.0 - atan(A/sqrt(1.0-A*A));
          double AA = (m_B*m_B + m_dref2*m_dref2 - m_dref1*m_dref1) / (2.0*m_dref2*m_B);
          AA = PI/2.0 - atan(AA/sqrt(1.0-AA*AA));
          m_Angle = PI- A - AA;
    }
    float CListViews::auml()
    {
	    float ower = m_Lower;
        float pper = m_Upper;
        float tmid = m_Mid;

        m_Lower = __min(pper,__min(tmid,ower));
        m_Upper = __max(pper,__max(tmid,ower));

        if((ower > m_Lower) && (ower < m_Upper))
		      m_Mid = ower;
        else if((pper > m_Lower) && (pper < m_Upper))
		    m_Mid = pper;
	    else if((tmid > m_Lower) && (tmid < m_Upper))
		    m_Mid = tmid;
   
	    return float((m_Lower + m_Upper)/2.0);
    }
    BOOL CListViews::PreTranslateMessage(MSG* pMsg) 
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

    LPCTSTR CListViews::GetPrompt()
    {
	    //m_ttText.Empty();
	    GetttnPrompt(m_lg, m_ttText, m_ListType);
        return (m_ttText);


    }

	BOOL CListViews::GetttnPrompt(CMSFlexGrid& grid, CString& ttText, LISTTYPES listType)
	{
		ttText.Empty();
		long rw = grid.GetMouseRow();
		long mc = grid.GetMouseCol();
		int TravPointIndex = GetIndex();
		CString CellTextValue(_T(""));

		bool av = true;

		if(listType == LISTTYPES::traversing)
		{
			switch (mc)
			{
				case 0:// From Station A
				case 13:// To Station B
				{
					if (TravPointIndex == 0)
					{
						CString ad, pID;
						if (!grid.GetTextMatrix(rw, mc).IsEmpty())
						{
							pID = grid.GetTextMatrix(rw, mc);// starting row
							ad.Format(_T(" Control Point at row %d:."), rw);
							ttText += rw == 0 ? _T("") : _T(" ") + pID + ad;
						}
						else
						{
							if (mc == 13L)
							{
								CellTextValue = grid.GetTextMatrix(0L, mc).Trim() + _T(" ") + grid.GetTextMatrix(1L, mc).Trim() + _T(" ") +grid.GetTextMatrix(2L, mc).Trim();
								ad.Format(_T(" Control Point at row %d: "), rw);
								ttText.Format(IDS_TRAV_COLUMN0, ad + CellTextValue);
							}
						}
					}
					else/*if (TravPointIndex < 0))*/
					{
						if (!grid.GetTextMatrix(rw, mc).IsEmpty())
						{
							BOOL ttype = m_ListType == LISTTYPES::traversing;
							long inc =  ttype ? 3 : 1;
							CString ad, pID = grid.GetTextMatrix(rw, mc);// starting row
							ad.Format(_T(" at row %d."), rw);
							ttText += rw == 0 ? _T("") : _T(" ") + pID + ad;
							if (mc == 0 && !ttype)
							{
								for (int i = inc; i < grid.GetRows() - 1; i+=inc)
								{
									if (i > grid.GetRows()-1)
										break;
									if (pID.Compare(grid.GetTextMatrix(i, mc)) == 0)
										{
											if (i == rw)
												continue;
											if (av)
											{
												ttText += _T(" Also available at:");
												av = false;
											}
											ad.Format(_T(" row %d"), i);
											ttText = grid.GetTextMatrix(0L, mc).Trim() + _T(":");
											ttText = ttText + ad;
										}

								}
							}
						}

					}
					break;
				}
				case 1://back bearing, observed angle, forward bearing
				{
					CString ad, pID;
					if (TravPointIndex >= 0)
					{
						if (rw == GetBearingRow(TravPointIndex))
						{
							pID = grid.GetTextMatrix(rw, mc).Trim();
							CellTextValue = grid.GetTextMatrix(0L, mc).Trim();// +_T(" ") + grid.GetTextMatrix(1L, mc).Trim() + _T(" ") + grid.GetTextMatrix(2L, mc).Trim();

						}
						else if (rw == GetAngleRow(TravPointIndex))
						{
							pID = grid.GetTextMatrix(rw, mc).Trim();
							CellTextValue = grid.GetTextMatrix(1L, mc).Trim();// +_T(" ") + grid.GetTextMatrix(2L, mc).Trim();

						}
						else if (rw == GetBackbearingRow(TravPointIndex))
						{
							pID = grid.GetTextMatrix(rw, mc).Trim();
							CellTextValue = grid.GetTextMatrix(2L, mc).Trim();

						}

						if (!grid.GetTextMatrix(rw, mc).IsEmpty())
						{
							ttText.Format(_T("Value of %s at row %d: %s."), CellTextValue, rw, pID);
						}
						else
						{
							CString ad;
							//CellTextValue = grid.GetTextMatrix(0L, mc).Trim() + _T(" ") + grid.GetTextMatrix(1L, mc).Trim() + _T(" ") + grid.GetTextMatrix(2L, mc).Trim();
							ad.Format(_T("Value of %s at row %d: NULL. "), CellTextValue, rw);
							ttText.Format(IDS_TRAV_COLUMN1, ad);
						}
					}
					break;
				}
				case 4:// measured length
				{
					CString ad, pID;
					if (m_TravPointIndex >= 0)
					{
						if (rw == GetBearingRow(TravPointIndex))
						{
							pID = grid.GetTextMatrix(2L, mc).Trim();
							if (!grid.GetTextMatrix(rw, mc).IsEmpty())
							{
								CellTextValue = grid.GetTextMatrix(0L, mc).Trim() + _T(" ") + grid.GetTextMatrix(1L, mc).Trim();// +_T(" ") + grid.GetTextMatrix(2L, mc).Trim();
								ttText.Format(_T("Value of %s at row %d: %s."), CellTextValue, rw, pID);
							}
							else
							{
								CString ad;
								CellTextValue = grid.GetTextMatrix(0L, mc).Trim() + _T(" ") + grid.GetTextMatrix(1L, mc).Trim();// +_T(" ") + grid.GetTextMatrix(2L, mc).Trim();
								ad.Format(_T(" Value of %s at row %d: NULL. "), CellTextValue, rw);
								ttText.Format(IDS_TRAV_COLUMN4, ad);
							}

						}
						else
						{
							ttText = _T("");
							//ttText.Format(IDS_TRAV_COLUMN4, ad);

						}

					}
					/*
					if (rw == GetBearingRow(m_TravPointIndex))
					{
						CellTextValue = grid.GetTextMatrix(0L, mc).Trim() + _T(" ") + grid.GetTextMatrix(1L, mc).Trim();
						ttText.Format(IDS_TRAV_COLUMN4, CellTextValue);

					}
					else if (rw == GetAngleRow(m_TravPointIndex))
						CellTextValue = _T("");
					else if (rw == GetBackbearingRow(m_TravPointIndex))
						CellTextValue = _T("");
					*/
					break;
				}
				case 11:// Northing N+ S- in units
				case 12:// Easting E+ W- in m
				{
					CString ad, pID;
					if (m_TravPointIndex >= 0)
					{
						if (rw == GetBearingRow(TravPointIndex))
						{
							if (!grid.GetTextMatrix(rw, mc).IsEmpty())
							{
								pID = grid.GetTextMatrix(rw, mc).Trim();
								CellTextValue = grid.GetTextMatrix(0L, mc).Trim();// +_T(" ") + grid.GetTextMatrix(1L, mc).Trim() + _T(" ") + grid.GetTextMatrix(2L, mc).Trim();
								ttText.Format(_T(" Value of %s at row %d: %s."), CellTextValue, rw, pID);
							}
							else
							{
								CString ad;
								CellTextValue = grid.GetTextMatrix(0L, mc).Trim();// +_T(" ") + grid.GetTextMatrix(1L, mc).Trim() + _T(" ") + grid.GetTextMatrix(2L, mc).Trim();
								ad.Format(_T(" Value of %s at row %d: NULL. "), CellTextValue, rw);
								ttText.Format(IDS_TRAV_COLUMN4, ad);
							}
						}
						else if (rw == GetBackbearingRow(TravPointIndex))
						{
							if (!grid.GetTextMatrix(rw, mc).IsEmpty())
							{
								pID = grid.GetTextMatrix(rw, mc).Trim();
								CellTextValue = grid.GetTextMatrix(0L, mc).Trim();// +_T(" ") + grid.GetTextMatrix(1L, mc).Trim() + _T(" ") + grid.GetTextMatrix(2L, mc).Trim();
								ttText.Format(_T(" Value of %s at row %d: %s."), CellTextValue, rw, pID);
							}
							else
							{
								CString ad;
								CellTextValue = grid.GetTextMatrix(0L, mc).Trim();// +_T(" ") + grid.GetTextMatrix(1L, mc).Trim() + _T(" ") + grid.GetTextMatrix(2L, mc).Trim();
								ad.Format(_T(" Value of %s at row %d: NULL. "), CellTextValue, rw);
								ttText.Format(IDS_TRAV_COLUMN4, ad);
							}

						}
						else if (rw == GetAngleRow(TravPointIndex))
						{
							if (!grid.GetTextMatrix(rw, mc).IsEmpty())
							{
								pID = grid.GetTextMatrix(rw, mc).Trim();
								CellTextValue = grid.GetTextMatrix(0L, mc).Trim();// +_T(" ") + grid.GetTextMatrix(1L, mc).Trim() + _T(" ") + grid.GetTextMatrix(2L, mc).Trim();
								ttText.Format(_T("Value of %s at row %d: %s."), CellTextValue, rw, pID);
							}
							else
							{
								CString ad;
								CellTextValue = grid.GetTextMatrix(0L, mc).Trim();// +_T(" ") + grid.GetTextMatrix(1L, mc).Trim() + _T(" ") + grid.GetTextMatrix(2L, mc).Trim();
								ad.Format(_T(" Value of %s at row %d: NULL. "), CellTextValue, rw);
								ttText.Format(IDS_TRAV_COLUMN4, ad);
							}

						}


					}
					break;
				}
				default:// Computed entities
				{
					if (rw == 0 || rw == 1 || rw == 2)
						return false;

					CString ad, pID = CellTextValue = grid.GetTextMatrix(0L, mc).Trim() + _T(" ") + grid.GetTextMatrix(1L, mc).Trim() + _T(" ") + grid.GetTextMatrix(2L, mc).Trim();
					ad.Format(_T(" at row %d."), rw);
					CellTextValue += rw == 0 ? _T("") : _T(" ") + pID + ad;
					//CellTextValue = _T("Derived item, to be computed");
					break;
				}

			}
		}
		else
		{
			if (!grid.GetTextMatrix(rw, mc).IsEmpty())
			{
				CString ad, pID = grid.GetTextMatrix(rw, mc);// starting row
				ad.Format(_T(" at row %d."), rw);
				ttText += rw == 0 ? _T("") : _T(" ") + pID + ad;
			}
			else
			{
				if (CellTextValue.Compare(_T("Derived item, to be computed")) == 0)
				{
					//CellTextValue = grid.GetTextMatrix(0L, mc).Trim() + _T(" ") + grid.GetTextMatrix(1L, mc).Trim() + _T(" ") + grid.GetTextMatrix(2L, mc).Trim();
					ttText = CellTextValue + _T("a derived quantity, to be computed");
				}
				else
				{
					if (CellTextValue.IsEmpty())
						ttText = _T("");
					else
						ttText.Format(IDS_ENTER_VALUE, CellTextValue);
				}
			}

		}
		return true;
	}

	BOOL CListViews::OnToolTipNotify(UINT id, NMHDR *pTTTStruct, LRESULT *pResult)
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
    void  CListViews::PropertyUpdate()
    {
	    int FirstPropertyIndex = m_pDoc->m_FirstPropertyIndex;
	    CString Name =_T("Coordinate Listing");
	    CString Value =_T("");
 	    CString Desc =_T("");
        CMFCPropertyGridProperty *pSection = CPropertiesViewBar::AddSection(Name);
	    Value =_T("");
	    Desc = _T("Listing type");
	    Value.Format(IDS_CURRENT_LISTING, m_nCurrentList);
	    Name =_T("List Type");
        int index = PROPDATA::Index++;
        if(m_pWnd->m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
            {
                LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
            }
        else
            CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
        theApp.PropertyMap.SetAt(Name, Value);
    
	    Name =_T("Number  Of Block");
	    Desc = _T("Number of Block Computed");
	    Value.Format(_T("%d"), m_BlockCount);
        index = PROPDATA::Index++;
        if(m_pWnd->m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
            {
                LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
            }
        else
            CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
        theApp.PropertyMap.SetAt(Name, Value);

	    Value.Format(_T("%d"), m_PlotCount);
	    Name =_T("Number  Of Plots");
	    Desc = _T("Number of Plots Computed");
        index = PROPDATA::Index++;
        if(m_pWnd->m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
            {
                LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
            }
        else
            CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
        theApp.PropertyMap.SetAt(Name, Value);

	    Name =_T("Input Mode");
	    Value = m_pDoc->m_demPredictive == predictive ? _T("Predictive") : _T("Normal");
	    Desc = _T("Data Input Mode");
        index = PROPDATA::Index++;
        if(m_pWnd->m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
            {
                LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
            }
        else
            CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
        theApp.PropertyMap.SetAt(Name, Value);
        m_pWnd->SendMessage(WM_USER_ADDGROUP_PROPERTIES, 0, (LPARAM)pSection);

    }
    void CListViews::OnViewProperties() 
    {
    //	ViewProperties(3);
    }
    void CListViews::ViewProperties(DWORD aggregate) 
    {
    /*
		    PropertyUpdate();
		    EData* de = new EData();
		    de->DInteger.high = 0;
		    de->DInteger.low = aggregate;
		    de->DInteger.res = 0;
		    COPYDATASTRUCT cds;
		    cds.dwData = (ULONG_PTR)de;
		    cds.cbData = ListPropValues.GetSize() * sizeof(CPropertyValues);
		    cds.lpData = &ListPropValues;
		    LPARAM lParam = (LONG)&cds;
		    WPARAM wParam = (WPARAM)this->m_hWnd;
		    m_pWnd->SendMessage(WM_COPYDATA, wParam, lParam);
		    delete de;
            */
    }

    LRESULT CListViews::OnSetListing(WPARAM wParam, LPARAM lParam)
    {
	    CString string;
	    int iCurrent = int(wParam);
	    if(iCurrent == m_pDoc->m_ListArray.GetSize() + 1)
	    {

		    string.Format(IDS_WANT_NEW);
		    if(AfxMessageBox( string, MB_YESNO ) == IDNO)
			    return 0;
		    m_nCurrentList = --iCurrent;
		    OnEditNewlist();// add object

		    ExtractList();
		    m_pListTabs->SetTitle(m_wList, IDS_LISTING0, IDS_LISTING_NEW);

	    }
	    else
	    {
    //	UpdateList();// previous
	    m_nCurrentList = iCurrent;
	    SetValues();
    //	if(m_ListType == alignment)
    //		GetALine(m_BlockCount, m_APoint1, m_APoint2);
	    }
	    m_lg.SetFocus();
	    return 0;	
    }
    LRESULT CListViews::OnGetCoordinates(WPARAM wParam, LPARAM lParam)
    {
	    UINT nID = UINT(wParam);
	    m_pWnd->SendMessage(WM_USER_RESPONSE, WPARAM(2));
	    switch(nID)
	    {
		    case IDC_CLOSING_POINT1:
		    m_easting1 = s2d( m_pWnd->m_Response[1]);
		    m_northing1 = s2d( m_pWnd->m_Response[0]);
		    break;
		    case IDC_CLOSING_POINT2:
		    m_easting2 = s2d(m_pWnd->m_Response[1]);
		    m_northing2 = s2d(m_pWnd->m_Response[0]);
		    break;
	    }

	    return 0;
    }
    LRESULT CListViews::OnGetResponse(WPARAM wParam, LPARAM lParam)
    {	
	    int nItems;
	    UINT nID = UINT(wParam);
	    CString str;
	    CDms br;
	    int f1 = FALSE, f2 = FALSE;
	    m_pWnd->SendMessage(WM_USER_RESPONSE, WPARAM(2));
	    m_pWnd->SendMessage(WM_USER_MSGINPUT, (WPARAM)WM_USER_RESPONSESIZE);

	    switch(nID)
	    {
	    case IDC_BLOCK_STRING:
		    m_BlockString = m_pWnd->m_Response[0];
	    break;
	    case IDC_COMMON_POINTS:
		    m_pListObj->nCommonPoints = s2i(m_pWnd->m_Response[0]);
		    break;
	    case IDC_ROTATION_ANGLE:
		    {
			    CDms dms(m_pWnd->m_Response[0]);
			    str.Format(_T("%f"), dms.radian);
                m_pListObj->m_Parameters.SetAt(_T("RotationAngle"), str);
                m_pListObj->m_Parameters.SetAt(_T("GridSF"), m_pWnd->m_Response[1]);
	    }
		    break;
	    case IDC_STARTING_POINT1:
		    if(m_ListType == parcelation || m_ListType == plottingpage)
		    {
			    m_lg.SetCol(0);
			    nItems = m_pWnd->m_ResponseSize;
			    for(int i = 0; i < nItems; i++)
			    {
				    m_CurRow = m_lg.GetRow();
				    m_lg.SetTextMatrix(m_CurRow, 0L, m_pWnd->m_Response[i]);// get from list
				    if(i  < nItems - 1)// for calculation
					    m_lg.SetRow(m_CurRow+1);
				    else
					    m_lg.SetCol(1L);

			    }
			    m_lg.SetTopRow(FindStartRow(m_CurRow));
			    m_bLockELEvents = FALSE;
		    }
		    else if(m_ListType == tachyometry || m_ListType == trilateration)
		    {
			    GetStartCoordinates();
		    }
		    else
		    {
    // check for right row
			    CString s = m_lg.GetTextMatrix(m_CurRow, 0L);

		    while(m_lg.GetTextMatrix(m_CurRow, 0L) == m_APoint2)
		    {
			    if(m_APoint2.IsEmpty())
				    break;
			    m_CurRow++;
			    if(m_lg.GetRows() == m_CurRow)
				    m_lg.SetRows(m_CurRow + 1);
			    m_lg.SetRow(m_CurRow);
		    }

		    f1 = GetCoordinates(m_APoint1 = m_pWnd->m_Response[0]);
		    if(f1 == (int)TRUE)
		    {
		    m_easting1 = s2d(m_easting);
		    m_northing1 = s2d(m_northing);
		    WriteTable(m_lg, m_CurRow, 0L, m_APoint1, m_pDoc->m_EditLock);
		    WriteTable(m_lg, m_CurRow, 3L, m_northing, m_pDoc->m_EditLock);
		    WriteTable(m_lg, m_CurRow, 4L, m_easting, m_pDoc->m_EditLock);
		    }
		    else if(f1 == (int)FALSE)
		    {
			    str.Format(IDS_POINT_NOTAVAIL, m_APoint1);
			    AfxMessageBox(str);
			    m_bLineBearingComputed = FALSE;
			    m_pWnd->SendMessage(WM_USER_PURGE);
			    return 0;
		    }

		    f2 = GetCoordinates(m_APoint2 = m_pWnd->m_Response[1]);

		    if(f2 == (int)TRUE)
		    {
		    m_easting2 = s2d(m_easting);
		    m_northing2 = s2d(m_northing);
		    m_eastingC = m_easting;
		    m_northingC = m_northing;
		    }
		    else if(f2 == (int)FALSE)
		    {
			    str.Format(IDS_POINT_NOTAVAIL, m_APoint2);
			    AfxMessageBox(str);
			    m_bLineBearingComputed = FALSE;
			    m_pWnd->SendMessage(WM_USER_MSGINPUT, (WPARAM)WM_USER_PURGE);
			    return 0;
	    }

		    if(f1 == (int)TRUE  && f2 == (int)TRUE)
		    {
		    str.Format(IDS_ALIGN_LINE, m_BlockCount,m_APoint1, m_APoint2);
		    WriteTable(m_lg, m_CurRow, 6L, str, m_pDoc->m_EditLock);
		    m_bearing = m_geometry.BearingFromXY(m_easting1,m_northing1,m_easting2,m_northing2);
		    m_distance = m_geometry.DistanceFromXY(m_easting1,m_northing1,m_easting2,m_northing2);
		    WriteTable(m_lg, m_CurRow, 1L, br.rtodms(m_bearing), m_pDoc->m_EditLock);
		    str.Format(_T("%-12.4f"),m_distance);
		    WriteTable(m_lg, m_CurRow, 2L, str, m_pDoc->m_EditLock);
		    m_bLineBearingComputed = TRUE;
		    OnEditAddrow();
		    m_bLockELEvents = true;
		    m_lg.SetCol(0);
		    m_bLockELEvents = false;
		    }
		    }
	    }

	    return 0;
    }
    LRESULT CListViews::OnTableProcess(WPARAM wParam, LPARAM lParam)
    {
	    UINT nID = UINT(wParam);
	    CString str = _T("");
	    switch(nID)
	    {
	    case 30:// copy to clipboarg
		    break;
	    case 40:// goto row (of lParam)
		    {
		    long row = long(lParam);
		    GotoRow(row);
		    break;
		    }
	    case 50:// delete item (of lParam)
		    {
		    EData *ed = (EData*)lParam;
		    int ln = ed->DInteger.low;// listindex
		    int si = ed->DInteger.high;// startindex (see CellStates functions)
		    DeleteItems(ln, si);
		    delete ed;
		    break;
		    }
	    case 60:// change items in row
		    {
		    CPoint3d *pt3d = (CPoint3d*)lParam;
		    SaveItems(pt3d);
		    break;
		    }
	    }
	    return 0;
    }
    void CListViews::SaveItems(CPoint3d* pt3d )
    {

	    // save entire row of items
	    // row must start at the first column
	    // which is usually the column of PointID
	    CString str;
	    int listNo/* = pt3d->data*/; 
	    if( listNo = pt3d->data >= m_pDoc->m_ListArray.GetSize())
		    return;
	    CListDataObj* pListObj	= m_pDoc->m_ListArray[listNo];
	    CCellState* cs = new CCellState();
	    if( pt3d->index >= pListObj->GridTexts.GetSize())
		    return;// 
	
	    cs = pListObj->GridTexts[pt3d->index];
	    cs->CellText = pt3d->pointId;// to carry text
	    pListObj->GridTexts[pt3d->index] = cs;

	    cs = pListObj->GridTexts[pt3d->index + 3];
	    str.Format(_T("%-12.4f"), pt3d->yy);
	    cs->CellText =str;// to carry text
	    pListObj->GridTexts[pt3d->index+ 3] = cs;

	    cs = pListObj->GridTexts[pt3d->index + 4];
	    str.Format(_T("%-12.4f"), pt3d->xx);
	    cs->CellText =str;// to carry text
	    pListObj->GridTexts[pt3d->index+ 4] = cs;
	
	    m_pDoc->SetModifiedFlag();
    }
    void CListViews::DeleteItems(int listNo, int startindex )
    {

	    // deletes entire row 
	    // row must start at the first column
	    // which is usually the column of PointID
	    if( listNo >= m_pDoc->m_ListArray.GetSize())
		    return;
	    int i = 0;
	    CListDataObj* pListObj	= m_pDoc->m_ListArray[listNo];
	    CCellState* cs;
	    if( startindex < pListObj->GridTexts.GetSize())
		    return;// usually to be sure the header is not deleted by this routine
	    while( i < pListObj->NumberOfColumns)
	    {
		    if((cs = pListObj->GridTexts.GetAt(startindex /*+ i*/)) != NULL)
		    {
			    pListObj->GridTexts.RemoveAt(startindex /*+ i*/);  // Element startindex + i moves up by 1. 
			    delete cs; // Delete the original element at startindex + i.
		    }
		    i++;
	    }
	    m_pDoc->SetModifiedFlag();
    }
    long CListViews::GetALine(int& nBlock, CString& pt1, CString& pt2)
    {
	    if(m_ListType != alignment)
		    return 0;
	    int i,n1, n2;
	    long row = m_CurRow;
	    pt1.Empty();
	    pt2.Empty();
	    CString s;
	    nBlock = 0;
	    for(int j = m_CurRow; j > 0; j--)
	    {
		    s = m_lg.GetTextMatrix(j, 6L);
		    if(s.IsEmpty())
			    continue;
		    s.TrimRight();
		    i = s.Find('-') - 1;
		    n1 = s.Find(':');
		    pt1 = s.Mid(n1+1, i - n1);
		    pt2 = s.Right(s.GetLength() - i - 2);
		    pt1.Trim();
		    pt2.Trim();
		    row = j;
    //previous block number
		    i = s.Find(':');
		    n1 = s.Find('.');
		    n2 = s.Find(')');
		    s = s.Mid(n1+1,n2-n1);
		    s.Trim();
		    nBlock = s2i(s);
		    break;
	    }
	    if(GetCoordinates(m_APoint2))
		    {
		    m_easting2 = s2d(m_easting);
		    m_northing2 = s2d(m_northing);
		    m_eastingC = m_easting;
		    m_northingC = m_northing;
		    }
	    return row;
    }
    void CListViews::Coordinating(bool getrow)
    {
	    CString str;
	    if(getrow)
	    {
		    for(long r = m_lg.GetRow() -1L; str == _T(""); r--)
		    {
		    str = m_lg.GetTextMatrix(r, 1);// find previous bearing
		    }
	    }
	    else
		    str = m_lg.GetTextMatrix(m_CurRow, 1);// find bearing

	    str.Replace(_T(".."), _T("."));
	    CDms br(str);
	    m_bearing = br.radian;
	    double distance = s2d(m_lg.GetTextMatrix(m_lg.GetRow(), 2L));
	    double easting1 = s2d(m_lg.GetTextMatrix(m_lg.GetRow() - 1, 4L));// previoul line
	    double northing1 = s2d(m_lg.GetTextMatrix(m_lg.GetRow() - 1, 3L));// coordinates
	    double northing2 = northing1 + cos(br.radian) * distance;
	    m_northing.Format(_T("%-12.4f"), northing2);
	    WriteTable(m_lg, m_lg.GetRow(), 3L, m_northing, m_pDoc->m_EditLock);
	    double easting2 = easting1 + sin(br.radian) * distance;
	    m_easting.Format(_T("%-12.4f"), easting2);
	    WriteTable(m_lg, m_lg.GetRow(), 4L, m_easting, m_pDoc->m_EditLock);
    }
    /*
    void CListViews::GetXY(CString str, UINT msg, UINT msg2)
    {
	    CString prompts;
	    prompts.Format(IDS_COORDINATES_OF, str);
	    INPUTMSG inputmsg;
	    inputmsg.prompt = prompts;
	    inputmsg.PMsg = msg;// prompting window message
	    inputmsg.RMsg = msg2;// Replying window message
	    inputmsg.SendingWnd = this;// window sending pMsg
	    inputmsg.flag = 0;// flag to interprete message
	    m_pWnd->SendMessage(WM_USER_GETINPUT, 0, (LPARAM)&inputmsg);

    }
    */
    long CListViews::FindStartRow(long sr, long sc)
    {
	    CString str;
	    str.Format(IDS_POINTID_HEADER);
	    long i;
	    if(sr == 0)
		    sr = m_lg.GetRow() < m_lg.GetRows() - 1? m_lg.GetRow() : m_lg.GetRows() - 1;
	    for( i = sr; m_lg.GetTextMatrix(i, sc) != str; i--)
				    ;;
			    i++;
	    return i;

    }
    void CListViews::RemoveListObject()
    {
	    int n;

	    int nObjects = m_pListObj->GridTexts.GetSize();
	    if(nObjects > 0)
	    {
		    for (n = 0; n < nObjects; n++)
		    {
			    delete m_pListObj->GridTexts[n];
		    }
	    m_pListObj->GridTexts.RemoveAll();
	    m_pListObj->GridTexts.SetSize(0);
	    }

    }
    double CListViews::SumColumn(long sr, long er, long col)
    {
	    double sum = 0.0;
	    for(long i = sr; i <= er; i++)
		    sum+=s2d(m_lg.GetTextMatrix(i, col));
	    return sum;

    }
    void CListViews::GetStartCoordinates()
    {
	    CString str;
	    str = m_pWnd->m_Response[0];
	    str.MakeUpper();
        if(str == "E")
	      {
          m_x0=m_x1+m_h1*sin(m_elevationAngle);
          m_y0=m_y1+m_h1*cos(m_elevationAngle);
	      }
          else if(str == "W")
	      {
          m_x0=m_x1-m_h1*sin(m_elevationAngle);
          m_y0=m_y1+m_h1*cos(m_elevationAngle);
	      }

          if(str == "N")
	      {
          if(m_y2 == m_y1)
	      {
          m_x0=m_x1+m_h1*cos(m_elevationAngle);
          m_y0=m_y1+m_h1*sin(m_elevationAngle);
          return;
	      }
	      if(m_y1 < m_y2)
			    {
          m_G=(m_y2-m_y1)/(m_y2-m_y1);
          m_G=atan(m_G);
          m_x0=m_x1+m_h1*cos(m_elevationAngle+m_G);
          m_y0=m_y1+m_h1*sin(m_elevationAngle+m_G);
          return;//GOTO 2660
			    }
	      else
		      m_G=(m_y1-m_y2)/(m_x2-m_x1);
	          m_G=atan(m_G);
          if(m_G <= m_elevationAngle)
	      {
          m_x0=m_x1+m_h1*cos(m_elevationAngle-m_G);
          m_y0=m_y1+m_h1*sin(m_elevationAngle-m_G);
          return;//GOTO 2660
	      }
	      else
	      {
			    m_x0=m_x1+m_h1*cos(m_G-m_elevationAngle);
			    m_y0=m_y1-m_h1*sin(m_G-m_elevationAngle);
          return;//GOTO 2660
	      }
	      }
          else if(str == "S")
	      {
          if(m_y1 == m_y2)
	      {
    //		  goto l160;
          m_x0=m_x1+m_h1*cos(m_elevationAngle);
          m_y0=m_y1-m_h1*sin(m_elevationAngle);
          return;//GOTO 2660
	      }
	      else if(m_y1 < m_y2)
	      {
	    //	  goto l180;
          m_G=(m_x2-m_y1)/(m_x2-m_x1);
          m_G=atan(m_G);
          if(m_G > m_elevationAngle)
	      {
    //		  goto l170;
          m_x0=m_x1+m_h1*cos(m_elevationAngle-m_G);
          m_y0=m_y1+m_h1*sin(m_elevationAngle-m_G);
          return;//GOTO 2660
	      }
	      else
	      {
	      m_x0=m_x1+m_h1*cos(m_elevationAngle-m_G);
          m_y0=m_y1-m_h1*sin(m_elevationAngle-m_G);
          return;//GOTO 2660
	      }
	      }
	      else
	      {
	    //	l180: 
	      m_G=(m_y1-m_y2)/(m_x2-m_x1);
          m_G=atan(m_G);
          m_x0=m_x1+m_h1*cos(m_elevationAngle+m_G);
          m_y0=m_y1-m_h1*sin(m_elevationAngle+m_G);
	      }
          }

	    if(m_InstrumentHeight != 0.0)
	    {
		    m_z0 = m_Instrument.zz - m_pDoc->m_HeightOfInstrument;
		    str.Format(_T("%12.4f"),m_z0);
		    WriteTable(m_lg, 3L, 8L, str, m_pDoc->m_EditLock);
	    }
	    else
	    {
		    m_z0 = s2d(m_lg.GetTextMatrix(3L, 8L));
	        m_Instrument.zz = m_z0 + m_pDoc->m_HeightOfInstrument;
	    }
		    str.Format(_T("%12.4f"),m_x0);
		    WriteTable(m_lg, 3L, 7L, str, m_pDoc->m_EditLock);
		    str.Format(_T("%12.4f"),m_y0);
		    WriteTable(m_lg, 3L, 0L, str, m_pDoc->m_EditLock);
	    if(m_lg.GetTextMatrix(1L,9L) == _T("Reference"))
	    {// point1 as reference for horizotal reading
	    m_x5 = s2d(m_lg.GetTextMatrix(1L, 7L));
	    m_y5 = s2d(m_lg.GetTextMatrix(1L, 6L));
	    str = m_lg.GetTextMatrix(1L, 0L);
	    }
	    else if(m_lg.GetTextMatrix(2L,9L) == _T("Reference"))
	    {// point2 as reference for horizotal reading
	    m_x5 = s2d(m_lg.GetTextMatrix(2L, 7L));
	    m_y5 = s2d(m_lg.GetTextMatrix(2L, 6L));
	    str = m_lg.GetTextMatrix(2L, 0L);
	    }
	    else
	    {// no selection, use point1 as reference for horizotal reading
	    m_x5 = s2d(m_lg.GetTextMatrix(1L, 7L));
	    m_y5 = s2d(m_lg.GetTextMatrix(1L, 6L));
	    str = m_lg.GetTextMatrix(1L, 0L);
	    }
        m_B9=sqrt((m_x5-m_x0)*(m_x5-m_x0)+(m_y5-m_y0)*(m_y5-m_y0));


    // compute bearing for reference from station
          m_G9=atan( (m_x5-m_x0)/(m_y5-m_y0) );
          m_G9=m_dms.sawcb(m_G9,m_y5-m_y0,m_x5-m_x0);

          if(m_pDoc->m_HeightOfInstrument == 0.0)
	      {
		    m_z0 = m_Instrument.zz - m_pDoc->m_HeightOfInstrument;
		    m_x0 = s2d(m_lg.GetTextMatrix(3L, 7L));
		    m_y0 = s2d(m_lg.GetTextMatrix(3L, 6L));
	      }
	      else
	      {
		     m_x0 = s2d(m_lg.GetTextMatrix(3L, 7L));
		     m_y0 = s2d(m_lg.GetTextMatrix(3L, 6L));
		     m_z0 = s2d(m_lg.GetTextMatrix(3L, 8L));
	      }
    }
    void CListViews::ParcelAnnotation(CString &block, CString &plot)
    {
	    CString str, s, s2;
	    s.LoadString(IDS_BLOCK);
	    switch(m_pDoc->m_BlockNotation)
	    {
	    case roman:
	    str.Format(_T("%d"), m_BlockCount);
    //	Arabic2Romans(str, s2);
        block = s + theApp.ArabicToRoman(m_BlockCount);//s2;
		    break;
	    case arabic:
	    str.Format(_T("%d"), m_BlockCount);
	    block = s + str;
		    break;
	    case Sletter:
	    Arabic2Small(m_BlockCount, s2);
	    block = s + s2;
		    break;
	    case Cletter:
    //	Arabic2Capital(m_BlockCount, s2);
        block = s + theApp.IndexToColumn(m_BlockCount);//s2;
		    break;
	    }

	    s.LoadString(IDS_PLOT);
	    switch(m_pDoc->m_PlotNotation)
	    {
	    case roman:
	    str.Format(_T("%d"), m_PlotCount);
	    Arabic2Romans(str, s2);
	    plot = s + theApp.ArabicToRoman(m_PlotCount);//s2;
		    break;
	    case arabic:
	    str.Format(_T("%d"), m_PlotCount);
	    plot = s + str;
		    break;
	    case Sletter:
	    Arabic2Small(m_PlotCount, s2);
	    plot = s + s2;
		    break;
	    case Cletter:
    //	Arabic2Capital(m_PlotCount, s2);
	    plot = s + theApp.IndexToColumn(m_BlockCount);//s2;
		    break;
	    }

    }
    BOOL CListViews::ExtractList()
    {
	    CListDataObj* pListObj;
	    m_wList.SetSize(0);
	    int i;
	    for(i = 0; i < m_pDoc->m_ListArray.GetSize(); i++)
	    {
        if(!(pListObj = m_pDoc->m_ListArray[i]))
		    continue;
	    m_wList.Add(int(pListObj->ListType));
	    }

	    return m_wList.GetSize();
    }
    CString CListViews::GetPlotOwner(CString b, CString p, CListDataObj* pListObj)
    {
	    CString s, strOwner = _T("");
	    if(b.IsEmpty() || p.IsEmpty())
		    return strOwner;

	    CCellState* cs;
	    b.Trim();
    //	b.TrimRight();
	    p.Trim();
    //	p.TrimRight();
	    int nObj, index;
	    nObj = pListObj->GridTexts.GetSize();
	    for(index = m_sIndex; index < nObj; index++)//= pListObj->NumberOfColumns)
		    {
			    cs = pListObj->GridTexts[index];
			    cs->CellText.TrimLeft();
			    cs->CellText.TrimRight();
			    if(cs->CellText.Find(b) == 0)
			    {
			    index+=pListObj->NumberOfColumns*5;
			    cs = pListObj->GridTexts[index];
			    s = cs->CellText;
			    strOwner = s.Right(s.GetLength() - s.Find(_T("=")) - 1);
			    return strOwner;
			    }
		    }
    //	}
	    //}
	    return strOwner;
    }
    CString CListViews::GetPlotArea(CString b, CString p, CString& strBeacon, CListDataObj* pListObj, int& nB)
    {
	    CString sp, sb, s, sc, strArea= _T("-1.0");
	    if(b.IsEmpty() || p.IsEmpty())
		    return strArea ;

	    CCellState* cs;
	    int nObj, index;
	    nObj = pListObj->GridTexts.GetSize();
	    b.Remove(' ');
	    for(index = m_sIndex; index < nObj; index+=pListObj->NumberOfColumns)
		    {
			    cs = pListObj->GridTexts[index];sc = cs->CellText;
			
			    sc.Remove(' ');
			    if(sc.Find(b) == 0)
			    {
				    cs = pListObj->GridTexts[index + 4 * pListObj->NumberOfColumns];
				    s = cs->CellText;
				    strArea = s.Right(s.GetLength() - s.Find(_T("=")) - 1);
				    strArea.TrimLeft();
				    strBeacon = GetBeaconList(index - pListObj->NumberOfColumns + 1, pListObj, nB);
				    m_sIndex = index + (nB+2) * pListObj->NumberOfColumns;
				    return strArea;
			    }
		    }
	    return strArea;
    }
    CString CListViews::GetBeaconList(int index, CListDataObj* pListObj, int& nB)
    {
	    CString strBeacon = _T("");
	    CCellState* cs;
	    int nObj, j;
	    nObj = pListObj->GridTexts.GetSize();
	    nB = 0;
	    for(j = index; j < nObj; j+= pListObj->NumberOfColumns)
	    {
	    cs = pListObj->GridTexts[j];
	    if(cs->CellText.IsEmpty())
		    break;
	    strBeacon+=cs->CellText + _T(" ");
	    nB++;
	    }
	    return strBeacon;
    }
    void CListViews::ModifyBP()
    {

    }
    int CListViews::GetPlotCount(CListDataObj* pListObj)
    {
	    CString plot, s;
	    plot.LoadString(IDS_PLOT);
	    CCellState* cs;
	    int nObj, index, plots = 0;
	    nObj = pListObj->GridTexts.GetSize();
	    plot.Remove(' ');
	    for(index = 2 * pListObj->NumberOfColumns - 1; index < nObj; index++)//=pListObj->NumberOfColumns)
		    {
			    cs = pListObj->GridTexts[index];s = cs->CellText;
			    s.Remove(' ');
			    if(s.Find(plot) == 0)
				    plots++;
	    }
	    return plots;	
    }
    void CListViews::BeaconListing()
    {	
	    if(m_lg.GetRows() > 3 && AfxMessageBox(IDS_REGENERATE, MB_YESNO) == IDNO)
		    return;
	    CListDataObj* pListObj;//temporary listObj
	    CString s, sb, strArea, strBeacon, block , plot = _T(" ");
	    long row = 1;
	    int nB, i, keepb = m_BlockCount, keepp = m_PlotCount ;//save
	    for(i = 0; i < m_pDoc->m_ListArray.GetSize(); i++)
	    {
		    pListObj = m_pDoc->m_ListArray[i];
		    while(pListObj->ListType == parcelation)
		    {
			    //fill table
		    m_sIndex = 2 * pListObj->NumberOfColumns - 1;
		    int n = 0, nRows = GetPlotCount(pListObj) + 1;
		    m_lg.SetRows(nRows);
		    m_LoopRowStart = 0;// disable entry
		    while(n < nRows - 1)
		    {
			    if(GetBPNumbers(block, plot, pListObj))
			    {
			    WriteTable(m_lg, row, 0L, block, m_pDoc->m_EditLock);
			    WriteTable(m_lg, row, 1L, plot, m_pDoc->m_EditLock);
			    strArea = GetPlotArea(block, plot, strBeacon, pListObj, nB);
			    if(strArea != _T("-1.0"))
			    {
			    WriteTable(m_lg, row, 2L, strArea, m_pDoc->m_EditLock);
			    WriteTable(m_lg, row, 3L, GetPlotOwner(block, plot, pListObj), m_pDoc->m_EditLock);
			    WriteTable(m_lg, row, 4L, strBeacon, m_pDoc->m_EditLock);
			    block.Remove(' ');
			    row++;
			    }
			    }
			    n++;
		    }
		    m_PlotCount = n;
		   // GetCellStates();
		   // m_pDoc->SetModifiedFlag();
		    m_BlockCount = keepb;
		    m_PlotCount = keepp;
		    break;
		    }
	    }
    }
    BOOL CListViews::GetBPNumbers(CString& b, CString& p, CListDataObj* pListObj, BOOL inc)
    {
	    CString sp, sb, s, str;
	    CCellState* cs;
	    int nObj, index, Count = 0;
	    BOOL bs, addOne = FALSE, CanReturn = FALSE;
	    nObj = pListObj->GridTexts.GetSize();

	    if(m_LoopRowStart == 1)
	    {
	    m_BlockCount = 1;
	    m_PlotCount = 1;
	    ParcelAnnotation(b, p);
	    return TRUE;
	    }

	    for(index = m_sIndex; index < nObj; index-=pListObj->NumberOfColumns)//)+=
	    {// search for block number
		    cs = pListObj->GridTexts[index];
		    sb.LoadString(IDS_BLOCK);
		    str = cs->CellText;
		    str.Remove(' ');
		    s = str.Right(str.GetLength() - sb.GetLength() + 1); 
		    bs = str.FindOneOf(_T(":"));

		    if(str.FindOneOf(_T(":")) >= 0 && !s.IsEmpty())
		    {
			    switch(m_pDoc->m_BlockNotation)
			    {
			    case roman:
		    //	Count = Romans2Arabic(s);
                Count = theApp.RomanToArabic(s);
			    break;
			    case arabic:
			    Count = s2i(s);
			    break;
			    case Sletter:
			    Count=s.GetAt(s.GetLength() - 1) - 'a' + 1;// a, b, c...
			    break;
			    case Cletter:
			    Count=s.GetAt(s.GetLength() - 1) - 'A' + 1;// A, B, C...
			    break;
			    }
			    m_BlockCount = Count;
			    CanReturn = Count;
		    }// block number found
		    if(!CanReturn)
			    continue;
		    if(index + pListObj->NumberOfColumns < pListObj->GridTexts.GetSize())
		    {// get plot number
		    cs = pListObj->GridTexts[index + pListObj->NumberOfColumns];
		    sp.LoadString(IDS_PLOT);
		    str = cs->CellText;
		    str.Remove(' ');
		    s = str.Right(str.GetLength() - sp.GetLength() + 1); 
		    bs = str.FindOneOf(_T(":"));
		    if(str.FindOneOf(_T(":")) >= 0 && !s.IsEmpty())
		    {
			    switch(m_pDoc->m_PlotNotation)
			    {
			    case roman:
		    //	Count = Romans2Arabic(s);
                    Count = theApp.RomanToArabic(s);
			    break;
			    case arabic:
			    Count = s2i(s);
			    break;
			    case Sletter:
			    Count=s.GetAt(s.GetLength() - 1) - 'a' + 1;// a, b, c...
			    break;
			    case Cletter:
			    Count=s.GetAt(s.GetLength() - 1) - 'A' + 1;// A, B, C...
			    break;
			    }
			    m_PlotCount = Count;
			    CanReturn = Count;
		    }// plot number found
		    }
		    if(CanReturn)
		    {
		    m_PlotCount+=inc;
		    ParcelAnnotation(b, p);
		    return TRUE;
		    }
	    }
		    return FALSE;
    }
    void CListViews::OnAddtoreport()
    {
		CRepDataFormat rdf;
		rdf.DoModal();

		// send tab separated values to report
	    SendToReport(m_lg, m_RowSel, m_ColSel, m_pWnd->m_RHandle, this, rdf.m_nFormat, rdf.m_chkAppenr.GetCheck()== BST_CHECKED);
	    m_RowSel.SetSize(0);
	    m_ColSel.SetSize(0);
    }
    void CListViews::OnUpdateAddtoreport(CCmdUI *pCmdUI)
    {
	    pCmdUI->Enable(m_RowSel.GetSize() > 0 && m_ColSel.GetSize());
	    // TODO: Add your command update UI handler code here
    }
    void CListViews::OnUpdateFilePrint(CCmdUI *pCmdUI)
    {
	    pCmdUI->Enable(m_pApp->m_Legal || m_pDoc->m_PrintLock);
    }
#pragma endregion Process

#pragma region Import and Export
void CListViews::OnProcessGrowexternaltable()
{
	GrowTable(m_pWnd->m_GridFile, m_lg);
	// TODO: Add your command handler code here
}
void CListViews::OnUpdateProcessGrowexternaltable(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_lg.GetRows() > 1);
	// TODO: Add your command update UI handler code here
}
void CListViews::MakeACadDXF()
{
//Use Ctrl Key + leftbutton to pick rows in parcellation
// point may start on a plot/block header and end an empty line
// or another header
// If no point is selected, the entire list is the selection.
// Because the essence of this function is to plot in AutoCAD, we restrict

        long iStart;
        long iEnd;

    if(m_selection)
    {
        iStart = m_SelStartRow;
        iEnd = m_SelEndRow;

    }
    else
    {
        iStart = 1;
        iEnd = m_lg.GetRows();
        if(m_RowSel.GetSize() == 2)
        {
	        iStart = m_RowSel[0];
	        iEnd = m_RowSel[1];
	        m_RowSel.SetSize(0);
        }
		m_selection = iStart >= 0 && iEnd > iStart;
	}
//    CString st =_T("Click Yes to use AutoCad Version 2000 and higher or No for AutoCad R12\n");
//    st.Append(_T("StartRow = "));
//    st.Append(i2s(iStart));
//    st.Append(_T(" EndRow = "));
//    st.Append(i2s(iEnd));
//    bool lib = false;
//    if(MessageBox(st, _T("WRITING AUTOCAD DXF FILE"), MB_YESNO| MB_ICONQUESTION) == IDYES)
//        {
		// TODO: Add your message handler code here and/or call default
    EData *ed = new EData;// = (EData*)lParam;
		ed->DInteger.low = iStart;
		ed->DInteger.high = iEnd;
		ed->DInteger.res = 60;
		COPYDATASTRUCT cds;
		cds.dwData = (ULONG_PTR)ed;
		cds.cbData = sizeof(m_lg);
		cds.lpData = &m_lg;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (WPARAM)this->m_hWnd;

		m_pWnd->SendMessage(WM_COPYDATA, wParam, lParam);
        delete ed;
       //      m_pApp->CreateACADDXF(&m_lg, iStart, iEnd);//WM_USER_AUTOCAD2000
  //     }
  //  else
  //      {
  //             WriteACADDXF(m_lg, iStart, iEnd);
  //   }
}
void CListViews::OnProcessExporttodxf()
{
	// here to parcellation alone
	if (m_ListType != parcelation)return;
	MakeACadDXF();
//CreateACADDXF(m_lg, 0, m_lg.GetRows() - 2);
}
void CListViews::OnProcessWritecsv()
{

	long iStart;
	long iEnd;

	if (m_selection)
	{
		iStart = m_SelStartRow;
		iEnd = m_SelEndRow;

	}
	else
	{
		iStart = 1;
		iEnd = m_lg.GetRows();
		if (m_RowSel.GetSize() == 2)
		{
			iStart = m_RowSel[0];
			iEnd = m_RowSel[1];
			m_RowSel.SetSize(0);
		}
		m_selection = iStart >= 0 && iEnd > iStart;
	}
	WriteCSV(m_lg, iStart, iEnd, m_ColSel, 1);
/*
	// write all table values as csv files
	CString WorkSheet;
	CString fileName = m_pDoc->GetPathName();
	int dotPosition = fileName.ReverseFind('.');
	fileName = fileName.Left(dotPosition);
	// Create a new workbook with 1 worksheet and write into it
	BasicExcel e;
	int nSheet = m_wList.GetCount();
	e.New(nSheet - 1);
	int keepList = m_nCurrentList;
	for (int nl = 0; nl < nSheet; nl++)
	{
		m_nCurrentList = nl;
		SetValues();
		WorkSheet = m_pListObj->ListName;
		e.RenameWorksheet((size_t)nl, WorkSheet);
		BasicExcelWorksheet* sheet = e.GetWorksheet(WorkSheet);
		if (sheet)
		{
			for (size_t r = 0; r < (size_t)m_lg.GetRows(); r++)
				for (size_t c = 0; c < (size_t)m_lg.GetCols(); c++)
				{
					sheet->Cell(r, c)->SetString(m_lg.GetTextMatrix((long)r, (long)c));
				}
			fileName = FILENAME(fileName.GetBuffer(), nl);
			fileName = fileName + _T(".csv");
			e.SaveAs(fileName.GetBuffer());
		}

		fileName.ReleaseBuffer();
	}
	m_nCurrentList = keepList;
	SetValues();
	*/
}
void CListViews::OnUpdateProcessWritecsv(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(m_lg.GetRows() > 2);
}
void CListViews::OnProcessExporttoexcel()
{
	// Export all table data to Excel Table
// Use mouse to select series of rows; or
// Select rows using Ctrl + Left Button, if no row is selected, all rows will be acted upon
// Select columns using Shift + Left Button, if no column is selected, all columns will be acted upon
// If no point is selected, the entire list is the selection.

	if(m_ColSel.GetSize() == 0)
		for(int i = 0; i < m_lg.GetCols(); i++)
			m_ColSel.Add(i);

	ExportTableToExcel(m_ColSel, &m_lg);
	m_ColSel.RemoveAll();
	m_ColSel.SetSize(0);

// TODO: Add your command handler code here
}
void CListViews::OnExportParceltodxf()
{
	// here to parcellation alone
	MakeACadDXF();
}
void CListViews::OnUpdateExportParceltodxf(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_ListType == parcelation);
}
void CListViews::OnExportParceltocsv()
{
	ExportTableToCSV(m_lg, m_ListType == LISTTYPES::traversing);
/*
	// write parcel which is the current list csv file
	CString WorkSheet;
	CString fileName = m_pDoc->GetPathName();
	int dotPosition = fileName.ReverseFind('.');
	fileName = fileName.Left(dotPosition);
	fileName = fileName + _T(".csv");

//	using namespace YExcel;
	// Create a new workbook with 1 worksheet and write into it
	BasicExcel e;
	int nSheet = m_wList.GetCount();
	e.New(nSheet - 1);
	int keepList = m_nCurrentList;

	WorkSheet = m_pListObj->ListName;
	e.RenameWorksheet("Sheet1", WorkSheet);
	BasicExcelWorksheet* sheet = e.GetWorksheet(WorkSheet);
	if (sheet)
	{
		for (size_t r = 0; r < (size_t)m_lg.GetRows(); r++)
			for (size_t c = 0; c < (size_t)m_lg.GetCols(); c++)
			{
				sheet->Cell(r, c)->SetString(m_lg.GetTextMatrix((long)r, (long)c));
			}
	}

	e.SaveAs(fileName.GetBuffer());
	fileName.ReleaseBuffer();
	*/
}
void CListViews::OnUpdateExportParceltocsv(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_nCurrentList == parcelation);
}
void CListViews::OnExportTabletoexcelworkbook()
{
	long iStart;
	long iEnd;

	if (m_selection)
	{
		iStart = m_SelStartRow;
		iEnd = m_SelEndRow;

	}
	else
	{
		iStart = 1;
		iEnd = m_lg.GetRows();
		if (m_RowSel.GetSize() == 2)
		{
			iStart = m_RowSel[0];
			iEnd = m_RowSel[1];
			m_RowSel.SetSize(0);
		}
		m_selection = iStart >= 0 && iEnd > iStart;
	}

	// export all the list to excel workbook, using the list name as 
	// workshhet
	ExportTableToExcel(m_ColSel, &m_lg, iStart, iEnd);
}
void CListViews::OnUpdateExportTabletoexcelworkbook(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_wList.GetCount());
	// TODO: Add your command update UI handler code here
}
void CListViews::OnExportTocsvforshapefileplot()
{
	// TODO: Add your command handler code here
	// write a extended csv file with the coordinates
	// to export to a shapefile processor
	m_bLockELEvents = !m_bLockELEvents;
	switch (m_ListType)// last parameter = false to create a csv intermediate file
	{
	case traversing:
		SendToDrawingT(m_lg, m_pWnd->m_DWHandle, this, 2);
		break;
	case registerlisting:
		SendToDrawingO(m_lg, m_pWnd->m_DWHandle, this, 2);
		break;
	case listing:
		SendToDrawingG(m_lg, m_pWnd->m_DWHandle, this, 1);
		break;
	case alignment:
		SendToDrawingA(m_lg, m_pWnd->m_DWHandle, this, 1);
		break;
	case parcelation:
	case plottingpage:
		SendToDrawing(m_lg, m_pWnd->m_DWHandle, this, 2);
		break;
	case tachyometry:
	case trilateration:
		break;
	}
	m_bLockELEvents = !m_bLockELEvents;
}
void CListViews::OnUpdateExportTocsvforshapefileplot(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_ListType == parcelation);
}

void CListViews::OnImportFromcsv()
{
	// import from a csv data file

	// open a file
	// get file dialog to open the data file
	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_CREATEPROMPT | OFN_NOCHANGEDIR;

	CFileDialog  myFileDlg(TRUE, _T("csv"), _T("xyzOutput.csv"), dwFlags, _T("CSV Files (*.csv)|*.csv|Text Files (*.txt)|*.txt|All Files (*.*)|*.*||"));
	myFileDlg.m_ofn.lpstrTitle = _T("Opening CSV File");
	myFileDlg.DoModal();
	CString myFile = myFileDlg.GetPathName();
	CCSVFile csvfile(myFile, CCSVFile::modeRead);

	CStringArray sArray;
	int r = 0;
	// import all to current table
	if(csvfile.ReadData(sArray))
	{
		if (r == 0)
		{
			for(long c = 0; c < m_lg.GetCols(); c++)
			if (m_lg.GetTextMatrix(0L, c) != sArray[(int)c])
			{
				AfxMessageBox(_T("Header Text Of Import Not Matching, Import terminated"));
				return;
			}
		}
		for (int c = 0; c < m_lg.GetCols(); c++)
			m_lg.SetTextMatrix(r, c, sArray[c]);// write to all col
		sArray.SetSize(0);
		AddRow();
		r++;
	}
	//GetCellStates();
//	SetValues();
}
void CListViews::OnUpdateImportFromcsv(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_lg.GetRows() > 2);
}
void CListViews::OnImportFromexcel()
{
	/*
	CString txtValue, WorkSheet;
	CString fileName = m_pDoc->GetPathName();
	int dotPosition = fileName.Find(".");
	fileName = fileName.Left(dotPosition) + _T(".xls");

	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_CREATEPROMPT | OFN_NOCHANGEDIR;
	CFileDialog  myFileDlg(TRUE, _T("xls"), fileName, dwFlags, _T("Excel Files (*.xls)|*.xls|All Files (*.*)|*.*||"));
	myFileDlg.m_ofn.lpstrTitle = _T("Opening Excel File");

	myFileDlg.DoModal();
	if (myFileDlg.GetFileExt() != _T("xls"))
	{
		AfxMessageBox(_T("File is not an excel document"));
		return;
	}
	CString myFile = myFileDlg.GetPathName();
	m_nCurrentList = 1;
	BasicExcel e;
	e.Load(myFile);
	size_t maxSheets = e.GetTotalWorkSheets();
	for (size_t i = 0; i < maxSheets; i++)
	{
		BasicExcelWorksheet* sheet = e.GetWorksheet(i);
		if (sheet)
		{
			size_t maxRows = sheet->GetTotalRows();
			size_t maxCols = sheet->GetTotalCols();
			if (maxRows == 0 || maxCols == 0)
				continue;
			m_lg.SetFixedRows(0);
			sheet->GetSheetName(WorkSheet.GetBuffer());
			ListName = WorkSheet;
			m_NumberOfColumns = (int)maxCols;
			InitObj((LISTTYPES)NameIndex(WorkSheet));
			for (size_t r = 0; r < maxRows; r++)
			{ 
				m_bLockELEvents = true;
				m_lg.SetRow((long)r);
				for (size_t c = 0; c < maxCols; c++)
				{
					m_lg.SetCol((long)c);
					txtValue = sheet->Cell(r, c)->GetString();
					m_lg.SetText(txtValue);
				}
				AddRow();
			}
			GetCellStates();
		}
		m_nCurrentList++;
	}
	m_nCurrentList = 1;
	*/
//	SetValues();
}
void CListViews::OnUpdateImportFromexcel(CCmdUI *pCmdUI)
{
	
	pCmdUI->Enable(m_lg.GetRows() == 2);
}
void CListViews::CopyToClipBoard()
{

	long iStart;
	long iEnd;

	if (m_selection)
	{
		iStart = m_SelStartRow;
		iEnd = m_SelEndRow;

	}
	else
	{
		iStart = 1;
		iEnd = m_lg.GetRows();
		if (m_RowSel.GetSize() == 2)
		{
			iStart = m_RowSel[0];
			iEnd = m_RowSel[1];
			m_RowSel.SetSize(0);
		}
		m_selection = iStart >= 0 && iEnd > iStart;
	}
	CString str = _T("");
	m_TP.ClipRow(m_lg, str, iStart, iEnd);
	GetClipData(str);
}
void CListViews::CopyFromClipBoard()
{
	long row = m_lg.GetRow();
	long col = 0;
	CString str, rowStr, cellStr;
	int CurPos = 0;
	int iStart = 0;
	PasteFromClipBoard(str);
	str.Replace(_T("\r\n"), _T("\n"));
	rowStr = str.Tokenize(_T("\n"), CurPos);


	while (rowStr != _T(""))
	{
		/*		cellStr = rowStr.Tokenize(_T("|"), iStart);
		while (cellStr != _T(""))
		{
		m_lg.SetTextMatrix(row, col, cellStr);
		cellStr = rowStr.Tokenize(_T("|"), iStart);
		col++;
		}
		*/
		m_TP.AddItemToTable(m_lg, rowStr, row);
		rowStr = str.Tokenize(_T("\n"), CurPos);
		row++;
		if (m_lg.GetRows() < row + 1)
			m_lg.SetRows(row + 1);
		m_lg.SetRow(row);
	}

	//GetCellStates();
}
void CListViews::PastingFromClipBoard()
{
	long row = m_lg.GetRow();
	long col = 0;
	CString str, rowStr, cellStr;
	int CurPos = 0;
	int iStart = 0;
	PasteFromClipBoard(str);
	str.Replace(_T("\r\n"), _T("\n"));
	rowStr = str.Tokenize(_T("\n"), CurPos);


	while (rowStr != _T(""))
	{
		cellStr = rowStr.Tokenize(_T("|"), iStart);
		while (cellStr != _T(""))
		{
		m_lg.SetTextMatrix(row, col, cellStr);
		cellStr = rowStr.Tokenize(_T("|"), iStart);
		col++;
		}
		
		rowStr = str.Tokenize(_T("\n"), CurPos);
		row++;
		if (m_lg.GetRows() < row + 1)
			m_lg.SetRows(row + 1);
		m_lg.SetRow(row);
		col = 0;
	}

	GetCellStates();
}

#pragma endregion
  
#pragma region Transformation
void CListViews::OnEditTranslatecoordinates()
{
         ComputeTableXY();
}
void CListViews::OnUpdateEditTranslatecoordinates(CCmdUI *pCmdUI)
{
         pCmdUI->Enable(
                         !m_pListObj->m_Parameters[_T("NT")].IsEmpty() && 
                         m_pListObj->m_Parameters[_T("NT")] != _T("0") &&
                         !m_pListObj->m_Parameters[_T("ET")].IsEmpty() && 
                         m_pListObj->m_Parameters[_T("ET")] != _T("0") &&
                         !m_pListObj->m_Parameters[_T("K1")].IsEmpty() && 
                         m_pListObj->m_Parameters[_T("K1")] != _T("0") &&
                         !m_pListObj->m_Parameters[_T("K2")].IsEmpty() && 
                         m_pListObj->m_Parameters[_T("K2")] != _T("0")
                         );
}

void CListViews::OnEditCorrecttabledata()
    {
         ComputeTableXY();
    }

void CListViews::OnUpdateEditCorrecttabledata(CCmdUI *pCmdUI)
    {
         pCmdUI->Enable(
                         !m_pListObj->m_Parameters[_T("NT")].IsEmpty() && 
                         m_pListObj->m_Parameters[_T("NT")] != _T("0") &&
                         !m_pListObj->m_Parameters[_T("ET")].IsEmpty() && 
                         m_pListObj->m_Parameters[_T("ET")] != _T("0") &&
                         !m_pListObj->m_Parameters[_T("K1")].IsEmpty() && 
                         m_pListObj->m_Parameters[_T("K1")] != _T("0") &&
                         !m_pListObj->m_Parameters[_T("K2")].IsEmpty() && 
                         m_pListObj->m_Parameters[_T("K2")] != _T("0")
                         );
    }
void CListViews::OnTransGrid()
{
	// TODO: Add your command handler code here
	m_ListType = grid;
	UpdateList();
	OnEditNewlist();

}

void CListViews::OnUpdateTransGrid(CCmdUI* pCmdUI)
{
	// TODO: Add your command update UI handler code here

}

void CListViews::OnTransGridangle()
{
	// TODO: Add your command handler code here
	m_ListType = pointandangle;
	m_pListObj->nCommonPoints = 1;
	UpdateList();
	OnEditNewlist();

}

void CListViews::OnUpdateTransGridangle(CCmdUI* pCmdUI)
{
	// TODO: Add your command update UI handler code here

}

void CListViews::OnTransUtmntmgeo()
{
	// TODO: Add your command handler code here
	m_ListType = utmntmgeo;
	UpdateList();
	OnEditNewlist();

}

void CListViews::OnUpdateTransUtmntmgeo(CCmdUI* pCmdUI)
{
	// TODO: Add your command update UI handler code here

}

void CListViews::SetProjectGrid()
{
    if(!SetGridConstants())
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
	    if (pg.DoModal() == IDOK)
	    {
		    //local grid
		    if (ltm.m_local)
		    {
			    //ltm		
			    str.Format(_T("%f"), ltm.GetFN());
                m_pListObj->m_Parameters.SetAt(_T("NTMFalseNorthing"), str);
				m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nLtmFalseNorthing);

			    str.Format(_T("%f"), ltm.GetFE());
                m_pListObj->m_Parameters.SetAt(_T("NTMFalseEasting"), str);
				m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nLtmFalseEasting);

			    str.Format(_T("%f"), ltm.GetSF());
                m_pListObj->m_Parameters.SetAt(_T("NTMScaleFactor"), str);
				m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nLtmScaleFactor);

				lon = ltm.GetCM();
			    str.Format(_T("%f"), lon.radian);
                m_pListObj->m_Parameters.SetAt(_T("NTMCentralMerian"), str);
				m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)(lon.m_sResult).GetBuffer(), (LPARAM)(int)PropertyIndexer::nLtmCentralMeridian);

                m_pListObj->m_Parameters.SetAt(_T("NTMGrid"), ltm.GetGrid());
				str = ltm.GetGrid();
				m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nNTMBelt);
			}
		    else
		    {
			    str.Format(_T("%f"), ntm.GetFN());
                m_pListObj->m_Parameters.SetAt(_T("NTMFalseNorthing"), str);
				m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nLtmFalseNorthing);

				str.Format(_T("%f"), ntm.GetFE());
                m_pListObj->m_Parameters.SetAt(_T("NTMFalseEasting"), str);
				m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nLtmFalseEasting);

			    str.Format(_T("%f"), ntm.GetSF());
                m_pListObj->m_Parameters.SetAt(_T("NTMScaleFactor"), str);
				m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nLtmScaleFactor);
				//		lon 
			    str.Format(_T("%f"), ntm.GetCM().radian);
                m_pListObj->m_Parameters.SetAt(_T("NTMCentralMeridian"),str);
				str = (ntm.GetCM()).m_sResult;
				m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nLtmCentralMeridian);

                m_pListObj->m_Parameters.SetAt(_T("NTMBelt"), ntm.GetBelt());
				str = ntm.GetBelt();
				m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nNTMBelt);
			}
		    //utm
	   	    str.Format(_T("%f"), utm.GetFN());
            m_pListObj->m_Parameters.SetAt(_T("UTMFalseNorthing"), str);
			m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nUtmFalseNorthing);

			str.Format(_T("%f"), utm.GetFE());
            m_pListObj->m_Parameters.SetAt(_T("UTMFalseEasting"), str);
			m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nUtmFalseEasting);

			str.Format(_T("%f"), utm.GetSF());
            m_pListObj->m_Parameters.SetAt(_T("UTMScaleFactor"), str);
			m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nUtmScaleFactor);

			CDms ucm = utm.GetCM();
		    str.Format(_T("%f"), utm.GetCM().radian);
            m_pListObj->m_Parameters.SetAt(_T("UTMCentralMeridian"),str);
			str = ucm.m_second;
			m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nUtmCentralMeridian);

			m_pListObj->m_Parameters.SetAt(_T("UTMZone"),utm.GetZone());
		    m_pDoc->m_UtmZone = utm.GetZoneNumber();
			str = utm.GetZone();
			m_pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)str.GetBuffer(), (LPARAM)(int)PropertyIndexer::nUTMZone);
			str.ReleaseBuffer();

		}
		    // format for latitude and longitude
		    COutputSpecs::GEOFormat = af.m_angFormat;// angular, dms
		    COutputSpecs::ANGFormat = af.m_angFormat;// angular, dms

		    COutputSpecs::DSTFormat = os.m_distanceFormat;// distance format
		    COutputSpecs::XYZFormat = os.m_coordinateFormat;//xyz format
	    }


	// to save these changes to document
	m_pDoc->SetModifiedFlag();

}

void CListViews::CountPoint()
{
	if (m_Counted)
		return;// already counted, no count increment
	if (m_pListObj->nPoints > m_lg.GetRows())
		return;// no count increment for repeat
	long rw = m_lg.GetRow();
	long nCol = m_lg.GetCols();
	for (long i = 0; i < nCol; i++)
	{
		if (m_lg.GetTextMatrix(rw, i) == _T(""))
			return;// no count increment for row with blank column
	}
	m_pListObj->nPoints++;
	m_Counted = TRUE;
	ClipRow();
	AddRow();

}

void CListViews::Utmntm(long rw, long c)
{
	ANGULARTYPES oldtype = CDms::SetAngularType(ang_dms);// remove line for user control
	CString str;

    if(!m_pConversions)
        m_pConversions = new CUGNconversions();
 //   if(m_pDoc->m_MajorAxis == 0.0|| m_pDoc->m_Flattening == 0.0)
 //       m_pDoc->OnSettingsReferenceellipsoid();
	m_pConversions->SeteConstants(m_pDoc->m_MajorAxis, m_pDoc->m_Flattening);
	switch (c)
	{
	case 2:// utm northing
	{
		if (m_lg.GetTextMatrix(rw, 2L).IsEmpty())
			return;// northing blank?
		if (m_lg.GetTextMatrix(rw, 3L).IsEmpty())
			return;// easting blank?
		m_ue = s2d(m_lg.GetTextMatrix(rw, 3L));
		m_un = s2d(m_lg.GetTextMatrix(rw, 2L));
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
		m_lg.SetTextMatrix(rw, 5L, str);// set ntm n
		str.Format(_T("%-12.4f"), m_pConversions->m_LtmEasting);
		m_lg.SetTextMatrix(rw, 6L, str);// set ntm n
										   //	str = an.rtodms(m_pConversions->m_latitude);
		m_lg.SetTextMatrix(rw, 8L, la.m_sResult);// set latitude n
													//	str = an.rtodms(m_pConversions->m_longitude);
		m_lg.SetTextMatrix(rw, 9L, lo.m_sResult);// set longitude
		m_lg.SetTextMatrix(rw, 7L, m_pListObj->m_Parameters[_T("NTMBelt")]);// set ntm belt
		m_lg.SetTextMatrix(rw, 4L, m_pListObj->m_Parameters[_T("UTMZoneT")]);// set utm zone
	}
	break;
	case 3:// utm easting
	{
		if (m_lg.GetTextMatrix(rw, 3L).IsEmpty())
			return;// northing blank?
		if (m_lg.GetTextMatrix(rw, 2L).IsEmpty())
			return;// northing blank?
		m_ue = s2d(m_lg.GetTextMatrix(rw, 3L));
		m_un = s2d(m_lg.GetTextMatrix(rw, 2L));
		GridConstants();//set utm sf, cmd, fn, fe
		m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe);
		m_pConversions->SetUtmNE(m_un, m_ue);
		m_pConversions->UtmToGeo();
		CDms la(m_pConversions->m_latitude);
		//	la.SetAngularType(ang_dms);
		CDms lo(m_pConversions->m_longitude);
		//		lo.SetAngularType(ang_dms);
		GridConstants(FALSE);//set ntm sf, cmd, fn, fe
		m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe, FALSE);
		m_pConversions->GeoToLtm();
		str.Format(_T("%-12.4f"), m_pConversions->m_LtmNorthing);
		m_lg.SetTextMatrix(rw, 5L, str);// set ntm n
		str.Format(_T("%-12.4f"), m_pConversions->m_LtmEasting);
		m_lg.SetTextMatrix(rw, 6L, str);// set ntm n
										   //	str = an.rtodms(m_pConversions->m_latitude);
		m_lg.SetTextMatrix(rw, 8L, la.m_sResult);// set latitude n
													//	str = an.rtodms(m_pConversions->m_longitude);
		m_lg.SetTextMatrix(rw, 9L, lo.m_sResult);// set longitude
		m_lg.SetTextMatrix(rw, 7L, m_pListObj->m_Parameters[_T("NTMBelt")]);// set ntm belt
		m_lg.SetTextMatrix(rw, 4L, m_pListObj->m_Parameters[_T("UTMZone")]);// set ntm zone
	}
	break;
	case 5:// ntm northing
	{
		if (m_lg.GetTextMatrix(rw, 5L).IsEmpty())
			return;// easting blank?
		if (m_lg.GetTextMatrix(rw, 6L).IsEmpty())
			return;// easting blank?
		m_ln = s2d(m_lg.GetTextMatrix(rw, 5L));
		m_le = s2d(m_lg.GetTextMatrix(rw, 6L));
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
		m_lg.SetTextMatrix(rw, 2L, str);// set utm n
		str.Format(_T("%-12.4f"), m_pConversions->m_UtmEasting);
		m_lg.SetTextMatrix(rw, 3L, str);// set utm n
										   //	str = an.rtodms(m_pConversions->m_latitude);
		m_lg.SetTextMatrix(rw, 8L, la.m_sResult);// set latitude n
													//		str = an.rtodms(m_pConversions->m_longitude);
		m_lg.SetTextMatrix(rw, 9L, lo.m_sResult);// set longitude
		m_lg.SetTextMatrix(rw, 7L, m_pListObj->m_Parameters[_T("NTMbelt")]);// set ntm belt
		m_lg.SetTextMatrix(rw, 4L, m_pListObj->m_Parameters[_T("UTMZoneT")]);// set ntm zone
	}
	break;
	case 6:// ntm easting
	{
		if (m_lg.GetTextMatrix(rw, 6L).IsEmpty())
			return;// northing blank?
		if (m_lg.GetTextMatrix(rw, 5L).IsEmpty())
			return;// northing blank?
		m_le = s2d(m_lg.GetTextMatrix(rw, 6L));
		m_ln = s2d(m_lg.GetTextMatrix(rw, c - 1));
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
		m_lg.SetTextMatrix(rw, 2L, str);// set utm n
		str.Format(_T("%-12.4f"), m_pConversions->m_UtmEasting);
		m_lg.SetTextMatrix(rw, 3L, str);// set utm n
										   //		str = an.rtodms(m_pConversions->m_latitude);
		m_lg.SetTextMatrix(rw, 8L, la.m_sResult);// set latitude n
													//			str = an.rtodms(m_pConversions->m_longitude);
		m_lg.SetTextMatrix(rw, 9L, lo.m_sResult);// set longitude
		m_lg.SetTextMatrix(rw, 7L, m_pListObj->m_Parameters[_T("NTMBelt")]);// set ntm belt
		m_lg.SetTextMatrix(rw, 4L, m_pListObj->m_Parameters[_T("UTMZone")]);// set ntm zone
	}
	break;
	case 8:// latitude
	{
		if (m_lg.GetTextMatrix(rw, 9L).IsEmpty())
			return;// longitude blank?
		CDms la(m_lg.GetTextMatrix(rw, 8L));
		CDms lo(m_lg.GetTextMatrix(rw, 9L));
		m_pConversions->Setgeo(la.radian, lo.radian);
		GridConstants(FALSE);//set ntm sf, cmd, fn, fe
		m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe, FALSE);
		m_pConversions->GeoToLtm();
		GridConstants();//set utm sf, cmd, fn, fe
		m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe);
		m_pConversions->GeoToUtm();
		str.Format(_T("%-12.4f"), m_pConversions->m_UtmNorthing);
		m_lg.SetTextMatrix(rw, 2L, str);// set utm n
		str.Format(_T("%-12.4f"), m_pConversions->m_UtmEasting);
		m_lg.SetTextMatrix(rw, 3L, str);// set utm e
		str.Format(_T("%-12.4f"), m_pConversions->m_LtmNorthing);
		m_lg.SetTextMatrix(rw, 5L, str);// set ntm n
		str.Format(_T("%-12.4f"), m_pConversions->m_LtmEasting);
		m_lg.SetTextMatrix(rw, 6L, str);// set ntm e
		str = la.rtodms(la.radian);
		m_lg.SetTextMatrix(rw, 8L, str);// set latitude n
		str = lo.rtodms(lo.radian);
		m_lg.SetTextMatrix(rw, 9L, str);// set longitude
		m_lg.SetTextMatrix(rw, 7L, m_pListObj->m_Parameters[_T("NTMBelt")]);// set ntm belt
		m_lg.SetTextMatrix(rw, 4L, m_pListObj->m_Parameters[_T("UTMZone")]);// set ntm zone
	}
	break;
	case 9:// longitude
	{
		if (m_lg.GetTextMatrix(rw, 8L).IsEmpty())
			return;// latutude blank?
		CDms la(m_lg.GetTextMatrix(rw, 8L));
		CDms lo(m_lg.GetTextMatrix(rw, 9L));

		m_pConversions->Setgeo(la.radian, lo.radian);
		GridConstants(FALSE);//set ntm sf, cmd, fn, fe
		m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe, FALSE);
		m_pConversions->GeoToLtm();
		GridConstants();//set utm sf, cmd, fn, fe
		m_pConversions->SetpConstants(m_sf, m_cmd, m_fn, m_fe);
		m_pConversions->GeoToUtm();
		str.Format(_T("%-12.4f"), m_pConversions->m_UtmNorthing);
		m_lg.SetTextMatrix(rw, 2L, str);// set utm n
		str.Format(_T("%-12.4f"), m_pConversions->m_UtmEasting);
		m_lg.SetTextMatrix(rw, 3L, str);// set utm e
		str.Format(_T("%-12.4f"), m_pConversions->m_LtmNorthing);
		m_lg.SetTextMatrix(rw, 5L, str);// set ntm n
		str.Format(_T("%-12.4f"), m_pConversions->m_LtmEasting);
		m_lg.SetTextMatrix(rw, 6L, str);// set ntm e
		str = la.rtodms(la.radian);
		m_lg.SetTextMatrix(rw, 8L, str);// set latitude n
		str = lo.rtodms(lo.radian);
		m_lg.SetTextMatrix(rw, 9L, str);// set longitude
		m_lg.SetTextMatrix(rw, 7L, m_pListObj->m_Parameters[_T("NTMBelt")]);// set ntm belt
		m_lg.SetTextMatrix(rw, 4L, m_pListObj->m_Parameters[_T("UTMZone")]);// set ntm zone
	}
	}
	(void)CDms::SetAngularType(oldtype);// remove line for user control

}

void CListViews::GridAngle(long rw, long c)
{
	CString str;
	//	CDms an;
	switch (c)
	{
	case 2:// Source Northing
	case 3:// Source Easting
		if (rw <= m_pListObj->nCommonPoints)
			GridParms();
		else
			ComputeXY(FALSE);// compute target x and y
		break;
	case 4:// Source Height
		break;
	case 5:// Target Northing
	case 6:// Target Easting
		if (rw <= m_pListObj->nCommonPoints)
			GridParms();
	case 7:// Target Height
		break;
	}

}

void CListViews::Datum(long rw, long c)
{

	CString str;
	double latitude, longitude, height;
	double x, y, z, h;
	CDms lat, lon;
	//	BOOL g;
	//	if(m_lg.GetRows() - 1 < m_pListObj->nCommonPoints)
	//		return;// not enough filled rows
	switch (c)
	{
	case 0:// Name
	case 1:// Location
		break;
	case 2:// Source Northing
	case 3:// Source Easting
	case 4:// Source Height
		if (m_lg.GetTextMatrix(rw, 2L).IsEmpty() || m_lg.GetTextMatrix(rw, 3L).IsEmpty() || m_lg.GetTextMatrix(rw, 4L).IsEmpty())
			return;
		y = s2d(m_lg.GetTextMatrix(rw, 2L));
		x = s2d(m_lg.GetTextMatrix(rw, 3L));
		z = s2d(m_lg.GetTextMatrix(rw, 4L));
		ComputeGeographics(m_as, m_es, x, y, z, latitude, longitude, height);
		m_lg.SetTextMatrix(rw, 5L, lon.rtodms(longitude));
		m_lg.SetTextMatrix(rw, 6L, lat.rtodms(latitude));
		str.Format(_T("%-12.4f"), height);
		m_lg.SetTextMatrix(rw, 7L, str);
		break;
	case 5:// source Latitude
	case 6:// Source Longitude
	case 7:// Source h
		if (m_lg.GetTextMatrix(rw, 5L).IsEmpty() || m_lg.GetTextMatrix(rw, 6L).IsEmpty() || m_lg.GetTextMatrix(rw, 7L).IsEmpty())
			return;
		lat.addmstor(m_lg.GetTextMatrix(rw, 5L));
		lon.addmstor(m_lg.GetTextMatrix(rw, 6L));
		h = s2d(m_lg.GetTextMatrix(rw, 7L));
		SpaceXYZ(m_as, m_es, lat.radian, lon.radian, h, x, y, z);
		str.Format(_T("%-12.4f"), y);
		m_lg.SetTextMatrix(rw, 2L, str);
		str.Format(_T("%-12.4f"), x);
		m_lg.SetTextMatrix(rw, 3L, str);
		str.Format(_T("%-12.4f"), z);
		m_lg.SetTextMatrix(rw, 4L, str);
		break;
	case 8:// Target Northing
	case 9:// Target Easting
	case 10:// Target Height
		if (m_lg.GetTextMatrix(rw, 8L).IsEmpty() || m_lg.GetTextMatrix(rw, 9L).IsEmpty() || m_lg.GetTextMatrix(rw, 10L).IsEmpty())
			return;
		y = s2d(m_lg.GetTextMatrix(rw, 8L));
		x = s2d(m_lg.GetTextMatrix(rw, 9L));
		z = s2d(m_lg.GetTextMatrix(rw, 7L));
		ComputeGeographics(m_at, m_et, x, y, z, latitude, longitude, height);
		m_lg.SetTextMatrix(rw, 11L, lon.rtodms(longitude));
		m_lg.SetTextMatrix(rw, 12L, lat.rtodms(latitude));
		str.Format(_T("%-12.4f"), height);
		m_lg.SetTextMatrix(rw, 13L, str);
		break;
	case 11:// Target Latitude
	case 12:// Target Longitude
	case 13:// Target h
		if (m_lg.GetTextMatrix(rw, 11L).IsEmpty() || m_lg.GetTextMatrix(rw, 12L).IsEmpty() || m_lg.GetTextMatrix(rw, 13L).IsEmpty())
			return;
		lat.addmstor(m_lg.GetTextMatrix(rw, 11L));
		lon.addmstor(m_lg.GetTextMatrix(rw, 12L));
		h = s2d(m_lg.GetTextMatrix(rw, 13L));
		SpaceXYZ(m_at, m_et, lat.radian, lon.radian, h, x, y, z);
		str.Format(_T("%-12.4f"), y);
		m_lg.SetTextMatrix(rw, 8L, str);
		str.Format(_T("%-12.4f"), x);
		m_lg.SetTextMatrix(rw, 9L, str);
		str.Format(_T("%-12.4f"), z);
		m_lg.SetTextMatrix(rw, 10L, str);
		break;
	}
	if (m_lg.GetRow() <= m_pListObj->nCommonPoints)
		DatumParms();
	else
	{
		// target space
		if (TransForm(x, y, z))
		{
			str.Format(_T("%-12.4f"), y);
			m_lg.SetTextMatrix(rw, 8L, str);
			str.Format(_T("%-12.4f"), x);
			m_lg.SetTextMatrix(rw, 9L, str);
			str.Format(_T("%-12.4f"), z);
			m_lg.SetTextMatrix(rw, 10L, str);
			//target geos
			ComputeGeographics(m_at, m_et, x, y, z, latitude, longitude, height);
			m_lg.SetTextMatrix(rw, 11L, lon.rtodms(longitude));
			m_lg.SetTextMatrix(rw, 12L, lat.rtodms(latitude));
			str.Format(_T("%-12.4f"), height);
			m_lg.SetTextMatrix(rw, 13L, str);
		}
	}

}
void CListViews::ComputeTableXY(BOOL bGridNoAngle)
    {

	CString str;
	double NT, ET, K1, K2, R0, GridSF, W, H, xt, yt, ys, xs;

    CListDataObj* pListObj;
	CCellState* cs;
	int nObj, index, i;
    
	    for(i = 0; i < m_wList.GetSize(); i++)
	    {

	        pListObj = m_pDoc->m_ListArray[i];// coordinates can only
			if (m_ListType != listing)
				continue;
			if (m_ListType != parcelation)
				continue;
			if (m_ListType != alignment)
				continue;

	        nObj = pListObj->GridTexts.GetSize();
	        for(index = 0; index < nObj; index+= pListObj->NumberOfColumns)
		        {
				    cs = pListObj->GridTexts[index + 3];// Northing
                    m_northing = cs->CellText; ys = s2d(m_northing);
				    cs = pListObj->GridTexts[index + 4];// Easting
                    m_easting = cs->CellText; xs = s2d(m_easting);

	                if (bGridNoAngle)
	                {
		                NT = s2d(m_pListObj->m_Parameters[_T("NT")]);
		                ET = s2d(m_pListObj->m_Parameters[_T("ET")]);
		                K1 = s2d(m_pListObj->m_Parameters[_T("K1")]);
		                K2 = s2d(m_pListObj->m_Parameters[_T("K2")]);
		                xt = K1 * xs - K2 * ys + ET;
		                yt = K1 * ys + K2 * xs + NT;
	                }
/*
	                else
	                {
		                ET = xs - xs1;
		                NT = ys - ys1;
		                if ((ET == 0.) || (NT == 0.))
		                {
			                xt = xs;
			                xt = ys;
		                }
		                else
		                {
			                R0 = s2d(m_pListObj->m_Parameters[_T("RotationAngle")]);
			                GridSF = s2d(m_pListObj->m_Parameters[_T("GridScaleFactor")]);
			                W = atan(ET / NT) + R0;
			                H = GridSF * sqrt(ET * ET + NT * NT);
			                xt = xs1 + H * sin(W);
			                xt = ys1 + H * cos(W);
		                }
	                }
*/
				    cs = pListObj->GridTexts[index + 3];
                    str.Format(_T("%f"), yt);
				    cs->CellText = str;
				    cs = pListObj->GridTexts[index + 4];
                    str.Format(_T("%f"), xt);
				    cs->CellText =  str;
                }
        }
    }
void CListViews::TableParms()
    {
     if(m_ListType != sdtfcorrection)
         return;

	BOOL gse, gsn, gte, gtn;
    long nrows = m_lg.GetRows(); 
    if(nrows < 3)
        return;
    if(nrows > 10)nrows = 10;
	int i;
	for (i = 1; i < nrows; i++)
	{
		gse = !m_lg.GetTextMatrix(i, 2L).IsEmpty();
		gsn = !m_lg.GetTextMatrix(i, 1L).IsEmpty();
		gte = !m_lg.GetTextMatrix(i, 5L).IsEmpty();
		gtn = !m_lg.GetTextMatrix(i, 4L).IsEmpty();
	}
	if (!(gse && gsn && gte && gtn))
		return;// all input must be completed 
	CString string;
	double xs[10];
	double xt[10];
	double ys[10];
	double yt[10];

	double T1 = 0.0, T2 = 0.0, T3 = 0.0, T4 = 0.0, T5 = 0.0, T6 = 0.0, T7 = 0.0;
	for (i = 0; i < nrows; i++)
	{
		xs[i] = s2d(m_lg.GetTextMatrix(1 + i, 2L));
		ys[i] = s2d(m_lg.GetTextMatrix(1 + i, 1L));
		xt[i] = s2d(m_lg.GetTextMatrix(1 + i, 5L));
		yt[i] = s2d(m_lg.GetTextMatrix(1 + i, 4L));
		T1 += (xs[i] * xt[i] + ys[i] * yt[i]);
		T2 += xs[i];
		T3 += xt[i];
		T4 += ys[i];
		T5 += yt[i];
		T6 += (xs[i] * xs[i] + ys[i] * ys[i]);
		T7 += (xs[i] * yt[i] - ys[i] * xt[i]);
	}// end parameter count

    float np = float(nrows);
	double K1 = (T1 - (T2*T3 + T4 * T5) / np) / (T6 - (T2*T2 + T4 * T4) / np);
	double K2 = (T7 - (T2*T5 - T3 * T4) / np) / (T6 - (T2*T2 + T4 * T4) / np);
	double ET = (T3 - K1 * T2 + K2 * T4) / np;
	double NT = (T5 - K1 * T4 - K2 * T2) / np;
	string.Format(_T("%f"), NT);
    m_pListObj->m_Parameters.SetAt(_T("NT"),string);
	string.Format(_T("%f"), ET);
    m_pListObj->m_Parameters.SetAt(_T("ET"),string);
	string.Format(_T("%f"), K1);
    m_pListObj->m_Parameters.SetAt(_T("K1"),string);
	string.Format(_T("%f"), K2);
    m_pListObj->m_Parameters.SetAt(_T("K2"),string);
	m_pDoc->SetModifiedFlag();

    }

void CListViews::Grid(long rw, long c)
{
	BOOL g;
	if (m_lg.GetRows() - 1 < m_pListObj->nCommonPoints)
		return;// not enough filled rows
	g = m_lg.GetRow() <= m_pListObj->nCommonPoints;
	CString str;
	//	CDms an;
	switch (c)
	{
	case 2:// source northing
	case 3:// source easting
		if (g)// on common point row
			GridParms();
		else
			ComputeXY();
	case 4:// source height
		break;
	case 5:// target northing
	case 6:// target easting
		if (g)// on common point row
			GridParms();
		//			else
		//				ComputeXY();
		break;
	case 7:// target height
		break;
	}
}

void CListViews::GridParms()
{
	CString string;
	double xs[10];
	double xt[10];
	double ys[10];
	double yt[10];
	BOOL gse, gsn, gte, gtn;
	gse = gsn = gte = gtn = false;
	int i;
	for (i = 1; i <= m_pListObj->nCommonPoints; i++)
	{
		gse = !m_lg.GetTextMatrix(i, 3L).IsEmpty();
		gsn = !m_lg.GetTextMatrix(i, 2L).IsEmpty();
		gte = !m_lg.GetTextMatrix(i, 6L).IsEmpty();
		gtn = !m_lg.GetTextMatrix(i, 5L).IsEmpty();
	}
	if (!(gse && gsn && gte && gtn))
		return;// all input must be completed 

	switch (m_ListType)
	{
	case grid:
	{

		double T1 = 0.0, T2 = 0.0, T3 = 0.0, T4 = 0.0, T5 = 0.0, T6 = 0.0, T7 = 0.0;
		for (i = 0; i < m_pListObj->nCommonPoints; i++)
		{
			xs[i] = s2d(m_lg.GetTextMatrix(1 + i, 3L));
			ys[i] = s2d(m_lg.GetTextMatrix(1 + i, 2L));
			xt[i] = s2d(m_lg.GetTextMatrix(1 + i, 6L));
			yt[i] = s2d(m_lg.GetTextMatrix(1 + i, 5L));
			T1 += (xs[i] * xt[i] + ys[i] * yt[i]);
			T2 += xs[i];
			T3 += xt[i];
			T4 += ys[i];
			T5 += yt[i];
			T6 += (xs[i] * xs[i] + ys[i] * ys[i]);
			T7 += (xs[i] * yt[i] - ys[i] * xt[i]);
		}// end parameter count

		float np = float(m_pListObj->nCommonPoints);
		double K1 = (T1 - (T2*T3 + T4 * T5) / np) / (T6 - (T2*T2 + T4 * T4) / np);
		double K2 = (T7 - (T2*T5 - T3 * T4) / np) / (T6 - (T2*T2 + T4 * T4) / np);
		double ET = (T3 - K1 * T2 + K2 * T4) / np;
		double NT = (T5 - K1 * T4 - K2 * T2) / np;
		string.Format(_T("%f"), NT);// n translation
        m_pListObj->m_Parameters.SetAt(_T("NT"), string);
		string.Format(_T("%f"), ET);// e translation
        m_pListObj->m_Parameters.SetAt(_T("ET"), string);
		string.Format(_T("%f"), K1);// K1
        m_pListObj->m_Parameters.SetAt(_T("K1"), string);
		string.Format(_T("%f"), K2);// K2 
        m_pListObj->m_Parameters.SetAt(_T("K2"), string);
		break;
	}
	}
	m_pDoc->SetModifiedFlag();

}

void CListViews::ComputeXY(BOOL bGridNoAngle)
{
	BOOL gse, gsn;
	long rw = m_lg.GetRow();
	gse = !m_lg.GetTextMatrix(rw, 3L).IsEmpty();
	gsn = !m_lg.GetTextMatrix(rw, 2L).IsEmpty();
	if (!(gse && gsn))
		return;// source can not be empty 

	CString str;
	double NT, ET, K1, K2, R0, GridSF, W, H, xt=0.0, yt=0.0;
	long row = m_lg.GetRow();
	double ys = s2d(m_lg.GetTextMatrix(row, 2L));
	double xs = s2d(m_lg.GetTextMatrix(row, 3L));
	double ys1 = s2d(m_lg.GetTextMatrix(1L, 2L));
	double xs1 = s2d(m_lg.GetTextMatrix(1L, 3L));

	if (bGridNoAngle)
	{
		NT = s2d(m_pListObj->m_Parameters[_T("NT")]);
		ET = s2d(m_pListObj->m_Parameters[_T("ET")]);
		K1 = s2d(m_pListObj->m_Parameters[_T("K1")]);
		K2 = s2d(m_pListObj->m_Parameters[_T("K2")]);

	//	NT = s2d(m_pListObj->Parameters[0]);
	//	ET = s2d(m_pListObj->Parameters[1]);
	//	K1 = s2d(m_pListObj->Parameters[2]);
	//	K2 = s2d(m_pListObj->Parameters[3]);
		xt = K1 * xs - K2 * ys + ET;
		yt = K1 * ys + K2 * xs + NT;
	}
	else
	{
		ET = xs - xs1;
		NT = ys - ys1;
		if ((ET == 0.) || (NT == 0.))
		{
			xt = xs;
			xt = ys;
		}
		else
		{
			R0 = s2d(m_pListObj->m_Parameters[_T("RotationAngle")]);
			GridSF = s2d(m_pListObj->m_Parameters[_T("GridSF")]);
			W = atan(ET / NT) + R0;
			H = GridSF * sqrt(ET * ET + NT * NT);
			xt = xs1 + H * sin(W);
			xt = ys1 + H * cos(W);
		}
	}
	str.Format(_T("%f"), xt);
	m_lg.SetTextMatrix(row, 6L, str);
	str.Format(_T("%f"), yt);
	m_lg.SetTextMatrix(row, 5L, str);

}

void CListViews::DatumParms()
{
	CString str;
	double *A, *B, *Bt, *t, *t1, *Delta, *N, *N1;// A[3][6],B[3][7],Delta[7],N[7][7];
	double *M, *F, *V, *M1, *M2, *M3,/**R3,*/*R;// M[3][3],F[6],V[6],M1[3][3], M2[3][3],M3[3][3], R[3][3];
	double iv/*initial value*/;
	double m_av = 1.0, m_bv = 1.0, m_s = 1.0, m_beta;
	double x, y, z;
	int n, i, nRows = m_lg.GetRows();
	BOOL OneColIsEmpty;
	N = new double[49];// 7 x 7 matrix
	for (n = 0; n < 7; n++)
		for (i = 0; i < 7; i++)
			N[7 * n + i] = 0.0;
	N1 = new double[49];// 7 x 7 matrix
	for (n = 0; n < 7; n++)
		for (i = 0; i < 7; i++)
			N1[7 * n + i] = 0.0;

	A = new double[21];// 3 x 7 matrix
	for (n = 0; n < 3; n++)
		for (i = 0; i < 7; i++)
			A[3 * n + i] = 0.0;

	B = new double[18]; // 3 x 6 matrix
	Bt = new double[18]; // 3 x 6 matrix B transpose
	for (n = 0; n < 3; n++)
		for (i = 0; i < 6; i++)
		{
			B[3 * n + i] = 0.0;
			Bt[3 * n + i] = 0.0;
		}

	F = new double[3];// array of 3 elements;
	t1 = new double[7];
	t = new double[7];
	Delta = new double[7];// initial values of parameteres
//	m_pListObj->Parameters.SetSize(20);
	iv = 1.0;//scale
	str.Format(_T("%f"), iv);
//	m_pListObj->Parameters[0] = str;
        m_pListObj->m_Parameters.SetAt(_T("Scale"), str);
	iv = 0.0;//rotation w
	str.Format(_T("%f"), iv);
//	m_pListObj->Parameters[1] = str;
    m_pListObj->m_Parameters.SetAt(_T("RotationW"), str);
	iv = 0.0;//rotation k
	str.Format(_T("%f"), iv);
    m_pListObj->m_Parameters.SetAt(_T("RotationK"), str);
//	m_pListObj->Parameters[2] = str;
	iv = 0.0;//rotation p
	str.Format(_T("%f"), iv);
//	m_pListObj->Parameters[3] = str;
	m_pListObj->m_Parameters.SetAt(_T("RotationP"), str);
    iv = 0.0;//shift x
	str.Format(_T("%f"), iv);
//	m_pListObj->Parameters[4] = str;
    m_pListObj->m_Parameters.SetAt(_T("ShiftX"), str);
	iv = 0.0;//shift y
	str.Format(_T("%f"), iv);
//	m_pListObj->Parameters[5] = str;
	m_pListObj->m_Parameters.SetAt(_T("ShiftY"), str);
    iv = 0.0;//shift z
	str.Format(_T("%f"), iv);
//	m_pListObj->Parameters[6] = str;
    m_pListObj->m_Parameters.SetAt(_T("ShiftZ"), str);

	V = new double[6];
	for (n = 0; n < 6; n++)//do 21 n=1,3
		V[n] = 0.0;
	for (n = 0; n < 7; n++)//do 21 n=1,3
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
	for (n = 0; n < 3; n++)
		for (i = 0; i < 3; i++)
			R[3 * n + i] = 0.0;
	R[1 * 3 + 2] = 1.0;
	R[2 * 3 + 1] = -1.0;
	pMATM(M, R, M1, 3, 3, 3);
	m_beta = 1.0 / (m_av * m_s * m_s + m_bv);
	OneColIsEmpty = FALSE;
	while (nRows <= m_pListObj->nCommonPoints)
	{
		for (i = 1; i <= nRows; i++)
		{
			OneColIsEmpty = FALSE;
			for (n = 0; n < 3; n++)
			{
				OneColIsEmpty = m_lg.GetTextMatrix(i, 3 + n).IsEmpty();
				OneColIsEmpty = m_lg.GetTextMatrix(i, 6 + n).IsEmpty();
				OneColIsEmpty = m_lg.GetTextMatrix(i, 10 + n).IsEmpty();
			}
		}
		if (OneColIsEmpty)
			continue;
		x = s2d(m_lg.GetTextMatrix(i, 4L));
		y = s2d(m_lg.GetTextMatrix(i, 3L));
		z = s2d(m_lg.GetTextMatrix(i, 5L));
		//B matrix
		B[7 * 0 + 0] = M[0] * x + M[1] * y + M[2] * z;
		B[7 * 1 + 0] = M[3] * x + M[4] * y + M[5] * z;
		B[7 * 2 + 0] = M[6] * x + M[7] * y + M[8] * z;

		B[7 * 0 + 1] = M1[0] * x + M1[1] * y + M1[2] * z;
		B[7 * 1 + 1] = M1[3] * x + M1[4] * y + M1[5] * z;
		B[7 * 2 + 1] = M1[6] * x + M1[7] * y + M1[8] * z;

		B[7 * 0 + 2] = M2[0] * x + M2[1] * y + M2[2] * z;
		B[7 * 1 + 2] = M2[3] * x + M2[4] * y + M2[5] * z;
		B[7 * 2 + 2] = M2[6] * x + M2[7] * y + M2[8] * z;

		B[7 * 0 + 3] = M3[0] * x + M3[1] * y + M3[2] * z;
		B[7 * 1 + 3] = M3[3] * x + M3[4] * y + M3[5] * z;
		B[7 * 2 + 3] = M3[6] * x + M3[7] * y + M3[8] * z;
		
		B[7 * 0 + 4] = B[7 * 0 + 5] = B[7 * 0 + 6] = 1.0;
//		B[7 * 0 + 5] = B[7 * 0 + 6] = B[7 * 0 + 4] = B[7 * 0 + 6] = B[7 * 0 + 4] = B[7 * 0 + 5] = 0.0;
		pMATRANS(B, Bt, 3, 7);
		pMATM(Bt, B, N1, 7, 3, 7);
		CArray<double, double> NN;
		NN.SetSize(47);
		for (i = 0; i < 7; i++)
			for (n = 0; n < 7; n++)
				NN[7 * i + n] += N1[7 * i + n];

		MATINV(NN);
		//cummulate normals
		for (i = 0; i < 7; i++)
			for (n = 0; n < 7; n++)
				N[7 * i + n] += NN[7 * i + n];

		F[0] = s2d(m_lg.GetTextMatrix(i, 11L));
		F[1] = s2d(m_lg.GetTextMatrix(i, 10L));
		F[2] = s2d(m_lg.GetTextMatrix(i, 12L));
		pMATM(Bt, F, t1, 7, 3, 1);
		for (n = 0; n < 7; n++)
			t[n] += t1[n];
	}

	pMATM(N, t, Delta, 7, 7, 1);
	str.Format(_T("%f"), Delta[0]);//scale
//	m_pListObj->Parameters[0] = str;
    m_pListObj->m_Parameters.SetAt(_T("Scale"), str);
	str.Format(_T("%f"), Delta[1]);//rotation w
//	m_pListObj->Parameters[1] = str;
        m_pListObj->m_Parameters.SetAt(_T("RotationW"), str);
	str.Format(_T("%f"), Delta[2]);//rotation k
//	m_pListObj->Parameters[2] = str;
        m_pListObj->m_Parameters.SetAt(_T("RotationK"), str);
	str.Format(_T("%f"), Delta[3]);//rotation p
//	m_pListObj->Parameters[3] = str;
        m_pListObj->m_Parameters.SetAt(_T("RotationP"), str);
	str.Format(_T("%f"), Delta[4]);//shift x
//	m_pListObj->Parameters[4] = str;
        m_pListObj->m_Parameters.SetAt(_T("ShiftX"), str);
	str.Format(_T("%f"), Delta[5]);//shift y
//	m_pListObj->Parameters[5] = str;
        m_pListObj->m_Parameters.SetAt(_T("ShiftY"), str);
	str.Format(_T("%f"), Delta[6]);//shift z
//	m_pListObj->Parameters[6] = str;
        m_pListObj->m_Parameters.SetAt(_T("ShiftZ"), str);
	//store stds
	str.Format(_T("%f"), sqrt(N[0]));//for scale (element at 0,0)
//	m_pListObj->Parameters[7] = str;
        m_pListObj->m_Parameters.SetAt(_T("StdScale"), str);
	str.Format(_T("%f"), sqrt(N[7 * 1 + 1]));//for rotation w (element at 1,1)
//	m_pListObj->Parameters[1] = str;
        m_pListObj->m_Parameters.SetAt(_T("StdRotationW"), str);
	str.Format(_T("%f"), sqrt(N[7 * 2 + 2]));//for rotation k (element at 2,2)
//	m_pListObj->Parameters[2] = str;
        m_pListObj->m_Parameters.SetAt(_T("StdRotationK"), str);
	str.Format(_T("%f"), sqrt(N[7 * 3 + 3]));//for rotation p (element at 3,3)
//	m_pListObj->Parameters[3] = str;
        m_pListObj->m_Parameters.SetAt(_T("StdRotationP"), str);
	str.Format(_T("%f"), sqrt(N[7 * 4 + 4]));//for shift x (element at 4,4)
//	m_pListObj->Parameters[4] = str;
        m_pListObj->m_Parameters.SetAt(_T("StdShiftX"), str);
	str.Format(_T("%f"), sqrt(N[7 * 5 + 5]));//fornshift y (element at 5,5)
//	m_pListObj->Parameters[5] = str;
        m_pListObj->m_Parameters.SetAt(_T("StdShiftY"), str);
	str.Format(_T("%f"), sqrt(N[7 * 6 + 6]));//for shift z (element at 6,6)
//	m_pListObj->Parameters[6] = str;
        m_pListObj->m_Parameters.SetAt(_T("StdShiftZ"), str);

}

void CListViews::SpaceXYZ(double a, double e, double p, double g, double h, double &x, double &y, double &z)
{
	double W = sqrt(1.0 - e * sin(p)* sin(p));
	double RN = a / W;
	x = (RN + h) * cos(p) * cos(g);
	y = (RN + h) * cos(p) * sin(g);
	z = (RN * (1.0 - e) + h) * sin(p);

}

void CListViews::GridConstants(BOOL utm)
{
	if (utm)
	{
		m_fn = s2d(m_pListObj->m_Parameters[_T("UTMFalseNorthing")]);
		m_fe = s2d(m_pListObj->m_Parameters[_T("UTMFalseEasting")]);
		m_sf = s2d(m_pListObj->m_Parameters[_T("UTMScaleFactor")]);
		m_cmd = s2d(m_pListObj->m_Parameters[_T("UTMCentralMeridian")]);
	}
	else
	{
		m_fn = s2d(m_pListObj->m_Parameters[_T("NTMFalseNorthing")]);
		m_fe = s2d(m_pListObj->m_Parameters[_T("NTMFalseEasting")]);
		m_sf = s2d(m_pListObj->m_Parameters[_T("NTMScaleFactor")]);
		m_cmd = s2d(m_pListObj->m_Parameters[_T("NTMCentralMeridian")]);
	}

}

bool CListViews::SetGridConstants(BOOL utm)
    {
	//PropertyMap 
    int iStart = 0;
    CString NameT = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nUTMZone);
    CString NameS = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nNTMBelt);
    bool uflg = NameT[0] == 'U';
    bool nflg = NameT[0] == 'N';


    CString str = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nMajorAxis);// major axis, 1/f
    if(!str.IsEmpty() || str == _T("0"))
        {
         m_pDoc->m_MajorAxis = s2d(str);
         m_pListObj->m_Parameters.SetAt(_T("MajorAxis"), str);
        }

    str = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nFlattening);// major axis, 1/f
    if(!str.IsEmpty() || str == _T("0"))
        {
         m_pDoc->m_Flattening = s2f(str);
         m_pListObj->m_Parameters.SetAt(_T("Flattening"), str);
        }

    if((str = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nFalseNorthingT)).IsEmpty() || str == _T("0"))
        return false;
        m_pListObj->m_Parameters.SetAt(_T("FalseNorthingT"), str);

    if((str = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nFalseNorthingS)).IsEmpty() || str == _T("0"))
        return false;
        m_pListObj->m_Parameters.SetAt(_T("FalseNorthingS"), str);

    if((str = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nFalseEastingT)).IsEmpty() || str == _T("0"))
        return false;
        m_pListObj->m_Parameters.SetAt(_T("FalseEasting"), str);

    if((str = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nFalseEastingS)).IsEmpty() || str == _T("0"))
        return false;
        m_pListObj->m_Parameters.SetAt(_T("FalseEastingS"), str);

    if((str = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nScaleFactorT)).IsEmpty() || str == _T("0"))
        return false;
         m_pListObj->m_Parameters.SetAt(_T("ScaleFactorT"), str);
   if((str = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nScaleFactorS)).IsEmpty() || str == _T("0"))
        return false;
         m_pListObj->m_Parameters.SetAt(_T("ScaleFactorS"), str);

    if((str = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nCentralMeridianT)).IsEmpty() || str == _T("0"))
        return false;
          m_pListObj->m_Parameters.SetAt(_T("CentralMeridianT"), str);
   if((str = m_pWnd->m_wndPropertiesBar.GetValue(_T(" "), (int)PropertyIndexer::nCentralMeridianS)).IsEmpty() || str == _T("0"))
        return false;
          m_pListObj->m_Parameters.SetAt(_T("CentralMeridianS"), str);

    if(uflg)
        {
          m_pListObj->m_Parameters[_T("UTMScaleFactor")] = m_pListObj->m_Parameters[_T("ScaleFactorS")];
          m_pListObj->m_Parameters[_T("UTMFalseEasting")] = m_pListObj->m_Parameters[_T("ScaleFactorS")];
          m_pListObj->m_Parameters[_T("UTMFalseNorthing")] = m_pListObj->m_Parameters[_T("FalseNorthingS")];
          m_pListObj->m_Parameters[_T("UTMCentralMeridian")] = m_pListObj->m_Parameters[_T("CentralMeridianS")];
        }
    else
        {
          m_pListObj->m_Parameters[_T("NTMScaleFactor")] = m_pListObj->m_Parameters[_T("ScaleFactorT")];
          m_pListObj->m_Parameters[_T("NTMFalseEasting")] = m_pListObj->m_Parameters[_T("ScaleFactorT")];
          m_pListObj->m_Parameters[_T("NTMFalseNorthing")] = m_pListObj->m_Parameters[_T("FalseNorthingT")];
          m_pListObj->m_Parameters[_T("NTMCentralMeridian")] = m_pListObj->m_Parameters[_T("CentralMeridianT")];
        }
    
    if(nflg)
        {
          m_pListObj->m_Parameters[_T("NTMScaleFactor")] = m_pListObj->m_Parameters[_T("ScaleFactorT")];
          m_pListObj->m_Parameters[_T("NTMFalseEasting")] = m_pListObj->m_Parameters[_T("ScaleFactorT")];
          m_pListObj->m_Parameters[_T("NTMFalseNorthing")] = m_pListObj->m_Parameters[_T("FalseNorthingT")];
          m_pListObj->m_Parameters[_T("NTMCentralMeridian")] = m_pListObj->m_Parameters[_T("CentralMeridianT")];
        }
    else
        {
          m_pListObj->m_Parameters[_T("UTMScaleFactor")] = m_pListObj->m_Parameters[_T("ScaleFactorS")];
          m_pListObj->m_Parameters[_T("UTMFalseEasting")] = m_pListObj->m_Parameters[_T("ScaleFactorS")];
          m_pListObj->m_Parameters[_T("UTMFalseNorthing")] = m_pListObj->m_Parameters[_T("FalseNorthingS")];
          m_pListObj->m_Parameters[_T("UTMCentralMeridian")] = m_pListObj->m_Parameters[_T("CentralMeridianS")];
        }

    return true;
    }

void CListViews::Initialise()
{
	CString prompts;
	switch (m_ListType)
	{
	case utmntmgeo:
		m_pDoc->OnSettingsReferenceellipsoid();
		SetProjectGrid();
		break;
	case pointandangle:
		m_pListObj->nCommonPoints = 1;
		{
			prompts.LoadString(IDS_ROTATION_SFACTOR);
			INPUTMSG inputmsg;
			inputmsg.prompt = prompts;
			inputmsg.PMsg = IDC_ROTATION_ANGLE;// prompting window message
			inputmsg.RMsg = WM_USER_GET_RESPONSE;// Replying window message
			inputmsg.SendingWnd = this;// window sending pMsg
			inputmsg.flag = 0;// flag to interprete message
			m_pWnd->SendMessage(WM_USER_GETINPUT, 0, (LPARAM)&inputmsg);
		}
		break;
	case grid:
	case datumtransformation:
	{
		m_pDoc->OnSettingsReferenceellipsoid();
		prompts.LoadString(IDS_COMMON_POINTS);

		INPUTMSG inputmsg;
		inputmsg.prompt = prompts;
		inputmsg.PMsg = IDC_COMMON_POINTS;//  message
		inputmsg.RMsg = WM_USER_GET_RESPONSE;// Replying window mprompting windowessage
		inputmsg.SendingWnd = this;// window sending pMsg
		inputmsg.flag = 0;// flag to interprete message
		m_pWnd->SendMessage(WM_USER_GETINPUT, 0, (LPARAM)&inputmsg);
	}
	}
}

void CListViews::ComputeGeographics(double a, double e, double &x, double &y, double &z, double &lat, double &lon, double &h)
{
	double tanP, W, RN;
	double p1 = sqrt(x*x + y * y);
	double p0 = z / p1 * (1.0 + e / (1.0 - e));
	double dp = atan(p0);
	int iter = 0;
	do
	{
		p0 = dp;
		W = sqrt(1.0 - e * pow(sin(p0), 2.0));
		RN = a / W;
		tanP = (z + e * RN*sin(p0)) / p1;
		dp = atan(tanP);
		iter++;
	} while ((fabs(p0 - dp) < 1.0e-015) || (iter < 20));
	lat = dp;
	lon = atan(y / x);
	h = p1 / cos(lat) - RN;

}

void CListViews::GetEllipsoids()
{
	CString str;
	CRefEllipsoid refell;
	str.LoadString(IDS_SOURCE_DATUM);
	refell.SetWindowText(str);
	if (refell.DoModal() == IDOK)
	{
		//		m_Ellipsoid = refell.GetName();
		m_as = refell.GetSemiMajorAxis();
		m_fs = refell.GetFlattening();
	}

	str.LoadString(IDS_TARGET_DATUM);
	refell.SetWindowText(str);
	if (refell.DoModal() == IDOK)
	{
		//	m_et = refell.GetName();
		m_at = refell.GetSemiMajorAxis();
		m_ft = refell.GetFlattening();
	}

}

void CListViews::On7parametertransformations()
{
	m_ListType = datumtransformation;
	UpdateList();
	OnEditNewlist();

}

void CListViews::OnUpdate7parmtransformations(CCmdUI* pCmdUI)
{

}

BOOL CListViews::TransForm(double &x, double &y, double &z)
{
	CString str;
	double *M, *M1, *M2, *M3;// M[3][3],M1[3][3], M2[3][3],M3[3][3];
	double *X;//source coordinates vector
	double *Y;//transformed coordinates vecor
	double *K;//translation vecor
	int i, nRow = m_lg.GetRow();
	BOOL OneColIsEmpty = FALSE;
	for (i = 0; i < 3; i++)
		OneColIsEmpty = m_lg.GetTextMatrix(nRow, 3 + i).IsEmpty();
	if (OneColIsEmpty)
		return FALSE;

	X = new double[3];
	Y = new double[3];
	K = new double[3];
	M1 = new double[9];//3x3 matrix M1
	M2 = new double[9];//3x3 matrix M2
	M3 = new double[9];//3x3 matrix M3
	M = new double[9];//3x3 matrix M rotation
	MR3(s2d(m_pListObj->m_Parameters[_T("RotationW")]), M1);// w
	MR1(s2d(m_pListObj->m_Parameters[_T("RotationP")]), M2);// p
	MR2(s2d(m_pListObj->m_Parameters[_T("RotationK")]), M3);// k
	pMATM3(M1, M2, M3, M, 3);

	X[0] = s2d(m_lg.GetTextMatrix(i, 4L));
	X[1] = s2d(m_lg.GetTextMatrix(i, 3L));
	X[2] = s2d(m_lg.GetTextMatrix(i, 5L));
	K[0] = s2d(m_pListObj->m_Parameters[_T("ShiftX")]);
	K[1] = s2d(m_pListObj->m_Parameters[_T("ShiftY")]);
	K[2] = s2d(m_pListObj->m_Parameters[_T("ShiftZ")]);

	pMATM(M, X, Y, 3, 3, 1);
	for (i = 0; i < 3; i++)
		Y[i] = s2d(m_pListObj->m_Parameters[_T("Scale")])*Y[i] + K[i];
	x = Y[0];
	y = Y[1];
	z = Y[2];
	return TRUE;
}


void CListViews::OnMakeShapefile()
{
	long rw = m_lg.GetRow();

	CArray<CTransPoint, CTransPoint&> *trArray = new CArray<CTransPoint, CTransPoint &>();

	for (long i = 0; i < m_lg.GetRows(); i++)
	{
	    CTransPoint transpoint;
		for (long j = 0; j < m_lg.GetCols(); j++)
		{
			if (m_lg.GetTextMatrix(i, j).IsEmpty())
				return;// northing blank?
		}

		CString pID(m_lg.GetTextMatrix(i, 0L));// pointID
		CString loc(m_lg.GetTextMatrix(i, 1L));// location
		double un = s2d(m_lg.GetTextMatrix(i, 2L));// utm northing
		double ue = s2d(m_lg.GetTextMatrix(i, 3L));// utm easting
		CString utmzone = m_lg.GetTextMatrix(i, 4L);// get utm zone
		double nn = s2d(m_lg.GetTextMatrix(i, 5L));// ntm northing
		double ne = s2d(m_lg.GetTextMatrix(i, 6L));// ntm easting
		CString ntmbelt = m_lg.GetTextMatrix(i, 7L);// get ntm belt
		CDms la(m_lg.GetTextMatrix(i, 8L));// latitude
		CDms lo(m_lg.GetTextMatrix(i, 9L));// longitude
		transpoint.index = i;
		transpoint.Lat = la.degrees;
		transpoint.Lon = lo.degrees;
		transpoint.Location = loc;
		transpoint.NTMBelt = ntmbelt;
		transpoint.UTMZone = utmzone;
		transpoint.nxx = ne;
		transpoint.nyy = nn;
		transpoint.uxx = ue;
		transpoint.uyy = un;
		trArray->Add(transpoint);
		}
		m_pWnd->SendMessage(WM_USER_TRANS_PLOT, (WPARAM)m_lg.GetRows(), (LPARAM)trArray);
}


void CListViews::OnUpdateMakeShapefile(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_ListType == utmntmgeo);
	// TODO: Add your command update UI handler code here
}
#pragma endregion


void CListViews::OnTimer(UINT_PTR nIDEvent)
{
	//AfxMessageBox(_T("Timer Event"));
	// TODO: Add your message handler code here and/or call default
//	GetCellStates();
	m_pDoc->SetModifiedFlag();

	CFormView::OnTimer(nIDEvent);
}


void CListViews::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default

	CFormView::OnChar(nChar, nRepCnt, nFlags);
}


void CListViews::OnBtnCelltext()
{
	CAngleReduction ar;
	if (ar.DoModal() == IDOK)
	{
		if ((m_lg.GetRow() == GetAngleRow()) && (!m_textString.IsEmpty()))
			m_lg.SetText(( m_textString = ar.m_strMeasured));
	}
}


void CListViews::OnUpdateBtnCelltext(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_ListType == LISTTYPES::traversing);
	// TODO: Add your command update UI handler code here
}
