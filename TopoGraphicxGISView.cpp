//namespace TopoGraphicxGIS {

// TopoGraphicxGISView.cpp : implementation of the CTopoGraphicxGISView class
//
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#include "stdafx.h"

#ifndef SHARED_HANDLERS
#include "TopoGraphicxGIS.h"
#endif
#include "MainFrm.h"
#include "TopoFrm.h"
#include "tpms\ShpBorder.h"
#include "ADDlg.h"
#include "tpms\utm convert.h"
#include "tpms\tpms.h"
#include "tpms\geometry.h"
#include "tpms\point3d.h"
#include "tpms\utmzoning.h"
#include "UserDefines.h"
#include "ProjectionControl.h"
#include "MyPropertySheet.h"
#include "LayerObject.h"
#include "tpms/DataObject.h"
#include "XYZCollector.h"
#include "MapObject.h"
#include <msclr\marshal.h>
#include <msclr\event.h>
#include "AttributeDialog.h"
#include "AttributeTable.h"
#include "LayerAttribFields.h"
#include "TopoGraphicxGISView.h"
#include "TopoGraphicxGISDoc.h"
#include "myCMFCRibbonButton.h"
#include "CreateShapeFile.h"
#include "QueryBuilder.h"
#include "ShapefileGeometryTypes.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

/* keyboard Flags */
#define KBD_FLAGS_EXTENDED 0x0100
#define KBD_FLAGS_EXTENDED1 0x0200
#define KBD_FLAGS_DOWN 0x4000
#define KBD_FLAGS_RELEASE 0x8000

/* Pointer Flags */
#define PTR_FLAGS_HWHEEL 0x0400
#define PTR_FLAGS_WHEEL 0x0200
#define PTR_FLAGS_WHEEL_NEGATIVE 0x0100
#define PTR_FLAGS_MOVE 0x0800
#define PTR_FLAGS_DOWN 0x8000
#define PTR_FLAGS_BUTTON1 0x1000 /* left */
#define PTR_FLAGS_BUTTON2 0x2000 /* right */
#define PTR_FLAGS_BUTTON3 0x4000 /* middle */
#define WheelRotationMask 0x01FF

/* Extended Pointer Flags */
#define PTR_XFLAGS_DOWN 0x8000
#define PTR_XFLAGS_BUTTON1 0x0001
#define PTR_XFLAGS_BUTTON2 0x0002

/* Keyboard Toggle Flags */
#define KBD_SYNC_SCROLL_LOCK 0x00000001
#define KBD_SYNC_NUM_LOCK 0x00000002
#define KBD_SYNC_CAPS_LOCK 0x00000004
#define KBD_SYNC_KANA_LOCK 0x00000008

//#pragma warning(pop)
//#pragma warning(push)
#pragma warning(disable : 4192) /* Ignore warnings for types that are duplicated in win32 header files */
#pragma warning(disable : 4146) /* Ignore warnings for use of minus on unsigned types */
#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */
#pragma warning(disable : 4244) /* Ignore warnings for types macro redefinition */
#pragma warning(disable : 6031) /* Ignore warnings for types macro redefinition */
#pragma warning(disable : 4101) /* Ignore warnings for types macro redefinition */

CPointArray m_pointCollect;

		using namespace System;
		using namespace System::Collections;
        using namespace System::Windows::Forms;
		using namespace System::IO;
		using namespace System::Diagnostics;
        using namespace _MapWinGIS;
		using namespace System::Runtime::InteropServices;
		using namespace std;
        using namespace msclr::interop;
		using namespace System::Collections::Generic;
        using namespace System::Linq;
		using namespace System::Json;
		using namespace ProjectionViewer;
		using namespace std;

class CdommyCntrItem;
#pragma region MapaData Defaults

CDMap* CMapObject::m_map = nullptr;
int CMapObject::m_epsgCode = 0;// map projection epsg code
CRect CMapObject::m_mapSelection = CRect(0, 0, 0, 0);// extent of map selection in screen coordinates
LPDISPATCH CMapObject::m_extents = nullptr;// full map extents
CString CMapData::BingApiKey = _T("");
bool CMapData::SHOW::ShowBearing = true;
bool CMapData::SHOW::ShowPoints = true;
bool CMapData::SHOW::ShowPointLabels = true;
bool CMapData::SHOW::ShowLength = true;
bool CMapData::SHOW::ShowTotalLength = true;
bool CMapData::SHOW::ShowArea = true;
bool CMapData::SHOW::ShowMapCoordinates = true;
bool CMapData::SHOW::ShowEditorCoordinates = true;
bool CMapData::SHOW::ShowScaleBar = true;
bool CMapData::SHOW::ShowZoombar = true;
bool CMapData::SHOW::ShowRedrawTime = true;

int CMapData::ANGLE::AngleFormat = (int)_MapWinGIS::tkAngleFormat::afDegrees;
int CMapData::ANGLE::BearingType = (int)_MapWinGIS::tkBearingType::btAbsolute;
int CMapData::UNITS::LengthUnit = (int)_MapWinGIS::tkLengthDisplayMode::ldmMetric;
int CMapData::UNITS::AreaUnit = (int)_MapWinGIS::tkAreaDisplayMode::admMetric;
int CMapData::UNITS::AngleUnit = (int)_MapWinGIS::tkAngleFormat::afDegrees;
int CMapData::UNITS::MapAngleUnit = (int)_MapWinGIS::tkAngleFormat::afDegrees;
int CMapData::UNITS::ScalebarUnit = (int)_MapWinGIS::tkScalebarUnits::GoogleStyle;

int CMapData::PRECISION::AnglePrecision = 3;
int CMapData::PRECISION::LengthPrecision = 3;
int CMapData::PRECISION::AreaPrecision = 3;
int CMapData::PRECISION::MapAnglePrecision = 3;

LONGLONG ld = CMapData::GetIPAdd();
//EData ed; 
//ed.ed = ld;
DWORD CMapData::PROXYADD::ProxyAdd = LOWORD(ld);// ed.Aggregate.lowword;
DWORD CMapData::PROXYADD::Port = HIWORD(ld);    // ed.Aggregate.highword;

COLORREF CMapData::COLOR::FillColor = RGB(0, 0, 0);
COLORREF CMapData::COLOR::LineColor = RGB(0, 0, 0);
COLORREF CMapData::COLOR::FillTransparency = RGB(0, 0, 0);
COLORREF CMapData::COLOR::BackColour = RGB(255, 255, 255);

int CMapData::STYLES::LineWidth = 1;
int CMapData::STYLES::LineStyle = 1;
int CMapData::STYLES::ZoomBehaviour = (int)_MapWinGIS::tkZoomBehavior::zbDefault;
int CMapData::STYLES::AnimationOnZooming = 1;
int CMapData::STYLES::ReuseTileBuffer = 1;
int CMapData::STYLES::ZoomBoxStyle = (int)_MapWinGIS::tkZoomBoxStyle::zbsBlue;
int CMapData::STYLES::MouseWheelDirection = 1;
int CMapData::STYLES::ResizeBehaviour = (int)_MapWinGIS::tkResizeBehavior::rbClassic;
int CMapData::STYLES::InertiaOnPanning = 1;
int CMapData::STYLES::ProjectionMismatch = 1;
int CMapData::STYLES::ProjectionAbsence = 1;


#pragma endregion

// CTopoGraphicxGISView

IMPLEMENT_DYNCREATE(CTopoGraphicxGISView, CFormView)

	BEGIN_MESSAGE_MAP(CTopoGraphicxGISView, CFormView)
		ON_WM_CONTEXTMENU()
		ON_WM_RBUTTONUP()
		ON_WM_LBUTTONDBLCLK()
		ON_WM_LBUTTONDOWN()
		ON_WM_MOUSEMOVE()
		ON_WM_RBUTTONDOWN()
		ON_WM_MOUSEMOVE()
		ON_WM_COPYDATA()
		ON_WM_SIZE()
		ON_WM_CREATE()
		ON_WM_TIMER()
		ON_COMMAND(ID_FILE_PRINT, &CTopoGraphicxGISView::OnFilePrint)
		ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
		ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CTopoGraphicxGISView::OnFilePrintPreview)
		ON_COMMAND(ID_FILE_PRINT_SETUP, &CTopoGraphicxGISView::OnFilePrintSetup)
		ON_COMMAND(ID_EDIT_COPY, &CTopoGraphicxGISView::OnEditCopy)
		ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, &CTopoGraphicxGISView::OnUpdateEditCopy)
		ON_COMMAND(ID_EXPORT_TOEXCELWORKSHOP, &CTopoGraphicxGISView::OnExportToexcelworkshop)
		ON_UPDATE_COMMAND_UI(ID_EXPORT_TOEXCELWORKSHOP, &CTopoGraphicxGISView::OnUpdateExportToexcelworkshop)
		ON_COMMAND(ID_HELP_KEYBOARDMAP, &CTopoGraphicxGISView::OnHelpKeyboardmap)
		ON_COMMAND(ID_ZOOM_PAN, &CTopoGraphicxGISView::OnZoomPan)
		ON_COMMAND(ID_ZOOM_OUT, &CTopoGraphicxGISView::OnZoomOut)
		ON_COMMAND(ID_ZOOM_IN, &CTopoGraphicxGISView::OnZoomIn)
		ON_COMMAND(ID_ZOOM_EXTENT, &CTopoGraphicxGISView::OnZoomExtent)
		ON_COMMAND(ID_ZOOM_SELECTED, &CTopoGraphicxGISView::OnZoomSelected)
		ON_COMMAND(ID_ZOOM_PREVIOUS, &CTopoGraphicxGISView::OnZoomPrevious)
		ON_COMMAND(ID_ZOOM_NEXT, &CTopoGraphicxGISView::OnZoomNext)
		ON_COMMAND(ID_ZOOM_LAYER, &CTopoGraphicxGISView::OnZoomLayer)
		ON_COMMAND(ID_ZOOM_SELECT, &CTopoGraphicxGISView::OnZoomSelect)
		ON_COMMAND(ID_ZOOM_TOPOINT, &CTopoGraphicxGISView::OnZoomTopoint)
		ON_COMMAND(ID_ZOOM_ARROW, &CTopoGraphicxGISView::OnZoomArrow)
 		ON_COMMAND(ID_EDIT_EXITCURSOR, &CTopoGraphicxGISView::OnEditExitcursor)
		ON_COMMAND(ID_ZOOM_MAXEXTENT, &CTopoGraphicxGISView::OnZoomMaxextent)
		ON_MESSAGE(WM_USER_ZOOMPERCENT, &CTopoGraphicxGISView::OnZoomPercent)
		ON_MESSAGE(WM_USER_ZOOMSETTINGS, &CTopoGraphicxGISView::OnZoomSettings)
		ON_MESSAGE(WM_USER_ZOOMTOPOINT, &CTopoGraphicxGISView::OnPointZoomToPoint)
		ON_MESSAGE(WM_USER_POINTPLOTTING, &CTopoGraphicxGISView::OnShapePlotting)
		ON_MESSAGE(WM_USER_DRAW_GEOMETRIES, &CTopoGraphicxGISView::GeometriesPlotting)
		ON_MESSAGE(WM_USER_DRAW_ROADPATTERNS, &CTopoGraphicxGISView::RoadTypesPlotting)
		ON_MESSAGE(WM_USER_TOOLS_TILESPROVIDER, &CTopoGraphicxGISView::OnTilesProvider)// Tiles Provider
		ON_MESSAGE(WM_USER_TRANS_PLOT, &CTopoGraphicxGISView::OnTransPlot)
		ON_COMMAND(ID_PANEL_LEGEND, &CTopoGraphicxGISView::OnPanelLegend)
		ON_UPDATE_COMMAND_UI(ID_PANEL_LEGEND, &CTopoGraphicxGISView::OnUpdatePanelLegend)
		ON_COMMAND(ID_PANEL_MAPPREVIEW, &CTopoGraphicxGISView::OnPanelMappreview)
		ON_UPDATE_COMMAND_UI(ID_PANEL_MAPPREVIEW, &CTopoGraphicxGISView::OnUpdatePanelMappreview)
		ON_COMMAND(ID_PANEL_SCALEBAR, &CTopoGraphicxGISView::OnPanelScalebar)
		ON_UPDATE_COMMAND_UI(ID_PANEL_SCALEBAR, &CTopoGraphicxGISView::OnUpdatePanelScalebar)
		ON_COMMAND(ID_MEASURE_DISTANCE, &CTopoGraphicxGISView::OnMeasureDistance)
		ON_UPDATE_COMMAND_UI(ID_MEASURE_DISTANCE, &CTopoGraphicxGISView::OnUpdateMeasureDistance)
		ON_UPDATE_COMMAND_UI(ID_MEASURE_AREA, &CTopoGraphicxGISView::OnUpdateMeasureArea)
		ON_COMMAND(ID_MEASURE_AREA, &CTopoGraphicxGISView::OnMeasureArea)
		ON_COMMAND(ID_DRAW_LINE, &CTopoGraphicxGISView::OnDrawLine)
		ON_COMMAND(ID_DRAW_RECTANGLE, &CTopoGraphicxGISView::OnDrawRectangle)
		ON_COMMAND(ID_DRAW_CIRCLE, &CTopoGraphicxGISView::OnDrawCircle)
		ON_COMMAND(ID_DRAW_POLYLINE, &CTopoGraphicxGISView::OnDrawPolyline)
		ON_COMMAND(ID_DRAW_POLYGON, &CTopoGraphicxGISView::OnDrawPolygon)
		ON_COMMAND(ID_DRAW_POINT, &CTopoGraphicxGISView::OnDrawPoint)
		ON_MESSAGE(WM_USER_DATAPLOT, &CTopoGraphicxGISView::OnDataPlot)
		ON_COMMAND(ID_MEASURING_UNDOPOINT, &CTopoGraphicxGISView::OnMeasuringUndopoint)
		ON_COMMAND(ID_MEAS_SHOWLENGTH, &CTopoGraphicxGISView::OnMeasShowlength)
		ON_UPDATE_COMMAND_UI(ID_MEAS_SHOWLENGTH, &CTopoGraphicxGISView::OnUpdateMeasShowlength)
		ON_COMMAND(ID_MEAS_SHOWBRG, &CTopoGraphicxGISView::OnMeasShowbrg)
		ON_UPDATE_COMMAND_UI(ID_MEAS_SHOWBRG, &CTopoGraphicxGISView::OnUpdateMeasShowbrg)
		ON_COMMAND(ID_UNIT_METRIC, &CTopoGraphicxGISView::OnUnitLength)
		ON_UPDATE_COMMAND_UI(ID_UNIT_METRIC, &CTopoGraphicxGISView::OnUpdateUnitLength)
		ON_COMMAND(ID_UNIT_AMERICAN, &CTopoGraphicxGISView::OnUnitLength)
		ON_UPDATE_COMMAND_UI(ID_UNIT_AMERICAN, &CTopoGraphicxGISView::OnUpdateUnitLength)
		ON_COMMAND(ID_ANGLEFORMAT_DEGREES, &CTopoGraphicxGISView::OnAngleformat)
		ON_UPDATE_COMMAND_UI(ID_ANGLEFORMAT_DEGREES, &CTopoGraphicxGISView::OnUpdateAngleformat)
		ON_COMMAND(ID_ANGLEFORMAT_MINUTES, &CTopoGraphicxGISView::OnAngleformat)
		ON_UPDATE_COMMAND_UI(ID_ANGLEFORMAT_MINUTES, &CTopoGraphicxGISView::OnUpdateAngleformat)
		ON_COMMAND(ID_ANGLEFORMAT_SECONDS, &CTopoGraphicxGISView::OnAngleformat)
		ON_UPDATE_COMMAND_UI(ID_ANGLEFORMAT_SECONDS, &CTopoGraphicxGISView::OnUpdateAngleformat)
		ON_COMMAND(ID_MEASURING_PERSISTENCE, &CTopoGraphicxGISView::OnMeasuringPersistence)
		ON_UPDATE_COMMAND_UI(ID_MEASURING_PERSISTENCE, &CTopoGraphicxGISView::OnUpdateMeasuringPersistence)
		ON_COMMAND(ID_MEASURING_SETTINGS, &CTopoGraphicxGISView::OnMeasuringSettings)
		ON_COMMAND(ID_ZOOM_NONE, &CTopoGraphicxGISView::OnZoomNone)
		ON_UPDATE_COMMAND_UI(ID_ZOOM_NONE, &CTopoGraphicxGISView::OnUpdateZoomNone)
		ON_MESSAGE(WM_USER_CHANGE_OBJECT_PROPERTIES, &CTopoGraphicxGISView::OnChangeObjectProps)
		ON_MESSAGE(WM_USER_APPLY_MAPSETTINGS, &CTopoGraphicxGISView::OnApplyMapSettings)
		ON_MESSAGE(WM_USER_PROJECTION_DETAILS, &CTopoGraphicxGISView::OnProjectionSelected)
		ON_COMMAND(ID_MAPOBJECT_EDITSHAPE, &CTopoGraphicxGISView::OnMapobjectEditshape)
		ON_COMMAND(ID_MAPOBJECT_ADDSHAPE, &CTopoGraphicxGISView::OnMapobjectAddshape)
		ON_UPDATE_COMMAND_UI(ID_MAPOBJECT_ADDSHAPE, &CTopoGraphicxGISView::OnUpdateMapobjectAddshape)
		ON_COMMAND(ID_MAPOBJECT_REMSHAPE, &CTopoGraphicxGISView::OnMapobjectRemshape)
		ON_UPDATE_COMMAND_UI(ID_MAPOBJECT_REMSHAPE, &CTopoGraphicxGISView::OnUpdateMapobjectRemshape)
		ON_COMMAND(ID_MAPSETEXTENTS, &CTopoGraphicxGISView::OnSetMapExtents)
		ON_UPDATE_COMMAND_UI(ID_MAPSETEXTENTS, &CTopoGraphicxGISView::OnUpdateSetMapExtents)
		ON_COMMAND(ID_MAPOBJECT_INSERTSHAPE, &CTopoGraphicxGISView::OnMapobjectInsertshape)
		ON_UPDATE_COMMAND_UI(ID_MAPOBJECT_INSERTSHAPE, &CTopoGraphicxGISView::OnUpdateMapobjectInsertshape)
		ON_COMMAND(ID_MAPOBJ_MARKED_POINTS, &CTopoGraphicxGISView::OnMapobjMarkedPoints)
		ON_COMMAND(ID_CLEAR_ALL_LAYERS, &CTopoGraphicxGISView::OnClearAllLayers)
		ON_UPDATE_COMMAND_UI(ID_CLEAR_ALL_LAYERS, &CTopoGraphicxGISView::OnUpdateClearAllLayers)
		ON_COMMAND(ID_TOOLS_LOADPARCELDATA, &CTopoGraphicxGISView::OnToolsLoadparceldata)
		ON_COMMAND(ID_TOOLS_CALCULATOR, &CTopoGraphicxGISView::OnToolCalculator)
		ON_COMMAND(ID_TOOLS_PROJECTION, &CTopoGraphicxGISView::OnToolsProjection)
		ON_UPDATE_COMMAND_UI(ID_TOOLS_PROJECTION, &CTopoGraphicxGISView::OnUpdateToolsProjection)
		ON_COMMAND(ID_PRINTMAP, &CTopoGraphicxGISView::OnPrintmap)
		ON_UPDATE_COMMAND_UI(ID_PRINTMAP, &CTopoGraphicxGISView::OnUpdatePrintmap)
		ON_COMMAND(ID_COLLECTPOINTXYZ, &CTopoGraphicxGISView::OnCollectpointxyz)
		ON_UPDATE_COMMAND_UI(ID_COLLECTPOINTXYZ, &CTopoGraphicxGISView::OnUpdateCollectpointxyz)
		ON_COMMAND(ID_BTN_LISTXYZ, &CTopoGraphicxGISView::OnBtnListxyz)
		ON_UPDATE_COMMAND_UI(ID_BTN_LISTXYZ, &CTopoGraphicxGISView::OnUpdateBtnListxyz)
		ON_COMMAND(ID_BTN_POINTLIST_MODE, &CTopoGraphicxGISView::OnBtnPointlistMode)
		ON_COMMAND(ID_BTN_COORDINATES, &CTopoGraphicxGISView::OnBtnCoordinates)
		ON_COMMAND(ID_PROJECTION_SETPARAMETERS, &CTopoGraphicxGISView::OnProjectionSetparameters)
		ON_COMMAND(ID_UNDO, &CTopoGraphicxGISView::OnUndo)
	//	ON_BN_CLICKED(IDBUTTON8, &CTopoGraphicxGISView::OnButtonClick)
		ON_COMMAND(ID_RIB_SHOW_ATTRIBUTETABLE, &CTopoGraphicxGISView::OnRibShowAttributetable)
		ON_COMMAND(ID_BTN_PLOTPOINT, &CTopoGraphicxGISView::OnBtnPlotpoint)
		ON_UPDATE_COMMAND_UI(ID_BTN_PLOTPOINT, &CTopoGraphicxGISView::OnUpdateBtnPlotpoint)
		ON_COMMAND(ID_MAPOBJECT_REMLAYER, &CTopoGraphicxGISView::OnMapobjectRemlayer)
		ON_COMMAND(ID_MAPOBJECT_ADDLAYER, &CTopoGraphicxGISView::OnMapobjectAddlayer)
		ON_COMMAND(ID_MAPOBJECT_ADDGRID, &CTopoGraphicxGISView::OnMapobjectAddgrid)
		ON_COMMAND(ID_MAPOBJECT_ADDIMAGE, &CTopoGraphicxGISView::OnMapobjectAddimage)
		ON_COMMAND(ID_MAPOBJECT_ADDRASTERLAYER, &CTopoGraphicxGISView::OnMapobjectAddrasterlayer)
		ON_UPDATE_COMMAND_UI(ID_MAPOBJECT_ADDGRID, &CTopoGraphicxGISView::OnUpdateMapobjectAddgrid)
		ON_UPDATE_COMMAND_UI(ID_MAPOBJECT_ADDIMAGE, &CTopoGraphicxGISView::OnUpdateMapobjectAddimage)
		ON_UPDATE_COMMAND_UI(ID_MAPOBJECT_ADDRASTERLAYER, &CTopoGraphicxGISView::OnUpdateMapobjectAddrasterlayer)
		ON_COMMAND(ID_BTN_IDENTITY, &CTopoGraphicxGISView::OnBtnIdentity)
		ON_UPDATE_COMMAND_UI(ID_BTN_IDENTITY, &CTopoGraphicxGISView::OnUpdateBtnIdentity)
		ON_COMMAND(ID_MAP_REDO, &CTopoGraphicxGISView::OnMapRedo)
		ON_UPDATE_COMMAND_UI(ID_MAP_REDO, &CTopoGraphicxGISView::OnUpdateMapRedo)
		ON_COMMAND(ID_MAP_UNDO, &CTopoGraphicxGISView::OnMapUndo)
		ON_UPDATE_COMMAND_UI(ID_MAP_UNDO, &CTopoGraphicxGISView::OnUpdateMapUndo)
		ON_COMMAND(ID_BTN_TILES, &CTopoGraphicxGISView::OnBtnTiles)
		ON_UPDATE_COMMAND_UI(ID_BTN_TILES, &CTopoGraphicxGISView::OnUpdateBtnTiles)
		ON_COMMAND_RANGE(IDR_MENU_ITEM_1, IDR_MENU_ITEM_LAST, &CTopoGraphicxGISView::OnTilesProviderRange)// Tiles Provider
		ON_UPDATE_COMMAND_UI_RANGE(IDR_MENU_ITEM_1, IDR_MENU_ITEM_LAST, &CTopoGraphicxGISView::OnUpdateTilesProviderRange)
		ON_COMMAND_RANGE(IDR_MENU_SCALE_100, IDR_MENU_SCALE_LAST, &CTopoGraphicxGISView::OnScaleSelection)
		ON_UPDATE_COMMAND_UI_RANGE(IDR_MENU_SCALE_CUR, IDR_MENU_SCALE_LAST, &CTopoGraphicxGISView::OnUpdateScaleSelection)
		ON_COMMAND(ID_MAPOBJECT_ADDVECTORLAYER, &CTopoGraphicxGISView::OnMapobjectAddvectorlayer)
		ON_COMMAND(ID_MAPOBJECT_ADDLAYER_FROMDB, &CTopoGraphicxGISView::OnMapobjectAddlayerFromdb)
		ON_COMMAND(ID_MAPOBJECT_CREATENEW, &CTopoGraphicxGISView::OnMapobjectCreatenew)
		ON_COMMAND(ID_OBJECT_FILLCOLOR, &CTopoGraphicxGISView::OnObjectFillColor)
		ON_COMMAND(ID_LEGOP_SAVELAYER_STYLE, &CTopoGraphicxGISView::OnLegopSavelayerStyle)
		ON_COMMAND(ID_LEGOP_LOADLAYERSTYLE, &CTopoGraphicxGISView::OnLegopLoadlayerstyle)
		ON_COMMAND(ID_LEGOP_OPENFILELOCATION, &CTopoGraphicxGISView::OnLegopOpenfilelocation)
		ON_COMMAND(ID_LEGOP_PROPERTIES, &CTopoGraphicxGISView::OnLayerProperties)
		ON_COMMAND(ID_EDITORMENU_PARALLELTOTHIS, &CTopoGraphicxGISView::OnEditormenuParalleltothis)
		ON_COMMAND(ID_EDITORMENU_PERPENDICULARTOTHIS, &CTopoGraphicxGISView::OnEditormenuPerpendiculartothis)
		ON_COMMAND(ID_HIGHLIGHTING_ALLLAYERS, &CTopoGraphicxGISView::OnHighlightingAlllayers)
		ON_COMMAND(ID_HIGHLIGHTING_CURRENTLAYER, &CTopoGraphicxGISView::OnHighlightingCurrentlayer)
		ON_COMMAND(ID_HIGHLIGHTING_NOLAYER, &CTopoGraphicxGISView::OnHighlightingNolayer)
		ON_COMMAND(ID_EDITORMENU_FINISHOPERATIONS, &CTopoGraphicxGISView::OnEditormenuFinishoperations)
		ON_COMMAND(ID_EDITORMENU_CLEARSNAPLINES, &CTopoGraphicxGISView::OnEditormenuClearsnaplines)
		ON_COMMAND(ID_EDITORMENU_CANCEL, &CTopoGraphicxGISView::OnEditormenuCancel)
			ON_COMMAND(ID_SNAPTOTARGETS_VERTICES, &CTopoGraphicxGISView::OnSnaptotargetsVertices)
			ON_COMMAND(ID_SNAPTOTARGETS_SEGMENTS, &CTopoGraphicxGISView::OnSnaptotargetsSegments)
			ON_COMMAND(ID_SNAPTOTARGETS_LINESANDSEGMENTS, &CTopoGraphicxGISView::OnSnaptotargetsLinesandsegments)
			ON_COMMAND(ID_SNAPSOURCES_ALLLAYERS, &CTopoGraphicxGISView::OnSnapsourcesAlllayers)
			ON_COMMAND(ID_SNAPSOURCES_CURRENTLAYER, &CTopoGraphicxGISView::OnSnapsourcesCurrentlayer)
			ON_COMMAND(ID_SNAPSOURCES_NOLAYER, &CTopoGraphicxGISView::OnSnapsourcesNolayer)
			ON_COMMAND(ID_SNAPPING_AUTOCLEARSNAPLINES, &CTopoGraphicxGISView::OnSnappingAutoclearsnaplines)
			ON_COMMAND(ID_EDITORMENU_BEARINGFROMTHIS, &CTopoGraphicxGISView::OnEditormenuBearingfromthis)
			ON_COMMAND(ID_EDITORMENU_DISTANCEFROMTHIS, &CTopoGraphicxGISView::OnEditormenuDistancefromthis)
			ON_COMMAND(ID_EDITORMENU_UNDOPOINT, &CTopoGraphicxGISView::OnEditormenuUndopoint)
			ON_COMMAND(ID_ADDSHAPE_SHOWBEARING, &CTopoGraphicxGISView::OnAddshapeShowbearing)
			ON_COMMAND(ID_ADDSHAPE_SHOWDISTANCE, &CTopoGraphicxGISView::OnAddshapeShowdistance)
			ON_COMMAND(ID_ANGLEFORMAT_DEGREES33252, &CTopoGraphicxGISView::OnAngleformatDegrees33252)
			ON_COMMAND(ID_ANGLEFORMAT_MINUTES33253, &CTopoGraphicxGISView::OnAngleformatMinutes33253)
			ON_COMMAND(ID_ANGLEFORMAT_SECONDS33254, &CTopoGraphicxGISView::OnAngleformatSeconds33254)
			ON_COMMAND(ID_DISTANCEUNIT_METRIC, &CTopoGraphicxGISView::OnDistanceunitMetric)
			ON_COMMAND(ID_DISTANCEUNIT_AMERICAN, &CTopoGraphicxGISView::OnDistanceunitAmerican)
			ON_COMMAND(ID_ADDSHAPE_SHOWAREA, &CTopoGraphicxGISView::OnAddshapeShowarea)
			ON_COMMAND(ID_ANGLEFORMAT_RADIANS33260, &CTopoGraphicxGISView::OnAngleformatRadians33260)
			ON_COMMAND(ID_ANGLEFORMAT_RADIANS, &CTopoGraphicxGISView::OnAngleformatRadians)
			ON_UPDATE_COMMAND_UI(ID_ADDSHAPE_SHOWBEARING, &CTopoGraphicxGISView::OnUpdateAddshapeShowbearing)
			ON_UPDATE_COMMAND_UI(ID_ADDSHAPE_SHOWAREA, &CTopoGraphicxGISView::OnUpdateAddshapeShowarea)
			ON_UPDATE_COMMAND_UI(ID_ADDSHAPE_SHOWDISTANCE, &CTopoGraphicxGISView::OnUpdateAddshapeShowdistance)
			ON_UPDATE_COMMAND_UI(ID_ANGLEFORMAT_DEGREES33252, &CTopoGraphicxGISView::OnUpdateAngleformatDegrees33252)
			ON_UPDATE_COMMAND_UI(ID_ANGLEFORMAT_SECONDS33254, &CTopoGraphicxGISView::OnUpdateAngleformatSeconds33254)
			ON_UPDATE_COMMAND_UI(ID_ANGLEFORMAT_RADIANS, &CTopoGraphicxGISView::OnUpdateAngleformatRadians)
			ON_UPDATE_COMMAND_UI(ID_ANGLEFORMAT_MINUTES33253, &CTopoGraphicxGISView::OnUpdateAngleformatMinutes33253)
			ON_UPDATE_COMMAND_UI(ID_DISTANCEUNIT_METRIC, &CTopoGraphicxGISView::OnUpdateDistanceunitMetric)
			ON_UPDATE_COMMAND_UI(ID_DISTANCEUNIT_AMERICAN, &CTopoGraphicxGISView::OnUpdateDistanceunitAmerican)
			ON_COMMAND(ID_CHK_COMLIB, &CTopoGraphicxGISView::OnChkComlib)
			ON_COMMAND(ID_CHECK_SURFACE, &CTopoGraphicxGISView::OnCheckSurface)
			ON_UPDATE_COMMAND_UI(ID_CHK_COMLIB, &CTopoGraphicxGISView::OnUpdateChkComlib)
	//		ON_COMMAND(ID_HELP_TOPOGRAPHICXHELP, &CTopoGraphicxGISView::OnHelpTopographicxhelp)
			ON_COMMAND(ID_EXPORT_TOKML, &CTopoGraphicxGISView::OnExportTokml)
			ON_COMMAND(ID_BTN_TOKML, &CTopoGraphicxGISView::OnBtnTokml)
			ON_COMMAND(ID_BTN_EXPRESS, &CTopoGraphicxGISView::OnBtnExpress)
			ON_COMMAND(ID_BTN_RURALROAD, &CTopoGraphicxGISView::OnBtnRuralroad)
			ON_COMMAND(ID_BTN_IMPFROMCSV, &CTopoGraphicxGISView::OnBtnImpfromcsv)
			ON_COMMAND(ID_ZOOM_POINT, &CTopoGraphicxGISView::OnZoomPoint)
			ON_COMMAND(ID_BTN_POINT, &CTopoGraphicxGISView::OnBtnPoint)
			ON_COMMAND(ID_SELECT_BYREC, &CTopoGraphicxGISView::OnSelectByRect)
			ON_COMMAND(ID_SELECT_BYPOLY, &CTopoGraphicxGISView::OnSelectByPoly)
			//ID_BTN_SELECT
			ON_UPDATE_COMMAND_UI(ID_SELECT_BYREC, &CTopoGraphicxGISView::OnUpdateSelectByRect)
			ON_UPDATE_COMMAND_UI(ID_SELECT_BYPOLY, &CTopoGraphicxGISView::OnUpdateSelectByPoly)
			ON_COMMAND(ID_BTN_SELECT, &CTopoGraphicxGISView::OnBtnSelect)
			ON_WM_CHAR()
			END_MESSAGE_MAP()

// CTopoGraphicxGISView construction/destruction
/*
void CXXView::DrawImage(CString filePath)
	{
		m_Map.RemoveAllLayers(); 
		MapWinGIS::IImagePtr pImage;
		pImage.CreateInstance(__uuidof(MapWinGIS::Image));
		pImage->Open(_bstr_t(filePath),MapWinGIS::USE_FILE_EXTENSION,TRUE,NULL);
		m_Map.AddLayer(pImage,true); 
		Invalidate();
	}
9、shp
void CXXView::DrawShp(CString filePath)
	{
		// shp
        m_Map.RemoveAllLayers(); 
		TopoGraphicxGIS::IShapefilePtr pShapefilebound;
		pShapefilebound.CreateInstance(__uuidof(MapWinGIS::Shapefile));
		pShapefilebound->Open(_bstr_t(filePath),false);
		m_Map.AddLayer(pShapefilebound,true);
		Invalidate();
		
	}
    */
	CTopoGraphicxGISView::CTopoGraphicxGISView() : CFormView(IDD_TOPOGRAPHICXVIEW)
		, m_ConvertToLatLon(false)
		, m_collectPointsXYZ(false)
		, m_epsgCode(0)
		, m_WKT(_T(""))
		, m_chkShowLength(0)
		, m_chkShowTotalLength(0)
		, m_chkShowPoints(0)
		, m_chkShowPointLabels(0)
		, m_cboLengthUnits(0)
		, m_udLengthPrecision(0)
		, m_cboAreaUnits(0)
		, m_udAreaPrecision(0)
		, m_chkShowBearing(0)
		, m_cboBearingType(0)
		, m_udBearingPrecision(0)
		, m_cboAngleFormat(0)
		, m_clpLineColor(0)
		, m_clpFillColor(0)
		, m_fillTransparency(0)
		, m_cboLineStyle(0)
		, m_layerHandle(-1)
		, m_pointNameID(-1)
		, m_pointDescID(-1)
		, m_pointXID(-1)
		, m_pointYID(-1)
		, m_markPoints(false)
		, m_Persistence(true)
		, m_coorInput(nullptr)
		, m_bHeader(true)
		, m_nMenuID(IDR_MENU_ITEM_1)
		, m_bEndMouseResponse(true)
		, m_inputNo(2)
		, m_pxMax(0)
		, m_pxMin(0)
		, m_pyMax(0)
		, m_pyMin(0)
		, m_nTileProvider(0)
		, m_ProjectionIsSet(false)
		, m_NumberOfLayers(0)
		, m_ShowArea(true)
		, m_ShowBearing(true)
		, m_ShowDistance(true)
		, m_useProjViewLib(true)
		, m_ProjectionLibActive(false)
		, m_nAngleFormat(0)
		, m_DistanceUnit(0)
 		{
			 m_ShapefileType = safe_cast<_MapWinGIS::ShpfileType>(0);
			 m_GeometryType = safe_cast<GeometryDrawingType>(0);
			 m_SelExtents = nullptr;
			 m_nProjectionType = (int)_MapWinGIS::tkMapProjection::PROJECTION_NONE;
			 m_tiles = NULL;
			 m_Measuring = NULL;
			 m_TileProviders = NULL;
			 m_dpInput = NULL;
		}

CTopoGraphicxGISView::~CTopoGraphicxGISView()
{
	//m_udList->ClearForLayer(m_layerHandle);
}

int CTopoGraphicxGISView::OnCreate(LPCREATESTRUCT lpCreateStruct)
    {
    if (CFormView::OnCreate(lpCreateStruct) == -1)
        return -1;
    theApp.m_pDrawingView = this;

    return 0;
    }

void CTopoGraphicxGISView::DoDataExchange(CDataExchange* pDX)
{
    CFormView::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_MAP1, m_map);
}

void CTopoGraphicxGISView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	m_pApp = (CTopoGraphicxGISApp*)AfxGetApp();	
	m_pDoc = GetDocument();
	m_pWnd = (CMainFrame*)AfxGetMainWnd();
    m_pApp->m_pDrawingView = this;
	m_pointCollect.SetSize(0);
	m_pWnd->m_wndLegendView.ShowWindow(SW_NORMAL);
	m_pWnd->m_wndMapPanel.ShowWindow(SW_NORMAL);
    using namespace System::Windows::Input;

    
#pragma region MapSettings
    m_globalSettings.CreateInstance(__uuidof(_MapWinGIS::GlobalSettings));
	m_globalSettings->put_AllowProjectionMismatch(VARIANT_BOOL(1));
	m_globalSettings->put_ReprojectLayersOnAdding(VARIANT_BOOL(1));
	m_globalSettings->BingApiKey = _bstr_t("K6dNy2rGbSxQhwctljkC~LM8lwB5aw7KHvsFdWYwH9A~AjfmcICCJxUbo8Ez-_wboJi1IInG20aaVWWhaFlSJrRfriZ7CTzckSBs7jjxPdWd");

	CMapObject::m_map = &m_map;
	m_udList.CreateInstance(__uuidof(_MapWinGIS::UndoList));
	m_udList = m_map.GetUndoList();
	m_map.put_Projection(_MapWinGIS::tkMapProjection::PROJECTION_NONE);

	// SetDefaultExtents()
		_MapWinGIS::IExtentsPtr _extents;
		_extents.CreateInstance(__uuidof(_MapWinGIS::Extents));
		_extents->SetBounds(0.0, 0.0, 0.0, 100.0, 100.0, 0.0);
		m_map.put_Extents(_extents);

    m_map.put_GrabProjectionFromData(TRUE);
	m_map.put_TrapRMouseDown(TRUE);
//	m_TrapRightMouseDown = TRUE;
    m_map.put_TileProvider(_MapWinGIS::tkTileProvider::ProviderNone);
	m_map.Put_SendMouseDown(TRUE);
	m_map.Put_SendSelectBoxDrag(VARIANT_BOOL(TRUE));
	m_map.Put_SendSelectBoxFinal(VARIANT_BOOL(TRUE));
	m_map.put_BackColor((long)m_pDoc->m_MapBackColor);

	/*	if (m_layerHandle == -1)
	{// Create empty, unnamed layer
		IShapefilePtr sf;
		sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
		sf->CreateNew(_T(""), _MapWinGIS::ShpfileType::SHP_POLYLINE);
		m_layerHandle = m_map.AddLayer(sf, VARIANT_BOOL(1));
		m_map.ZoomToSelected(m_layerHandle);
	}
*/

	m_shapeEditor.CreateInstance(__uuidof(_MapWinGIS::ShapeEditor));
	m_shapeEditor = m_map.GetShapeEditor();
	
	VARIANT_BOOL doptionsFlag = true;
	m_options.CreateInstance(__uuidof(_MapWinGIS::ShapeDrawingOptions));
	m_options->put_DynamicVisibility(doptionsFlag);
	m_options->put_FrameType(_MapWinGIS::tkLabelFrameType::lfRectangle);
	m_options->AlignPictureByBottom = true;
	CString path(Environment::CurrentDirectory);

	path.Append(_T("\\HelpFiles\\icons\\marker.png"));
	IImagePtr img;
	img.CreateInstance(__uuidof(_MapWinGIS::Image));
	img = OpenMarker(path);

	if (img)
		m_options->put_Picture(img);
	m_options->put_PointType(_MapWinGIS::tkPointSymbolType::ptSymbolPicture);


    #ifdef NDEBUG
    m_map.put_CurrentZoom(1);
    m_map.put_ZoomBarMinZoom(0);
    m_map.put_ZoomBarMaxZoom(100);
    #endif


#pragma endregion

#ifdef NDEBUG
#endif // NDEBUG
	PopulateProvidersMenu();
	isLoadingArchive = true;
	// load archived layers
	LoadLayers();
	isLoadingArchive = false;


}
void CTopoGraphicxGISView::PopulateProvidersMenu()
{

	m_tileMenu.LoadMenu(IDR_MENU_TILES);
	// If there is a menu and it has items, we'll 
	// delete the first one. 
	if (m_tileMenu.GetMenuItemCount() > 0)
	{
		m_tileMenu.DeleteMenu(0, MF_BYPOSITION);
		// force a redraw of the menu bar
	}

	m_tileMenu.AppendMenu(MF_STRING, IDR_MENU_ITEM_1, _T("No Provider"));
	m_tileMenu.AppendMenu(MF_SEPARATOR);
	m_tiles = /*(struct Tiles*)*/m_map.get_Tiles();
    struct _MapWinGIS::ITiles* _tiles = nullptr;
    m_tiles->QueryInterface(IID_ITiles, (void**)&_tiles);

	m_TileProviders.CreateInstance(__uuidof(_MapWinGIS::TileProviders));
	m_TileProviders = _tiles->Providers;

	// Measuring 
	m_Measuring.CreateInstance(__uuidof(_MapWinGIS::Measuring));
	m_Measuring = m_map.GetMeasuring();

	//	m_btnMenu.m_bOSMenu = FALSE;
	CMFCRibbonButton* pButton = DYNAMIC_DOWNCAST(CMFCRibbonButton, m_pWnd->m_wndRibbonBar.FindByID(ID_BTN_TILES));
    // and then the legacy providers
	for (int i = 0; i < m_TileProviders->Count; i++)
	{
		m_tileMenu.AppendMenu(MF_STRING, ++m_nMenuID, CString(m_TileProviders->GetName(i)));

	}

	m_tileMenu.AppendMenu(MF_STRING, ++m_nMenuID, _T("Custom Provider"));
	m_tileMenu.AppendMenu(MF_SEPARATOR);
	m_tileMenu.AppendMenu(MF_STRING, ++m_nMenuID, _T("Set Bing Api Key"));
	m_tileMenu.AppendMenu(MF_SEPARATOR);
	m_tileMenu.AppendMenu(MF_STRING, ++m_nMenuID, _T("Configure Tiles..."));
	pButton->SetMenu(m_tileMenu.GetSafeHmenu(), TRUE, TRUE);


	m_pWnd->m_wndRibbonBar.AdjustLayout();
	m_tiles->Release();
#define IDR_MENU_ITEM_LAST m_nMenuID

}

void CTopoGraphicxGISView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
	int edit = 1, add = 2, others = 3;
	UINT nCommand = 0;
	switch (m_curCursor)
	{
	case _MapWinGIS::tkCursorMode::cmMeasure:
	{

		//if (m_measuringType == _MapWinGIS::tkMeasuringType::MeasureDistance)
		//	;
		//else if (m_measuringType == _MapWinGIS::tkMeasuringType::MeasureArea)
		//	;
		nCommand = IDR_POPUP_EDIT2;
		theApp.GetContextMenuManager()->AddMenu(_T("Measuring Menu"), IDR_POPUP_EDIT2);
	}

		break;
	case _MapWinGIS::tkCursorMode::cmZoomIn:
	case _MapWinGIS::tkCursorMode::cmZoomOut:
		break;
	case _MapWinGIS::tkCursorMode::cmAddShape:
	{
		nCommand = IDR_SHAPE_CONTEXT_MENU_ADD;
		theApp.GetContextMenuManager()->AddMenu(_T("Add Shape Menu"), IDR_SHAPE_CONTEXT_MENU_ADD);
	}
		break;
	case _MapWinGIS::tkCursorMode::cmEditShape:
	{
		nCommand = IDR_SHAPE_CONTEXT_MENU_EDIT;
		theApp.GetContextMenuManager()->AddMenu(_T("Edit Shape Menu"), IDR_SHAPE_CONTEXT_MENU_EDIT);
	}
		break;
	default:
		nCommand = IDR_POPUP_EDIT;
		theApp.GetContextMenuManager()->AddMenu(_T("Edit Menu"), IDR_POPUP_EDIT);
		break;
	}

#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(nCommand, point.x, point.y, this, TRUE);
#endif
}

// CTopoGraphicxGISView diagnostics

#ifdef _DEBUG
void CTopoGraphicxGISView::AssertValid() const
{
	CView::AssertValid();
}

void CTopoGraphicxGISView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CTopoGraphicxGISDoc* CTopoGraphicxGISView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTopoGraphicxGISDoc)));
	return (CTopoGraphicxGISDoc*)m_pDocument;
}
#endif //_DEBUG


// CTopoGraphicxGISView message handlers
void CTopoGraphicxGISView::OnFileOpen()
{
}

BOOL CTopoGraphicxGISView::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
{
     if((int)pCopyDataStruct->dwData ==  800) // change map projection
         {
             m_epsgCode = (long)pCopyDataStruct->lpData;
             m_map.put_Projection(m_epsgCode);
             m_map.Redraw();
         }
     else
         {
	        // TODO: Add your message handler code here and/or call default
	        EData* ed = (EData*)pCopyDataStruct->dwData;
	        int nPoints = ed->flags.sInt;
	        int nDrawType = ed->DInteger.low;
	        int ndataType = ed->DInteger.high;

	        CPoint3d* userData = (CPoint3d*)pCopyDataStruct->lpData;
	        CString pid;

	        if(pWnd->m_hWnd == m_pWnd->m_asHandle)// from astro
		        {
			        ;
		        }
	        else if (pWnd->m_hWnd == m_pWnd->m_DbHandle || pWnd->m_hWnd == m_pWnd->m_DWHandle)
		        {
			        if(ndataType == 0)// point
			        {
				        unsigned long colour = RGB(0,0,0);
				        OnDrawing(userData, nPoints, colour, false);	// 
			        }
			        else if(ndataType == 1 )// line
			        {
				        unsigned long colour = RGB(0,0,0);
				        OnDrawingToMapD(userData, nPoints, colour, false);	// 
			        }
			        else if(ndataType == 2 )// drawdirect
			        {
				        unsigned long colour = RGB(0,0,0);
				        OnDrawingToMap(userData, nPoints, colour, false);	// 
			        }


		        }
	        else if(pWnd->m_hWnd ==  m_pWnd->m_leHandle)// from level
		        {
			        ;
		        }
         }
	return TRUE;

}

void CTopoGraphicxGISView::OnToolCalculator()
{
	CString s;
	Calculator(s, NULL);
}

void CTopoGraphicxGISView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

		if(m_map.m_hWnd == NULL)return;
		if(IsWindow(m_map.m_hWnd))
		{
			CRect rectClient;
			GetClientRect(&rectClient);
			m_map.MoveWindow(rectClient);
			m_map.ZoomToPrev();
		}
}

void CTopoGraphicxGISView::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	theApp.OnHelpProductvalidation();
	//CFormView::OnTimer(nIDEvent);
}
void CTopoGraphicxGISView::OnToolsLoadparceldata()
{
	// TODO: Add your command handler code here
}

#pragma region Edit
void CTopoGraphicxGISView::OnEditCopy()
{
	long width = m_pxMax - m_pxMin;
	IExtentsPtr bx = nullptr;
	bx.CreateInstance(__uuidof(_MapWinGIS::Extents));
	bx->SetBounds(m_pxMin/*left*/, m_pyMin/*bottom*/, 0.0, m_pxMax/*right*/, m_pyMax/*top*/, 0.0);
		
	HBITMAP hBitmap = NULL;

#pragma region SaveToPrintLayout Clipboard
	//below will be true if no selection has been made
	if (m_pxMin == 0.0 || m_pxMax == 0.0 || m_pyMax == 0.0 || m_pyMin == 0.0)
	{
		m_SelExtents = m_map.get_Extents();
		m_SelExtents->QueryInterface(IID_IExtents, (void**)&bx);
		if (bx == nullptr)
		{
			return;
		}

		m_pxMin = bx->GetxMin();
		m_pyMin = bx->GetyMin();
		m_pxMax = bx->GetxMax();
		m_pyMax = bx->GetyMax();
		width = bx->GetWidth();
	}


	IImagePtr image;
	image.CreateInstance(__uuidof(_MapWinGIS::Image));
	image = m_map.SnapShot(bx);
	image->Save(_bstr_t("myTempBitmapFile.bmp"), true, _MapWinGIS::ImageType::BITMAP_FILE, nullptr);

	{	
		CBitmap BmpMap;
		// Load the bitmap from file
		hBitmap = (HBITMAP)LoadImage(NULL, _T("myTempBitmapFile.bmp"), IMAGE_BITMAP, m_pxMax - m_pxMin, m_pyMax - m_pyMin, LR_LOADFROMFILE | LR_CREATEDIBSECTION );
		BmpMap.Attach(hBitmap);

	}
#pragma endregion
		CWnd *pWndPrev, *pWndChild;

#pragma region BringUpPrintLayout
	// activate an application with a window with a specific class name
			// Determine if CPrintLayoutView window exists...
		pWndPrev = FindWindow(NULL, /*_T("CPrintLayoutView")*/ _T("PrintLayout") );
		
		if (pWndPrev == NULL)
		{
			ToolsPrintLayoutlaunch();
			pWndPrev = FindWindow(NULL, /*_T("CPrintLayoutView")*/ _T("PrintLayout"));

		}
		pWndChild = nullptr;
		if (pWndPrev != NULL)
		{
			// If so, does it have any popups?
			pWndChild = pWndPrev->GetLastActivePopup();

			// If iconic, restore the main window 
			if (pWndPrev->IsIconic())
				pWndPrev->ShowWindow(SW_RESTORE);

			// Bring the main window or its popup to the foreground
			pWndChild->SetForegroundWindow();

			// and you are done activating the other application 
		}

#pragma endregion

		if (pWndChild != NULL)
		{		
			BitmapToClipboard(hBitmap, pWndChild->m_hWnd /*m_map.m_hWnd*/);
		    pWndChild->SendMessage(ID_EDIT_PASTE);
		}

}

void CTopoGraphicxGISView::OnUpdateEditCopy(CCmdUI *pCmdUI)
{

}
void CTopoGraphicxGISView::ToolsPrintLayoutlaunch()
{

	STARTUPINFO si;
	PROCESS_INFORMATION pi;

	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	TCHAR szCmdline[] = _T("PrintLayout.exe");

	// Start the child process. 
	if (!CreateProcess(NULL,   // No module name (use command line)
		szCmdline,        // Command line
		NULL,           // Process handle not inheritable
		NULL,           // Thread handle not inheritable
		FALSE,          // Set handle inheritance to FALSE
		0,              // No creation flags
		NULL,           // Use parent's environment block
		NULL,           // Use parent's starting directory 
		&si,            // Pointer to STARTUPINFO structure
		&pi)            // Pointer to PROCESS_INFORMATION structure
		)
	{
		AfxMessageBox(_T("CreateProcess failed (%d).\n"), GetLastError());
		return;
	}

	// Wait until child process exits.
	//WaitForSingleObject(pi.hProcess, INFINITE);

	// Close process and thread handles. 
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
}

#pragma endregion

#pragma region ExportData

void CTopoGraphicxGISView::OnExportToexcelworkshop()
{
//	m_ViewControl->ExportAttributeTableToExcel();
	// TODO: Add your command handler code here
}

void CTopoGraphicxGISView::OnUpdateExportToexcelworkshop(CCmdUI *pCmdUI)
{
//	pCmdUI->Enable(m_ViewControl->ControlVisible);
	// TODO: Add your command update UI handler code here
}

void CTopoGraphicxGISView::OnHelpKeyboardmap()
{
	((CMainFrame*)AfxGetMainWnd())->SendMessage(ID_HELP_KEYBOARDMAP);
}
#pragma endregion

#pragma region DrawingToMap
// OnDrawingToMap is called from a client or through OnCopyData
_MapWinGIS::ShpfileType CTopoGraphicxGISView::GetShapeType(CString pointId)
{
	if (pointId.CompareNoCase(_T("Point")) == 0)
	{
		return SHP_POINT;
	}
	else if (pointId.CompareNoCase(_T("PointZ")) == 0)
	{
		return SHP_POINTZ;
	}
	else if (pointId.CompareNoCase(_T("PointM")) == 0)
	{
		return SHP_POINTM;
	}
	else if (pointId.CompareNoCase(_T("PolyLine")) == 0)
	{
		return SHP_POLYLINE;
	}
	else if (pointId.CompareNoCase(_T("PolyLineZ")) == 0)
	{
		return SHP_POLYLINEZ;
	}
	else if (pointId.CompareNoCase(_T("PolyLineM")) == 0)
	{
		return SHP_POLYLINEM;
	}
	else if (pointId.CompareNoCase(_T("PolyGon")) == 0)
	{
		return SHP_POLYGON;
	}
	else if (pointId.CompareNoCase(_T("PolyGonZ")) == 0)
	{
		return SHP_POLYGONZ;
	}
	else if (pointId.CompareNoCase(_T("PolyGonM")) == 0)
	{
		return SHP_POLYGONM;
	}
	else if (pointId.CompareNoCase(_T("MultiPoint")) == 0)
	{
		return SHP_MULTIPOINT;
	}
	else if (pointId.CompareNoCase(_T("MultiPointZ")) == 0)
	{
		return SHP_MULTIPOINTZ;
	}
	else if (pointId.CompareNoCase(_T("MultiPointM")) == 0)
	{
		return SHP_MULTIPOINTM;
	}
	else if (pointId.CompareNoCase(_T("MultiPatch")) == 0)
	{
		return SHP_MULTIPATCH;
	}
	else
	{
		CShapefileGeometryTypes sft;
		if (sft.DoModal() == IDOK)
		{
			return (_MapWinGIS::ShpfileType)sft.m_ShapeType;
		}
	}
	return (_MapWinGIS::ShpfileType)0;

}

void CTopoGraphicxGISView::CreateShapeFileFD(String^ docpath, ArrayList^ pointID,  ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType, bool ToExistingShapeFile)
{
	m_ShapefileType = (_MapWinGIS::ShpfileType)CreatePlotsShapeFile(docpath, pointID, bp, x, y, ToExistingShapeFile);
	m_ShapefileType = (_MapWinGIS::ShpfileType)CreatePointIDShapeFile(docpath, pointID, bp, x, y, ToExistingShapeFile);
	m_ShapefileType = (_MapWinGIS::ShpfileType)CreateAreaShapeFile(docpath, pointID, bp, x, y, ToExistingShapeFile);
	m_ShapefileType = (_MapWinGIS::ShpfileType)CreateDetailsShapeFile(docpath, pointID, bp, x, y, ToExistingShapeFile);
	m_ShapefileType = (_MapWinGIS::ShpfileType)CreateGerericShapefile(docpath, pointID, bp, x, y, ToExistingShapeFile);

}

int CTopoGraphicxGISView::CreateGerericShapefile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType, bool ToExistingShapeFile)
{
	IShapefilePtr sf;
	sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));

	if (ToExistingShapeFile)
	{
		if ((m_layerHandle = m_pWnd->m_wndLegendView.GetSelectedLayer()) != -1)
		        sf = m_map.get_Shapefile(m_layerHandle);
	}
	else
	{

		ILabelsPtr pLabels;
		pLabels.CreateInstance(__uuidof(_MapWinGIS::Labels));
		if (m_ProjectionIsSet)
		{
			IGeoProjectionPtr gp;
			gp.CreateInstance(__uuidof(_MapWinGIS::GeoProjection));
			gp->ImportFromEPSG(m_epsgCode);
			sf->put_GeoProjection(gp);

		}

		CString shapefileStub = System::IO::Path::GetFileNameWithoutExtension(docpath);
		CString CombinedLayerFile = _T("");

	//	VARIANT vBlock;
		VARIANT_BOOL createFlag = true;
		VARIANT_BOOL cellFlag = true;
		VARIANT_BOOL vFlag = true;
		VARIANT_BOOL doptionsFlag = true;
		VARIANT_BOOL shapeFlag = true;

	#pragma region DrawingOptions

		IShapeDrawingOptionsPtr pDrawingOptions;
		pDrawingOptions.CreateInstance(__uuidof(_MapWinGIS::ShapeDrawingOptions));
		pDrawingOptions->put_DynamicVisibility(doptionsFlag);
		pDrawingOptions->put_FrameType(_MapWinGIS::tkLabelFrameType::lfRectangle);
	#pragma endregion

		USES_CONVERSION;
		CombinedLayerFile = shapefileStub + _T("Layer");
		createFlag = sf->CreateNew(_bstr_t(CombinedLayerFile), _MapWinGIS::ShpfileType::SHP_POLYLINE);

		sf->get_Labels(&pLabels);
		pLabels->put_AvoidCollisions(true);
		sf->put_DefaultDrawingOptions(pDrawingOptions);
		pLabels->put_Alignment(_MapWinGIS::tkLabelAlignment::laCenterLeft);
		pLabels->put_AutoOffset(true);
		pLabels->put_FrameVisible(false);
		pLabels->put_RemoveDuplicates(true);

		long blockID = 0;
		long plotID = 1;
		long plotOwner = 2;
		long fldArea = 3;
		blockID = sf->EditAddField(_bstr_t("BlockNo"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12);
		plotID = sf->EditAddField(_bstr_t("PlotNo"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12);
		plotOwner = sf->EditAddField(_bstr_t("PlotOwner"), _MapWinGIS::FieldType::STRING_FIELD, 42, 42);
		fldArea = sf->EditAddField(_bstr_t("Area"), _MapWinGIS::FieldType::DOUBLE_FIELD, 22, 22);
	//	long NumShapes;
		CString Block = _T(""), Plot = _T(""), Area = _T("");
		int ArealRotation = 0, rotation = 45;
	//	double dis = 0.0, distance = 0.0;
	}

	int nPoints = 0, nStart = 0, nEnd = 0;
	bool bnewShape = false;
	long shpIndex = 0;
	long dtlIndex = 0;

	IShapePtr shp;
	shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
	VARIANT_BOOL bBool = shp->Create(_MapWinGIS::ShpfileType::SHP_POLYLINE);

	for (int i = 0; i < x->Count; i++)
	{

		IPointPtr pnt;
		pnt.CreateInstance(__uuidof(_MapWinGIS::Point));
		VARIANT_BOOL sflag = true;

		pnt->put_x(x[i]);
		pnt->put_y(y[i]);
		long index;
		shp->get_numPoints(&index);
		sflag = shp->InsertPoint(pnt, &index);
		if (nPoints > 0)
		{
			bnewShape = pointID[nStart]->Equals(pointID[nEnd]);
		}
		nPoints++; nEnd++;
		long numShapes;
		sf->get_NumShapes(&numShapes);
		sf->EditInsertShape(shp, &numShapes);
	}

	if (!ToExistingShapeFile)
	{
		long layerHandle = m_map.AddLayer(sf, true);
	}

	m_map.Redraw();

	return (int)_MapWinGIS::ShpfileType::SHP_POLYLINE;

}

int CTopoGraphicxGISView::CreatePlotsShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType, bool ToExistingShapeFile)
{
	IShapefilePtr PlotsShapeFile;
	VARIANT vBlock;
	VARIANT_BOOL createFlag = true;
	VARIANT_BOOL cellFlag = true;
	VARIANT_BOOL vFlag = true;
	VARIANT_BOOL doptionsFlag = true;
	long blockID = 0;
	long plotID = 1;
	long plotOwner = 2;
	long fldArea = 3;
	CWordArray fieldIndex;
	if (ToExistingShapeFile)
	{
		if ((m_layerHandle = m_pWnd->m_wndLegendView.GetSelectedLayer()) != -1)
			PlotsShapeFile = m_map.get_Shapefile(m_layerHandle);
		for (int i = 0; i < PlotsShapeFile->NumFields; i++)
		{
			_MapWinGIS::IFieldPtr field;
			field.CreateInstance(__uuidof(Field));
			PlotsShapeFile->get_Field(i, &field);
			vFlag = PlotsShapeFile->get_FieldIndexByName(field->GetName(), &blockID);
			fieldIndex.Add(blockID);
		}
	}
	else
	{
	PlotsShapeFile.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
	if (m_ProjectionIsSet)
	{
		IGeoProjectionPtr gp;
		gp.CreateInstance(__uuidof(_MapWinGIS::GeoProjection));
		gp->ImportFromEPSG(m_epsgCode);
		PlotsShapeFile->put_GeoProjection(gp);
	}
	ILabelsPtr pPlotLabels;
	pPlotLabels.CreateInstance(__uuidof(_MapWinGIS::Labels));

	CString shapefileStub = System::IO::Path::GetFileNameWithoutExtension(docpath);
	CString PlotLayerFile = _T("");


#pragma region DrawingOptions
	IShapeDrawingOptionsPtr pDrawingOptions;
	pDrawingOptions.CreateInstance(__uuidof(_MapWinGIS::ShapeDrawingOptions));
	pDrawingOptions->put_DynamicVisibility(doptionsFlag);
	pDrawingOptions->put_FrameType(_MapWinGIS::tkLabelFrameType::lfRectangle);

#pragma endregion

	USES_CONVERSION;
	PlotLayerFile = shapefileStub + _T("Layer");
	HRESULT result = PlotsShapeFile->CreateNew(_bstr_t(PlotLayerFile), _MapWinGIS::ShpfileType(shapeType));
	PlotsShapeFile->put_Key(_bstr_t(PlotLayerFile));
	PlotsShapeFile->get_Labels(&pPlotLabels);
	pPlotLabels->put_AvoidCollisions(true);
	PlotsShapeFile->put_DefaultDrawingOptions(pDrawingOptions);
	pPlotLabels->put_Alignment(_MapWinGIS::tkLabelAlignment::laCenterLeft);
	pPlotLabels->put_AutoOffset(true);
	pPlotLabels->put_FrameVisible(false);
	pPlotLabels->put_RemoveDuplicates(true);

	fieldIndex.Add(PlotsShapeFile->EditAddField(_bstr_t("BlockNo"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12));
	fieldIndex.Add(PlotsShapeFile->EditAddField(_bstr_t("PlotNo"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12));
	fieldIndex.Add(PlotsShapeFile->EditAddField(_bstr_t("PlotOwner"), _MapWinGIS::FieldType::STRING_FIELD, 42, 42));
	fieldIndex.Add(PlotsShapeFile->EditAddField(_bstr_t("Area"), _MapWinGIS::FieldType::DOUBLE_FIELD, 22, 22));
}

	VARIANT_BOOL shapeFlag = true;
	int nPoints = 0, nStart = 0, nEnd = 0;
	bool bnewShape = false;
	long shpIndex = 0;
	long dtlIndex = 0;
	long NumShapes;
	CString Block = _T(""), Plot = _T(""), Area = _T("");
	IShapePtr shp;
	shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
	shapeFlag = shp->Create(_MapWinGIS::ShpfileType(shapeType));

	for (int i = 0; i < x->Count; i++)
	{

		IPointPtr pnt;
		pnt.CreateInstance(__uuidof(_MapWinGIS::Point));
		VARIANT_BOOL sflag = true;

		pnt->put_x(x[i]);
		pnt->put_y(y[i]);
		long index;
		shp->get_numPoints(&index);
		sflag = shp->InsertPoint(pnt, &index);
		if (nPoints > 0)
		{
			bnewShape = pointID[nStart]->Equals(pointID[nEnd]);
		}
		nPoints++; nEnd++;
/*
		if (i > 0)
		{
			CGeometry geom;
			CDms dms(geom.BearingFromXY(x[i - 1], y[i - 1], x[i], y[i]));
			rotation = dms.degree + 45;
			if ((dis = geom.DistanceFromXY(x[i - 1], y[i - 1], x[i], y[i])) > distance)
			{
				distance = dis;
				ArealRotation = dms.degree;
			}
		}
*/

		String^ s = gcnew String(bp[i]->ToString());
		if (s->Contains("Block"))
			Block = s;
		else if (s->Contains("Plot"))
			Plot = s;


		if (bnewShape)
		{
			//  MessageBox.Show("Adding to Plot Shapefile");
			shapeFlag = PlotsShapeFile->EditInsertShape(shp, &shpIndex);
			double area;
			shp->get_Area(&area);
			BSTR bstr = Block.AllocSysString();
			vBlock.pbstrVal = &bstr;
			cellFlag = PlotsShapeFile->EditCellValue(fieldIndex[0], shpIndex, vBlock);
			cellFlag = PlotsShapeFile->EditCellValue(fieldIndex[1], shpIndex, s2v(Plot));
			CString tmp = shpIndex.ToString();
			cellFlag = PlotsShapeFile->EditCellValue(fieldIndex[2], shpIndex, s2v(tmp));
			cellFlag = PlotsShapeFile->EditCellValue(fieldIndex[3], shpIndex, s2v(Area));

			//	CPoint Centre();
			_MapWinGIS::IPoint** Center = nullptr;
			shp->get_Center(Center);
			IPointPtr pt = *Center;
			double xx; pt->get_x(&xx);
			double yy; pt->get_y(&yy);
			PlotsShapeFile->get_NumShapes(&NumShapes);
			shpIndex = NumShapes + 1;
			bnewShape = false;
			VARIANT_BOOL retval = shp->Create(_MapWinGIS::ShpfileType::SHP_POLYGON);
			nStart = i + 1; nEnd = i + 1; nPoints = 0;
		}
	}
	if (!ToExistingShapeFile)
	{
		long layerHandle = m_map.AddLayer(PlotsShapeFile, true);
	}

	 
	return (int)_MapWinGIS::ShpfileType::SHP_POLYGON;
}

int CTopoGraphicxGISView::CreatePointIDShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType, bool ToExistingShapeFile)
{
	IShapefilePtr PointIDShapeFile;
		BSTR bStr = NULL;
	VARIANT_BOOL createFlag = true;
	VARIANT_BOOL cellFlag = true;
	VARIANT_BOOL vFlag = true;
	VARIANT_BOOL doptionsFlag = true;
	VARIANT_BOOL shapeFlag = true;

	ILabelsPtr pPointIDLabels;
	pPointIDLabels.CreateInstance(__uuidof(_MapWinGIS::Labels));
	IPointPtr pPoint;
	pPoint.CreateInstance(__uuidof(_MapWinGIS::Point));

	if (ToExistingShapeFile)
	{
		if ((m_layerHandle = m_pWnd->m_wndLegendView.GetSelectedLayer()) != -1)
			PointIDShapeFile = m_map.get_Shapefile(m_layerHandle);
	}
	else
	{
		PointIDShapeFile.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
		if (m_ProjectionIsSet)
		{
			IGeoProjectionPtr gp;
			gp.CreateInstance(__uuidof(_MapWinGIS::GeoProjection));
			gp->ImportFromEPSG(m_epsgCode);
			PointIDShapeFile->put_GeoProjection(gp);
		}

		CString shapefileStub = System::IO::Path::GetFileNameWithoutExtension(docpath);
		CString PointIDLayerFile = _T("");


#pragma region DrawingOptions
		IShapeDrawingOptionsPtr pDrawingOptions;
		pDrawingOptions.CreateInstance(__uuidof(_MapWinGIS::ShapeDrawingOptions));
		pDrawingOptions->put_DynamicVisibility(doptionsFlag);
		pDrawingOptions->put_FrameType(_MapWinGIS::tkLabelFrameType::lfRectangle);
#pragma endregion

		USES_CONVERSION;
		PointIDShapeFile->get_Labels(&pPointIDLabels);
		PointIDLayerFile = shapefileStub + _T("PointIDLayer");
		createFlag = PointIDShapeFile->CreateNew(_bstr_t(PointIDLayerFile), _MapWinGIS::ShpfileType::SHP_POINT);
		pPointIDLabels->put_AvoidCollisions(true);
		pPointIDLabels->put_Alignment(_MapWinGIS::tkLabelAlignment::laCenterLeft);
		pPointIDLabels->put_AutoOffset(true);
		pPointIDLabels->put_FrameVisible(false);
		pPointIDLabels->put_RemoveDuplicates(true);
		PointIDShapeFile->put_DefaultDrawingOptions(pDrawingOptions);
	}

	int rotation = 0;
	for (int i = 0; i < x->Count; i++)
	{

		IShapePtr shp;
		shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
		createFlag = shp->Create(_MapWinGIS::ShpfileType::SHP_POINT);
		IPointPtr pnt;
		pnt.CreateInstance(__uuidof(_MapWinGIS::Point));
		VARIANT_BOOL sflag = true;

		pnt->put_x(x[i]);
		pnt->put_y(y[i]);
		long index, shpIndex;
		shp->get_numPoints(&index);
		sflag = shp->InsertPoint(pnt, &index);
		CString tmp = pointID[i]->ToString();
		bStr = tmp.AllocSysString();
		pPointIDLabels->AddLabel(bStr, x[i], y[i], 0.0, 0.0, rotation, 1);
		sflag = PointIDShapeFile->get_NumShapes(&shpIndex);
		cellFlag = PointIDShapeFile->EditInsertShape(shp, &shpIndex);
	}
	
	::SysFreeString(bStr + '\0'); //finished using the BSTR
	if (!ToExistingShapeFile)
	{
		m_layerHandle = m_map.AddLayer(PointIDShapeFile, true);
	}
	m_map.Redraw();
	return (int)_MapWinGIS::ShpfileType::SHP_POINT;
}

int CTopoGraphicxGISView::CreateAreaShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType, bool ToExistingShapeFile)
{
	IShapefilePtr AreaShapeFile;
	AreaShapeFile.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
	ILabelsPtr pAreaLabels;
	pAreaLabels.CreateInstance(__uuidof(_MapWinGIS::Labels));
   
	CString shapefileStub = System::IO::Path::GetFileNameWithoutExtension(docpath);
	CString AreaLayerFile = _T("");

//	VARIANT vBlock;
	BSTR bStr = NULL;
	VARIANT_BOOL createFlag = true;
	VARIANT_BOOL cellFlag = true;
	VARIANT_BOOL vFlag = true;
	VARIANT_BOOL doptionsFlag = true;
	VARIANT_BOOL shapeFlag = true;

#pragma region DrawingOptions
	IShapeDrawingOptionsPtr pDrawingOptions;
	pDrawingOptions.CreateInstance(__uuidof(_MapWinGIS::ShapeDrawingOptions));
	pDrawingOptions->put_DynamicVisibility(doptionsFlag);
	pDrawingOptions->put_FrameType(_MapWinGIS::tkLabelFrameType::lfRectangle);
#pragma endregion
//	USES_CONVERSION;
	//  MessageBox.Show("Creating to Area Shapefile");
	AreaLayerFile = shapefileStub + _T("AreaLayer");
	AreaShapeFile->get_Labels(&pAreaLabels);
	createFlag = AreaShapeFile->CreateNew(_bstr_t(AreaLayerFile), _MapWinGIS::ShpfileType::SHP_POLYGON);
	pAreaLabels->put_AvoidCollisions(true);
	pAreaLabels->put_Alignment(_MapWinGIS::tkLabelAlignment::laCenterLeft);
	pAreaLabels->put_AutoOffset(true);
	pAreaLabels->put_FrameVisible(false);
	pAreaLabels->put_RemoveDuplicates(false);
	AreaShapeFile->put_DefaultDrawingOptions(pDrawingOptions);

	int nPoints = 0, nStart = 0, nEnd = 0;
	bool bnewShape = false;
	long shpIndex = 0;
	long NumShapes = 0;
	CString Block = _T(""), Plot = _T(""), Area = _T("");
	int ArealRotation = 0, rotation = 45;
	double dis = 0.0, distance = 0.0;
	IShapePtr shp;
	shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
	shapeFlag = shp->Create(_MapWinGIS::ShpfileType::SHP_POLYGON);
	for (int i = 0; i < x->Count; i++)
	{

		IPointPtr pnt;
		pnt.CreateInstance(__uuidof(_MapWinGIS::Point));
		VARIANT_BOOL sflag = true;

		pnt->put_x(x[i]);
		pnt->put_y(y[i]);
		long index;
		shp->get_numPoints(&index);
		sflag = shp->InsertPoint(pnt, &index);
		if (nPoints > 0)
		{
			bnewShape = pointID[nStart]->Equals(pointID[nEnd]);
		}
		nPoints++; nEnd++;

		if (i > 0)
		{
			CGeometry geom;
			CDms dms(geom.BearingFromXY(x[i - 1], y[i - 1], x[i], y[i]));
			ArealRotation = dms.degree;
		}

		String^ s = gcnew String(bp[i]->ToString());
		if (s->Contains("Area"))
			Area = s;


		if (bnewShape)
		{
			{
				//	CPoint Centre();
				_MapWinGIS::IPoint** Center = nullptr;
				shp->get_Center(Center);
				_MapWinGIS::IPointPtr pt = *Center;
				double xx; pt->get_x(&xx);
				double yy; pt->get_y(&yy);
				bStr = Area.AllocSysString();
				pAreaLabels->AddLabel(bStr, xx, yy, 0.0, 0.0, ArealRotation, 2);
				shpIndex = NumShapes + 1;
			}
			bnewShape = false;
			createFlag = shp->Create(_MapWinGIS::ShpfileType::SHP_POLYGON);
			nStart = i + 1; nEnd = i + 1; nPoints = 0;
		}
	}
		::SysFreeString(bStr + '\0'); //finished using the BSTR
		m_layerHandle = m_map.AddLayer(AreaShapeFile, true);
		m_map.Redraw();
		return (int)_MapWinGIS::ShpfileType::SHP_POLYGON;
}

int CTopoGraphicxGISView::CreateDetailsShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType, bool ToExistingShapeFile)
{
	IShapefilePtr DetailsShapeFile;
		bool bDetails = false;
		VARIANT_BOOL createFlag = true;
		VARIANT_BOOL cellFlag = true;
		VARIANT_BOOL vFlag = true;

		bool bnewShape = false;
		long shpIndex = 0;
		long dtlIndex = 0;
		long NumShapes;
		int nPoints = 0, nStart = 0, nEnd = 0;

		if (ToExistingShapeFile)
		{
			if ((m_layerHandle = m_pWnd->m_wndLegendView.GetSelectedLayer()) != -1)
				DetailsShapeFile = m_map.get_Shapefile(m_layerHandle);
		}
		else
		{
		DetailsShapeFile.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
		if (m_ProjectionIsSet)
		{
			IGeoProjectionPtr gp;
			gp.CreateInstance(__uuidof(_MapWinGIS::GeoProjection));
			gp->ImportFromEPSG(m_epsgCode);
			DetailsShapeFile->put_GeoProjection(gp);
		}

		ILabelsPtr pDetailsLabels;
		pDetailsLabels.CreateInstance(__uuidof(_MapWinGIS::Labels));

		CString shapefileStub = System::IO::Path::GetFileNameWithoutExtension(docpath);
		CString DetailsLayerFile = _T("");
		//	VARIANT vBlock;
		VARIANT_BOOL doptionsFlag = true;

#pragma region DrawingOptions
		IShapeDrawingOptionsPtr pDrawingOptions;
		pDrawingOptions.CreateInstance(__uuidof(_MapWinGIS::ShapeDrawingOptions));
		pDrawingOptions->put_DynamicVisibility(doptionsFlag);
		pDrawingOptions->put_FrameType(_MapWinGIS::tkLabelFrameType::lfRectangle);
#pragma endregion

		USES_CONVERSION;
		DetailsLayerFile = shapefileStub + _T("DetailsLayer");
		createFlag = DetailsShapeFile->CreateNew(_bstr_t(DetailsLayerFile), _MapWinGIS::ShpfileType(shapeType));
		DetailsShapeFile->put_DefaultDrawingOptions(pDrawingOptions);
	}
		VARIANT_BOOL shapeFlag = true;

	IShapePtr shp;
	shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
	shapeFlag = shp->Create(_MapWinGIS::ShpfileType(shapeType));
	for (int i = 0; i < x->Count; i++)
	{

		IPointPtr pnt;
		pnt.CreateInstance(__uuidof(_MapWinGIS::Point));
		VARIANT_BOOL sflag = true;

		pnt->put_x(x[i]);
		pnt->put_y(y[i]);
		long index;
		shp->get_numPoints(&index);
		sflag = shp->InsertPoint(pnt, &index);
		if (nPoints > 0)
		{
			bnewShape = pointID[nStart]->Equals(pointID[nEnd]);
		}
		nPoints++; nEnd++;

		String^ s = gcnew String(bp[i]->ToString());
		if (s->Contains("Details"))
			bDetails = true;


		if (bnewShape)
		{
			if (bDetails)
			{// only to plot hatched shape
				createFlag = DetailsShapeFile->EditInsertShape(shp, &dtlIndex);
				DetailsShapeFile->get_NumShapes(&NumShapes);
				bDetails = false;
			}
			bnewShape = false;
			createFlag = shp->Create(_MapWinGIS::ShpfileType(shapeType));
			nStart = i + 1; nEnd = i + 1; nPoints = 0;
		}
	}

	if (!ToExistingShapeFile)
	{
		m_layerHandle = m_map.AddLayer(DetailsShapeFile, true);
	}
	m_map.Redraw();
	return _MapWinGIS::ShpfileType::SHP_POLYLINE;

}

void  CTopoGraphicxGISView::OnDrawingToMapD(CPoint3d* p3d, int nPoints, unsigned long colour, bool ToExistingShapeFile)
	{
		System::Collections::ArrayList^ pid = gcnew System::Collections::ArrayList();
		System::Collections::ArrayList^ bp = gcnew System::Collections::ArrayList();
		System::Collections::Generic::List<double>^ x = gcnew System::Collections::Generic::List<double>;
		System::Collections::Generic::List<double>^ y = gcnew System::Collections::Generic::List<double>;
		double  rGap = 14.0, lGap=24.0, tGap = 24.0, bGap=14.0;
		double  xMin, yMin, xMax, yMax;
//		double lon, lat;

        String^ docPath = gcnew String(OpenLayerFile());
		int PlotType;

		xMin = 0.0;
		yMin = 0.0;
		xMax = 0.0;
		yMax = 0.0;

		for(int i = 0; i < nPoints; i++)
		{
			if (i == 0)
			{
				PlotType = GetShapeType(p3d[i].pointId);
				if (p3d[0].xx != 0.0)
				{
					m_epsgCode = int(p3d[0].xx);// epsgCode
					m_ProjectionIsSet = true;
				}
				continue;
			}

			xMin = __min(xMin, p3d[i].xx);
			yMin = __min(yMin, p3d[i].yy);
			xMax = __max(xMax, p3d[i].xx);
			yMax = __max(yMax, p3d[i].yy);
			y->Add(p3d[i].yy);
			x->Add(p3d[i].xx);
			System::String^ str = gcnew System::String(p3d[i].pointId);
			pid->Add(str);
			str = gcnew System::String(p3d[i].extraData1);
			bp->Add(str);
		}	

		if(m_pDoc->m_BorderRectangle)
		{
				CShpBorder border;
				border.m_SetBorder = true;
				border.m_tGap = tGap;
				border.m_bGap = bGap;
				border.m_lGap = lGap;
				border.m_rGap = rGap;
				if(border.DoModal() == IDOK)
				{
					tGap = border.m_tGap;
					bGap = border.m_bGap;
					lGap = border.m_lGap;
					rGap = border.m_rGap;
				}
				y->Add(yMax+tGap);// top left corner of border
				x->Add(xMin-lGap);
				System::String^ str = gcnew System::String(_T("b1"));
				System::String^ estr = gcnew System::String(_T(""));
				pid->Add(str);
				bp->Add(estr);
				y->Add(yMax+tGap);// top right corner of border
				x->Add(xMax+rGap);
				str = gcnew System::String(_T("b2"));
				pid->Add(str);
				bp->Add(estr);

				y->Add(yMin-bGap);// bottom right corner of border
				x->Add(xMax+rGap);
				str = gcnew System::String(_T("b3"));
				pid->Add(str);
				bp->Add(estr);

				y->Add(yMin-bGap);// bottom left corner of border
				x->Add(xMin-lGap);
				str = gcnew System::String(_T("b4"));
				pid->Add(str);
				bp->Add(estr);

				y->Add(yMax+tGap);// close to top left corner of border
				x->Add(xMin-lGap);
				str = gcnew System::String(_T("b1"));
				pid->Add(str);
				bp->Add(estr);
		}
		CreateShapeFileFD(docPath, pid, bp, x, y,ToExistingShapeFile);
	}

void CTopoGraphicxGISView::OnDrawingToMapD(std::vector<CPoint3d>& input, int nPoints, unsigned long colour, bool fill, bool ToExistingShapeFile)
	{
		System::Collections::ArrayList^ pid = gcnew System::Collections::ArrayList();
		System::Collections::ArrayList^ bp = gcnew System::Collections::ArrayList();
		System::Collections::Generic::List<double>^ x = gcnew System::Collections::Generic::List<double>;
		System::Collections::Generic::List<double>^ y = gcnew System::Collections::Generic::List<double>;
		double  rGap = 14.0, lGap = 24.0, tGap = 24.0, bGap = 14.0;
		double  xMin, yMin, xMax, yMax;
//		double lon, lat;

		String^ docPath = gcnew String(OpenLayerFile());
    	vector<CPoint3d>::iterator iter;

		int PlotType;
		xMin = 0.0;
		yMin = 0.0;
		xMax = 0.0;
		yMax = 0.0;

		for (iter = input.begin(); iter != input.end(); iter++)
		{
			if (iter == input.begin())
			{
				PlotType = GetShapeType(iter->pointId);
				if (iter->xx != 0.0)
				{
					m_epsgCode = int(iter->xx);// epsgCode
					m_ProjectionIsSet = true;
				}
				continue;
			}
/*
			if (iter->pointId.CompareNoCase("Point") != 0)
			{
				PlotType = SHP_POINT;
				continue;
			}
			else if (iter->pointId.CompareNoCase("PointZ") != 0)
			{
				PlotType = SHP_POINTZ;
				continue;
			}
			else if (iter->pointId.CompareNoCase("PolyLine") != 0)
			{
				PlotType = SHP_POLYLINE;
				continue;
			}
			else if (iter->pointId.CompareNoCase("PolyLine") != 0)
			{
				PlotType = SHP_POLYLINEZ;
				continue;
			}
			else if (iter->pointId.CompareNoCase("PolyGon") != 0)
			{
				PlotType = SHP_POLYGON;
				continue;
			}
			else if (iter->pointId.CompareNoCase("PolyGonZ") != 0)
			{
				PlotType = SHP_POLYGONZ;
				continue;
			}
*/

			xMin = __min(xMin, iter->xx);
			yMin = __min(yMin, iter->yy);
			xMax = __max(xMax, iter->xx);
			yMax = __max(yMax, iter->yy);
			y->Add(iter->yy);
			x->Add(iter->xx);
			System::String^ str = gcnew System::String(iter->pointId);
			pid->Add(str);
			str = gcnew System::String(iter->extraData1);
			bp->Add(str);
		}

		if (m_pDoc->m_BorderRectangle)
		{
			CShpBorder border;
			border.m_SetBorder = true;
			border.m_tGap = tGap;
			border.m_bGap = bGap;
			border.m_lGap = lGap;
			border.m_rGap = rGap;
			if (border.DoModal() == IDOK)
			{
				tGap = border.m_tGap;
				bGap = border.m_bGap;
				lGap = border.m_lGap;
				rGap = border.m_rGap;
			}
			y->Add(yMax + tGap);// top left corner of border
			x->Add(xMin - lGap);
			System::String^ str = gcnew System::String(_T("b1"));
			System::String^ estr = gcnew System::String(_T(""));
			pid->Add(str);
			bp->Add(estr);
			y->Add(yMax + tGap);// top right corner of border
			x->Add(xMax + rGap);
			str = gcnew System::String(_T("b2"));
			pid->Add(str);
			bp->Add(estr);

			y->Add(yMin - bGap);// bottom right corner of border
			x->Add(xMax + rGap);
			str = gcnew System::String(_T("b3"));
			pid->Add(str);
			bp->Add(estr);

			y->Add(yMin - bGap);// bottom left corner of border
			x->Add(xMin - lGap);
			str = gcnew System::String(_T("b4"));
			pid->Add(str);
			bp->Add(estr);

			y->Add(yMax + tGap);// close to top left corner of border
			x->Add(xMin - lGap);
			str = gcnew System::String(_T("b1"));
			pid->Add(str);
			bp->Add(estr);
		}
		CreateShapeFileFD(docPath, pid, bp, x, y, PlotType);
	}

void  CTopoGraphicxGISView::OnDrawing(CPoint3d* p3d, int nPoints, unsigned long colour,bool fill, bool ToExistingShapeFile)
{

     TCHAR szFilters[]= _T("TCSV Files (*.tcsv)|*.tcsv|Text Files (*.txt)|*.txt|ALL Files (*.*)|*.*||");  
     CFileDialog fileDlg (TRUE,_T("tcsv"),_T("TopoGISPD"), OFN_LONGNAMES| OFN_HIDEREADONLY |OFN_CREATEPROMPT, szFilters, this);  
	 fileDlg.m_ofn.lpstrInitialDir = m_pApp->GetPV(m_pApp->myPropValues, _T("Working Folder")); 
	 System::String ^ mydoc;

		if( fileDlg.DoModal ()==IDOK )  
		{  
			m_strFilePath = fileDlg.GetPathName(); 
			mydoc = gcnew System::String(m_strFilePath);
		}  


		double  rGap = 14.0, lGap=24.0, tGap = 24.0, bGap=14.0;
		double  xMin, yMin, xMax, yMax;
//		double lon, lat;
		CString ss = _T("");
		CString st = _T("");
		int PlotType;

		xMin = 0;
		yMin = 0;
		xMax = 0;
		yMax = 0;

		// Create a file to write to.
		StreamWriter^ outfile = File::CreateText( mydoc );
		try
		{

			for(int i = 0; i < nPoints; i++)
				{

				if (i == 0)
				{
					PlotType = GetShapeType(p3d[i].pointId);
					if (p3d[0].xx != 0.0)
					{
						m_epsgCode = int(p3d[0].xx);// epsgCode
						m_ProjectionIsSet = true;
					}
					continue;
				}

	/*
	if(m_ConvertToLatLon)
					{
					ConversionsToGeo(lat, lon, 1);
					lat = p3d[i].yy;
					lon = p3d[i].xx;
					xMin = __min(xMin, lat);
					yMin = __min(yMin, lon);
					xMax = __max(xMax, lat);
					yMax = __max(yMax, lon);
					ss.Empty();
					ss.Append(p3d[i].pointId);ss.Append(_T(","));
					ss.Append(d2s(p3d[i].yy));ss.Append(_T(","));
					ss.Append(d2s(p3d[i].xx));ss.Append(_T(","));
					ss.Append(p3d[i].extraData1);//ss.Append(_T("\n"));
					String^ sss = gcnew String(ss);
					outfile->WriteLine( sss );
					}
					else
						*/
					{
					xMin = __min(xMin, p3d[i].xx);
					yMin = __min(yMin, p3d[i].yy);
					xMax = __max(xMax, p3d[i].xx);
					yMax = __max(yMax, p3d[i].yy);
					ss.Empty();
					ss.Append(p3d[i].pointId);ss.Append(_T(","));
					ss.Append(d2s(p3d[i].yy));ss.Append(_T(","));
					ss.Append(d2s(p3d[i].xx));ss.Append(_T(","));
					ss.Append(p3d[i].extraData1);
					String^ sss = gcnew String(ss);
					outfile->WriteLine( sss );
					}
			}	

			if(m_pDoc->m_BorderRectangle)
			{
					CShpBorder border;
					border.m_SetBorder = true;
					border.m_tGap = tGap;
					border.m_bGap = bGap;
					border.m_lGap = lGap;
					border.m_rGap = rGap;
					if(border.DoModal() == IDOK)
					{
						tGap = border.m_tGap;
						bGap = border.m_bGap;
						lGap = border.m_lGap;
						rGap = border.m_rGap;
					}
					ss.Empty();
					ss.Append(_T("border1"));ss.Append(_T(","));
					ss.Append(d2s(yMax+tGap));ss.Append(_T(","));
					ss.Append(d2s(xMin-lGap));ss.Append(_T(","));
					ss.Append(_T(" "));
					String^ sss = gcnew String(ss);
					outfile->WriteLine( sss );

					ss.Empty();
					ss.Append(_T("border2"));ss.Append(_T(","));
					ss.Append(d2s(yMax+tGap));ss.Append(_T(","));
					ss.Append(d2s(xMax+rGap));ss.Append(_T(","));
					ss.Append(_T(" "));
					sss = gcnew System::String(ss);
					outfile->WriteLine( sss );

					ss.Empty();
					ss.Append(_T("border3"));ss.Append(_T(","));
					ss.Append(d2s(yMin-bGap));ss.Append(_T(","));
					ss.Append(d2s(xMax+rGap));ss.Append(_T(","));
					ss.Append(_T(" "));
					sss = gcnew System::String(ss);
					outfile->WriteLine( sss );

					ss.Empty();
					ss.Append(_T("border4"));ss.Append(_T(","));
					ss.Append(d2s(yMin-bGap));ss.Append(_T(","));
					ss.Append(d2s(xMin-lGap));ss.Append(_T(","));
					ss.Append(_T(" "));
					sss = gcnew System::String(ss);
					outfile->WriteLine( sss );

					ss.Empty();
					ss.Append(_T("border1"));ss.Append(_T(","));
					ss.Append(d2s(yMax+tGap));ss.Append(_T(","));
					ss.Append(d2s(xMin-lGap));ss.Append(_T(","));
					ss.Append(_T(" "));
					sss = gcnew String(ss);
					outfile->WriteLine( sss );
			}
		}
        finally
		{
         if ( outfile )
                  delete (IDisposable^)(outfile);
        }

}

void  CTopoGraphicxGISView::OnDrawingToMap(CPoint3d* p3d, int nPoints, unsigned long colour,bool fill, bool ToExistingShapeFile)
{

 // 	CLayerProperty* tLayer = new CLayerProperty;
	bool m_BorderRectangle = true;
	double  rGap = 14.0, lGap=24.0, tGap = 24.0, bGap=14.0;
	double  xMin, yMin, xMax, yMax;
	double x1, y1, x2, y2;
	CString ss = _T("");
	CString st = _T("");
	int PlotType;

	xMin = 0;
	yMin = 0;
	xMax = 0;
	yMax = 0;

	try
	{

		int rs = 0;
		while( rs < nPoints - 1)
			{

			if (rs == 0)
			{
				PlotType = GetShapeType(p3d[rs].pointId);
				if (p3d[0].xx != 0.0)
				{
					m_epsgCode = int(p3d[0].xx);// epsgCode
					m_ProjectionIsSet = true;
				}
				continue;
			}
			{
				xMin = __min(xMin, p3d[rs].xx);
				yMin = __min(yMin, p3d[rs].yy);
				xMax = __max(xMax, p3d[rs].xx);
				yMax = __max(yMax, p3d[rs].yy);

				x1 = p3d[rs].xx;
				y1 = p3d[rs].yy;
				x2 = p3d[rs+1].xx;
				y2 = p3d[rs+1].yy;
                m_map.DrawLine(x1, y1, x2, y2, 0, (long)_MapWinGIS::tkMapColor::Black);
				}
				rs++;
			}	

			if(m_pDoc->m_BorderRectangle)
			{
				CShpBorder border;
				border.m_SetBorder = true;
				border.m_tGap = tGap;
				border.m_bGap = bGap;
				border.m_lGap = lGap;
				border.m_rGap = rGap;
				if(border.DoModal() == IDOK)
				{
					tGap = border.m_tGap;
					bGap = border.m_bGap;
					lGap = border.m_lGap;
					rGap = border.m_rGap;
				}

				mapBorder(m_map, xMin-lGap, yMin-bGap, xMax+rGap, yMax+tGap, (long)_MapWinGIS::tkMapColor::Black);
				mapGridLines(m_map, xMin, yMin, xMax, yMax, (long)_MapWinGIS::tkMapColor::Black);
			}
		}
		finally
		{
			;
		}

}

int CTopoGraphicxGISView::mapGridLines(CDMap& map, float x1, float y1, float x2, float y2, int nColor)
{
	int m_GridIntervalX = 100, m_GridIntervalY = 100;
    map.DrawLine(x1, y1, x1, y2, 0, nColor);
    map.DrawLine(x1, y2, x2, y2, 0, nColor);
    map.DrawLine(x2, y2, x2, y1, 0, nColor);
    map.DrawLine(x1, y1, x2, y1, 0, nColor);
	int nSpacesX = (int)(x2 - x1)/m_GridIntervalX + 0.5;
	int nSpacesY = (int)(y2 - y1)/m_GridIntervalY + 0.5;
			
	for (int i = 1; i <= nSpacesY; i++)
	{
		double nn = double(i);
		double y3 = y1 + (m_GridIntervalY * nn);
        map.DrawLine(x1, y3, x2, y3, 0, nColor);
	}

	for (int i = 1; i <= nSpacesX; i++)
	{
		double nn = double(i);
		double x3 = x1 + (m_GridIntervalX * nn);
        map.DrawLine(x3, y1, x3, y2, 0, nColor);
	}

	double size = 2.5;
	CString Title5;
	int dot;

	for(int i = 0; i <= nSpacesY; i++)
	{
		double nn = double(i);
		double y3 = y1 + (m_GridIntervalY * nn);
		Title5 = d2s(y3); 
		dot = Title5.Find('.');
		Title5 = Title5.Left(dot);
		map.DrawLabel(Title5, x1-20.0, y3, 0.0);
		map.DrawLabel(Title5, x1+1.0, y3, 0.0);
	}

	for (int i = 0; i <= nSpacesX; i++)
	{
		double nn = double(i);
		double x3 = x1 + (m_GridIntervalX * nn);
		Title5 = d2s(x3);
		dot = Title5.Find('.');
		Title5 = Title5.Left(dot);
		map.DrawLabel(Title5, x3, y2-1.0, 0.0);
		map.DrawLabel(Title5, x3, y1+1.0, 0.0);
	}
	return 5;
}

int CTopoGraphicxGISView::mapBorder(CDMap& map, double x1, double y1, double x2, double y2, int nColor)
{

    map.DrawLine(x1, y1, x1, y2, 0, nColor);
    map.DrawLine(x1, y2, x2, y2, 0, nColor);
    map.DrawLine(x2, y2, x2, y1, 0, nColor);
    map.DrawLine(x1, y1, x2, y1, 0, nColor);

	CString Title1 = _T("Shapefile Plotting Of TogoGraphicxGIS Output ");
	double size = 2.0;
	map.DrawLabel(Title1, x1, y2+25.0, 0.0);
	CString Title2 = _T("CopyRight: Kehinde O. A. Isijola, 2015");
	double yDelta = y1 - 30;
	map.DrawLabel(Title2, x1, y2+20.0, 0.0);
	CString datePatt = _T("d/M/yyyy hh:mm:ss tt  UTC");
	CTime currentTime = CTime::GetCurrentTime(); 
	CString Title3;
	Date2Str(currentTime, Title3);
	map.DrawLabel(Title3, x1, y2+15.0, 0.0);
	CString Title4 = _T("Eastings");
	size = 4.0;
	map.DrawLabel(Title4, x1+6, y2-6.0, 0.0);
	CString Title7 = _T("Northings");
	map.DrawLabel(Title7, x1+2, y2-3.0, -90.0);

	return 5;
}

LRESULT CTopoGraphicxGISView::OnShapePlotting(WPARAM wParam, LPARAM lParam)
{
	CArray<CPoint3d, CPoint3d&>* ArrayP3d = (CArray<CPoint3d, CPoint3d&>*)(LPARAM)lParam;
	int nProjectionType = LOWORD((WORD)(WPARAM)wParam);//ProjectionType
	int nShapeType = HIWORD((WORD)(WPARAM)wParam);//Shapefile Type
	long numPoints, shpIndex;
	IShapefilePtr sf;
	sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
	VARIANT_BOOL sflag = true;
	VARIANT pID; VariantInit(&pID);
	VARIANT pDommy; VariantInit(&pDommy);
	VARIANT pX; VariantInit(&pX);
	VARIANT_BOOL retVal;
	IPointPtr pnt;
	IShapePtr shp;
	double xx = 0.0;
	double yy = 0.0;
	double pixelX = 0.0;
	double pixelY = 0.0;
	LRESULT lResult = (LRESULT)1;
// This section draws array of x,y coordinates with _MapWinGIS::tkCursorMode::cmMeasure;

	if (m_IsDistanceMeasuring || m_IsAreaMeasuring)
	{
		for (int i = 0; i < ArrayP3d->GetCount(); i++)
		{
			CPoint3d p3d = (CPoint3d)ArrayP3d->GetAt(i);
			xx = p3d.xx;
			yy = p3d.yy;
			m_map.ProjToPixel(xx, yy, &pixelX, &pixelY);
			DoMouseDownEvent(pixelX, pixelY);
		}
		return lResult;
	}

	for (int i = 0; i < ArrayP3d->GetCount(); i++)
	{
		CPoint3d p3d = (CPoint3d)ArrayP3d->GetAt(i);

		pnt.CreateInstance(__uuidof(_MapWinGIS::Point));
		shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
		retVal = shp->Create(safe_cast<_MapWinGIS::ShpfileType>(nShapeType));

		sf = m_map.get_Shapefile(m_layerHandle);
		xx = p3d.xx;
		yy = p3d.yy;
		pnt->put_x(xx);
		pnt->put_y(yy);
		shp->get_NumParts(&numPoints);
		sflag = shp->InsertPoint(pnt, &numPoints);
	}

		HRESULT hResult = sf->get_NumShapes(&shpIndex);
		if (sf->StartEditingShapes(true, nullptr))
		{
			sf->EditInsertShape(shp, &shpIndex);

			for (int fld = 0; fld < m_FieldNames.GetCount(); fld++)
			{

				if (m_FieldTypes[fld].Compare(L"STRING_FIELD"))
				{
					VariantInit(&pDommy);
					pDommy.vt = VT_BSTR;
					pDommy.bstrVal = L"";
					if (!sf->EditCellValue(m_fldID[fld], shpIndex, pDommy))
					{
						long errorCode; sf->get_LastErrorCode(&errorCode);
						BSTR lastError; sf->get_ErrorMsg(errorCode, &lastError);
						CString errMsg(lastError);
						AfxMessageBox(errMsg);
					}
				}
				else if (m_FieldNames[fld].Compare(L"INTEGER_FIELD"))
				{
					VariantInit(&pID);
					pID.vt = VT_INT;
					pID.intVal = 0;
					if (!sf->EditCellValue(m_fldID[fld], shpIndex, pID))
					{
						long errorCode; sf->get_LastErrorCode(&errorCode);
						BSTR lastError; sf->get_ErrorMsg(errorCode, &lastError);
						CString errMsg(lastError);
						AfxMessageBox(errMsg);
					}

				}
				else if (m_FieldNames[fld].Compare(L"DOUBLE_FIELD"))
				{
					VariantInit(&pX);
					pX.vt = VT_R8;
					pX.dblVal = 0.0; pX.pdblVal = &xx;
					if (!sf->EditCellValue(m_fldID[fld], shpIndex, pX))
					{
						long errorCode; sf->get_LastErrorCode(&errorCode);
						BSTR lastError; sf->get_ErrorMsg(errorCode, &lastError);
						CString errMsg(lastError);
						AfxMessageBox(errMsg);
					}
				}

		}
	}
		m_map.Redraw2((long)_MapWinGIS::tkRedrawType::RedrawSkipDataLayers);
		m_pDoc->SetModifiedFlag();
		VariantClear(&pDommy);
		VariantClear(&pX);
		VariantClear(&pID);

		return lResult;
}

LRESULT CTopoGraphicxGISView::OnDataPlot(WPARAM wParam, LPARAM lParam)
    {
		using namespace std;
		int shpfiletype = 1;
		long Color = 0;
		BOOL fill = FALSE;

		double x1, y1, pixelX, pixelY;
		LRESULT lResult = (LRESULT)1;

		if (m_IsDistanceMeasuring || m_IsAreaMeasuring)
		{
			vector<Point3D>::iterator iter;

			m_pDoc->DataReader(m_pDoc->GetPathName(), (int)wParam);
			vector<Point3D>& input = const_cast<vector<Point3D>&>(m_pDoc->m_ir.Get3DPoints());

			for (iter = input.begin(); iter != input.end(); iter++)
			{
				// This section draws array of x,y coordinates with _MapWinGIS::tkCursorMode::cmMeasure;
				if (iter == input.begin())
				{
					x1 = iter->x;
					y1 = iter->y;
					m_map.ProjToPixel(x1, y1, &pixelX, &pixelY);
					DoMouseDownEvent(pixelX, pixelY);
				}
			}
		}
		else
		{
			vector<CPoint3d>::iterator iter;
			m_pDoc->DataReader(m_pDoc->GetPathName(), (int)wParam);
			vector<CPoint3d>& input = const_cast<vector<CPoint3d>&>(m_pDoc->m_ir.GetCPoint3ds());
			OnDrawingToMapD(input, input.size(), Color, fill);
			input.clear();
		}
		return lResult;

    }

LRESULT CTopoGraphicxGISView::OnTransPlot(WPARAM wp, LPARAM lp)
{
	CArray<CTransPoint, CTransPoint &> *tpArray = (CArray<CTransPoint, CTransPoint &> *)lp;
	int nPoints = (int)wp;
	int nLayers = m_map.GetNumLayers();
	BSTR bStr = NULL;
	bool bShapefileExits = false;
	int layerHandle = nLayers;
	long nXNTM, nYNTM, nXUTM, nYUTM, nLon, nLat, npointID, nLocation, nOrder;

	IShapefilePtr _sf;
	IShapePtr shp;

	for (int i = 0; i < nLayers; i++)
	{
		_sf = m_map.get_Shapefile(i);
		_sf->get_Filename(&bStr);
		if (bStr == _bstr_t("PointsFromTrans"))
		{
			bShapefileExits = true;
			layerHandle = i;
			break;
		}

	}
	
#pragma region DrawingOptions
		VARIANT_BOOL doptionsFlag = true;

		IShapeDrawingOptionsPtr pDrawingOptions;
		pDrawingOptions.CreateInstance(__uuidof(_MapWinGIS::ShapeDrawingOptions));
		pDrawingOptions->put_DynamicVisibility(doptionsFlag);
		pDrawingOptions->put_FrameType(_MapWinGIS::tkLabelFrameType::lfRectangle);
		m_options->AlignPictureByBottom = true;
		m_options->put_PointType(_MapWinGIS::tkPointSymbolType::ptSymbolPicture);
		CString path(Environment::CurrentDirectory);

		path.Append(_T("\\HelpFiles\\icons\\marker.png"));
		IImagePtr img;
		img.CreateInstance(__uuidof(_MapWinGIS::Image));
		img = OpenMarker(path);

		if (img)
			m_options->put_Picture(img);
		m_options->put_PointType(_MapWinGIS::tkPointSymbolType::ptSymbolPicture);

#pragma endregion

	if (!bShapefileExits)
	{
		_sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));

		ILabelsPtr pLabels;
		pLabels.CreateInstance(__uuidof(_MapWinGIS::Labels));
// Set projection
//		if (m_ProjectionIsSet)
//		{
//			IGeoProjectionPtr gp;
//			gp.CreateInstance(__uuidof(_MapWinGIS::GeoProjection));
//			gp->ImportFromEPSG(m_epsgCode);
//			sf->put_GeoProjection(gp);
//
//		}

		CString shapefileStub(_T("PointsFromTrans"));

		//	VARIANT vBlock;
		VARIANT_BOOL createFlag = true;
		VARIANT_BOOL cellFlag = true;
		VARIANT_BOOL vFlag = true;
		VARIANT_BOOL shapeFlag = true;


		USES_CONVERSION;
		createFlag = _sf->CreateNew(_bstr_t("PointsFromTrans.shp"), nPoints > 1? _MapWinGIS::ShpfileType::SHP_MULTIPOINT: _MapWinGIS::ShpfileType::SHP_POINT);

		//_sf->get_Labels(&pLabels);
		pLabels->put_AvoidCollisions(true);
		_sf->put_DefaultDrawingOptions(pDrawingOptions);
		pLabels->put_Alignment(_MapWinGIS::tkLabelAlignment::laCenterLeft);
		pLabels->put_AutoOffset(true);
		pLabels->put_FrameVisible(false);
		pLabels->put_RemoveDuplicates(true);
		_sf->put_Labels(pLabels);
		nXNTM = _sf->EditAddField(_bstr_t("NTM_EASTING"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12);
		nYNTM = _sf->EditAddField(_bstr_t("NTM_NORTHING"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12);
		nXUTM = _sf->EditAddField(_bstr_t("UTM_EASTING"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12);
		nYUTM = _sf->EditAddField(_bstr_t("UTM_NORTHING"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12);
		nLon = _sf->EditAddField(_bstr_t("Longitude"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12);
		nLat = _sf->EditAddField(_bstr_t("Latitude"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12);
		npointID = _sf->EditAddField(_bstr_t("PointID"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12);
		nLocation = _sf->EditAddField(_bstr_t("Location"), _MapWinGIS::FieldType::STRING_FIELD, 42, 42);
		nOrder = _sf->EditAddField(_bstr_t("Order"), _MapWinGIS::FieldType::INTEGER_FIELD, 1, 3);
		//	double dis = 0.0, distance = 0.0;
	}
	else
	{
		_sf = m_map.get_Shapefile(layerHandle);
		nXNTM = _sf->GetFieldIndexByName(_bstr_t("NTM_EASTING"));
		nYNTM = _sf->GetFieldIndexByName(_bstr_t("NTM_NORTHING"));
		nXUTM = _sf->GetFieldIndexByName(_bstr_t("UTM_EASTING"));
		nYUTM = _sf->GetFieldIndexByName(_bstr_t("UTM_NORTHING"));
		nLon = _sf->GetFieldIndexByName(_bstr_t("Longitude"));
		nLat = _sf->GetFieldIndexByName(_bstr_t("Latitude"));
		npointID = _sf->GetFieldIndexByName(_bstr_t("PointID"));
		nLocation = _sf->GetFieldIndexByName(_bstr_t("Location"));
		nOrder = _sf->GetFieldIndexByName(_bstr_t("Order"));

	}

	// check if PointsFromTrans shapefile exits
	// no, create
	// add points shape to shapefile
	for (int i = 0; i < nPoints; i++)
	{
		CTransPoint& tp = tpArray->GetAt(i);

		CString markerFile(_T("\\HelpFiles\\icons\\beaconmarker"));
		CString ss;
		ss.Format(_T("%d%s"), tp.Order,_T(".png"));
		ss.Trim();
		markerFile.Append(ss);

		path.Append(markerFile);
		if (!PathFileExists(path))
		{
			CString path2(Environment::CurrentDirectory);
			path2.Append(_T("\\HelpFiles\\icons\\marker.png"));
			path = path2;
		}

		IImagePtr img;
		img.CreateInstance(__uuidof(_MapWinGIS::Image));
		img = OpenMarker(path);

		if (img)
			m_options->put_Picture(img);

		IPointPtr pnt;
		pnt.CreateInstance(__uuidof(_MapWinGIS::Point));
		VARIANT_BOOL sflag = true;

		pnt->put_x(tp.Lat);
		pnt->put_y(tp.Lon);
		long index;
		shp->get_numPoints(&index);
		sflag = shp->InsertPoint(pnt, &index);

		long shpIndex;
		_sf->get_NumShapes(&shpIndex);
		_sf->EditInsertShape(shp, &shpIndex);
		VARIANT pX; VariantInit(&pX);

		VariantInit(&pX);
		pX.vt = VT_BSTR;
		pX.bstrVal = _bstr_t(tp.Location);

		if (!_sf->EditCellValue(m_fldID[nLocation], shpIndex, pX))
		{
			long errorCode; _sf->get_LastErrorCode(&errorCode);
			BSTR lastError; _sf->get_ErrorMsg(errorCode, &lastError);
			CString errMsg(lastError);
			AfxMessageBox(errMsg);
		}

		VariantInit(&pX);
	//	pX.vt = VT_BSTR;
		pX.bstrVal = _bstr_t(tp.NTMBelt);

		if (!_sf->EditCellValue(m_fldID[nNTMBelt], shpIndex, pX))
		{
			long errorCode; _sf->get_LastErrorCode(&errorCode);
			BSTR lastError; _sf->get_ErrorMsg(errorCode, &lastError);
			CString errMsg(lastError);
			AfxMessageBox(errMsg);
		}

		VariantInit(&pX);
		pX.bstrVal = _bstr_t(tp.UTMZone);
		if (!_sf->EditCellValue(m_fldID[nUTMZone], shpIndex, pX))
		{
			long errorCode; _sf->get_LastErrorCode(&errorCode);
			BSTR lastError; _sf->get_ErrorMsg(errorCode, &lastError);
			CString errMsg(lastError);
			AfxMessageBox(errMsg);
		}

		VariantInit(&pX);
		pX.bstrVal = _bstr_t(tp.nxx);
		if (!_sf->EditCellValue(m_fldID[nXNTM], shpIndex, pX))
		{
			long errorCode; _sf->get_LastErrorCode(&errorCode);
			BSTR lastError; _sf->get_ErrorMsg(errorCode, &lastError);
			CString errMsg(lastError);
			AfxMessageBox(errMsg);
		}

		VariantInit(&pX);
		pX.bstrVal = _bstr_t(tp.nyy);
		if (!_sf->EditCellValue(m_fldID[nYNTM], shpIndex, pX))
		{
			long errorCode; _sf->get_LastErrorCode(&errorCode);
			BSTR lastError; _sf->get_ErrorMsg(errorCode, &lastError);
			CString errMsg(lastError);
			AfxMessageBox(errMsg);
		}

		VariantInit(&pX);
		pX.bstrVal = _bstr_t(tp.uxx);
		if (!_sf->EditCellValue(m_fldID[nXUTM], shpIndex, pX))
		{
			long errorCode; _sf->get_LastErrorCode(&errorCode);
			BSTR lastError; _sf->get_ErrorMsg(errorCode, &lastError);
			CString errMsg(lastError);
			AfxMessageBox(errMsg);
		}

		VariantInit(&pX);
		pX.bstrVal = _bstr_t(tp.uyy);
		if (!_sf->EditCellValue(m_fldID[nYUTM], shpIndex, pX))
		{
			long errorCode; _sf->get_LastErrorCode(&errorCode);
			BSTR lastError; _sf->get_ErrorMsg(errorCode, &lastError);
			CString errMsg(lastError);
			AfxMessageBox(errMsg);
		}

		VariantInit(&pX);
		pX.bstrVal = _bstr_t(tp.pointId);
		if (!_sf->EditCellValue(m_fldID[npointID], shpIndex, pX))
		{
			long errorCode; _sf->get_LastErrorCode(&errorCode);
			BSTR lastError; _sf->get_ErrorMsg(errorCode, &lastError);
			CString errMsg(lastError);
			AfxMessageBox(errMsg);
		}

		VariantInit(&pX);
		pX.bstrVal = _bstr_t(tp.Lat);
		if (!_sf->EditCellValue(m_fldID[nLat], shpIndex, pX))
		{
			long errorCode; _sf->get_LastErrorCode(&errorCode);
			BSTR lastError; _sf->get_ErrorMsg(errorCode, &lastError);
			CString errMsg(lastError);
			AfxMessageBox(errMsg);
		}

		VariantInit(&pX);
		pX.bstrVal = _bstr_t(tp.Lon);
		if (!_sf->EditCellValue(m_fldID[nLon], shpIndex, pX))
		{
			long errorCode; _sf->get_LastErrorCode(&errorCode);
			BSTR lastError; _sf->get_ErrorMsg(errorCode, &lastError);
			CString errMsg(lastError);
			AfxMessageBox(errMsg);
		}

		VariantInit(&pX);
		pX.vt = VT_INT;
		pX.bstrVal = _bstr_t(tp.Order);
		if (!_sf->EditCellValue(m_fldID[nOrder], shpIndex, pX))
		{
			long errorCode; _sf->get_LastErrorCode(&errorCode);
			BSTR lastError; _sf->get_ErrorMsg(errorCode, &lastError);
			CString errMsg(lastError);
			AfxMessageBox(errMsg);
		}
		_sf->Save(nullptr);
		VariantClear(&pX);
	}

	return (LRESULT)0;
}

void CTopoGraphicxGISView::OnUpdateDataPlot(CCmdUI *pCmdUI)
    {
    // TODO: Add your command update UI handler code here
    }

void CTopoGraphicxGISView::OnBtnPlotpoint()
    {
	if (!m_dpInput)
	{
		m_dpInput = new CPointDataInput(&m_map, m_layerHandle, this);
		CString str;
		str.Format(IDS_INPUTBOX_TITLE, AfxGetAppName());
		m_dpInput->SetWindowText(str);
		m_dpInput->SetMessage(WM_USER_POINTPLOTTING);// Set Plotting Message
		m_dpInput->ShowWindow(SW_NORMAL);
	}
	else
	{
		m_dpInput->ShowWindow(SW_NORMAL);
	}
    }

void CTopoGraphicxGISView::OnUpdateBtnPlotpoint(CCmdUI *pCmdUI)
    {
  /*    
    IShapefilePtr sf;
    HRESULT hResult = sf.CreateInstance(CLSID_Shapefile);
    sf = m_map.get_Shapefile(m_layerHandle);
    MapWinGIS::ShpfileType shpfiletype = sf->GetShapefileType();
    pCmdUI->Enable(shpfiletype == MapWinGIS::SHP_POINT);
    */
    }
#pragma endregion

#pragma region Drawings
LRESULT CTopoGraphicxGISView::GeometriesPlotting(WPARAM wParam, LPARAM lParam)
{
	//ILinePatternPtr lp;
	//lp.CreateInstance(__uuidof(LinePattern));
	//lp->AddLine(tkMapColor::Black, 6.0, _MapWinGIS::tkDashStyle::dsDash);

	double pixelX = 0.0;
	double pixelY = 0.0;
	CArray<CPoint3d, CPoint3d> *ArrayP3d = (CArray<CPoint3d, CPoint3d>*)(LPARAM)lParam;
	int* code = (int*)(WPARAM)wParam;
	int nSize = code[0];// LOWORD((WORD)(WPARAM)wParam);//ProjectionType
	int nGeometryType = code[1];// HIWORD((WORD)(WPARAM)wParam);//Geometry Type
	double x1, y1, x2, y2;
	int nPoints = ArrayP3d->GetCount();
	LRESULT lResult = (LRESULT)1;


	if (m_IsDistanceMeasuring || m_IsAreaMeasuring)
	{
	// This section draws array of x,y coordinates with _MapWinGIS::tkCursorMode::cmMeasure;
		for (int i = 0; i < nPoints; i++)
		{
			CPoint3d p3d = (CPoint3d)ArrayP3d->GetAt(i);
			x1 = p3d.xx;
			y1 = p3d.yy;
			m_map.ProjToPixel(x1, y1, &pixelX, &pixelY);
			DoMouseDownEvent(pixelX, pixelY);
		}
		return lResult;
	}

	long pixelSize = 1;
	unsigned long Color = m_pDoc->m_MapForeColor;
	VARIANT* xPoints = new VARIANT[nPoints];
	VARIANT* yPoints = new VARIANT[nPoints];

	if (m_layerHandle == -1)
	{
		IShapefilePtr sf;
		sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
		sf->CreateNew(_T(""), _MapWinGIS::ShpfileType::SHP_POLYLINE);
		m_layerHandle = m_map.AddLayer(sf, VARIANT_BOOL(1));
	}
	else
	{
		m_layerHandle = m_pWnd->m_wndLegendView.GetSelectedLayer();
	}


	switch (safe_cast<GeometryDrawingType>(nGeometryType))
	{
	case GeometryDrawingType::DrawPoint:
	{
		x1 = ArrayP3d->GetAt(0).xx;
	    y1 = ArrayP3d->GetAt(0).yy;
		m_map.DrawPointEx(m_layerHandle, x1, y1, pixelSize, Color);
		break;
	}
	case GeometryDrawingType::DrawLine:
	{
		x1 = ArrayP3d->GetAt(0).xx;
		y1 = ArrayP3d->GetAt(0).yy;
		x2 = ArrayP3d->GetAt(1).xx;
		y2 = ArrayP3d->GetAt(1).yy;
		m_map.DrawLineEx(m_layerHandle, x1, y1, x2, y2, pixelSize, Color);
/*
		//get next point for continuous line
		m_Prompts.RemoveAll();
		m_Prompts.Add(_T("Enter coordinates of next point"));
		double * oldValues = new double[2];
		oldValues[0] = x2;
		oldValues[1] = y2;
		int * code = new int[3];
		code[0] = m_nProjectionType;
		code[1] = m_GeometryType;
		code[2] = m_inputNo++;
		m_pWnd->m_wndInputBar.GetInput(m_Prompts, code, WM_USER_DRAW_GEOMETRIES, this, 2, oldValues);
		delete[] oldValues;
*/
		delete[] code;
		break;
	}
	case GeometryDrawingType::DrawRectangle:
	case GeometryDrawingType::DrawPolygon:
	{
		for (int i = 0; i < nPoints; i++)
		{
			(xPoints + i)->dblVal = ArrayP3d->GetAt(i).xx;
			(yPoints + i)->dblVal = ArrayP3d->GetAt(i).xx;
		}
		m_map.DrawPolygonEx(m_layerHandle, xPoints, yPoints, nPoints, Color, FALSE);
		break;
	}
	case GeometryDrawingType::DrawCircle:
	{
		x1 = ArrayP3d->GetAt(0).xx;
		y1 = ArrayP3d->GetAt(0).yy;
		double pixelRadius = ArrayP3d->GetAt(0).zz;
		BOOL fill = FALSE;
		m_map.DrawCircleEx(m_layerHandle, x1, y1, pixelRadius, Color, fill);

	}	
	case GeometryDrawingType::DrawWideCircle:
	{
		x1 = ArrayP3d->GetAt(0).xx;
		y1 = ArrayP3d->GetAt(0).yy;
		double pixelRadius = ArrayP3d->GetAt(0).zz;
		short Width = (short)ArrayP3d->GetAt(0).data;
		BOOL fill = FALSE;
		m_map.DrawWideCircleEx(m_layerHandle, x1, y1, pixelRadius, Color, fill, Width);
		break;
	}
	case GeometryDrawingType::DrawWidePolygon:
	{
		short Width = 10;
		BOOL fill = FALSE;
		for (int i = 0; i < nPoints; i++)
		{
			(xPoints + i)->dblVal = ArrayP3d->GetAt(i).xx;
			(yPoints + i)->dblVal = ArrayP3d->GetAt(i).xx;
		}
		m_map.DrawWidePolygonEx(m_layerHandle, xPoints, yPoints, nPoints, Color, fill, Width);
		break;
	}
	}
	m_map.Redraw2(_MapWinGIS::tkRedrawType::RedrawMinimal);
	m_map.ZoomToLayer(m_layerHandle);

	delete[] xPoints;
	delete[] yPoints;
	lResult = 0;
	return lResult;
}
LRESULT CTopoGraphicxGISView::RoadTypesPlotting(WPARAM wParam, LPARAM lParam)
{
	return LRESULT(0);
}

void CTopoGraphicxGISView::OnDrawLine()
	{
	//MAKELPARAM(m_nProjectionType, m_GeometryType);
	// get end line coordinates
	m_GeometryType = (int)GeometryDrawingType::DrawLine;
	m_Prompts.RemoveAll();
	m_Prompts.Add(_T("Enter coordinates of first point (x1,y1)"));
	m_Prompts.Add(_T("Enter coordinates of second point (x2,y2)"));
	int * code = new int[4];
	code[0] = m_nProjectionType;
	code[1] = m_GeometryType;
	code[2] = m_inputNo++;
	code[3] = 2;
	m_pWnd->m_wndInputBar.GetInput(m_Prompts, code, WM_USER_DRAW_GEOMETRIES, this, 2);
	delete[] code;
	// TODO: Add your command handler code here
	}

void CTopoGraphicxGISView::OnDrawRectangle()
	{
	m_GeometryType = (int)GeometryDrawingType::DrawRectangle;
	m_Prompts.RemoveAll();
	m_Prompts.Add(_T("Enter coordinates of first point (x1,y1)"));
	m_Prompts.Add(_T("Enter coordinates of second point (x2,y2)"));
	m_Prompts.Add(_T("Enter coordinates of third point (x3,y3)"));
	m_Prompts.Add(_T("Enter coordinates of fourth(last) point (x4,y4)"));
	int * code = new int[4];
	code[0] = m_nProjectionType;
	code[1] = m_GeometryType;
	code[2] = m_inputNo++;
	code[3] = 4;
	m_pWnd->m_wndInputBar.GetInput(m_Prompts, code, WM_USER_DRAW_GEOMETRIES, this, 2);
	delete [] code;
}

void CTopoGraphicxGISView::OnDrawCircle()
	{//double x, double y, double pixelRadius, unsigned long Color, BOOL fill, short Width
	m_GeometryType = (int)GeometryDrawingType::DrawCircle;
	m_Prompts.RemoveAll();
	m_Prompts.Add(_T("Enter coordinates of first point (x,y) and circle radius"));
	int * code = new int[4];
	code[0] = m_nProjectionType;
	code[1] = m_GeometryType;
	code[2] = m_inputNo++;
	code[3] = 1;
	m_pWnd->m_wndInputBar.GetInput(m_Prompts, code, WM_USER_DRAW_GEOMETRIES, this, 3);
	delete[] code;
}

void CTopoGraphicxGISView::OnDrawPolygon()
{//VARIANT * xPoints, VARIANT * yPoints, long numPoints, unsigned long Color, BOOL fill

	m_GeometryType = (int)GeometryDrawingType::DrawPolygon;
	m_Prompts.RemoveAll();
	m_Prompts.Add(_T("Enter number of points in polygon)"));
	m_Prompts.Add(_T("Enter coordinates of first point (x,y)"));
	m_Prompts.Add(_T("Enter coordinates of next point"));
	int * code = new int[4];
	code[0] = m_nProjectionType;
	code[1] = m_GeometryType;
	code[2] = m_inputNo++;
	code[3] = -1;
	m_pWnd->m_wndInputBar.GetInput(m_Prompts, code, WM_USER_DRAW_GEOMETRIES, this, 2);
	delete[] code;

}

void CTopoGraphicxGISView::OnDrawPolyline()
	{//VARIANT * xPoints, VARIANT * yPoints, long numPoints, unsigned long Color, BOOL fill
	m_GeometryType = (int)GeometryDrawingType::DrawPolyline;
	m_Prompts.RemoveAll();
	m_Prompts.Add(_T("Enter number of points in polyline)"));
	m_Prompts.Add(_T("Enter coordinates of first point (x,y)"));
	m_Prompts.Add(_T("Enter coordinates of next point"));
	int * code = new int[4];
	code[0] = m_nProjectionType;
	code[1] = m_GeometryType;
	code[2] = m_inputNo++;
	code[3] = -1;
	m_pWnd->m_wndInputBar.GetInput(m_Prompts, code, WM_USER_DRAW_GEOMETRIES, this, 2);
	delete[] code;
}

void CTopoGraphicxGISView::OnDrawPoint()
	{//(double x, double y, long pixelSize, unsigned long Color
	m_GeometryType = (int)GeometryDrawingType::DrawLine;
	m_Prompts.RemoveAll();
	m_Prompts.Add(_T("Enter coordinates of point (x,y)"));
	int * code = new int[4];
	code[0] = m_nProjectionType;
	code[1] = m_GeometryType;
	code[2] = m_inputNo++;
	code[3] = 1;
	m_pWnd->m_wndInputBar.GetInput(m_Prompts, code, WM_USER_DRAW_GEOMETRIES, this, 2);
	delete[] code;
}
IShapefilePtr CTopoGraphicxGISView::CreateLines(POINTF p1, POINTF p2)
{
	IShapefilePtr sf;
	sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
	sf->CreateNew(_T(""), _MapWinGIS::ShpfileType::SHP_POLYLINE);
	IShapePtr shp;
	shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
	shp->Create(_MapWinGIS::ShpfileType::SHP_POLYLINE);
	IPointPtr pt;
	pt.CreateInstance(__uuidof(_MapWinGIS::Point));
	pt->x = p1.x;
	pt->y = p1.y;
	long index = shp->numPoints;
	shp->InsertPoint(pt, &index);
	pt->x = p2.x;
	pt->y = p2.y;
	index = shp->numPoints;
	shp->InsertPoint(pt, &index);

	index = sf->NumShapes;
	sf->EditInsertShape(shp, &index);
	return sf;

}

void CTopoGraphicxGISView::OnBtnExpress()
{
	// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnBtnRuralroad()
{
	// TODO: Add your command handler code here
}


#pragma endregion

#pragma region ZoomingAndMeasuring
long CTopoGraphicxGISView::SafeCursor(long newCursor)
{
	m_oldCursor = m_map.GetCursorMode();
	m_map.SetCursorMode(newCursor);
	return m_oldCursor;
}
void CTopoGraphicxGISView::RestoreCursor()
{
	m_map.SetCursorMode(m_oldCursor);
}
void CTopoGraphicxGISView::OnScaleSelection(UINT nID)
{
	double nScale = 0.0;
	if (nID == IDR_MENU_SCALE_LAST)
	{
		COneInput *oneinput = new COneInput(this);
		oneinput->SetWindowText(_T("Get User Scale"));

		if (oneinput->DoModal() == IDOK)
		{
			nScale = s2d(oneinput->m_OneInput);
		}
		delete oneinput;
	}
	else
	{

		CString str;
		int i = 0;
		str.LoadString(nID);
		i = str.ReverseFind('1');
		str = str.Right(str.GetLength() - i);
		nScale = s2d(str);
	}

	m_map.put_CurrentScale(nScale);
	m_map.Redraw();

}
void CTopoGraphicxGISView::OnUpdateScaleSelection(CCmdUI *pCmdUI)
{

}

void CTopoGraphicxGISView::OnZoomPan()
{
	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmPan);
	m_curCursor = _MapWinGIS::tkCursorMode::cmPan;
	m_map.Redraw();
	m_bEndMouseResponse = true;
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom Pan"));
//	_MapWinGIS::tkCursorMode::cmAddShape;
	// TODO: Add your command handler code here
}

void CTopoGraphicxGISView::OnZoomOut()
{
	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmZoomOut);
	m_curCursor = _MapWinGIS::tkCursorMode::cmZoomOut;
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom Out"));
}

void CTopoGraphicxGISView::OnZoomIn()
{
	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmZoomIn);
	m_curCursor = _MapWinGIS::tkCursorMode::cmZoomIn;
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom In"));
}

void CTopoGraphicxGISView::OnEditExitcursor()
{
	m_map.SetCursorMode(_MapWinGIS::tkCursorMode::cmNone);
	// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnZoomMaxextent()
{
	m_map.ZoomToMaxExtents();
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom Max Extent"));
}

void CTopoGraphicxGISView::OnZoomExtent()
{
	m_map.ZoomToMaxExtents();
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom Extent"));
}

void CTopoGraphicxGISView::OnZoomSelected()
{

	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmSelection);
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom Selected"));
}

void CTopoGraphicxGISView::OnZoomPrevious()
{
	m_map.ZoomToPrev();
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom Previous"));
}

void CTopoGraphicxGISView::OnZoomNext()
{
        m_map.ZoomToNext();
		m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom Next"));
}

void CTopoGraphicxGISView::OnZoomLayer()
{
		// TODO: Add your command handler code here
	if ((m_layerHandle = m_pWnd->m_wndLegendView.GetSelectedLayer()) != -1)
	{
		//Get the layer handle for the selected treeview item
		m_map.ZoomToLayer(m_layerHandle);
	}
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom To Layer"));
}

void CTopoGraphicxGISView::OnZoomSelect()
{
	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmSelection);

}
LRESULT CTopoGraphicxGISView::OnPointZoomToPoint(WPARAM wParam, LPARAM lParam)
    {
	  //  CStringArray * ArrayP3d = (CStringArray*)(LPARAM)lParam;
		CPoint3d *p3d = (CPoint3d*)(LPARAM)lParam;
        double Lat = p3d->xx;
        double Lon = p3d->yy;
        if(Lat > 90 || Lat < -90) Lat = 90;// north - south
        if(Lon > 180 || Lon < -180) Lon = 180;// east - west
	//	m_map.SetGeographicExtents2(Lon, Lat, 20.0);// redundant call
	//	// or
        m_map.put_Longitude(Lon);
        m_map.put_Latitude(Lat);
	//	long nScale = m_map.get_CurrentScale();
		m_map.ZoomIn(10.0);
        m_map.Redraw2(_MapWinGIS::tkRedrawType::RedrawMinimal);
		LRESULT lResult = 1;
		m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom To Point"));
		return lResult;
    }

void CTopoGraphicxGISView::OnZoomTopoint()
{
	// get coordinates input
	m_Prompts.RemoveAll();
	m_Prompts.Add(_T("Get Coordinates of Point to zoom (x, y"));
	int * code = new int[3];
	code[0] = m_nProjectionType;
	code[1] = m_GeometryType;
	code[2] = m_inputNo++;
	m_pWnd->m_wndInputBar.GetInput(m_Prompts, code, WM_USER_DRAW_GEOMETRIES, this, 2);
}

void CTopoGraphicxGISView::OnZoomPoint()
{
	// get coordinates input
	m_Prompts.RemoveAll();
	m_Prompts.Add(_T("Get Coordinates of Point to zoom (x, y"));
	int * code = new int[3];
	code[0] = m_nProjectionType;
	code[1] = m_GeometryType;
	code[2] = m_inputNo++;
	m_pWnd->m_wndInputBar.GetInput(m_Prompts, code, WM_USER_DRAW_GEOMETRIES, this, 2);
}

void CTopoGraphicxGISView::OnSelectByRect()
{
	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmSelection);
	m_curCursor = _MapWinGIS::tkCursorMode::cmSelection;
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom Select By Rect"));

}
void CTopoGraphicxGISView::OnSelectByPoly()
{
	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmSelectByPolygon);
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom Select By Poly"));

}

void CTopoGraphicxGISView::OnUpdateSelectByRect(CCmdUI *pCmdUI)
{
	//pCmdUI->Enable(m_map.GetNumLayers() >= 1);
}
void CTopoGraphicxGISView::OnUpdateSelectByPoly(CCmdUI *pCmdUI)
{
	//pCmdUI->Enable(m_map.GetNumLayers() >= 1);

}

void CTopoGraphicxGISView::OnZoomArrow()
{
    m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmNone);
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom Arrow"));
	// TODO: Add your command handler code here
}

void CTopoGraphicxGISView::OnZoomNone()
{
	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmNone);
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom None"));
}

LRESULT CTopoGraphicxGISView::OnZoomSettings(WPARAM wParam, LPARAM lParam)
    {
    AfxMessageBox(_T("Zoom Setting Dialog"));
    return (LRESULT)0;
    }
LRESULT CTopoGraphicxGISView::OnZoomPercent(WPARAM wParam, LPARAM lParam)
    {
          double zoomValue = int(lParam);
          bool zd = (bool)(WPARAM)(wParam);

          if(zd)
              m_map.ZoomIn(zoomValue);
          else
              m_map.ZoomOut(zoomValue);
	      m_map.Redraw();
		  m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Zoom Percent:") + CString(d2s(zoomValue)));
		  return (LRESULT)0;
    }
void CTopoGraphicxGISView::OnBtnIdentity()
{

	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmIdentify);
	m_curCursor = _MapWinGIS::tkCursorMode::cmIdentify;
	IIdentifierPtr identi;
	identi.CreateInstance(__uuidof(_MapWinGIS::Identifier));
	identi = m_map.GetIdentifier();
	identi->put_IdentifierMode(_MapWinGIS::tkIdentifierMode::imAllLayers);
	identi->put_HotTracking((VARIANT_BOOL)TRUE);
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Identity"));
	// TODO: Add your command handler code here
}

void CTopoGraphicxGISView::OnUpdateBtnIdentity(CCmdUI* pCmdUI)
{
	// TODO: Add your command update UI handler code here
}

void CTopoGraphicxGISView::OnUpdateZoomNone(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}


void CTopoGraphicxGISView::MarkPoints()
        {
        IShapefilePtr sf;
        HRESULT hResult = sf.CreateInstance(CLSID_Shapefile);
        m_layerAtribute.SetSize(0);

        CString filename = m_pApp->m_docFolder + "topoPoints.shp";
	USES_CONVERSION;
         VARIANT_BOOL retVal = true;
         hResult = sf->Open(_bstr_t(filename), nullptr);
         retVal = true;

         m_layerHandle = m_map.AddLayer(sf, true); // in case a copy of shapefile was created by 
                                                   // GlobalSettings.ReprojectLayersOnAdding
         retVal = true;
         if(!sf->CreateNew(_bstr_t(""), _MapWinGIS::ShpfileType::SHP_POINT))
            {
                long errorCode;
                hResult = sf->get_LastErrorCode(&errorCode);
                BSTR errorMessage; 
                sf->get_ErrorMsg(errorCode, &errorMessage);
                CString serror(errorMessage);
                AfxMessageBox(_T("Failed to create shapefile: ") + serror + _T(" ") + filename);// + sf.ErrorMsg[sf.LastErrorCode]);
                return;
            }
    #pragma region DrawingOptions
        sf->InteractiveEditing = true;
        sf->put_CollisionMode(_MapWinGIS::tkCollisionMode::AllowCollisions);
        sf->put_DefaultDrawingOptions(m_options);
    #pragma endregion
        if(sf->StartEditingShapes(true, nullptr))
            {
                m_pointNameID = sf->EditAddField(_bstr_t("PointName"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12);
                m_pointDescID = sf->EditAddField(_bstr_t("PointDescription"), _MapWinGIS::FieldType::STRING_FIELD, 12, 12);
                m_pointXID = sf->EditAddField(_bstr_t("POINT_X"), _MapWinGIS::FieldType::DOUBLE_FIELD, 6, 12);
                m_pointYID = sf->EditAddField(_bstr_t("POINT_Y"), _MapWinGIS::FieldType::DOUBLE_FIELD, 6, 12);
            }
        sf->SaveAs(_bstr_t(filename), nullptr);
        m_layerHandle = m_map.AddLayer(sf, true);  
      //  sf->Save(nullptr);
        m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmNone);
        m_layerAtribute.SetSize(0);
        m_layerAtribute.Add(filename);
        m_layerAtribute.Add(_T("PointName"));
        m_layerAtribute.Add(_T("PointDescription"));
        m_layerAtribute.Add(_T("POINT_X"));
        m_layerAtribute.Add(_T("POINT_Y"));
		m_udList->BeginBatch();// begin undolist


        }
void CTopoGraphicxGISView::ZoomToValues()
    {        
/*    
        m_menu = nullptr;  // a menu to be displayed
        int _fieldIndex = -1;           // the index of the [Name] field
        IShapefilePtr sf;
        HRESULT hResult = sf.CreateInstance(CLSID_Shapefile);
   
        // <summary>
        // Loads layers, builds the lists of unique names for the [Name] field, registers event handler
        // </summary>
        m_map.put_Projection(tkMapProjection::PROJECTION_GOOGLE_MERCATOR);

            CString filename = "buildings.shp";

//            if (!File.Exists(filename))
//            {
//                MessageBox.Show("Couldn't file the file: " + filename);
//                return;
//            }
//
            sf->Open(_bstr_t(filename), nullptr);
            m_layerHandle = m_map.AddLayer(sf, true);
            sf = m_map.get_Shapefile(m_layerHandle);     // in case a copy of shapefile was created 
                                                         // by GlobalSettings.ReprojectLayersOnAdding

            sf->Labels->Generate(_bstr_t("[Name]"), tkLabelPositioning::lpCenter, false);
            sf->Labels->TextRenderingHint = tkTextRenderingHint::SystemDefault;
            _fieldIndex = (long)sf->Table->FieldIndexByName(_bstr_t("Name"));
            Dictionary<System::String^, int>^ names = gcnew Dictionary<System::String^, int>();
            VARIANT name;
            for (int i = 0; i < sf->NumShapes; i++)
            {
                name = sf->Table->CellValue[i][_fieldIndex];
               CString s(name.bstrVal);
               String^ ss(s);
                if (names->ContainsKey(ss)
                {
                names[name.cVal]++;
                }
                else
                {
                names->Add(name.cVal, 1);
                }
            }

            gcroot<System::Collections::Generic::IEnumerable<System::String^>> list = names->Where(val => val.Value == 1).Select(val => val.Key);
            m_menu = gcnew ContextMenuStrip();

            // there can be to much names to show in a single dropdown, 
            // therefore let's add letters of alphabet as the first level of the menu
            System::String^ s = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
            for (int i = 0; i < s->Length; i++)
            {
                ToolStripMenuItem^ item = gcnew ToolStripMenuItem();
                item->Name = s[i].ToString();
                item->Text = s[i].ToString();
                m_menu->Items->Add(item);
            }

            // adding names under particular letters
          //  foreach (string name in list)

            gcroot<System::Collections::Generic::IEnumerator<System::String^>^> iter;
            iter = list->GetEnumerator();
       //     iter->MoveNext();
            while(iter->MoveNext())
            {
            System::String^ name = (String^)iter->Current;
            System::SByte^ ch = name->Substring[0];//.ToString();
                for each (ToolStripMenuItem^ item in m_menu->Items)
                {
                if (item->Name->Substring[0] == (System::SByte^)ch)
                    {
                        m_subItem = gcnew ToolStripMenuItem();
                        //m_subItem->Click += gcnew EventHandler(&CTopoGraphicxGISView::OnItemClicked);
                        m_subItem->Click += MAKE_DELEGATE( System::EventHandler, OnItemClicked );
                        m_subItem->Text = name;
                        m_subItem->Tag = "zoomable";
                        item->DropDownItems->Add(m_subItem);
                        break;
                    }
                }
            }
        
            // now let's remove the unused letters
            for (int i = m_menu->Items->Count - 1; i >= 0; i--)
            {
                ToolStripMenuItem^ item = (ToolStripMenuItem^)m_menu->Items[i];// as ToolStripMenuItem;
                if (item->DropDownItems->Count == 0)
                    m_menu->Items->Remove(item);
            }
       
          //  axMap1.SendMouseDown = true;
          //  axMap1.CursorMode = tkCursorMode.cmNone;
          //  axMap1.MapUnits = tkUnitsOfMeasure.umMeters;
          //  MapEvents.MouseDownEvent += AxMap1MouseDownEvent4;  // change MapEvents to axMap1
  //      */
}

void CTopoGraphicxGISView::OnItemClicked(Object^ sender, EventArgs^ e)
        {
/* 
 //          gcroot<ToolStripMenuItem^> item = (ToolStripMenuItem^)sender;
//            if(item == nullptr) return;
            int _fieldIndex = -1;           // the index of the [Name] field
  //          CString S(item->Tag);
  //          if (item->Tag->ToString() == "zoomable")
             {
               IShapefilePtr sf;
               HRESULT hResult = sf.CreateInstance(CLSID_Shapefile);
               VARIANT* pVal = nullptr;
               sf = m_map.get_Shapefile(m_layerHandle);
                if (sf != nullptr)
                {
                    for (int i = 0; i <sf->NumShapes; i++)
                    {
                        HRESULT hResult = sf->get_CellValue(_fieldIndex, i, pVal);
                       // Debug.Print(s); 
                        CString s(item->Text);
                        if (pVal->bstrVal == s.AllocSysString())//_bstr_t(s))
                        {
                        m_map.ZoomToShape(m_layerHandle, i);
                        m_map.put_CurrentScale(2000);
                            break;
                        }
                    }
                }
            }
            */
       }
   /*    
void CTopoGraphicxGISView::MarkPoints2()
        {
         m_map.put_Projection((long)tkMapProjection::PROJECTION_GOOGLE_MERCATOR);
        CShapefile *sf = new CShapefile();
        CString filename = OpenLayerFile(false);// dataPath + "points.shp";
	USES_CONVERSION;
        BOOL hResult = sf->Open(filename, nullptr);
   //     COleDispatchDriver oddWMP;
        m_layerHandle = m_map.AddLayer(reinterpret_cast<LPDISPATCH>(sf), true);  // in case a copy of shapefile was created by GlobalSettings.ReprojectLayersOnAdding
         if (!sf->CreateNewWithShapeID("", MapWinGIS::ShpfileType::SHP_POINT))
            {
                long errorCode = sf->get_LastErrorCode();
                CString errorMessage = sf->get_ErrorMsg(errorCode);
                AfxMessageBox("Failed to create shapefile: " + errorMessage + " " + filename);// + sf.ErrorMsg[sf.LastErrorCode]);
                return;
            }
         IDispatch* newsf;
      //   newsf->QueryInterface((CLSID_Shapefile, &newsf)//= new CShapefile(sf);
         m_layerHandle = m_map.AddLayer(newsf, true);  // in case a copy of shapefile was created by GlobalSettings.ReprojectLayersOnAdding

#pragma region DrawingOptions
	VARIANT_BOOL doptionsFlag = true;
	IShapeDrawingOptionsPtr options;
	options.CreateInstance(__uuidof(ShapeDrawingOptions));
    options = sf->get_DefaultDrawingOptions();
	options->put_DynamicVisibility(doptionsFlag);
	options->put_FrameType(tkLabelFrameType::lfRectangle);
    options->put_Picture(OpenMarker("HelpFiles\\Icons\\marker.png"));
    options->put_PointType(tkPointSymbolType::ptSymbolPicture);
    sf->put_CollisionMode(tkCollisionMode::AllowCollisions);
    sf->put_DefaultDrawingOptions(options);
#pragma endregion
	     m_map.SetCursorMode((long)MapWinGIS::tkCursorMode::cmNone);
         m_map.put_TrapRMouseDown(true);

        }
*/
IImagePtr CTopoGraphicxGISView::OpenMarker(CString dataPath)
{
    CFileFind fileFind;
    if (!fileFind.FindFile(dataPath))
    {
        AfxMessageBox(_T("Can't find the file: ") + dataPath);
        return nullptr;
    }

//	USES_CONVERSION;
        IImagePtr img;
        img.CreateInstance(__uuidof(_MapWinGIS::Image));
        VARIANT_BOOL variant_bool = true;
        if (!img->Open(_bstr_t(dataPath), _MapWinGIS::ImageType::USE_FILE_EXTENSION, true, nullptr))
        {
        long errorCode; img->get_LastErrorCode(&errorCode);
        BSTR lastError; img->get_ErrorMsg(errorCode, &lastError);
        CString errMsg(lastError);
        AfxMessageBox(errMsg);
        img->Close();
        }
        else
            return img;

        return nullptr;
 }
void CTopoGraphicxGISView::OnButtonClick()
    {
}

void CTopoGraphicxGISView::OnMeasureDistance()
{
//	IMeasuringPtr m_Measuring;
//	m_Measuring.CreateInstance(__uuidof(_MapWinGIS::Measuring));
	m_Measuring = m_map.GetMeasuring();
	m_Measuring->put_MeasuringType(_MapWinGIS::tkMeasuringType::MeasureDistance);
	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmMeasure);
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Measure Distance"));
	m_measuringType = _MapWinGIS::tkMeasuringType::MeasureDistance;
	m_IsDistanceMeasuring = true;
	m_Measuring->put_Persistent(VARIANT_BOOL(m_Persistence));
	

}
void CTopoGraphicxGISView::OnMeasureArea()
{

//	IMeasuringPtr m_Measuring;
//	m_Measuring.CreateInstance(__uuidof(_MapWinGIS::Measuring));
	m_Measuring = m_map.GetMeasuring();
	m_Measuring->put_MeasuringType(_MapWinGIS::tkMeasuringType::MeasureArea);
	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmMeasure);
	m_pWnd->m_wndOutputView.AddToOutputWindow(_T("Measure Area"));
	m_measuringType = _MapWinGIS::tkMeasuringType::MeasureArea;
	m_Measuring->put_Persistent(VARIANT_BOOL(m_Persistence));
	m_IsAreaMeasuring = true;

	// TODO: Add your command handler code here
}
void CTopoGraphicxGISView::OnUpdateMeasureDistance(CCmdUI *pCmdUI)
{
	bool flag = m_measuringType == _MapWinGIS::tkMeasuringType::MeasureDistance;
	pCmdUI->Enable(!flag);
}
void CTopoGraphicxGISView::OnUpdateMeasureArea(CCmdUI *pCmdUI)
{
	bool flag = m_measuringType == _MapWinGIS::tkMeasuringType::MeasureArea;
	pCmdUI->Enable(!flag);
}
#pragma endregion

#pragma region ShapeEditing
void CTopoGraphicxGISView::OnMapobjectEditshape()
    {
        m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmEditShape);
		m_curCursor = tkCursorMode::cmEditShape;
    }
void CTopoGraphicxGISView::OnMapobjectAddshape()
{
    m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cmAddShape);
	m_curCursor = tkCursorMode::cmAddShape;
}
void CTopoGraphicxGISView::OnUpdateMapobjectAddshape(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}
void CTopoGraphicxGISView::OnMapobjectRemshape()
{
	
//	m_map.SetCursorMode((long)_MapWinGIS::tkCursorMode::cm);
}
void CTopoGraphicxGISView::OnUpdateMapobjectRemshape(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}
void CTopoGraphicxGISView::OnMapobjectCreatenew()
{
	IShapefilePtr sf;
	sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
	CString shpFilePath(_T(""));
repeat:
	CreateShapeFile cnsf;
	m_fldID.RemoveAll();
	int nFileInsert = -1, dotpoint = 0, ndots = 0, nNumbers=0;
	if (cnsf.DoModal() == IDOK)
	{
		//_lastPath = txtPath.Text;

		if (cnsf.m_strEditFilePath.IsEmpty())
		{
			AfxMessageBox(L"Enter layer name.");
			goto repeat;
			//return;
		}

		if (cnsf.m_nShapeType == ShpfileType::SHP_MULTIPATCH || cnsf.m_nShapeType == ShpfileType::SHP_NULLSHAPE)
		{
			AfxMessageBox(L"Unsupported shape type.");
			goto repeat;
			//return;
		}

		if (PathFileExists(cnsf.m_strEditFilePath))
		{
			if (AfxMessageBox(L"File with such name already exists; \nWill clone Existing File?", MB_YESNO) == IDYES)
			{
				do
				{
					wchar_t ch = '.';
					ndots = dotpoint = cnsf.m_strEditFilePath.ReverseFind(ch);
					ndots--;

					while (isdigit(cnsf.m_strEditFilePath[ndots]))
					{
						nNumbers++;
						ndots--;
					}

					if (isdigit(cnsf.m_strEditFilePath[dotpoint - 1]))
						nFileInsert = s2i(cnsf.m_strEditFilePath.Mid(dotpoint - nNumbers, nNumbers));
					CString oldss, ss; ss.Format(L"%d", ++nFileInsert);
					oldss = cnsf.m_strEditFilePath.Mid(dotpoint - nNumbers, nNumbers);
				//	cnsf.m_strEditFilePath.Insert(dotpoint, ss.GetString());
					cnsf.m_strEditFilePath.Replace(oldss.GetString(), ss.GetString());
					shpFilePath = cnsf.m_strEditFilePath;
				} while (PathFileExists(cnsf.m_strEditFilePath));
			}
			else
			{
			    goto repeat;

			}
		}
	}

	sf->CreateNewWithShapeID(_bstr_t(shpFilePath), _MapWinGIS::ShpfileType(cnsf.m_nShapeType));
	sf->InteractiveEditing = VARIANT_TRUE;

	for (int fld = 0; fld < cnsf.m_FieldNames.GetCount(); fld++)
	{
		CString Field;
		CString FieldType;
		int Precision;
		int Width;
		m_FieldNames.Add((Field = cnsf.m_FieldNames[fld]));
		m_FieldTypes.Add((FieldType = cnsf.m_FieldTypes[fld]));
		m_Precision.Add((Precision = cnsf.m_Precision[fld]));
		m_FieldWidth.Add((Width = cnsf.m_FieldWidth[fld]));

		if (m_FieldTypes[fld].Compare(L"STRING_FIELD") == 0)
		{
			m_fldID.Add(sf->EditAddField(Field.AllocSysString(), _MapWinGIS::FieldType(STRING_FIELD), Precision, Width));

		}
		else if (m_FieldTypes[fld].Compare(L"INTEGER_FIELD") == 0)
		{
			m_fldID.Add(sf->EditAddField(Field.AllocSysString(), _MapWinGIS::FieldType(INTEGER_FIELD), Precision, Width));

		}
		else if (m_FieldTypes[fld].Compare(L"DOUBLE_FIELD") == 0)
		{
			m_fldID.Add(sf->EditAddField(Field.AllocSysString(), _MapWinGIS::FieldType(DOUBLE_FIELD), Precision, Width));
		}

	}
	_MapWinGIS::IExtentsPtr extents;
	extents.CreateInstance(__uuidof(_MapWinGIS::Extents));
	extents->SetBounds(cnsf.m_dXMin, cnsf.m_dYMin, 0.0, cnsf.m_dXMax, cnsf.m_dYMax, 0.0);
	//sf->Extents = extents;
	m_layerHandle = m_map.AddLayer(sf, true);

	}

void CTopoGraphicxGISView::OnUpdateMapobjectCreatenew(CCmdUI *pCmdUI)
{

	// TODO: Add your command update UI handler code here
}
void CTopoGraphicxGISView::OnMapobjectInsertshape()
{
	// TODO: Add your command handler code here
}
void CTopoGraphicxGISView::OnUpdateMapobjectInsertshape(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}

// context interaction menu from here
void CTopoGraphicxGISView::OnEditormenuParalleltothis()
{
	// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnEditormenuPerpendiculartothis()
{
	//	m_shapeEditor->
		// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnHighlightingAlllayers()
{
	m_shapeEditor->PutHighlightVertices(_MapWinGIS::tkLayerSelection::lsAllLayers);
	// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnHighlightingCurrentlayer()
{
	m_shapeEditor->put_HighlightVertices(_MapWinGIS::tkLayerSelection::lsActiveLayer);
		// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnHighlightingNolayer()
{
	m_shapeEditor->put_HighlightVertices(_MapWinGIS::tkLayerSelection::lsNoLayer);
		// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnEditormenuFinishoperations()
{
	if (m_shapeEditor->GetHasChanges())
		m_shapeEditor->SaveChanges();
//	CPoint    point;
//	GetCursorPos(&point);
//	m_map.SendMessage(WM_LBUTTONDOWN, MK_CONTROL | MK_LBUTTON, MAKELPARAM(point.x, point.y));
		// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnEditormenuClearsnaplines()
{
}


void CTopoGraphicxGISView::OnEditormenuCancel()
{
}



void CTopoGraphicxGISView::OnSnaptotargetsVertices()
{
	m_shapeEditor->put_SnapBehavior(tkLayerSelection::lsActiveLayer); ;
	// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnSnaptotargetsSegments()
{
	m_shapeEditor->put_SnapBehavior(_MapWinGIS::tkLayerSelection::lsAllLayers);
}


void CTopoGraphicxGISView::OnSnaptotargetsLinesandsegments()
{
	// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnSnapsourcesAlllayers()
{
	m_shapeEditor->put_SnapBehavior(_MapWinGIS::tkLayerSelection::lsAllLayers);
}


void CTopoGraphicxGISView::OnSnapsourcesCurrentlayer()
{
	m_shapeEditor->put_SnapBehavior(_MapWinGIS::tkLayerSelection::lsActiveLayer);
}


void CTopoGraphicxGISView::OnSnapsourcesNolayer()
{
	m_shapeEditor->put_SnapBehavior(_MapWinGIS::tkLayerSelection::lsNoLayer);
}


void CTopoGraphicxGISView::OnSnappingAutoclearsnaplines()
{
	m_shapeEditor->PutSnapMode(_MapWinGIS::tkSnapMode::smLines);
}


void CTopoGraphicxGISView::OnEditormenuBearingfromthis()
{
	// TODO: Add your command handler code here
}



void CTopoGraphicxGISView::OnEditormenuDistancefromthis()
{
	// TODO: Add your command handler code here
}

void CTopoGraphicxGISView::OnEditormenuUndopoint()
{
	VARIANT_BOOL bResult; 
	m_shapeEditor->get_IsDigitizing(&bResult);
	if (bResult)
	   m_shapeEditor->UndoPoint();
}

void CTopoGraphicxGISView::OnAddshapeShowarea()
{
	VARIANT_BOOL bResult;
	m_ShowArea = !m_ShowArea;
	m_shapeEditor->get_IsDigitizing(&bResult);

	if (bResult)
	{
		m_shapeEditor->get_ShowArea(&bResult);
		m_shapeEditor->put_ShowArea(!bResult);

	}
}


void CTopoGraphicxGISView::OnAddshapeShowbearing()
{
	VARIANT_BOOL bResult;
	m_ShowBearing = !m_ShowBearing;
		m_shapeEditor->get_IsDigitizing(&bResult);
	if (bResult)
	{
		m_shapeEditor->get_ShowBearing(&bResult);
		m_shapeEditor->put_ShowBearing(!bResult);

	}
}

void CTopoGraphicxGISView::OnUpdateAddshapeShowarea(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_ShowArea);
	// TODO: Add your command update UI handler code here
}
void CTopoGraphicxGISView::OnUpdateAddshapeShowdistance(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_ShowDistance);
	// TODO: Add your command update UI handler code here
}
void CTopoGraphicxGISView::OnUpdateAddshapeShowbearing(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_ShowBearing);
	// TODO: Add your command update UI handler code here
}

void CTopoGraphicxGISView::OnAddshapeShowdistance()
{
	VARIANT_BOOL bResult;
	m_ShowDistance = !m_ShowDistance;

	m_shapeEditor->get_IsDigitizing(&bResult);
	if (bResult)
	{
		m_shapeEditor->get_ShowLength(&bResult);
		m_shapeEditor->put_ShowLength(!bResult);

	}
}


void CTopoGraphicxGISView::OnAngleformatDegrees33252()
{
	m_nAngleFormat = 0;
	VARIANT_BOOL bResult;
	m_shapeEditor->get_IsDigitizing(&bResult);

	if (bResult)
	{
		m_shapeEditor->put_ShowBearing(_MapWinGIS::tkAngleFormat::afDegrees);

	}
}


void CTopoGraphicxGISView::OnAngleformatMinutes33253()
{
	m_nAngleFormat = 1; 
	VARIANT_BOOL bResult;
	m_shapeEditor->get_IsDigitizing(&bResult);

	if (bResult)
	{
		m_shapeEditor->put_ShowBearing(_MapWinGIS::tkAngleFormat::afMinutes);

	}
}


void CTopoGraphicxGISView::OnAngleformatSeconds33254()
{
	m_nAngleFormat = 2; 
	VARIANT_BOOL bResult;
	m_shapeEditor->get_IsDigitizing(&bResult);

	if (bResult)
	{
		m_shapeEditor->put_ShowBearing(_MapWinGIS::tkAngleFormat::afSeconds);

	}
}


void CTopoGraphicxGISView::OnAngleformatRadians33260()
{
	m_nAngleFormat = 3; 
	VARIANT_BOOL bResult;
	m_shapeEditor->get_IsDigitizing(&bResult);

	if (bResult)
	{
		m_shapeEditor->put_ShowBearing(_MapWinGIS::tkAngleFormat::afRadians);

	}
}


void CTopoGraphicxGISView::OnAngleformatRadians()
{
	m_nAngleFormat = 3; 
	VARIANT_BOOL bResult;
	m_shapeEditor->get_IsDigitizing(&bResult);

	if (bResult)
	{
		m_shapeEditor->put_ShowBearing(_MapWinGIS::tkAngleFormat::afRadians);

	}
}

void CTopoGraphicxGISView::OnDistanceunitMetric()
{
	m_DistanceUnit = 0;
	VARIANT_BOOL bResult;
	m_shapeEditor->get_IsDigitizing(&bResult);

	if (bResult)
	{
		m_shapeEditor->put_LengthDisplayMode(_MapWinGIS::tkLengthDisplayMode::ldmMetric);
		m_shapeEditor->put_AreaDisplayMode(_MapWinGIS::tkAreaDisplayMode::admMetric);

	}
}


void CTopoGraphicxGISView::OnDistanceunitAmerican()
{
	m_DistanceUnit = 1;
	VARIANT_BOOL bResult;
	m_shapeEditor->get_IsDigitizing(&bResult);

	if (bResult)
	{
		m_shapeEditor->put_LengthDisplayMode(_MapWinGIS::tkLengthDisplayMode::ldmAmerican);
		m_shapeEditor->put_AreaDisplayMode(_MapWinGIS::tkAreaDisplayMode::admAmerican);

	}
}

void CTopoGraphicxGISView::OnUpdateAngleformatDegrees33252(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_nAngleFormat == 0);
	// TODO: Add your command update UI handler code here
}


void CTopoGraphicxGISView::OnUpdateAngleformatSeconds33254(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_nAngleFormat == 2);
}


void CTopoGraphicxGISView::OnUpdateAngleformatRadians(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_nAngleFormat == 3);
}


void CTopoGraphicxGISView::OnUpdateAngleformatMinutes33253(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_nAngleFormat == 1);
}


void CTopoGraphicxGISView::OnUpdateDistanceunitMetric(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_DistanceUnit == 0);
}


void CTopoGraphicxGISView::OnUpdateDistanceunitAmerican(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_DistanceUnit == 1);
}

#pragma endregion

#pragma region LayerOperations
void* CTopoGraphicxGISView::OpenLayerObject(CString Filename)
{
	System::String^ ss = gcnew System::String(Filename);

	if (ss->EndsWith(gcnew System::String(".SHP")))
	{
		IShapefilePtr newLayer;

		return newLayer;
	}
	else if (ss->EndsWith(gcnew System::String(".GRD")))
	{
		IGridPtr newLayer;
		return newLayer;
	}
	else if (ss->EndsWith(gcnew System::String(".BMP")) || ss->EndsWith(gcnew System::String(".BMP")) || ss->EndsWith(gcnew System::String(".jpeg")))
	{

		IImagePtr newLayer;
		return newLayer;

	}
	return NULL;
}
CString  CTopoGraphicxGISView::OpenLayerFile(BOOL filemustExist)
{
	// TODO: Add your command handler code here
     TCHAR szFilters[]= _T("SHP Files (*.shp)|*.shp|ALL Files (*.*)|*.*||");  
     CFileDialog fileDlg (TRUE,_T("shp"),_T("*.shp"),  
         (filemustExist ? OFN_FILEMUSTEXIST : OFN_CREATEPROMPT) | OFN_HIDEREADONLY, szFilters, this);  
	 CString Path(_T(""));
    if( fileDlg.DoModal ()==IDOK )  
    {  
        Path = fileDlg.GetPathName(); 

  }  
    return Path;
}
CString  CTopoGraphicxGISView::OpenGridFile(BOOL filemustExist)
{
	// TODO: Add your command handler code here
     TCHAR szFilters[]= _T("GRID Files (*.grd)|*.grd|ALL Files (*.*)|*.*||");  
     CFileDialog fileDlg (TRUE,_T("grd"),_T("*.grd"),  
     (filemustExist ? OFN_FILEMUSTEXIST : OFN_CREATEPROMPT) | OFN_HIDEREADONLY, szFilters, this);  
	 CString Path(_T(""));

    if( fileDlg.DoModal ()==IDOK )  
    {  
        Path = fileDlg.GetPathName(); 
  }  
    return Path;
}
CString  CTopoGraphicxGISView::OpenImageFile(BOOL filemustExist)
{
	// TODO: Add your command handler code here
     TCHAR szFilters[]= _T("TIFF Files (*.tif)|*.tif|BITMAP Files (*.bmp)|*.bmp|JPEG Files (*.jpeg)|*.jpeg|ALL Files (*.*)|*.*||");  
     CFileDialog fileDlg (TRUE,_T("bmp"),_T("*.bmp"),  
     (filemustExist ? OFN_FILEMUSTEXIST : OFN_CREATEPROMPT) | OFN_HIDEREADONLY, szFilters, this);  
	 CString Path(_T(""));

    if( fileDlg.DoModal ()==IDOK )  
    {  
        Path = fileDlg.GetPathName(); 
  }  
    return Path;
}
void CTopoGraphicxGISView::MapobjectAddlayer(CString layerPath)
{
	_MapWinGIS::IFileManagerPtr fm;
	fm.CreateInstance(__uuidof(_MapWinGIS::FileManager));
	BSTR pVal;
	VARIANT_BOOL bSupported;
	BOOL fe = PathFileExists(layerPath);
	BSTR bStr = layerPath.AllocSysString();

	if (!fe)
	{
		AfxMessageBox(_T("New file, will create a new shapefile layer"));
		_MapWinGIS::IShapefilePtr newlayer;
		newlayer.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
		VARIANT_BOOL createFlag = newlayer->CreateNew(bStr, _MapWinGIS::ShpfileType::SHP_POLYLINE);
		m_layerHandle = m_map.AddLayer(newlayer, true);
		newlayer->Save(nullptr);
	}
	else
	{

		HRESULT hResult = fm->get_IsSupported(bStr, &bSupported);
		if (bSupported == VARIANT_FALSE)
		{
			AfxMessageBox(_T("Datasource isn't supported by MapWinGIS"));
			::SysFreeString(bStr); //finished using the BSTR
			return;
		}
		else
		{
			LPDISPATCH obj = fm->Open(bStr, _MapWinGIS::tkFileOpenStrategy::fosAutoDetect, nullptr);
			/*
			if (obj != nullptr && fm->LastOpenIsSuccess)
			{
				m_layerHandle = m_map.AddLayer(obj, true);
			}
			*/
			if (fm->LastOpenIsSuccess)
			{
				if (fm->LastOpenStrategy == _MapWinGIS::tkFileOpenStrategy::fosVectorLayer)
				{
					_MapWinGIS::IShapefilePtr shpfile;
					shpfile.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
					shpfile = (IShapefilePtr)obj;
					if (shpfile != nullptr)
						m_layerHandle = m_map.AddLayer(shpfile, true);
				}
				else
				{
					_MapWinGIS::IImagePtr image;
					image.CreateInstance(__uuidof(_MapWinGIS::Image));
					image = (IImagePtr)obj;
					if (image != nullptr)
						m_layerHandle = m_map.AddLayer(image, true);
				}

			}
			else
			{
				fm->get_ErrorMsg(fm->LastErrorCode, &pVal);
				CString str(pVal);
				AfxMessageBox(_T("Failed to open datasource: ") + str);
				return;
			}
		}

	}
}

void CTopoGraphicxGISView::OnMapobjectAddlayer()
{
	MapobjectAddlayer(OpenLayerFile(false));
}
void CTopoGraphicxGISView::OnMapobjectRemlayer()
{

	HTREEITEM hItem;
	long layerHandle;
	//Check if there is an item selected in the treeview
	if( (hItem = (m_pWnd->m_wndLegendView.m_wndLegendTreeView.GetSelectedItem())) != NULL)
	{
		//Get the layer handle for the selected treeview item
		if ( (layerHandle = m_pWnd->m_wndLegendView.GetSelectedLayer()) != -1)
		{
		//Remove the selected shapefile layer from the map
			m_map.RemoveLayer(layerHandle);
		}
		//Remove the selected shapefile layer from the treeview
		m_pWnd->m_wndLegendView.m_wndLegendTreeView.DeleteItem(hItem);
	}

}
void CTopoGraphicxGISView::OnMapobjectAddgrid()
{
    CString filepath = OpenGridFile(false);
    BOOL fe = PathFileExists(filepath);
    if(!fe)
        {
        AfxMessageBox(_T("New file, will create a new grid layer"));
        IGridPtr newgrid;
        newgrid.CreateInstance(__uuidof(_MapWinGIS::Grid));
        IGridHeaderPtr header;
        header.CreateInstance(__uuidof(_MapWinGIS::GridHeader));
        header->NumberRows = 180;
        header->NumberCols = 180;
		_MapWinGIS::GridDataType DataType = _MapWinGIS::GridDataType::DoubleDataType;
        VARIANT InitValue; VariantInit(&InitValue);
        InitValue.dblVal = 0.0;
        newgrid->CreateNew(_bstr_t(""), header, DataType, InitValue, VARIANT_BOOL(false), _MapWinGIS::GridFileType::Ascii, nullptr);
        m_layerHandle = m_map.AddLayer(newgrid, true);
//Save the new grid
        newgrid->Save(_bstr_t(filepath), _MapWinGIS::GridFileType::Ascii, nullptr);
        //Close the grid
        newgrid->Close();

        }
    else
        {
	    // TODO: Add your command handler code here
    //    USES_CONVERSION;
        m_layerHandle = m_map.AddLayerFromFilename(_bstr_t(filepath), (long)_MapWinGIS::tkFileOpenStrategy::fosAutoDetect, true);
        m_map.Redraw();

        }
}
void CTopoGraphicxGISView::OnMapobjectAddimage()
{

	// TODO: Add your command handler code here
    CString filepath = OpenImageFile(false);
    BOOL fe = PathFileExists(filepath);
    long newWidth = 200, newHeight = 200;
    if(!fe)
        {
        AfxMessageBox(_T("New file, will create a new imagefile layer"));
        IImagePtr newimg;
        VARIANT_BOOL WriteWorldFile = true;
        newimg.CreateInstance(__uuidof(_MapWinGIS::Image));
        newimg->CreateNew(newWidth, newHeight);  
        m_layerHandle = m_map.AddLayer(newimg, true);
        //Save the new grid
        newimg->Save(_bstr_t(filepath), WriteWorldFile, _MapWinGIS::ImageType::ASC_FILE, nullptr);
        //Close the grid
        newimg->Close();

        }
    else
        {
	    // TODO: Add your command handler code here
    //    USES_CONVERSION;
        m_layerHandle = m_map.AddLayerFromFilename(_bstr_t(filepath), (long)_MapWinGIS::tkFileOpenStrategy::fosAutoDetect, true);
        m_map.Redraw();

        }

    /*
    if(layerHandle >= 0)
	{
  		CLayerProperty* tLayer = new CLayerProperty;
		tLayer->m_LayerPath=m_strFilePath;
		tLayer->m_LayerHandle=layerHandle;
		tLayer->m_LayerVisibility=true;
		tLayer->m_EditLock=false;
		tLayer->m_PrintLock=false;
		CString s0;
		int s1 = i2str(layerHandle, s0);
		int lastindex = m_strFilePath.ReverseFind('\\');
		CString s2 = m_strFilePath.Right(m_strFilePath.GetLength() - lastindex-1); 
		CString s = _T("0")+s0+_T(":") + s2;
		tLayer->m_LayerName= s2;
		m_pDoc->m_Layers.Add(tLayer);
		m_pDoc->SetModifiedFlag();

		m_layerAtribute.Add(s);
		m_pWnd->m_wndLegendView.FillLegendView(m_layerAtribute);
	}
    */
}
void CTopoGraphicxGISView::LoadLayers()
{
	for (int i = 0; i < m_pDoc->m_Layers.GetCount(); i++)
	{
		CLayerProperty* tLayer = new CLayerProperty;
		tLayer = m_pDoc->m_Layers[i];
		MapobjectAddlayer(tLayer->m_LayerPath);
	}

}
void CTopoGraphicxGISView::AddLayerLegend(CString filePath)
{
	;
}
void CTopoGraphicxGISView::OnMapobjectSetmapscale()
{
	long m_nMapScale = 100;
	m_map.put_CurrentScale(m_nMapScale);
	// TODO: Add your command handler code here
}
void CTopoGraphicxGISView::OnMapobjectAddrasterlayer()
{
	;
//	m_ViewControl->LoadDEM();
	// TODO: Add your command handler code here
}
void CTopoGraphicxGISView::OnProjectionSetparameters()
	{
           m_pWnd->OnToolsProjectionSetparameters();
    }
void CTopoGraphicxGISView::OnMapobjMarkedPoints()
    {
    // TODO: Add your command handler code here
      m_markPoints = !m_markPoints;
      if(m_markPoints)
          {
          MarkPoints();
          }
      else
          {
  	       IShapefilePtr sf;
	       sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
           sf = m_map.get_Shapefile(m_layerHandle);
           sf->StopEditingShapes(true, true, nullptr);
		   m_udList->EndBatch();;

          }
    }
void CTopoGraphicxGISView::OnUpdateMapobjectAddgrid(CCmdUI *pCmdUI)
    {
    // TODO: Add your command update UI handler code here
    }
void CTopoGraphicxGISView::OnUpdateMapobjectAddimage(CCmdUI *pCmdUI)
    {
    // TODO: Add your command update UI handler code here
    }
void CTopoGraphicxGISView::OnUpdateMapobjectAddrasterlayer(CCmdUI *pCmdUI)
    {
    // TODO: Add your command update UI handler code here
    }
void CTopoGraphicxGISView::OnClearAllLayers()
{
	// TODO: Add your command handler code here
}
void CTopoGraphicxGISView::OnUpdateClearAllLayers(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}
void CTopoGraphicxGISView::OnMapobjectAddvectorlayer()
{
	// TODO: Add your command handler code here
}
void CTopoGraphicxGISView::OnMapobjectAddlayerFromdb()
{
	CDatabase* pDatabase = m_pDoc->GetDatabase();
	CRecordset* pSet = new CRecordset(pDatabase);

	CString connectionString = pSet->GetDefaultConnect();

	LPWSTR LayerNameOrQuery;
	CQueryBuilder qb(pDatabase);
	if (qb.DoModal() == IDOK)
	{
		LayerNameOrQuery = (LPWSTR)qb.m_SQLString.GetString();
		m_map.AddLayerFromDatabase((LPWSTR)connectionString.GetString(), LayerNameOrQuery, True);
	}
	// TODO: Add your command handler code here
}

void CTopoGraphicxGISView::AddingLayerLegend(long layerHandle)
{
	/*
	IShapefilePtr sf;
	sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
	sf = m_map.get_Shapefile(layerHandle);

	CLayerProperty *lprop = new CLayerProperty();
	lprop->m_LayerHandle = layerHandle;
	lprop->m_LayerKey = m_map.get_LayerKey(layerHandle);
	lprop->m_LayerName = m_map.get_LayerName(layerHandle);
	lprop->m_LayerPath = m_map.get_LayerFilename(layerHandle);
	lprop->m_IsVisible = (bool)(VARIANT_BOOL)m_map.get_LayerVisible(layerHandle);
	lprop->m_ShapefileType = m_ShapefileType;
	lprop->m_dynamicVisibilityWidth = m_map.get_LayerDynamicVisibility(layerHandle);
	lprop->m_InteractiveEditing = (bool)(VARIANT_BOOL)sf->InteractiveEditing;
	lprop->m_Fields.RemoveAll();
	m_pWnd->m_wndLegendView.SendMessage(WM_USER_TREELAYERITEM, (WPARAM)m_NumberOfLayers, (LPARAM)(CDMap*)&m_map);
	*/
	m_pWnd->m_wndOutputView.AddToOutputWindow(CString(_T("Layer ")) + i2s(layerHandle) + _T(" layer Added"));

}
void CTopoGraphicxGISView::AddShapes(CArray<CPoint3d, CPoint3d&> *ArrayP3d)
{// Add shape to current Shapefile with m_layerHandle
	if (m_layerHandle == -1)
		return;
	IShapefilePtr sf;
	sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
	sf = m_map.get_Shapefile(m_layerHandle);
	sf->InteractiveEditing = true;
	sf->put_CollisionMode(_MapWinGIS::tkCollisionMode::AllowCollisions);
	sf->put_DefaultDrawingOptions(m_options);

	_MapWinGIS::ShpfileType Value;
	HRESULT hResult = sf->get_ShapefileType(&Value);
	switch (Value)
	{
		case _MapWinGIS::ShpfileType::SHP_POINT://1
		case _MapWinGIS::ShpfileType::SHP_POINTZ://11
		case _MapWinGIS::ShpfileType::SHP_POINTM://21
		{
			int is = ArrayP3d->GetCount() - 1;
			for (int i = is; i < ArrayP3d->GetCount(); i++)
			{
			// create point
				IPointPtr pnt;
				pnt.CreateInstance(__uuidof(_MapWinGIS::Point));
				pnt->put_x(ArrayP3d->GetAt(i).xx);
				pnt->put_y(ArrayP3d->GetAt(i).yy);
				VARIANT_BOOL sflag = true;
			// create shape
			IShapePtr shp;
			shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
			VARIANT_BOOL bBool = shp->Create(_MapWinGIS::ShpfileType::SHP_POINT);
			// insert point to shape 
				long index;
				shp->get_numPoints(&index);
				sflag = shp->InsertPoint(pnt, &index);
			// add shape to sf via EditInsertShape
				long numShapes;
				sf->get_NumShapes(&numShapes);
				sf->EditInsertShape(shp, &numShapes);

			}
			break;
		}
		case _MapWinGIS::ShpfileType::SHP_MULTIPOINT://8
		case _MapWinGIS::ShpfileType::SHP_MULTIPOINTZ://18
		case _MapWinGIS::ShpfileType::SHP_MULTIPOINTM://28
		{
			break;
		}
		case _MapWinGIS::ShpfileType::SHP_POLYLINE://3
		case _MapWinGIS::ShpfileType::SHP_POLYLINEZ://13
		case _MapWinGIS::ShpfileType::SHP_POLYLINEM://23
		{
			IShapePtr shp;
			shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
			VARIANT_BOOL bBool = shp->Create(_MapWinGIS::ShpfileType::SHP_POLYLINE);
			int is = ArrayP3d->GetCount() - 2;
			for (int i = is; i < ArrayP3d->GetCount(); i++)
			{
				// create point
				IPointPtr pnt;
				pnt.CreateInstance(__uuidof(_MapWinGIS::Point));
				pnt->put_x(ArrayP3d->GetAt(i).xx);
				pnt->put_y(ArrayP3d->GetAt(i).yy);
				VARIANT_BOOL sflag = true;
				// create shape
				// insert point to shape 
				long index;
				shp->get_numPoints(&index);
				sflag = shp->InsertPoint(pnt, &index);

			}
			// add shape to sf via EditInsertShape
			long numShapes;
			sf->get_NumShapes(&numShapes);
			sf->EditInsertShape(shp, &numShapes);
			break;
		}
		case _MapWinGIS::ShpfileType::SHP_POLYGON://5
		case _MapWinGIS::ShpfileType::SHP_POLYGONZ://15
		case _MapWinGIS::ShpfileType::SHP_POLYGONM://25
		{
			IShapePtr shp;
			shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
			VARIANT_BOOL bBool = shp->Create(_MapWinGIS::ShpfileType::SHP_POLYGON);
			int is = ArrayP3d->GetCount() - 2;
			for (int i = is; i < ArrayP3d->GetCount(); i++)
			{
				// create point
				IPointPtr pnt;
				pnt.CreateInstance(__uuidof(_MapWinGIS::Point));
				pnt->put_x(ArrayP3d->GetAt(i).xx);
				pnt->put_y(ArrayP3d->GetAt(i).yy);
				VARIANT_BOOL sflag = true;
				// create shape
				// insert point to shape 
				long index;
				shp->get_numPoints(&index);
				sflag = shp->InsertPoint(pnt, &index);

			}
			// add shape to sf via EditInsertShape
			long numShapes;
			sf->get_NumShapes(&numShapes);
			sf->EditInsertShape(shp, &numShapes);
			break;
		}
		default:
			AfxMessageBox(L"Null Shape Type Not Supported");
		break;
	}
	m_map.Redraw();

//	OnRibShowAttributetable() or;
	SendMessage(ID_RIB_SHOW_ATTRIBUTETABLE);
}
#pragma endregion

#pragma region MapMouse Events

BEGIN_EVENTSINK_MAP(CTopoGraphicxGISView, CFormView)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 1, CTopoGraphicxGISView::MouseDownMap1, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 2, CTopoGraphicxGISView::MouseUpMap1, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 3, CTopoGraphicxGISView::MouseMoveMap1, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 4, CTopoGraphicxGISView::FileDroppedMap1, VTS_BSTR)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 5, CTopoGraphicxGISView::SelectBoxFinalMap1, VTS_I4 VTS_I4 VTS_I4 VTS_I4)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 6, CTopoGraphicxGISView::SelectBoxDragMap1, VTS_I4 VTS_I4 VTS_I4 VTS_I4)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 7, CTopoGraphicxGISView::ExtentsChangedMap1, VTS_NONE)
    ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 16, CTopoGraphicxGISView::BeforeShapeEditMap1, VTS_I4 VTS_I4 VTS_PI4)
    ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 18, CTopoGraphicxGISView::AfterShapeEditMap1, VTS_I4 VTS_I4 VTS_I4)
    ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 19, CTopoGraphicxGISView::ChooseLayerMap1, VTS_R8 VTS_R8 VTS_PI4)
    ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 22, CTopoGraphicxGISView::BeforeDeleteShapeMap1, VTS_I4 VTS_PI4)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 25, CTopoGraphicxGISView::SelectionChangedMap1, VTS_I4)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 28, CTopoGraphicxGISView::ProjectionMismatchMap1, VTS_I4 VTS_PI4 VTS_PI4)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 29, CTopoGraphicxGISView::LayerReprojectedMap1, VTS_I4 VTS_BOOL)
    ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 30, CTopoGraphicxGISView::LayerAddedMap1, VTS_I4)
    ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 31, CTopoGraphicxGISView::LayerRemovedMap1, VTS_I4 VTS_BOOL)
 	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 34, CTopoGraphicxGISView::GridOpenedMap1, VTS_I4 VTS_BSTR VTS_I4 VTS_BOOL)
    ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 37, CTopoGraphicxGISView::BeforeLayersMap1, VTS_I4 VTS_I4 VTS_I4 VTS_I4 VTS_I4 VTS_PI4)
 	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 38, CTopoGraphicxGISView::AfterLayersMap1, VTS_I4 VTS_I4 VTS_I4 VTS_I4 VTS_I4 VTS_PI4)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 39, CTopoGraphicxGISView::LayerReprojectedIncompleteMap1, VTS_I4 VTS_I4 VTS_I4)
//	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, 1, CTopoGraphicxGISView::MouseDownMap1, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CTopoGraphicxGISView, IDC_MAP1, DISPID_DBLCLICK, CTopoGraphicxGISView::DblClickMap1, VTS_NONE)
END_EVENTSINK_MAP()
UINT CTopoGraphicxGISView::DoMouseDownEvent(double x, double y)
{
	INPUT inputs;
	ZeroMemory(&inputs, sizeof(INPUT));
	float width = (float)GetSystemMetrics(SM_CXSCREEN);
	float height = (float)GetSystemMetrics(SM_CYSCREEN); 
	inputs.type = INPUT_MOUSE;
	inputs.mi.dwFlags = MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_MOVE | MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_RIGHTUP;
	inputs.mi.dx = (LONG)((float)x * (65535.0f / width));
	inputs.mi.dy = (LONG)((float)y * (65535.0f / height));
	return SendInput(1, &inputs, sizeof(inputs));

	/*	if (SendInput(1, &inputs, sizeof(INPUT)) != 1))
	{
		GetLastError();
		AfxMessageBox(L"Message Send Failed: 0x%x\n", HRESULT_FROM_WIN32(GetLastError()));
	};
*/
}

	//**********************************************************************
	//
	// Sends Z to the desktop
	//
	//**********************************************************************
	void CTopoGraphicxGISView::DoKeyboardEvent(UINT16 code)
	{

	//	OutputString(L"Sending 'Z'\r\n");
		INPUT inputs[2];
		ZeroMemory(inputs, sizeof(inputs));


		inputs[0].type = INPUT_KEYBOARD;
		inputs[0].ki.wVk = code;

		inputs[1].type = INPUT_KEYBOARD;
		inputs[1].ki.wVk = code;
		inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;


		if (SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT)) != ARRAYSIZE(inputs))
		{
			GetLastError();
			AfxMessageBox(L"Message Send Failed: 0x%x\n", HRESULT_FROM_WIN32(GetLastError()));
		};
	}

	BOOL wf_peer_keyboard_event(/*rdpInput* input, */UINT16 flags, UINT16 code)
	{
		INPUT keyboard_event;
	//	WINPR_UNUSED(input);
		keyboard_event.type = INPUT_KEYBOARD;
		keyboard_event.ki.wVk = 0;
		keyboard_event.ki.wScan = code;
		keyboard_event.ki.dwFlags = KEYEVENTF_SCANCODE;
		keyboard_event.ki.dwExtraInfo = 0;
		keyboard_event.ki.time = 0;

		if (flags & KBD_FLAGS_RELEASE)
			keyboard_event.ki.dwFlags |= KEYEVENTF_KEYUP;

		if (flags & KBD_FLAGS_EXTENDED)
			keyboard_event.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;

		SendInput(1, &keyboard_event, sizeof(INPUT));
		return TRUE;
	}

	BOOL wf_peer_unicode_keyboard_event(/*rdpInput* input,*/ UINT16 flags, UINT16 code)
	{
		INPUT keyboard_event;
	//	WINPR_UNUSED(input);
		keyboard_event.type = INPUT_KEYBOARD;
		keyboard_event.ki.wVk = 0;
		keyboard_event.ki.wScan = code;
		keyboard_event.ki.dwFlags = KEYEVENTF_UNICODE;
		keyboard_event.ki.dwExtraInfo = 0;
		keyboard_event.ki.time = 0;

		if (flags & KBD_FLAGS_RELEASE)
			keyboard_event.ki.dwFlags |= KEYEVENTF_KEYUP;

		SendInput(1, &keyboard_event, sizeof(INPUT));
		return TRUE;
	}

	/*
	BOOL wf_peer_mouse_event(rdpInput* input, UINT16 flags, UINT16 x, UINT16 y)
	{
		INPUT mouse_event;
		float width, height;
	//	WINPR_UNUSED(input);
		ZeroMemory(&mouse_event, sizeof(INPUT));
		mouse_event.type = INPUT_MOUSE;

		if (flags & PTR_FLAGS_WHEEL)
		{
			mouse_event.mi.dwFlags = MOUSEEVENTF_WHEEL;
			mouse_event.mi.mouseData = flags & WheelRotationMask;

			if (flags & PTR_FLAGS_WHEEL_NEGATIVE)
				mouse_event.mi.mouseData *= -1;

			SendInput(1, &mouse_event, sizeof(INPUT));
		}
		else
		{
		//	wfInfo* wfi;
		//	wfi = wf_info_get_instance();

		//	if (!wfi)
		//		return FALSE;

			//width and height of primary screen (even in multimon setups
			width = (float)GetSystemMetrics(SM_CXSCREEN);
			height = (float)GetSystemMetrics(SM_CYSCREEN);
			x += wfi->servscreen_xoffset;
			y += wfi->servscreen_yoffset;
			mouse_event.mi.dx = (LONG)((float)x * (65535.0f / width));
			mouse_event.mi.dy = (LONG)((float)y * (65535.0f / height));
			mouse_event.mi.dwFlags = MOUSEEVENTF_ABSOLUTE;

			if (flags & PTR_FLAGS_MOVE)
			{
				mouse_event.mi.dwFlags |= MOUSEEVENTF_MOVE;
				SendInput(1, &mouse_event, sizeof(INPUT));
			}

			mouse_event.mi.dwFlags = MOUSEEVENTF_ABSOLUTE;

			if (flags & PTR_FLAGS_BUTTON1)
			{
				if (flags & PTR_FLAGS_DOWN)
					mouse_event.mi.dwFlags |= MOUSEEVENTF_LEFTDOWN;
				else
					mouse_event.mi.dwFlags |= MOUSEEVENTF_LEFTUP;

				SendInput(1, &mouse_event, sizeof(INPUT));
			}
			else if (flags & PTR_FLAGS_BUTTON2)
			{
				if (flags & PTR_FLAGS_DOWN)
					mouse_event.mi.dwFlags |= MOUSEEVENTF_RIGHTDOWN;
				else
					mouse_event.mi.dwFlags |= MOUSEEVENTF_RIGHTUP;

				SendInput(1, &mouse_event, sizeof(INPUT));
			}
			else if (flags & PTR_FLAGS_BUTTON3)
			{
				if (flags & PTR_FLAGS_DOWN)
					mouse_event.mi.dwFlags |= MOUSEEVENTF_MIDDLEDOWN;
				else
					mouse_event.mi.dwFlags |= MOUSEEVENTF_MIDDLEUP;

				SendInput(1, &mouse_event, sizeof(INPUT));
			}
		}

		return TRUE;
	}

	BOOL wf_peer_extended_mouse_event(rdpInput* input, UINT16 flags, UINT16 x, UINT16 y)
	{
		if ((flags & PTR_XFLAGS_BUTTON1) || (flags & PTR_XFLAGS_BUTTON2))
		{
			INPUT mouse_event;
			ZeroMemory(&mouse_event, sizeof(INPUT));
			mouse_event.type = INPUT_MOUSE;

			if (flags & PTR_FLAGS_MOVE)
			{
				float width, height;
			//	wfInfo* wfi;
			//	wfi = wf_info_get_instance();

			//	if (!wfi)
			//		return FALSE;

				//width and height of primary screen (even in multimon setups
				width = (float)GetSystemMetrics(SM_CXSCREEN);
				height = (float)GetSystemMetrics(SM_CYSCREEN);
				x += wfi->servscreen_xoffset;
				y += wfi->servscreen_yoffset;
				mouse_event.mi.dx = (LONG)((float)x * (65535.0f / width));
				mouse_event.mi.dy = (LONG)((float)y * (65535.0f / height));
				mouse_event.mi.dwFlags = MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_MOVE;
				SendInput(1, &mouse_event, sizeof(INPUT));
			}

			mouse_event.mi.dx = mouse_event.mi.dy = mouse_event.mi.dwFlags = 0;

			if (flags & PTR_XFLAGS_DOWN)
				mouse_event.mi.dwFlags |= MOUSEEVENTF_XDOWN;
			else
				mouse_event.mi.dwFlags |= MOUSEEVENTF_XUP;

			if (flags & PTR_XFLAGS_BUTTON1)
				mouse_event.mi.mouseData = XBUTTON1;
			else if (flags & PTR_XFLAGS_BUTTON2)
				mouse_event.mi.mouseData = XBUTTON2;

			SendInput(1, &mouse_event, sizeof(INPUT));
		}
		else
		{
			wf_peer_mouse_event(input, flags, x, y);
		}

		return TRUE;
	}
	*/
	
	void CTopoGraphicxGISView::MouseDownMap1(short Button, short Shift, long x, long y)
		{
			double xx = 0.0, yy = 0.0;
			CString projFile = _T("ProjectionText.proj");
			VARIANT_BOOL retVal = false;

			if (Button == 2)// right button up
			{
				switch (m_curCursor)
				{
					case _MapWinGIS::tkCursorMode::cmPan:
					case _MapWinGIS::tkCursorMode::cmZoomIn:
					case _MapWinGIS::tkCursorMode::cmZoomOut:
					{
						break;
					}
					case _MapWinGIS::tkCursorMode::cmAddShape:
					case _MapWinGIS::tkCursorMode::cmEditShape:
					{
						break;
					}
					case _MapWinGIS::tkCursorMode::cmMeasure:
					{
						break;
					}
					default:
					{
							break;

					}

						// TODO: Add your message handler code here
				}

			}
		}

    BOOL CTopoGraphicxGISView::GetUtmCoords(double lat, double lon)
		{
		//double lon = m_map.get_Longitude();
		//double lat = m_map.get_Latitude();
	//	if(m_map.get_GeoProjection())
		_MapWinGIS::IGeoProjectionPtr geopr;
		geopr.CreateInstance(__uuidof(_MapWinGIS::GeoProjection));
		geopr = m_map.get_GeoProjection();

		CUGNconversions utm;
		int epsg_code = utm.EPSGCode(lon, lat);
		_MapWinGIS::IGeoProjectionPtr geop;
		geop.CreateInstance(__uuidof(_MapWinGIS::GeoProjection));
		geop->ImportFromEPSG(epsg_code);
		if(geop->GetIsSame(geopr))
			return FALSE;
		if (m_map.get_Projection() == _MapWinGIS::tkMapProjection::PROJECTION_NONE)
			return FALSE;
		BSTR pName;
	
		CString strX, strY;
		double cm, sf, a, f;
		int zone = utm.GetUtmZone(lon * DEGREE_TO_RADIAN);
		cm = utm.GetUtmCM(zone);
		VARIANT_BOOL retVal;
		HRESULT hResult = geop->get_GeogCSParam(tkGeogCSParameter::InverseFlattening, &f, &retVal);
		hResult = geop->get_GeogCSParam(tkGeogCSParameter::SemiMajor, &a, &retVal);
	//	m_pWnd->m_ProjectionName = CString(pName);
		m_pWnd->m_ProjectionName = _T("WGS84");
		sf = 0.9996;
		std::string UTMZone;
		double Easting, Northing;
		utm.UTMProjectionCoordinates(Easting, Northing, lon * DEGREE_TO_RADIAN, lat * DEGREE_TO_RADIAN, 1.0/f, cm * DEGREE_TO_RADIAN, sf, a);
		LLtoUTM(lat, lon, Northing, Easting,  UTMZone);

		strX.Format(_T(" %12.3fmE Lon: %9.5f°"), Easting, lon);
		strY.Format(_T(" %12.3fmN Lat: %9.5f°"), Northing, lat);
		m_pWnd->m_XPos = strX;
		m_pWnd->m_YPos = strY;
		m_pWnd->m_strZone = UTMZone.c_str();// .Format(_T("Utm Zone:%d"), zone);
		return TRUE;
    }

	void CTopoGraphicxGISView::MouseMoveMap1(short Button, short Shift, long x, long y)
		{
		double lat, lon, xx = x, yy = y;
		m_map.PixelToDegrees(xx, yy, &lon, &lat);
		if (!GetUtmCoords(lat, lon))// returns false for non-geographic projections
		{
			;// get
		}

		}

	void CTopoGraphicxGISView::MouseUpMap1(short Button, short Shift, long x, long y)
		{
			UINT nFlags = Shift;
			CPoint point(x, y);
			if (Button == 2)// right button up
			{
				switch (m_curCursor)
				{
				case _MapWinGIS::tkCursorMode::cmPan:
				case _MapWinGIS::tkCursorMode::cmZoomIn:
				case _MapWinGIS::tkCursorMode::cmZoomOut:
					OnRButtonUp(nFlags, point);// context menu activates
					break;
				case _MapWinGIS::tkCursorMode::cmClipByPolygon:
				case _MapWinGIS::tkCursorMode::cmEraseByPolygon:
				case _MapWinGIS::tkCursorMode::cmMoveShapes:
				case _MapWinGIS::tkCursorMode::cmRotateShapes:
				case _MapWinGIS::tkCursorMode::cmSelectByPolygon:
				case _MapWinGIS::tkCursorMode::cmSelection:
				case _MapWinGIS::tkCursorMode::cmSplitByPolygon:
				case _MapWinGIS::tkCursorMode::cmSplitByPolyline:
				case _MapWinGIS::tkCursorMode::cmAddShape:
				case _MapWinGIS::tkCursorMode::cmEditShape:
				{
					break;
				}
				case _MapWinGIS::tkCursorMode::cmMeasure:
				{
					OnRButtonUp(nFlags, point);// context menu activates
					break;
				}
				default:
				{
					//OnRButtonUp(nFlags, point);// context menu activates
					break;

				}

				// TODO: Add your message handler code here
				}

			}
			else if (Button == 1)// Left Button Up
			{

				OnLButtonUp(nFlags, point);// nothing yet

			}
		}

	void CTopoGraphicxGISView::AfterLayersMap1(long hDC, long xMin, long xMax, long yMin, long yMax, long* Handled)
	{
		// TODO: Add your message handler code here
 //        m_pWnd->m_wndLegendView.FillLegendView(m_layerAtribute, m_layerHandle);
    AfxMessageBox(_T("AfterLayerMap1"));
	}

	void CTopoGraphicxGISView::ExtentsChangedMap1()
	{
		// TODO: Add your message handler code here
     //    m_pWnd->SetSlider((int)m_map.get_CurrentZoom(), (int)m_map.get_ZoomBarMinZoom(), (int)m_map.get_ZoomBarMaxZoom());
	}

	void CTopoGraphicxGISView::FileDroppedMap1(LPCTSTR Filename)
	{
         CString filename = Filename;
		 _MapWinGIS::IFileManagerPtr fm;
		 fm.CreateInstance(__uuidof(_MapWinGIS::FileManager));
		 VARIANT_BOOL bSupported;
		 BSTR bStr = filename.AllocSysString();
		 HRESULT hResult = fm->get_IsSupported(bStr, &bSupported);

		if (bSupported == VARIANT_FALSE)
		{
			AfxMessageBox(_T("Datasource isn't supported by MapWinGIS"));
			::SysFreeString(bStr); //finished using the BSTR
			return;
		}
		else
		{
			LPDISPATCH obj = fm->Open(bStr, _MapWinGIS::tkFileOpenStrategy::fosAutoDetect, nullptr);
			if (fm->LastOpenIsSuccess)
			{
				if (fm->LastOpenStrategy == _MapWinGIS::tkFileOpenStrategy::fosVectorLayer)
				{
					_MapWinGIS::IShapefilePtr shpfile;
					shpfile.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
					shpfile = (IShapefilePtr)obj;
					if (shpfile != nullptr)
						m_layerHandle = m_map.AddLayer(shpfile, true);
				}
				else
				{
					_MapWinGIS::IImagePtr image;
					image.CreateInstance(__uuidof(_MapWinGIS::Image));
					image = (IImagePtr)obj;
					if (image != nullptr)
						m_layerHandle = m_map.AddLayer(image, true);
				}

			}
			else
			{
				fm->get_ErrorMsg(fm->LastErrorCode, &bStr);
				CString str(bStr);
				AfxMessageBox(_T("Failed to open datasource: ") + str);
				return;
			}
		}


	::SysFreeString(bStr); //finished using the BSTR
	m_map.Redraw();

/*
         IShapefilePtr sf;
		 sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
         IGridPtr g;
		 g.CreateInstance(__uuidof(_MapWinGIS::Grid));
         IImagePtr img;
  		 img.CreateInstance(__uuidof(_MapWinGIS::Image));
         
         if (filename.MakeLower().Find('.shp')!= -1)
            {
            if (sf->Open(_bstr_t(filename), nullptr))
                m_map.AddLayer(sf, true);
            }
         else
             {
                 BSTR filter;
                 g->get_CdlgFilter(&filter); 
                 CString extg(System::IO::Path::GetExtension(gcnew System::String(filter)));
                if (filename.MakeLower().Find(extg) != -1)
                    {
                          m_map.AddLayer(g, true);
                          return;
                    }

                 img->get_CdlgFilter(&filter); 
                 CString exti(System::IO::Path::GetExtension(gcnew System::String(filter)));
                 if(filename.MakeLower().Find(exti) != -1)
                          m_map.AddLayer(img, true);
             }
		 */
         m_pDoc->SetModifiedFlag();
		 /*        private void MapFileDropped(object sender, FileDroppedEventArgs e)
        {
            if (TryParseTmsProviderFromDroppedFilename(e.Filename))
            {
                return;
            }

            if (e.Filename.ToLower().EndsWith(".mwproj") ||
                e.Filename.ToLower().EndsWith(".mwprj"))
            {
                _projectService.Open(e.Filename, false);
                return;
            }

            _layerService.AddLayersFromFilename(e.Filename);
            var handle = _layerService.LastLayerHandle;
            _map.ZoomToLayer(handle);
        }
*/
	}
	
	void CTopoGraphicxGISView::LayerAddedMap1(long LayerHandle)
	{
		//m_NumberOfLayers++;
		//AddingLayerLegend(LayerHandle);
		CString outInfo(_T(""));
		outInfo.Format(_T("Layer %d added"), LayerHandle);
		m_pWnd->m_wndOutputView.AddToOutputWindow(outInfo);
		m_pWnd->m_wndLegendView.SendMessage(WM_USER_TREELAYERITEM, (WPARAM)0, (LPARAM)&m_map);
		if (!isLoadingArchive)
		{
			if (LayerHandle >= 0)
			{

				CLayerProperty *lprop = new CLayerProperty();
				lprop->m_LayerHandle = LayerHandle;
				lprop->m_LayerKey = m_map.get_LayerKey(LayerHandle);
				lprop->m_LayerName = m_map.get_LayerName(LayerHandle);
				lprop->m_LayerPath = m_map.get_LayerFilename(LayerHandle);
				lprop->m_IsVisible = (bool)(VARIANT_BOOL)m_map.get_LayerVisible(LayerHandle);
				lprop->m_ShapefileType = m_ShapefileType;
				lprop->m_dynamicVisibilityWidth = m_map.get_LayerDynamicVisibility(LayerHandle);
				_MapWinGIS::IShapefilePtr sf;
				sf = m_map.get_Shapefile(LayerHandle);
				lprop->m_InteractiveEditing = (bool)(VARIANT_BOOL)sf->InteractiveEditing;
				lprop->m_Fields.RemoveAll();
				m_pDoc->m_Layers.Add(lprop);
				m_pDoc->SetModifiedFlag();

			}
		}
	}
	
	void CTopoGraphicxGISView::LayerRemovedMap1(long LayerHandle, BOOL fromRemoveAllLayers)
	{
		if (fromRemoveAllLayers)
		{
			m_map.RemoveAllLayers();
			m_pDoc->m_Layers.RemoveAll();
			// clear legend
		}
		else
		{
			m_udList->ClearForLayer(m_layerHandle);
			m_map.RemoveLayer(m_layerHandle);
			m_pDoc->m_Layers.RemoveAt(LayerHandle);
			// remove from legend

		}

		m_pWnd->m_wndOutputView.AddToOutputWindow(CString(_T("Layer ")) + i2s(LayerHandle) + _T(" removed"));
		// TODO: Add your message handler code here
	}

    void CTopoGraphicxGISView::BeforeLayersMap1(long hDC, long xMin, long xMax, long yMin, long yMax, long* Handled)
    {

        m_globalSettings->put_AllowProjectionMismatch(VARIANT_BOOL(1));
        m_globalSettings->get_ReprojectLayersOnAdding(VARIANT_BOOL(0));
		m_globalSettings->BingApiKey = _bstr_t("K6dNy2rGbSxQhwctljkC~LM8lwB5aw7KHvsFdWYwH9A~AjfmcICCJxUbo8Ez-_wboJi1IInG20aaVWWhaFlSJrRfriZ7CTzckSBs7jjxPdWd");

    }

    void CTopoGraphicxGISView::AfterShapeEditMap1(long Operation, long LayerHandle, long ShapeIndex)
    {
		IShapefilePtr sf;
		sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
		if (Operation == _MapWinGIS::tkUndoOperation::uoEditShape)
		{
			sf = m_map.get_Shapefile(LayerHandle);
			if (sf != nullptr)
			{
				CAttributeDialog attrDlg(sf, ShapeIndex, this);
				attrDlg.DoModal();
			}
		}
	}

    void CTopoGraphicxGISView::BeforeDeleteShapeMap1(long target, long* Cancel)
    {
		//m_udList->Add(tkUndoOperation::uoRemoveShape, LayerHandle, ShapeIndex);
		// TODO: Add your message handler code here
    }
    
	void CTopoGraphicxGISView::BeforeShapeEditMap1(long LayerHandle, long ShapeIndex, long* Cancel)
    {
		//m_udList->Add(tkUndoOperation::uoEditShape, LayerHandle, ShapeIndex);

    // TODO: Add your message handler code here
    }

    void CTopoGraphicxGISView::ChooseLayerMap1(double xProj, double yProj, long* LayerHandle)
    {
		if((m_layerHandle = m_pWnd->m_wndLegendView.GetSelectedLayer()) != -1)
		{
			*LayerHandle = m_layerHandle;
			ArrayP3d.RemoveAll();
		}
    // TODO: Add your message handler code here
    }

	void CTopoGraphicxGISView::SelectBoxFinalMap1(long left, long right, long bottom, long top)
	{
		CMapObject::m_mapSelection = m_pDoc->m_mapSelection = CRect(left, top, right, bottom);
		_MapWinGIS::IExtents *box = nullptr;
		IShapefilePtr sf;
		if (m_layerHandle == -1)
		{// Create empty, unnamed layer
			sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
			sf->CreateNew(_T(""), _MapWinGIS::ShpfileType::SHP_POLYLINE);
			m_layerHandle = m_map.AddLayer(sf, VARIANT_BOOL(1));
		}
		else
		{
			if (m_layerHandle = m_pWnd->m_wndLegendView.GetSelectedLayer() != -1)
			{
				m_map.ZoomToSelected(m_layerHandle);
				sf = m_map.get_GetObject(m_layerHandle);
			}
		}

		// SetDefaultExtents()
		_MapWinGIS::IExtentsPtr myExtents;
		myExtents.CreateInstance(__uuidof(_MapWinGIS::Extents));
		//			_extents->SetBounds(0.0, 0.0, 0.0, 100.0, 100.0, 0.0);

		VARIANT* selectedShapes = new VARIANT();
		selectedShapes->vt = VT_ARRAY | VT_INT;
		int i, hndl;
		Double pxMin, pxMax, pyMin, pyMax, pzMin, pzMax;
		unsigned long col;
		//Check if the map is in selection mode
		long cu = m_map.GetCursorMode();
		if (m_curCursor == (long)_MapWinGIS::tkCursorMode::cmSelection)
		{
			//Get the handle of the layer at position 0
			hndl = m_map.get_LayerHandle(0);
			//Get the shapefile in the specified layer
			//Convert the boundaries of the selection box from pixel units to projected map coordinates
			m_map.PixelToProj(left, bottom, &pxMin, &pyMin);
			m_map.PixelToProj(right, top, &pxMax, &pyMax);
			//Set the extents object to be used to find shapes that have been selected in the shapefile
			myExtents->SetBounds(pxMin, pyMin, 0, pxMax, pyMax, 0);
			//Check if there are any shapes with in the shapefile that intersect with the selection box
			if (sf->SelectShapes(myExtents, 0, _MapWinGIS::SelectMode::INTERSECTION, selectedShapes))
			{
				SAFEARRAY* sap = selectedShapes->parray;
				int count = sap->rgsabound[0].cElements;
				int LBound = sap->rgsabound[0].lLbound;
				int* layerHandles = (int*)sap->pvData;
				//Get the System.Drawing.Color which is being used as the fill color for the shapes in the layer
				col = m_map.get_ShapeLayerFillColor(hndl);
				//Set all shapes in the shapefile back to their original color
				m_map.put_ShapeLayerFillColor(hndl, col);
				//For each of the selected shapes in the shapefile, color them differently than their original fill color
				for (i = 0; i < count; i++);
				m_map.put_ShapeFillColor(layerHandles[i], RGB(100, 100, 0));
			}
		}
	}

	void CTopoGraphicxGISView::SelectionChangedMap1(long LayerHandle)
	{
		// TODO: Add your message handler code here
	}
	void CTopoGraphicxGISView::SelectionWorks(long LayerHandle)
	{

	}

	void CTopoGraphicxGISView::SelectBoxDragMap1(long left, long right, long bottom, long top)
	{
		/*
		    This event is fired while the user is dragging a selection box in the map control.The map property SendSelectBoxDrag must
			be set to True for this event to be fired.
			See also SendSelectBoxDrag
			Parameters
			bottom The bottom boundary of the selection box in pixel coordinates.
			left The left boundary of the selection box in pixel coordinates.
			right The right boundary of the selection box in pixel coordinates.
			top The top boundary of the selection box in pixel coordinates.
			*/

			IShapefilePtr sf;
			if (m_layerHandle == -1)
			{// Create empty, unnamed layer
				sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
				sf->CreateNew(_T(""), _MapWinGIS::ShpfileType::SHP_POLYLINE);
				m_layerHandle = m_map.AddLayer(sf, VARIANT_BOOL(1));
			}
			else
			{
				if (m_layerHandle = m_pWnd->m_wndLegendView.GetSelectedLayer() != -1)
				{
					m_map.ZoomToSelected(m_layerHandle);
					sf = m_map.get_GetObject(m_layerHandle);
				}
			}

			// SetDefaultExtents()
			_MapWinGIS::IExtentsPtr myExtents;
			myExtents.CreateInstance(__uuidof(_MapWinGIS::Extents));
//			_extents->SetBounds(0.0, 0.0, 0.0, 100.0, 100.0, 0.0);

			VARIANT* selectedShapes = new VARIANT();
			selectedShapes->vt = VT_ARRAY | VT_INT;
			int i, hndl;
			Double pxMin, pxMax, pyMin, pyMax, pzMin, pzMax;
			unsigned long col;
			//Check if the map is in selection mode
			long cu = m_map.GetCursorMode();
				if(m_curCursor == (long)_MapWinGIS::tkCursorMode::cmSelection)
				{
					//Get the handle of the layer at position 0
					hndl = m_map.get_LayerHandle(0);
					//Get the shapefile in the specified layer
					//Convert the boundaries of the selection box from pixel units to projected map coordinates
					m_map.PixelToProj(left, bottom, &pxMin, &pyMin);
					m_map.PixelToProj(right, top, &pxMax, &pyMax);
						//Set the extents object to be used to find shapes that have been selected in the shapefile
					myExtents->SetBounds(pxMin, pyMin, 0, pxMax, pyMax, 0);
					//Check if there are any shapes with in the shapefile that intersect with the selection box
					if (sf->SelectShapes(myExtents, 0, _MapWinGIS::SelectMode::INTERSECTION, selectedShapes))
					{
						SAFEARRAY* sap = selectedShapes->parray;
						int count = sap->rgsabound[0].cElements;
						int LBound = sap->rgsabound[0].lLbound;
						int* layerHandles = (int*)sap->pvData;
						//Get the System.Drawing.Color which is being used as the fill color for the shapes in the layer
						col = m_map.get_ShapeLayerFillColor(hndl);
						//Set all shapes in the shapefile back to their original color
						m_map.put_ShapeLayerFillColor(hndl, col);
						//For each of the selected shapes in the shapefile, color them differently than their original fill color
						for (i = 0; i < count; i++);
							m_map.put_ShapeFillColor(layerHandles[i], RGB(100, 100, 0));
					}
				}
	}
	
	void CTopoGraphicxGISView::GridOpenedMap1(long LayerHandle, LPCTSTR gridFilename, long bandIndex, BOOL isUsingProxy)
	{
		// TODO: Add your message handler code here
	}
	
	void CTopoGraphicxGISView::LayerReprojectedMap1(long LayerHandle, BOOL Success)
	{
		// TODO: Add your message handler code here
	}
	
	void CTopoGraphicxGISView::LayerReprojectedIncompleteMap1(long LayerHandle, long NumReprojected, long NumShapes)
	{
		// TODO: Add your message handler code here
	}
	
	void CTopoGraphicxGISView::ProjectionMismatchMap1(long LayerHandle, long* cancelAdding, long* bReproject)
	{
		*cancelAdding = FALSE;
		*bReproject = TRUE;
/*

		// TODO: Add your message handler code here
	//	long nProjectionCount;
		IShapefilePtr sf;
		sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
		if (*cancelAdding)
			return;

		_MapWinGIS::IGeoProjectionPtr prj;
		prj.CreateInstance(__uuidof(_MapWinGIS::GeoProjection));
		prj = m_map.get_Projection();

		sf = m_map.get_Shapefile(LayerHandle);
	//	MapWinGIS::ShpfileType *pshapefileType = 1;
	//	HRESULT hResult = sf->get_ShapefileType(pshapefileType);
		System::String ^fn = gcnew System::String(sf->Filename);
		CString newFilename = FilenameWithProjectionSuffix(gcnew System::String(sf->Filename), sf->Projection, prj);
		
		newFilename = GetSafeNewName(CString(newFilename));
		System::String^ ss = gcnew System::String(newFilename);

		if (ss->EndsWith(gcnew System::String(".SHP")))
		{
			IShapefilePtr newLayer = Reproject(sf, prj, newFilename);
			m_map.AddLayer(newLayer, TRUE);
		}
		else if (ss->EndsWith(gcnew System::String(".GRD")))
		{
			IGridPtr newLayer = Reproject((IGridPtr)sf, prj, newFilename);
			m_map.AddLayer(newLayer, TRUE);
		}
		else if (ss->EndsWith(gcnew System::String(".BMP")) || ss->EndsWith(gcnew System::String(".BMP")) || ss->EndsWith(gcnew System::String(".jpeg")))
		{

			IImagePtr newLayer = Reproject((IImagePtr)sf, prj, newFilename);
			m_map.AddLayer(newLayer, TRUE);

		}
*/
	}

	void CTopoGraphicxGISView::DblClickMap1()
	{
		long ShapeIndex = 0;
		IShapefilePtr sf;
		sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
		if (m_curCursor == _MapWinGIS::tkCursorMode::cmEditShape)
		{
			sf = m_map.get_Shapefile((m_layerHandle = m_pWnd->m_wndLegendView.GetSelectedLayer()));
			if (sf != nullptr)
			{
				CAttributeDialog attrDlg(sf, ShapeIndex, this);
				attrDlg.DoModal();
			}
		}
	}


/*        private bool TryParseTmsProviderFromDroppedFilename(string filename)
        {
            // expected format: "TmsProvider|" + Provider.Id (see RepositoryTreeView)
            if (!filename.ToLower().StartsWith("tmsprovider")) return false;

            var parts = filename.Split('|');
            if (parts.Length != 2) return false;

            if (!int.TryParse(parts[1], out var providerId)) return false;

            _map.SetTileProvider(providerId);
            _map.Redraw(RedrawType.Minimal, true);
            _context.View.Update();

            return true;

        }
*/
#pragma endregion

#pragma region ReprojectService

LayerType CTopoGraphicxGISView::get()
		{
			if (m_map.get_OgrLayer(m_layerHandle) != nullptr)
			{
				return LayerType::ltVector;
			}

			if (m_map.get_Shapefile(m_layerHandle) != nullptr)
			{
				return LayerType::ltShapefile;
			}

			if (m_map.get_Image(m_layerHandle) != nullptr)
			{
				return LayerType::ltImage;
			}

			if (m_map.get_WmsLayer(m_layerHandle) != nullptr)
			{
				return LayerType::ltWmsLayer;
			}

			return LayerType::ltInvalid;
		}


IShapefilePtr CTopoGraphicxGISView::Reproject(IShapefilePtr fsSource, IGeoProjectionPtr newProjection, CString saveAsFilename)
{
	long count;
	IShapefilePtr  fs  = fsSource->Reproject(newProjection, &count);
	long le;
	BSTR bStr;
	HRESULT hResult = fsSource->get_LastErrorCode(&le);

	if (fs == nullptr)
	{
		fsSource->get_ErrorMsg(le, &bStr);
		MessageBox((_bstr_t)("Failed to reproject vector datasource: ") +  bStr);
		return nullptr;
	}
	long nShapes;
	hResult = fsSource->get_NumShapes(&nShapes);

	if (count == nShapes) 
	{
		VARIANT_BOOL result = fsSource->SaveAs((_bstr_t)saveAsFilename, nullptr);
		if (!result)
		{
			hResult = fsSource->get_LastErrorCode(&le);
			fsSource->get_ErrorMsg(le, &bStr);
			MessageBox((_bstr_t)("Failed to save reprojected shapefile: ") + bStr);
			fsSource->Close();
			return nullptr;
		}

		MessageBox((_bstr_t)("Vector datasource is reprojected: ") + _bstr_t(saveAsFilename));
		return fs;
	}

	MessageBox((_bstr_t)("Not all features of the datasource were reprojected. The results are discarded."));

	fsSource->Close();
	return nullptr;

}

IGridPtr CTopoGraphicxGISView::Reproject(IGridPtr grid, IGeoProjectionPtr newProjection, CString saveAsFilename)
{
	IGdalUtilsPtr utils;
	utils.CreateInstance(__uuidof(_MapWinGIS::GdalUtils));
	SAFEARRAY Options;
	//sArray.
	if (utils->GdalRasterWarp(grid->Filename, _bstr_t(saveAsFilename), &Options/*newProjection*/))
	{
		//gridNew.AssignNewProjection(newProjection.ExportToProj4());
		grid->AssignNewProjection(newProjection->ExportToProj4());
		return grid;
	}

	MessageBox((_bstr_t)"Failed to warp raster datasource: " + grid->Filename);
	return nullptr;

}

IImagePtr CTopoGraphicxGISView::Reproject(IImagePtr image, IGeoProjectionPtr newProjection, CString saveAsFilename)
{
	IGdalUtilsPtr utils;
	utils.CreateInstance(__uuidof(_MapWinGIS::GdalUtils));
	SAFEARRAY Options;

	if (utils->GdalRasterWarp(image->Filename, (_bstr_t)saveAsFilename, &Options/*newProjection*/))
	{
		image->Open((_bstr_t)saveAsFilename, _MapWinGIS::ImageType::BITMAP_FILE, false, nullptr);
		return image;// BitmapSource.Open(saveAsFilename, false);
	}

	MessageBox((_bstr_t)"Failed to warp raster datasource: " + image->Filename);
	return nullptr;

}

CString CTopoGraphicxGISView::GetSafeNewName(CString filename)
{
	int index = 0;
	System::String ^testName = gcnew System::String(filename);

	while (File::Exists(testName))
	{
		testName = Path::GetFileNameWithoutExtension(testName) + "_" + index + Path::GetExtension(testName);
		index++;
	}

	return 	CString(testName);

}

System::String^ CTopoGraphicxGISView::FilenameWithProjectionSuffix(System::String^ filename, IGeoProjectionPtr oldProjection, IGeoProjectionPtr newProjection)
{
	if (System::String::IsNullOrWhiteSpace(filename))
	{
		return gcnew System::String(filename);
	}

	// projection name will be included in file name
	System::String^ oldProjName = gcnew System::String(oldProjection->Name);
	oldProjName = oldProjName->Replace("/", " - ");

	System::String^ testName;
	System::String^ extension = System::IO::Path::GetExtension(filename);
	if (filename->EndsWith("." + oldProjName + extension, StringComparison::OrdinalIgnoreCase))
	{
		// in case current projection included in file name already, it should be be removed
		testName = filename->Substring(0, filename->Length - oldProjName->Length - extension->Length - 1);
	}
	else
	{
		// otherwise take the whole name
		testName = Path::GetDirectoryName(filename) + "\\" + Path::GetFileNameWithoutExtension(filename);
	}

	System::String^ newProjName = gcnew System::String(newProjection->Name);
	newProjName->Replace("/", " - ");
        
	return (testName + "." + newProjName + extension);
}

/*
bool CTopoGraphicxGISView::SeekSubstituteFile(IShapefilePtr layer, IGeoProjectionPtr targetProjection, IShapefilePtr newLayer)
{
	newLayer = nullptr;

	if (layer->ShapefileType == tkLayerType::ltVector)
	{
		// no substibutes for OGR layers
		return false;
	}

	System::String^ testName = FilenameWithProjectionSuffix(gcnew System::String(layer->Filename), layer->Projection, targetProjection);

	if (!File::Exists(testName))
	{
		return false;
	}


#pragma region OpenObject

	if (testName->EndsWith(gcnew System::String(".SHP")))
	{
		IShapefilePtr layerTest;

	}
	else if (testName->EndsWith(gcnew System::String(".GRD")))
	{
		IGridPtr layerTest;
	}
	else if (testName->EndsWith(gcnew System::String(".BMP")) || testName->EndsWith(gcnew System::String(".BMP")) || testNameEndsWith(gcnew System::String(".jpeg")))
	{

		IImagePtr layerTest;

	}
	else
	{
		layerTest = NULL;

	}
#pragma endregion

#pragma region tryopenas
//	private static IDatasource TryOpenAsDatabaseLayer(string filename)
	{
		// the expected format is: "OgrConnection|<connection>|<query_or_layer_name>"
		if (testName == nullptr || !testName->ToLower()->StartsWith("ogrconnection"))
		{
			return nullptr;
		}

		array<System::String^>^ strs = testName->Split('|');

		if (strs->Length == 3)
		{
			Object^ source = _manager.OpenFromDatabase(strs[1], strs[2]);

#pragma region Convert
		//	public static IDatasource Convert(object source)
			{
				if (source == OgrDatasource)
				{
					return gcnew VectorDatasource((OgrDatasource)source);
				}
			//	return ConvertToLayer(source);
			}

		//	public static ILayerSource ConvertToLayer(object source)
			{
				if (source == Shapefile)
				{
					return new FeatureSet(source as Shapefile);
				}

				if (source == Image)
				{
					return BitmapSource.Wrap(source as Image);
				}

				if (source == OgrLayer)
				{
					return new VectorLayer(source as OgrLayer);
				}

				if (source == Grid)
				{
					return new GridSource(source as Grid);
				}

				if (source == WmsLayer)
				{
					return new WmsSource(source as WmsLayer);
				}

				return nullptr;
			}
#pragma endregion
		//	return LayerSourceHelper.Convert(source);
		}

		//return null;
	}
#pragma endregion
//	void* layerTest = (IShapefilePtr)OpenLayerObject(ss);

	if (layerTest == nullptr)
	{
		return false;
	}

	FileInfo^ f1 = gcnew FileInfo(gcnew System::String(layer->Filename));
	FileInfo^ f2 = gcnew FileInfo(testName);

	// the size of .shp files must be exactly the same
	bool equalSize = !(layerTest.LayerType == tkLayerType::ltShapefile && f1->Length != f2->Length);

	if (layerTest->Projection->IsSameExt(targetProjection, layerTest.Envelope, 10) && equalSize)
	{
		newLayer = layerTest;
		return true;
	}

	return false;
}
*/
#pragma endregion

#pragma region MouseEvents
void CTopoGraphicxGISView::OnLButtonDown(UINT nFlags, CPoint point)
    {
//	if (m_bEndMouseResponse)
//		return;
	// TODO: Add your message handler code here and/or call default

    CFormView::OnLButtonDown(nFlags, point);
    }


void CTopoGraphicxGISView::OnMouseMove(UINT nFlags, CPoint point)
    {
    // TODO: Add your message handler code here and/or call default
//	if (m_bEndMouseResponse)
//		return;

    CFormView::OnMouseMove(nFlags, point);
    }


void CTopoGraphicxGISView::OnRButtonDown(UINT nFlags, CPoint point)
    {

    CFormView::OnRButtonDown(nFlags, point);
    }

void CTopoGraphicxGISView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	if (m_bEndMouseResponse)
		return;
	// TODO: Add your message handler code here and/or call default
	ClientToScreen(&point);
	OnContextMenu(this, point);
	CFormView::OnLButtonDblClk(nFlags, point);
}

void CTopoGraphicxGISView::OnRButtonUp(UINT  nFlags , CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
	CFormView::OnRButtonDown(nFlags, point);
}
#pragma endregion

#pragma region Map Operations
    LRESULT CTopoGraphicxGISView::OnProjectionSelected(WPARAM wParam, LPARAM lParam)
	{
		m_ProjectionLibActive = true;
		m_epsgCode = int(wParam);
		m_map.put_Projection( m_epsgCode );
		m_map.Redraw();
		m_pWnd->m_wndMapPanel.SetMap((long)(m_epsgCode));

		return 0;

	}

    void CTopoGraphicxGISView::OnToolsProjection()
	{
		try
		{
			if (m_useProjViewLib && !m_ProjectionLibActive)
			{
				COMRuntime runtime;
				m_ProjectionLibActive = true;

				ProjectionViewerLib::IProjectionViewPtr ptr;
				ptr.CreateInstance(L"ProjectionViewLib.User");

					if (ptr != nullptr)
					{
						try
						{
							ptr->PutHWND((long)this->m_hWnd);
							ptr->ShowProjView();
						}
						catch (_com_error const & e)
						{
							AfxMessageBox((wchar_t*)e.ErrorMessage());
						}
					}

			}

	    }
		catch (_com_error const & e)
		{
			try
			{
				CProjectionControl pc(this);
				pc.m_ctrl1->HWND = (int)this->m_hWnd;

				if (pc.DoModal() == IDOK)
				{
				}

			}
			catch(_com_error const & e)
			{
				AfxMessageBox((wchar_t*)e.ErrorMessage());

			}

		}
		
			
	}
	void CTopoGraphicxGISView::OnUpdateToolsProjection(CCmdUI *pCmdUI)
	{
		pCmdUI->Enable(!m_ProjectionIsSet);
		// TODO: Add your command update UI handler code here
	}
	void CTopoGraphicxGISView::ConversionsToGeo(double& easting, double& northing, int To)
	{
		double cm = 0.0, sf = 0.0, fe = 0.0, fn = 0.0;
		if (!CRegData::ProjectionAssigned)
		{
			theApp.SetGrid();
			CRegData::ProjectionAssigned = TRUE;
			// to save these changes to registry
			theApp.SaveCustomState();
		}


		if (To == 1)
		{
			cm = CRegData::UtmCentralMeridian;
			sf = CRegData::UtmScaleFactor;
			fe = CRegData::UtmFalseEasting;
			fn = CRegData::UtmFalseNorthing;
		}
		else if (To == 2)
		{
			cm = CRegData::LtmCentralMeridian;
			sf = CRegData::LtmScaleFactor;
			fe = CRegData::LtmFalseEasting;
			fn = CRegData::LtmFalseNorthing;
		}

		CUGNconversions ugnc;
		ugnc.SetpConstants(sf, cm, fn, fe);
		if (To == 1)
		{
			ugnc.m_UtmEasting = easting;
			ugnc.m_UtmNorthing = northing;
			ugnc.UtmToGeo();// convert
			northing = ugnc.m_latitude;
			easting = ugnc.m_longitude;
		}
		else if (To == 2)
		{
			ugnc.m_LtmEasting = easting;
			ugnc.m_LtmNorthing = northing;
			ugnc.LtmToGeo();// convert
			northing = ugnc.m_latitude;
			easting = ugnc.m_longitude;
		}

	}
	void CTopoGraphicxGISView::ConversionsToProj(double& lat, double& lon, double& easting, double& northing)
	{
		CString projFile = _T("ProjectionText.proj");
		VARIANT_BOOL retVal = true;
		IGeoProjectionPtr pProj;
		pProj.CreateInstance(__uuidof(_MapWinGIS::GeoProjection));
//		int epsgCode;
		retVal = pProj->ReadFromFile(_bstr_t(projFile));
        BSTR WKT = pProj->ExportToWKT(); 
        CString m_WKT(WKT);
	    //JsonArray = System::Json::Parse(m_WKT);
        double cm = s2d(m_pWnd->GetGeoParameter(m_WKT, _T("central_meridian")));
        double fn = s2d(m_pWnd->GetGeoParameter(m_WKT, _T("false_northing")));
        double fe = s2d(m_pWnd->GetGeoParameter(m_WKT, _T("false_easting")));
    //    double LatitudeOfOrigin = s2d(m_pWnd->GetGeoParameter(m_WKT, "latitude_of_origin"));
        double sf = s2d(m_pWnd->GetGeoParameter(m_WKT, _T("scale_factor")));
		CUGNconversions ugnc;
		ugnc.SetpConstants(sf, cm, fn, fe);
		ugnc.Setgeo(lat, lon);
		ugnc.GeoToUtm();
		northing = ugnc.m_UtmNorthing;
		easting = ugnc.m_UtmEasting;

	}
    void CTopoGraphicxGISView::OnPanelLegend()
	{
					// TODO: Add your command handler code here
	}
	void CTopoGraphicxGISView::OnUpdatePanelLegend(CCmdUI *pCmdUI)
	{
		pCmdUI->SetCheck(m_pWnd->bItemChecked ? true : false);
	}
	void CTopoGraphicxGISView::OnPanelMappreview()
	{
		// TODO: Add your command handler code here
	}
	void CTopoGraphicxGISView::OnUpdatePanelMappreview(CCmdUI *pCmdUI)
	{
		pCmdUI->SetCheck(m_pWnd->bItemChecked ? true : false);
	}
	void CTopoGraphicxGISView::OnPanelScalebar()
	{
		// TODO: Add your command handler code here
	}
	void CTopoGraphicxGISView::OnUpdatePanelScalebar(CCmdUI *pCmdUI)
	{
		pCmdUI->SetCheck(m_pWnd->bItemChecked ? true : false);
	}
	void CTopoGraphicxGISView::OnMeasuringUndopoint()
{
	// TODO: Add your command handler code here
}
	void CTopoGraphicxGISView::OnSetMapExtents()
	{
		m_GeometryType = (int)0;
		m_Prompts.RemoveAll();
		m_Prompts.Add(_T("Enter Coordinates of point of interest(Lat,Lon)"));
		int * code = new int[3];
		code[0] = 0;
		code[1] = 0;
		code[2] = 0;
		m_pWnd->m_wndInputBar.GetInput(m_Prompts, code, WM_USER_ZOOMTOPOINT, this, 2);
		delete[] code;

	}
	void CTopoGraphicxGISView::OnUpdateSetMapExtents(CCmdUI *pCmdUI)
	{
		bool fl = m_map.get_TileProvider() == _MapWinGIS::tkTileProvider::ProviderNone;
		pCmdUI->Enable(!fl);
		
	}
	void CTopoGraphicxGISView::OnBtnTiles()
		{
	
		if (auto button = static_cast<CMyMFCRibbonButton*>(m_pWnd->m_wndRibbonBar.FindByID(ID_BTN_TILES)))
			{
			button->SetRightAlignMenu();
			button->OnShowPopupMenu();
			}
		/**/
	}
	void CTopoGraphicxGISView::OnUpdateBtnTiles(CCmdUI *pCmdUI)
		{
		// TODO: Add your command update UI handler code here
		}
	LRESULT CTopoGraphicxGISView::OnTilesProvider(WPARAM wParam, LPARAM lParam)
		{
		m_nTileProvider = (long)safe_cast<_MapWinGIS::tkTileProvider>((int)(WPARAM)wParam);
        long CommandProvider = (long)(LPARAM)lParam;
/*
        if (tProvider == (long)(tkTileProvider::ProviderCustom))// Custom Provider
		{
            m_map.put_Projection(tkMapProjection::PROJECTION_GOOGLE_MERCATOR);
            m_map.SetMapUnits((long)tkUnitsOfMeasure::umDecimalDegrees);
 	        ITileProvidersPtr m_TileProviders;
	        m_TileProviders.CreateInstance(__uuidof(TileProviders));
            struct ITiles* _tiles = nullptr;
            m_tiles = m_map.get_Tiles();
            m_tiles->QueryInterface(IID_ITiles, (void**)&_tiles);
            m_TileProviders = _tiles->Providers;
            int providerID = (int)tkTileProvider::ProviderCustom + 1;
            m_TileProviders->Add(providerID, (_bstr_t)("OpenStreetMap contributors"),
                _bstr_t("https:://{switch:a,b,c}.tile.openstreetmap.org/{zoom}/{x}/{y}.png"),
                tkTileProjection::SphericalMercator, 0, 13, _bstr_t("© OpenStreetMap contributors"));

				m_pWnd->m_wndMapPanel.SetPreviewTileProvider(providerID);
			m_tiles->Release();
		}
        else if(tProvider == (long)(tkTileProvider::ProviderNone))
            {
            m_map.SetMapUnits((long)tkUnitsOfMeasure::umMeters);
 			m_map.put_TileProvider(tProvider);
            m_map.Redraw3(tkRedrawType::RedrawAll, TRUE);
           }
        else
		{
			m_TileProvider = tProvider;
		    SendMessage(CommandProvider);// call Tiles Provider range

	 
			m_map.put_Projection(tkMapProjection::PROJECTION_GOOGLE_MERCATOR);
            m_map.SetMapUnits((int)tkUnitsOfMeasure::umDecimalDegrees);
			m_map.put_TileProvider(tProvider);
            m_map.Redraw3(tkRedrawType::RedrawAll, TRUE);
			m_pWnd->m_wndMapPanel.SetPreviewTileProvider(tProvider);
        
		    }
		*/
		SendMessage(CommandProvider);// call Tiles Provider range
		return (LRESULT)0;
  }
    void CTopoGraphicxGISView::OnPrintmap()
{
/*	
long width = m_pxMax - m_pxMin;
		IExtentsPtr bx = nullptr;
		bx.CreateInstance(__uuidof(MapWinGIS::Extents));
		bx->SetBounds(m_pxMin, m_pyMin, 0.0, m_pxMax, m_pyMax, 0.0);

		//below will be true if no selection has been made
		if (m_pxMin == 0.0 || m_pxMax == 0.0 || m_pyMax == 0.0 || m_pyMin == 0.0)
		{
			m_SelExtents = m_map.get_Extents();
			m_SelExtents->QueryInterface(IID_IExtents, (void**)&bx);
			if (bx == nullptr)
			{
				return;
			}

			m_pxMin = bx->GetxMin();
			m_pyMin = bx->GetyMin();
			m_pxMax = bx->GetxMax();
			m_pyMax = bx->GetyMax();
			width = bx->GetWidth();
		}

		IImagePtr image;
		image.CreateInstance(__uuidof(MapWinGIS::Image));
		image = m_map.SnapShot(bx);
		image = m_map.SnapShot3(m_pxMin, m_pxMax, m_pyMax, m_pyMin, width);
		image->GetPicture();
		image->Save(_bstr_t("myTempBitmapFile.bmp"), true, ImageType::BITMAP_FILE, nullptr);
*/
	theApp.OnDocPrint();
	// TODO: Add your command handler code here
}

    void CTopoGraphicxGISView::OnUpdatePrintmap(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_SelExtents != nullptr);
}

	void CTopoGraphicxGISView::OnTilesProviderRange(UINT nID)
	{
		if(nID == IDR_MENU_ITEM_LAST-1)// Set Bing Api Key
			{// Bing API Key
			CBingAPIKey bak;
			bak.m_strBingKey = CMapData::BingApiKey;
			if(bak.DoModal() == IDOK)
				{
					if(m_map.get_TileProvider() == _MapWinGIS::tkTileProvider::BingMaps ||
						m_map.get_TileProvider() == _MapWinGIS::tkTileProvider::BingHybrid ||
						m_map.get_TileProvider() == _MapWinGIS::tkTileProvider::BingSatellite)
						return;

					_MapWinGIS::IGlobalSettingsPtr globalSettings;
					globalSettings.CreateInstance(__uuidof(_MapWinGIS::IGlobalSettings));
					globalSettings->BingApiKey = _bstr_t(bak.m_strBingKey);
					m_map.Redraw2(_MapWinGIS::tkRedrawType::RedrawSkipAllLayers);
					return;
				}
			}
		else if (nID == IDR_MENU_ITEM_LAST - 2)// Custom Provider
		{
	//		if (tProvider == (long)(tkTileProvider::ProviderCustom))//
	//		{
			m_map.put_Projection(_MapWinGIS::tkMapProjection::PROJECTION_GOOGLE_MERCATOR);
			m_map.SetMapUnits((long)_MapWinGIS::tkUnitsOfMeasure::umDecimalDegrees);
		//	ITileProvidersPtr m_TileProviders;
		//	m_TileProviders.CreateInstance(__uuidof(_MapWinGIS::TileProviders));
			struct _MapWinGIS::ITiles* _tiles = nullptr;
			m_tiles = /*(struct Tiles*)*/m_map.get_Tiles();
			m_tiles->QueryInterface(IID_ITiles, (void**)&_tiles);
			m_TileProviders = _tiles->Providers;
			int providerID = (int)_MapWinGIS::tkTileProvider::ProviderCustom + 1;
			m_TileProviders->Add(providerID, (_bstr_t)("OpenStreetMap contributors"),
				_bstr_t("https:://{switch:a,b,c}.tile.openstreetmap.org/{zoom}/{x}/{y}.png"),
				_MapWinGIS::tkTileProjection::SphericalMercator, 0, 13, _bstr_t("© OpenStreetMap contributors"));
			m_map.put_TileProvider(providerID);
			m_pWnd->m_wndMapPanel.SetPreviewTileProvider(providerID);
			m_tiles->Release();
		//	}
		}
		else if (nID == IDR_MENU_ITEM_LAST)// Settings Configure Tiles
		{
			int nTileConfig = 4;
			CMyPropertySheet *pPropSheet = new CMyPropertySheet(CMFCPropertySheet::PropSheetLook_OutlookBar,
				                                                            &m_map, m_pDoc->m_pMapData, IDB_ICONS_LARGE, 32, nTileConfig);
			pPropSheet->EnablePageHeader(m_bHeader ? HEADER_HEIGHT : 0);
			pPropSheet->DoModal();

			delete pPropSheet;
			return;
		}
		else if (nID == IDR_MENU_ITEM_1)// Provider None
		{
			m_map.SetMapUnits((long)_MapWinGIS::tkUnitsOfMeasure::umMeters);
			m_map.put_TileProvider(_MapWinGIS::tkTileProvider::ProviderNone);
			m_map.Redraw3(_MapWinGIS::tkRedrawType::RedrawAll, TRUE);
		}
		else
		{
			
				m_map.put_Projection(_MapWinGIS::tkMapProjection::PROJECTION_GOOGLE_MERCATOR);
				m_map.SetMapUnits((int)_MapWinGIS::tkUnitsOfMeasure::umDecimalDegrees);
				m_map.put_TileProvider(m_nTileProvider);
				m_map.Redraw3(_MapWinGIS::tkRedrawType::RedrawAll, TRUE);
				m_pWnd->m_wndMapPanel.SetPreviewTileProvider(m_nTileProvider);
			
		}

	}
	void CTopoGraphicxGISView::OnUpdateTilesProviderRange(CCmdUI* pCmdUI)
	{

	}
    /*namespace MW5.Projections.Services
{
    /// <summary>
    /// Reprojects shapefiles, images and grids from one coordinate system to another.
    /// </summary>
    public class ReprojectingService: IReprojectingService
    {
        /// <summary>
        /// Reprojects layer source, including shapefiles, images and grids.
        /// </summary>
        public TestingResult Reproject(ILayerSource layer, out ILayerSource newLayer, ISpatialReference projection, TesterReportForm report)
        {
            if (layer.SeekSubstituteFile(projection, out newLayer))
            {
                return TestingResult.Substituted;
            }

            string newFilename = ProjectionHelper.FilenameWithProjectionSuffix(layer.Filename, layer.Projection, projection);
            newFilename = GetSafeNewName(newFilename);
            
            switch(layer.LayerType)
            {
                case LayerType.Shapefile:
                    newLayer = Reproject(layer as IFeatureSet, projection, newFilename);
                    break;
                case LayerType.Grid:
                    newLayer = Reproject(layer as GridSource, projection, newFilename);
                    break;
                case LayerType.Image:
                    newLayer = Reproject(layer as BitmapSource, projection, newFilename);
                    break;
            }
            return newLayer != null ? TestingResult.Ok : TestingResult.Error;
        }

        /// <summary>
        /// Reprojects the specified vector layer.
        /// </summary>
        private IFeatureSet Reproject(IFeatureSet fsSource, ISpatialReference newProjection, string saveAsFilename)
        {
            int count;

            var fs = fsSource.Reproject(newProjection, out count);

            if (fs == null)
            {
                Logger.Current.Warn("Failed to reproject vector datasource: " + fsSource.LastError);
                return null;
            }

            if (count == fsSource.Features.Count)
            {
                bool result = fs.SaveAs(saveAsFilename);
                if (!result)
                {
                    Logger.Current.Warn("Failed to save reprojected shapefile: " + fs.LastError);
                    fs.Close();
                    return null;
                }

                Logger.Current.Info("Vector datasource is reprojected: " + saveAsFilename);
                return fs;
            }

            Logger.Current.Warn("Not all features of the datasource were reprojected. The results are discarded.");

            fs.Close();
            return null;
        }

        /// <summary>
        /// Reprojects a grid
        /// </summary>
        public GridSource Reproject(GridSource grid, ISpatialReference newProjection, string saveAsFilename)
        {
            if (GdalUtils.Instance.WarpRaster(grid.Filename, saveAsFilename, newProjection))
            {
                //gridNew.AssignNewProjection(newProjection.ExportToProj4());
                return new GridSource(saveAsFilename);
            }

            Logger.Current.Warn("Failed to warp raster datasource: " + grid.Filename);
            return null;
        }
        
        /// <summary>
        /// Reprojects image
        /// </summary>
        public IImageSource Reproject(IImageSource image, ISpatialReference projection, string saveAsFilename)
        {
            if (GdalUtils.Instance.WarpRaster(image.Filename, saveAsFilename, projection))
            {
                return BitmapSource.Open(saveAsFilename, false);
            }

            Logger.Current.Warn("Failed to warp raster datasource: " + image.Filename);
            return null;
        }

        /// <summary>
        /// Returns new filename and ensures that such file doesn't exist. Adds postfix if necessary.
        /// </summary>
        public static string GetSafeNewName(string filename)
        {
            int index = 0;
            string testName = filename;

            while (File.Exists(testName))
            {
                testName = Path.GetFileNameWithoutExtension(filename) + "_" + index + Path.GetExtension(filename);
                index++;
            }

            return testName;
        }
    }
}
*/
void CTopoGraphicxGISView::OnUndo()
    {
		// TODO: Add your command handler code here
		VARIANT_BOOL bResult; 
		m_shapeEditor->get_IsDigitizing(&bResult);
		if (bResult)
		{
			m_shapeEditor->UndoPoint();
		}
		else
		{
			m_map.Undo();

		}

    }

void CTopoGraphicxGISView::OnRibShowAttributetable()
    {
	if (m_layerHandle == -1)
	{
		AfxMessageBox(_T("No Shapefile layer loaded"));
		return;
	}
	if(!m_attributeTable)
		m_attributeTable = new CAttributeTable(&m_map, m_layerHandle,this);
//	CString str;
//	str.Format(IDS_ATTRIBTETABLE_TITLE, AfxGetAppName());
//	m_attributeTable->SetWindowText(str);
	if(!m_attributeTable->IsWindowVisible())
		m_attributeTable->ShowWindow(SW_SHOWNORMAL);
	else
	{
		m_attributeTable->ShowWindow(SW_SHOWMINIMIZED);

	}

    // TODO: Add your command handler code here
    }

void CTopoGraphicxGISView::OnMapRedo()
    {
    // TODO: Add your command handler code here
	   m_udList->Redo((VARIANT_BOOL)(TRUE));
    }


void CTopoGraphicxGISView::OnUpdateMapRedo(CCmdUI *pCmdUI)
    {
    // TODO: Add your command update UI handler code here
	pCmdUI->Enable(m_udList->RedoCount > 0);
    }


void CTopoGraphicxGISView::OnMapUndo()
    {
    // TODO: Add your command handler code here
	   m_udList->Undo((VARIANT_BOOL)(TRUE));

	//    m_map.Undo();
    }


void CTopoGraphicxGISView::OnUpdateMapUndo(CCmdUI *pCmdUI)
    {
    // TODO: Add your command update UI handler code here
	pCmdUI->Enable(m_udList->UndoCount > 0);

    }
#pragma endregion


#pragma region MapSettings
	void CTopoGraphicxGISView::OnMeasShowlength()
	{
		//IMeasuringPtr m_Measuring;
		//m_Measuring.CreateInstance(__uuidof(_MapWinGIS::Measuring));
		m_Measuring = m_map.GetMeasuring();
		m_Measuring->put_ShowLength(m_chkShowLength=!m_chkShowLength);
        m_Measuring->put_Persistent(VARIANT_BOOL(true));
		m_map.Redraw();
		// TODO: Add your command handler code here
	}
	void CTopoGraphicxGISView::OnUpdateMeasShowlength(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
	void CTopoGraphicxGISView::OnMeasShowbrg()
	{
	
	//	IMeasuringPtr m_Measuring;
	//	m_Measuring.CreateInstance(__uuidof(_MapWinGIS::Measuring));
		m_Measuring = m_map.GetMeasuring();
		m_Measuring->put_ShowBearing(m_chkShowBearing = !m_chkShowBearing);
		m_map.Redraw();
		// TODO: Add your command handler code here
	}
	void CTopoGraphicxGISView::OnUpdateMeasShowbrg(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
	void CTopoGraphicxGISView::OnUnitLength()
	{
	//	IMeasuringPtr m_Measuring;
	//	m_Measuring.CreateInstance(__uuidof(_MapWinGIS::Measuring));
	//	m_Measuring = m_map.GetMeasuring();
		m_Measuring->put_LengthUnits((_MapWinGIS::tkLengthDisplayMode) m_cboLengthUnits);
		m_map.Redraw();
			// TODO: Add your command handler code here
	}
	void CTopoGraphicxGISView::OnUpdateUnitLength(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
	void CTopoGraphicxGISView::OnAngleformat()
	{
	//	IMeasuringPtr m_Measuring;
	//	m_Measuring.CreateInstance(__uuidof(_MapWinGIS::Measuring));
	//	m_Measuring = m_map.GetMeasuring();
		m_Measuring->put_AngleFormat((_MapWinGIS::tkAngleFormat) m_cboAngleFormat);
		m_map.Redraw();
		// TODO: Add your command handler code here
	}
	void CTopoGraphicxGISView::OnUpdateAngleformat(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
	void CTopoGraphicxGISView::OnMeasuringPersistence()
	{
        m_Persistence = !m_Persistence;
        m_Measuring->put_Persistent(m_Persistence);
		m_map.Redraw();
	}
	void CTopoGraphicxGISView::OnUpdateMeasuringPersistence(CCmdUI *pCmdUI)
	{
		pCmdUI->SetCheck(m_Persistence);
		// TODO: Add your command update UI handler code here
	}
	void CTopoGraphicxGISView::OnMeasuringSettings()
	{
		CMyPropertySheet *pPropSheet = new CMyPropertySheet(CMFCPropertySheet::PropSheetLook_OutlookBar, &m_map, m_pDoc->m_pMapData, IDB_ICONS_LARGE, 32);
	    pPropSheet->EnablePageHeader(m_bHeader ? HEADER_HEIGHT : 0);
		pPropSheet->DoModal();

		delete pPropSheet;
	}
	LRESULT CTopoGraphicxGISView::OnApplyMapSettings(WPARAM wParam, LPARAM lParam)
	{
		OnMeasuringSettings();
		return (LRESULT)0;
	}

#pragma endregion

#pragma region Coordinates Extraction
// works with MouseDownMap1
void CTopoGraphicxGISView::OnCollectpointxyz()
{
	//	m_collectPointsXYZ = true;
		// TODO: Add your command handler code here
}

void CTopoGraphicxGISView::OnBtnListxyz()
{
	int nobject = 4;
	CXYZCollector xyzc(m_pointCollect, nobject);
	const int NumPoints = xyzc.m_pa.GetSize();
	if (xyzc.DoModal() == IDOK)
	{
		m_pointCollect.RemoveAll();
		m_pointCollect.SetSize(0);
	}
	m_collectPointsXYZ = false;
}

void CTopoGraphicxGISView::OnUpdateBtnListxyz(CCmdUI *pCmdUI)
{
	//	pCmdUI->Enable(m_pointCollect.GetSize());
		// TODO: Add your command update UI handler code here
}

void CTopoGraphicxGISView::OnUpdateCollectpointxyz(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(!m_pointCollect.GetSize());
}

void CTopoGraphicxGISView::OnBtnPointlistMode()
{
	m_collectPointsXYZ = true;
}

void CTopoGraphicxGISView::OnBtnCoordinates()
{
	int nobject = 0;
	CXYZCollector xyzc(/*nobject,*/m_pointCollect);
	CString X, Y, Z, Loc;
	const int NumPoints = xyzc.m_pa.GetSize();
	if (xyzc.DoModal() == IDOK)
	{
		m_pointCollect.RemoveAll();
		m_pointCollect.SetSize(0);
		ofstream To_Text(_T("MyTextFile.txt"), ios::out);
		for (int i = 0; i < xyzc.m_pa.GetSize(); i++)
		{
			X = xyzc.m_pa[i]->Easting;
			Y = xyzc.m_pa[i]->Northing;
			Z = xyzc.m_pa[i]->Height;
			Loc = xyzc.m_pa[i]->Location;
			To_Text << Loc << Y << X << Z << endl;
		}
	}
	m_collectPointsXYZ = false;
}
#pragma endregion 

LRESULT CTopoGraphicxGISView::OnChangeObjectProps(WPARAM, LPARAM)
{
	// The user-defined WM_USER_CHANGE_OBJECT_PROPS message is sent
	// by the modal CModalShapePropSheet when the user chooses Apply Now,
	// or by the modeless CModelessShapePropSheet when the user
	// changes any setting in a property page.


	return 0;
}
/*
int CTopoGraphicxGISView::AddNamesFromEnum(Type^ myenum, CComboBox& box)
{
	return 0;
	System::Type^ enumList = myenum->GetType();
	if (!myenum->IsEnum)
		return 0;

	//System::Array^ names = myenum->GetEnumNames();
	System::Array^ names = Enum::GetNames(myenum);
	for (int i = 0; i < names->Length; i++)
	{
		Object^ o = names->GetValue(i);
		IntPtr ptrToNativeString = Marshal::StringToHGlobalAnsi(o->ToString());
		char* nativeString = static_cast<char*>(ptrToNativeString.ToPointer());//	System::Array^ names = System::Enum::GetNames(myenum);
		CString str(nativeString);
		box.AddString(str);
	}

	return names->Length;
}
*/

/*
LRESULT CTopoGraphicxGISView::OnTableProcess(WPARAM wParam, LPARAM lParam)
{
	UINT nID = UINT(wParam);
	CString str = _T("");
	switch (nID)
	{
	case 30:// copy to clipboarg
		break;
	case 40:// goto row (of lParam)
	{
		break;
	}
	case 50:// delete item (of lParam)
	{
		break;
	}
	case 60:// change items in row
	{
		break;
	}
	}
	return 0;
}
*/
#pragma region General


BOOL CTopoGraphicxGISView::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add your specialized code here and/or call the base class

	return CFormView::OnNotify(wParam, lParam, pResult);
}

void CTopoGraphicxGISView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	// TODO: Add your specialized code here and/or call the base class
	CFormView::OnActivateView(bActivate, pActivateView, pDeactiveView);
	m_pWnd->MakeCategoryActive(3);
}


void CTopoGraphicxGISView::OnObjectFillColor()
{
	m_pDoc->m_MapBackColor = ((CMainFrame*)AfxGetMainWnd())->GetColorFromColorButton(ID_OBJECT_FILLCOLOR);

	if (m_pDoc->m_MapBackColor == (COLORREF)-1)
	{
		return;
	}
	m_map.put_BackColor((long)m_pDoc->m_MapBackColor);
	m_map.Redraw2(tkRedrawType::RedrawSkipAllLayers);

}


void CTopoGraphicxGISView::OnLegopSavelayerStyle()
{
	// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnLegopLoadlayerstyle()
{
	// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnLegopOpenfilelocation()
{
	// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnLayerProperties()
{
	// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnChkComlib()
{
	CMFCRibbonBaseElement* pElement = m_pWnd->m_wndRibbonBar.FindByID(ID_CHK_COMLIB);
	// Get the active MDI child window.

	if (pElement->GetRuntimeClass() == RUNTIME_CLASS(CMFCRibbonCheckBox))
	{
		CMFCRibbonCheckBox* pCheckBox = DYNAMIC_DOWNCAST(CMFCRibbonCheckBox, pElement);
		m_ProjectionLibActive = pCheckBox->IsChecked() ? false : true;
	}
}

void CTopoGraphicxGISView::OnUpdateChkComlib(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_ProjectionLibActive);
	// TODO: Add your command update UI handler code here
}

void CTopoGraphicxGISView::OnCheckSurface()
{
	// TODO: Add your command handler code here
}


/*
void CTopoGraphicxGISView::OnHelpTopographicxhelp()
{
	CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_pszHelpFilePath;
	s.Append(_T("::/hid_afx_Calculator.htm"));
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC, 0);
}
*/

void CTopoGraphicxGISView::OnExportTokml()
{
	_MapWinGIS::IGdalUtilsPtr util;
	util.CreateInstance(__uuidof(_MapWinGIS::GdalUtils));
	SAFEARRAYBOUND sab;                              // define an array bound 
													 // for one dimension with
	sab.cElements = 3;                               // 3 elements
	sab.lLbound = 0;                                 // starting from index 0

	SAFEARRAY* options = SafeArrayCreate(VT_BSTR, 1, &sab); // create a one dimensional array 
													        // of BSTR strings

	BSTR value;
	CStringArray temp;
	temp.Add(L"-f:.kml");
	temp.Add(L"-overwrite");
	temp.Add(L"-nln kmlLayer");
	for (long i = 0; i < 3; i++)
	{
		value = temp[i].AllocSysString();
		SafeArrayPutElement(options, &i, &value);           // put elements in the array 1
	}

	CString strFilePath = OpenLayerFile();
	if (!strFilePath.IsEmpty())
	{
		BSTR shpFilePath = strFilePath.AllocSysString();
		strFilePath.Left(strFilePath.GetLength() - 4).Append(L".kml");
		BSTR kmlFilePath = strFilePath.AllocSysString();
		util->GdalVectorTranslate(shpFilePath, kmlFilePath, options, VARIANT_BOOL(false));
		SafeArrayDestroy(options);                            // destroy the array
	}
}


void CTopoGraphicxGISView::OnBtnTokml()
{
	_MapWinGIS::IGdalUtilsPtr util;
	util.CreateInstance(__uuidof(_MapWinGIS::GdalUtils));
	SAFEARRAYBOUND sab;                              // define an array bound 
													 // for one dimension with
	sab.cElements = 3;                               // 3 elements
	sab.lLbound = 0;                                 // starting from index 0

	SAFEARRAY* options = SafeArrayCreate(VT_BSTR, 1, &sab); // create a one dimensional array 
															// of BSTR strings

	BSTR value;
	CStringArray temp;
	temp.Add(L"-f:.kml");
	temp.Add(L"-overwrite");
	temp.Add(L"-nln kmlLayer");
	for (long i = 0; i < 3; i++)
	{
		value = temp[i].AllocSysString();
		SafeArrayPutElement(options, &i, &value);           // put elements in the array 1
	}

	CString strFilePath = OpenLayerFile();
	CString strZipFilePath;
	strZipFilePath.Left(strFilePath.GetLength() - 4).Append(L".kmz");
	if (!strFilePath.IsEmpty())
	{
		BSTR shpFilePath = strFilePath.AllocSysString();
		strFilePath.Left(strFilePath.GetLength() - 4).Append(L".kml");
		BSTR kmlFilePath = strFilePath.AllocSysString();
		util->GdalVectorTranslate(shpFilePath, kmlFilePath, options, VARIANT_BOOL(false));
		SafeArrayDestroy(options);                            // destroy the array
	}
	// change to kmz file
	theApp.CompressFile(strZipFilePath, strZipFilePath);
}
#pragma endregion

void CTopoGraphicxGISView::OnFilePrint()
{
	    CFormView::OnFilePrint();
	    long width = m_pxMax - m_pxMin;
		IExtentsPtr bx = nullptr;
		bx.CreateInstance(__uuidof(_MapWinGIS::Extents));
		bx->SetBounds(m_pxMin, m_pyMin, 0.0, m_pxMax, m_pyMax, 0.0);
		m_SelExtents = bx;
			//below will be true if no selection has been made
		if (m_pxMin == 0.0 || m_pxMax == 0.0 || m_pyMax == 0.0 || m_pyMin == 0.0)
		{
			m_SelExtents = m_map.get_Extents();
			m_SelExtents->QueryInterface(IID_IExtents, (void**)&bx);
			if (bx == nullptr)
			{
				return;
			}

			m_pxMin = bx->GetxMin();
			m_pyMin = bx->GetyMin();
			m_pxMax = bx->GetxMax();
			m_pyMax = bx->GetyMax();
			width = bx->GetWidth();
			}
		//m_pDoc->ComputePageSize();
}
void CTopoGraphicxGISView::SetPageSize(CSize size)
{
	CClientDC dc(NULL);
	size.cx = MulDiv(size.cx, dc.GetDeviceCaps(LOGPIXELSX), 100);
	size.cy = MulDiv(size.cy, dc.GetDeviceCaps(LOGPIXELSY), 100);
	SetScrollSizes(MM_TEXT, size);
	GetDocument()->UpdateAllViews(NULL, NULL/*HINT_UPDATE_WINDOW*/, NULL);

}

void CTopoGraphicxGISView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	// TODO: Add your specialized code here and/or call the base class
	//GetDocument()->ComputePageSize();

	CFormView::OnBeginPrinting(pDC, pInfo);
}


void CTopoGraphicxGISView::OnEndPrintPreview(CDC* pDC, CPrintInfo* pInfo, POINT point, CPreviewView* pView)
{
	// TODO: Add your specialized code here and/or call the base class
	CFormView::OnEndPrintPreview(pDC, pInfo, point, pView);
}

void CTopoGraphicxGISView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo)
{
	CFormView::OnPrepareDC(pDC, pInfo);

	// If we are printing, set the mapmode and the window 
	// extent properly, then set viewport extent. Use the 
	// SetViewportOrg member function in the CDC class to 
	// move the viewport origin to the center of the view. 

	if (pDC->IsPrinting()) // Is the DC a printer DC.
	{
		CRect rect;
		GetClientRect(&rect);

		pDC->SetMapMode(MM_ISOTROPIC);
		CSize ptOldWinExt = pDC->SetWindowExt(1000, 1000);
		ASSERT(ptOldWinExt.cx != 0 && ptOldWinExt.cy != 0);
		CSize ptOldViewportExt = pDC->SetViewportExt(rect.Width(), -rect.Height());
		ASSERT(ptOldViewportExt.cx != 0 && ptOldViewportExt.cy != 0);
		CPoint ptOldOrigin = pDC->SetViewportOrg(rect.Width() / 2, rect.Height() / 2);
	}
}


void CTopoGraphicxGISView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo)
{
	// TODO: Add your specialized code here and/or call the base class

	CFormView::OnEndPrinting(pDC, pInfo);
}


BOOL CTopoGraphicxGISView::OnPreparePrinting(CPrintInfo* pInfo)
{

	// TODO:  call DoPreparePrinting to invoke the Print dialog box

	return CFormView::OnPreparePrinting(pInfo);
}


void CTopoGraphicxGISView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	// TODO: Add your specialized code here and/or call the base class
	if (pDC->IsPrinting()) // Is the DC a printer DC.
	{
		CRect rect;
		GetClientRect(&rect);
		bool success = m_map.SnapShotToDC(pDC->m_hDC, m_SelExtents, rect.Width()/* 100*/);
	}
	CFormView::OnPrint(pDC, pInfo);
}


void CTopoGraphicxGISView::OnDraw(CDC* /*pDC*/)
{
	// TODO: Add your specialized code here and/or call the base class
}


void CTopoGraphicxGISView::OnFilePrintPreview()
{


	CClientDC dc(this);
	bool success = m_map.SnapShotToDC(dc.m_hDC, m_SelExtents, m_pDoc->m_size.cx);

	CFormView::OnFilePrintPreview();
}


void CTopoGraphicxGISView::OnFilePrintSetup()
{
	m_pDoc->ComputePageSize();
	// TODO: Add your command handler code here
}



void CTopoGraphicxGISView::OnBtnImpfromcsv()
{
	IShapefilePtr sf;
	sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
	CString shpFilePath(_T(""));
repeat:
	CreateShapeFile cnsf;
	m_fldID.RemoveAll();
	int nFileInsert = -1, dotpoint = 0, ndots = 0, nNumbers = 0;
	cnsf.m_thisExt = _T(".csv");

	if (cnsf.DoModal() == IDOK)
	{
		//_lastPath = txtPath.Text;

		if (cnsf.m_strEditFilePath.IsEmpty())
		{
			AfxMessageBox(L"Enter layer name.");
			goto repeat;
			//return;
		}

		if (cnsf.m_nShapeType == ShpfileType::SHP_MULTIPATCH || cnsf.m_nShapeType == ShpfileType::SHP_NULLSHAPE)
		{
			AfxMessageBox(L"Unsupported shape type.");
			goto repeat;
			//return;
		}

		if (PathFileExists(cnsf.m_strEditFilePath))
		{
			if (AfxMessageBox(L"File with such name already exists; \nWill clone Existing File?", MB_YESNO) == IDYES)
			{
				do
				{
					wchar_t ch = '.';
					ndots = dotpoint = cnsf.m_strEditFilePath.ReverseFind(ch);
					ndots--;

					while (isdigit(cnsf.m_strEditFilePath[ndots]))
					{
						nNumbers++;
						ndots--;
					}

					if (isdigit(cnsf.m_strEditFilePath[dotpoint - 1]))
						nFileInsert = s2i(cnsf.m_strEditFilePath.Mid(dotpoint - nNumbers, nNumbers));
					CString oldss, ss; ss.Format(L"%d", ++nFileInsert);
					oldss = cnsf.m_strEditFilePath.Mid(dotpoint - nNumbers, nNumbers);
					//	cnsf.m_strEditFilePath.Insert(dotpoint, ss.GetString());
					cnsf.m_strEditFilePath.Replace(oldss.GetString(), ss.GetString());
					shpFilePath = cnsf.m_strEditFilePath;
				} while (PathFileExists(cnsf.m_strEditFilePath));
			}
			else
			{
				goto repeat;

			}
		}
	}
	CString csvPath;

	if (shpFilePath.Right(4).CompareNoCase(L".csv") == 0)
	{
		csvPath = shpFilePath;
		shpFilePath = shpFilePath.Left(shpFilePath.GetLength() - 3);
		shpFilePath.Append(_T("shp"));
		// read csvfile and convert to shapefile

	}

	sf->CreateNewWithShapeID(_bstr_t(shpFilePath), _MapWinGIS::ShpfileType(cnsf.m_nShapeType));
	sf->InteractiveEditing = VARIANT_TRUE;

	for (int fld = 0; fld < cnsf.m_FieldNames.GetCount(); fld++)
	{
		CString Field;
		CString FieldType;
		int Precision;
		int Width;
		m_FieldNames.Add((Field = cnsf.m_FieldNames[fld]));
		m_FieldTypes.Add((FieldType = cnsf.m_FieldTypes[fld]));
		m_Precision.Add((Precision = cnsf.m_Precision[fld]));
		m_FieldWidth.Add((Width = cnsf.m_FieldWidth[fld]));

		if (m_FieldTypes[fld].Compare(L"STRING_FIELD") == 0)
		{
			m_fldID.Add(sf->EditAddField(Field.AllocSysString(), _MapWinGIS::FieldType(STRING_FIELD), Precision, Width));

		}
		else if (m_FieldTypes[fld].Compare(L"INTEGER_FIELD") == 0)
		{
			m_fldID.Add(sf->EditAddField(Field.AllocSysString(), _MapWinGIS::FieldType(INTEGER_FIELD), Precision, Width));

		}
		else if (m_FieldTypes[fld].Compare(L"DOUBLE_FIELD") == 0)
		{
			m_fldID.Add(sf->EditAddField(Field.AllocSysString(), _MapWinGIS::FieldType(DOUBLE_FIELD), Precision, Width));
		}

	}

	// read csvfile and convert to shapefile sf
	CStringArray sArray;
	CCSVFile csvfile(csvPath, CCSVFile::modeRead);
	csvfile.ReadData(sArray); // header columns

	IShapePtr shp;
	shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
	VARIANT_BOOL shapeFlag = shp->Create(_MapWinGIS::ShpfileType(cnsf.m_nShapeType));
	long NumShapes = 0;
	switch (cnsf.m_nShapeType)
	{
	case _MapWinGIS::SHP_POINT:
	case _MapWinGIS::SHP_POINTM:
	case _MapWinGIS::SHP_POINTZ:
	{
		while (csvfile.ReadData(sArray))
		{
			IShapePtr shp;
			shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
			VARIANT_BOOL shapeFlag = shp->Create(_MapWinGIS::ShpfileType(cnsf.m_nShapeType));
			long NumShapes = 0;
			CString pID = sArray[0];
			double lat = (float)s2d(sArray[1]);
			double lon = (float)s2d(sArray[2]);
			//	CPoint Centre();
			IPointPtr pt; pt.CreateInstance(__uuidof(_MapWinGIS::Point));
			shp->AddPoint(lat, lon);
			sf->EditAddShape(shp);
			//sf->EditCellValue(0, ShapeIndex, pID);
			//sf->EditCellValue(1, ShapeIndex, lat);
			//sf->EditCellValue(2, ShapeIndex, lon);
		}

	}
	    break;
	case _MapWinGIS::SHP_POLYGON:
	case _MapWinGIS::SHP_POLYGONM:
	case _MapWinGIS::SHP_POLYGONZ:
	{
		while (csvfile.ReadData(sArray))
		{
			IShapePtr shp;
			shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
			VARIANT_BOOL shapeFlag = shp->Create(_MapWinGIS::ShpfileType::SHP_POINT);
			long NumShapes = 0;
			CString pID = sArray[0];
			double lat = (float)s2d(sArray[1]);
			double lon = (float)s2d(sArray[2]);
			//	CPoint Centre();
			IPointPtr pt; pt.CreateInstance(__uuidof(_MapWinGIS::Point));
			shp->AddPoint(lat, lon);
		}
			sf->EditAddShape(shp);
			//sf->EditCellValue(0, ShapeIndex, pID);
			//sf->EditCellValue(1, ShapeIndex, lat);
			//sf->EditCellValue(2, ShapeIndex, lon);

	}
	    break;
	case _MapWinGIS::SHP_POLYLINE:
	case _MapWinGIS::SHP_POLYLINEM:
	case _MapWinGIS::SHP_POLYLINEZ:
	{
		while (csvfile.ReadData(sArray))
		{
			IShapePtr shp;
			shp.CreateInstance(__uuidof(_MapWinGIS::Shape));
			VARIANT_BOOL shapeFlag = shp->Create(_MapWinGIS::ShpfileType::SHP_POINT);
			long NumShapes = 0;
			CString pID = sArray[0];
			double lat = (float)s2d(sArray[1]);
			double lon = (float)s2d(sArray[2]);
			//	CPoint Centre();
			IPointPtr pt; pt.CreateInstance(__uuidof(_MapWinGIS::Point));
			shp->AddPoint(lat, lon);
		}
		sf->EditAddShape(shp);
		//sf->EditCellValue(0, ShapeIndex, pID);
		//sf->EditCellValue(1, ShapeIndex, lat);
		//sf->EditCellValue(2, ShapeIndex, lon);

	}
	    break;
	case _MapWinGIS::SHP_MULTIPOINT:
	case _MapWinGIS::SHP_MULTIPOINTM:
	case _MapWinGIS::SHP_MULTIPOINTZ:
	{

	}
	    break;
	default:
		break;
	}

	_MapWinGIS::IExtentsPtr extents;
	extents.CreateInstance(__uuidof(_MapWinGIS::Extents));
	extents->SetBounds(cnsf.m_dXMin, cnsf.m_dYMin, 0.0, cnsf.m_dXMax, cnsf.m_dYMax, 0.0);
	//sf->Extents = extents;
	m_layerHandle = m_map.AddLayer(sf, true);

}



void CTopoGraphicxGISView::OnBtnPoint()
{
	OnBtnPlotpoint();
	// TODO: Add your command handler code here
}



void CTopoGraphicxGISView::OnBtnSelect()
{
	// TODO: Add your command handler code here
}


void CTopoGraphicxGISView::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
		/*
		0-15  Specifies the repeat count. The value is the number of times the keystroke is repeated as a result of the user holding down the key.

		16-23  Specifies the scan code. The value depends on the original equipment manufacturer (OEM)

		24 Specifies whether the key is an extended key, such as the right-hand ALT and CTRL keys that appear on an enhanced 101- or 102-key keyboard. The value is 1 if it is an extended key; otherwise, it is 0.

		25-28  Used internally by Windows.

		29  Specifies the context code. The value is 1 if the ALT key is held down while the key is pressed; otherwise, the value is 0.

		30 Specifies the previous key state. The value is 1 if the key is down before the message is sent, or it is 0 if the key is up.

		31 Specifies the transition state. The value is 1 if the key is being released, or it is 0 if the key is being pressed.

		*/
	union MYCHAR {	
		    UINT chs;
			struct {
			unsigned short rc : 16;    // 0..15  (16 bits) Specifies the repeat count. 
			unsigned short key : 8;    // 16..23  (1 bit) Specifies the scan code
			unsigned short ek : 1;    // 24  (1 bit) Specifies whether the key is an extended key
			unsigned short t3 : 4;    // 25..28  (4 bits), internally used by windows
			unsigned short cc : 1;    // 29  (1 bit) Specifies the context code
			unsigned short ks : 1;    // 30  (1 bit) Specifies the previous key state
			unsigned short ts : 1;    // 31  (1 bit) Specifies the transition state
			} myChar;
            };
	MYCHAR thisChar;
	thisChar.chs = nChar;
	switch (thisChar.myChar.key)
	{
	case VK_F11:
	case VK_BACK:
	case VK_DOWN:
	case VK_UP:
	case VK_F1:
		break;
	default:
		break;
	}
	CFormView::OnChar(nChar, nRepCnt, nFlags);

}


