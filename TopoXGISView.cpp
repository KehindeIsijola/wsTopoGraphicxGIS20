
// TopoGraphicxGISView.cpp : implementation of the CTopoGraphicxGISView class
//
#include "stdafx.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "TopoGraphicxGIS.h"
#endif

#include "MainFrm.h"
#include "DrawDoc.h"
#include "TopoXGISDoc.h"
#include "TopoXGISView.h"
#include "tpms\ShpBorder.h"
#include "ADDlg.h"
#include "tpms\tpms.h"
#include "tpms\geometry.h"
#include "tpms\point3d.h"
#include "tpms\utmzoning.h"
#include "UserDefines.h"
#include "MeasuringDialog.h"
#include "ProjectionControl.h"
#include "MyPropertySheet.h"
#include "LayerObject.h"
#include "tpms/DataObject.h"
#include "XYZCollector.h"
#include "MapObject.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif



#pragma warning(pop)
#pragma warning(push)
#pragma warning(disable : 4192) /* Ignore warnings for types that are duplicated in win32 header files */
#pragma warning(disable : 4146) /* Ignore warnings for use of minus on unsigned types */
#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */
extern CPointArray m_pointCollect;

//#pragma warning(pop)
		using namespace System;
		using namespace System::Collections;
		using namespace System::Collections::Generic;
		using namespace System::IO;
		using namespace System::Diagnostics;
        using namespace MapWinGIS;
		using namespace System;
		using namespace System::Runtime::InteropServices;
		using namespace std;

class CdommyCntrItem;
/*
#pragma region MapaData Defaults

CDMap* CMapObject::m_map = nullptr;
int CMapObject::m_epsgCode = 0;// map projection epsg code
CRect CMapObject::m_mapSelection = CRect(0, 0, 0, 0);// extent of map selection in screen coordinates
LPDISPATCH CMapObject::m_extents = nullptr;// full map extents

bool CMapData::SHOW::ShowBearing = true;
bool CMapData::SHOW::ShowLength = true;
bool CMapData::SHOW::ShowTotalLength = true;
int CMapData::ANGLE::AngleFormat = (int)tkAngleFormat::afDegrees;
int CMapData::ANGLE::BearingType = (int)tkBearingType::btAbsolute;
int CMapData::ANGLE::LengthUnits = (int)tkLengthDisplayMode::ldmMetric;
int CMapData::ANGLE::AreaUnits = (int)tkAreaDisplayMode::admMetric;
int CMapData::PRECISION::AnglePrecision = 1;
int CMapData::PRECISION::LengthPrecision =1;
int CMapData::PRECISION::AreaPrecision = 1;
bool CMapData::VISIBILITY::PointsVisible = true;
bool CMapData::VISIBILITY::PointLabelsVisible = true;
COLORREF CMapData::COLOR::FillColor = RGB(0, 0, 0);
COLORREF CMapData::COLOR::LineColor = RGB(0, 0, 0);
COLORREF CMapData::COLOR::FillTransparency = RGB(0, 0, 0);
int CMapData::STYLES::LineWidth = 1;
int CMapData::STYLES::LineStyle = 1;
#pragma endregion
*/
// CTopoXGISView

IMPLEMENT_DYNCREATE(CTopoXGISView, CWinFormsView)

BEGIN_MESSAGE_MAP(CTopoXGISView, CWinFormsView)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_COMMAND(ID_FILE_PRINT, &CTopoXGISView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	//ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CTopoXGISView::OnFilePrintPreview)
    ON_WM_LBUTTONDBLCLK()
	ON_WM_MOUSEMOVE()
	ON_WM_COPYDATA()
	ON_COMMAND(ID_TOOLS_CALCULATOR, &CTopoXGISView::OnToolCalculator)
	ON_COMMAND(ID_EXPORT_TOEXCELWORKSHOP, &CTopoXGISView::OnExportToexcelworkshop)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_TOEXCELWORKSHOP, &CTopoXGISView::OnUpdateExportToexcelworkshop)
	ON_COMMAND(ID_HELP_KEYBOARDMAP, &CTopoXGISView::OnHelpKeyboardmap)
	ON_WM_SIZE()
    ON_WM_CREATE()
	ON_WM_TIMER()
	ON_COMMAND(ID_ZOOM_PAN, &CTopoXGISView::OnZoomPan)
	ON_COMMAND(ID_ZOOM_OUT, &CTopoXGISView::OnZoomOut)
	ON_COMMAND(ID_ZOOM_IN, &CTopoXGISView::OnZoomIn)
	ON_COMMAND(ID_ZOOM_EXTENT, &CTopoXGISView::OnZoomExtent)
	ON_COMMAND(ID_ZOOM_SELECTED, &CTopoXGISView::OnZoomSelected)
	ON_COMMAND(ID_ZOOM_PREVIOUS, &CTopoXGISView::OnZoomPrevious)
	ON_COMMAND(ID_ZOOM_NEXT, &CTopoXGISView::OnZoomNext)
	ON_COMMAND(ID_ZOOM_LAYER, &CTopoXGISView::OnZoomLayer)
	ON_COMMAND(ID_ZOOM_SELECT, &CTopoXGISView::OnZoomSelect)
	ON_COMMAND(ID_ZOOM_TOPOINT, &CTopoXGISView::OnZoomTopoint)
	ON_COMMAND(ID_ZOOM_ARROW, &CTopoXGISView::OnZoomArrow)
	ON_COMMAND(ID_TOOLS_LOADPARCELDATA, &CTopoXGISView::OnToolsLoadparceldata)
	ON_COMMAND(ID_MAPOBJECT_ADDLAYER, &CTopoXGISView::OnMapobjectAddlayer)
	ON_COMMAND(ID_TOOLS_PROJECTION, &CTopoXGISView::OnToolsProjection)
    ON_COMMAND(ID_TOOLS_TILEPROVIDER, &CTopoXGISView::OnToolsTileprovider)
    ON_UPDATE_COMMAND_UI(ID_TOOLS_TILEPROVIDER, &CTopoXGISView::OnUpdateToolsTileprovider)
	ON_COMMAND(ID_PANEL_LEGEND, &CTopoXGISView::OnPanelLegend)
	ON_UPDATE_COMMAND_UI(ID_PANEL_LEGEND, &CTopoXGISView::OnUpdatePanelLegend)
	ON_COMMAND(ID_PANEL_MAPPREVIEW, &CTopoXGISView::OnPanelMappreview)
	ON_UPDATE_COMMAND_UI(ID_PANEL_MAPPREVIEW, &CTopoXGISView::OnUpdatePanelMappreview)
	ON_COMMAND(ID_PANEL_SCALEBAR, &CTopoXGISView::OnPanelScalebar)
	ON_UPDATE_COMMAND_UI(ID_PANEL_SCALEBAR, &CTopoXGISView::OnUpdatePanelScalebar)
	ON_COMMAND(ID_MEASURE_DISTANCE, &CTopoXGISView::OnMeasureDistance)
	ON_COMMAND(ID_MEASURE_AREA, &CTopoXGISView::OnMeasureArea)
    ON_COMMAND(ID_DRAW_LINE, &CTopoXGISView::OnDrawLine)
    ON_COMMAND(ID_DRAW_RECTANGLE, &CTopoXGISView::OnDrawRectangle)
    ON_COMMAND(ID_DRAW_CIRCLE, &CTopoXGISView::OnDrawCircle)
    ON_COMMAND(ID_DRAW_POLYLINE, &CTopoXGISView::OnDrawPolyline)
    ON_COMMAND(ID_DRAW_POINT, &CTopoXGISView::OnDrawPoint)
	ON_COMMAND(ID_MEASURING_UNDOPOINT, &CTopoXGISView::OnMeasuringUndopoint)
	ON_COMMAND(ID_MEAS_SHOWLENGTH, &CTopoXGISView::OnMeasShowlength)
	ON_UPDATE_COMMAND_UI(ID_MEAS_SHOWLENGTH, &CTopoXGISView::OnUpdateMeasShowlength)
	ON_COMMAND(ID_MEAS_SHOWBRG, &CTopoXGISView::OnMeasShowbrg)
	ON_UPDATE_COMMAND_UI(ID_MEAS_SHOWBRG, &CTopoXGISView::OnUpdateMeasShowbrg)
	ON_COMMAND(ID_UNIT_METRIC, &CTopoXGISView::OnUnitLength)
	ON_UPDATE_COMMAND_UI(ID_UNIT_METRIC, &CTopoXGISView::OnUpdateUnitLength)
	ON_COMMAND(ID_UNIT_AMERICAN, &CTopoXGISView::OnUnitLength)
	ON_UPDATE_COMMAND_UI(ID_UNIT_AMERICAN, &CTopoXGISView::OnUpdateUnitLength)
	ON_COMMAND(ID_ANGLEFORMAT_DEGREES, &CTopoXGISView::OnAngleformat)
	ON_UPDATE_COMMAND_UI(ID_ANGLEFORMAT_DEGREES, &CTopoXGISView::OnUpdateAngleformat)
	ON_COMMAND(ID_ANGLEFORMAT_MINUTES, &CTopoXGISView::OnAngleformat)
	ON_UPDATE_COMMAND_UI(ID_ANGLEFORMAT_MINUTES, &CTopoXGISView::OnUpdateAngleformat)
	ON_COMMAND(ID_ANGLEFORMAT_SECONDS, &CTopoXGISView::OnAngleformat)
	ON_UPDATE_COMMAND_UI(ID_ANGLEFORMAT_SECONDS, &CTopoXGISView::OnUpdateAngleformat)
	ON_COMMAND(ID_MEASURING_PERSISTENCE, &CTopoXGISView::OnMeasuringPersistence)
	ON_UPDATE_COMMAND_UI(ID_MEASURING_PERSISTENCE, &CTopoXGISView::OnUpdateMeasuringPersistence)
	ON_COMMAND(ID_MEASURING_SETTINGS, &CTopoXGISView::OnMeasuringSettings)
	ON_COMMAND(ID_ZOOM_NONE, &CTopoXGISView::OnZoomNone)
	ON_UPDATE_COMMAND_UI(ID_ZOOM_NONE, &CTopoXGISView::OnUpdateZoomNone)
	ON_MESSAGE(WM_USER_CHANGE_OBJECT_PROPERTIES, &CTopoXGISView::OnChangeObjectProps)
	ON_MESSAGE(WM_USER_TABLEPROCESS, &CTopoXGISView::OnTableProcess)
	ON_COMMAND(ID_MAPOBJECT_ADDSHAPE, &CTopoXGISView::OnMapobjectAddshape)
	ON_UPDATE_COMMAND_UI(ID_MAPOBJECT_ADDSHAPE, &CTopoXGISView::OnUpdateMapobjectAddshape)
	ON_COMMAND(ID_MAPOBJECT_REMSHAPE, &CTopoXGISView::OnMapobjectRemshape)
	ON_UPDATE_COMMAND_UI(ID_MAPOBJECT_REMSHAPE, &CTopoXGISView::OnUpdateMapobjectRemshape)
	ON_COMMAND(ID_MAPOBJECT_CREATENEW, &CTopoXGISView::OnMapobjectCreatenew)
	ON_UPDATE_COMMAND_UI(ID_MAPOBJECT_CREATENEW, &CTopoXGISView::OnUpdateMapobjectCreatenew)
	ON_COMMAND(ID_MAPOBJECT_INSERTSHAPE, &CTopoXGISView::OnMapobjectInsertshape)
	ON_UPDATE_COMMAND_UI(ID_MAPOBJECT_INSERTSHAPE, &CTopoXGISView::OnUpdateMapobjectInsertshape)
	ON_COMMAND(ID_CLEAR_ALL_LAYERS, &CTopoXGISView::OnClearAllLayers)
	ON_UPDATE_COMMAND_UI(ID_CLEAR_ALL_LAYERS, &CTopoXGISView::OnUpdateClearAllLayers)
	ON_UPDATE_COMMAND_UI(ID_TOOLS_PROJECTION, &CTopoXGISView::OnUpdateToolsProjection)
	ON_COMMAND(ID_PRINTMAP, &CTopoXGISView::OnPrintmap)
	ON_COMMAND(ID_COLLECTPOINTXYZ, &CTopoXGISView::OnCollectpointxyz)
	ON_UPDATE_COMMAND_UI(ID_COLLECTPOINTXYZ, &CTopoXGISView::OnUpdateCollectpointxyz)
	ON_COMMAND(ID_BTN_LISTXYZ, &CTopoXGISView::OnBtnListxyz)
	ON_UPDATE_COMMAND_UI(ID_BTN_LISTXYZ, &CTopoXGISView::OnUpdateBtnListxyz)
	ON_COMMAND(ID_BTN_POINTLIST_MODE, &CTopoXGISView::OnBtnPointlistMode)
	ON_COMMAND(ID_BTN_COORDINATES, &CTopoXGISView::OnBtnCoordinates)
	ON_COMMAND(ID_PROJECTION_SETPARAMETERS, &CTopoXGISView::OnProjectionSetparameters)
END_MESSAGE_MAP()

// CTopoXGISView construction/destruction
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
CTopoXGISView::CTopoXGISView() : CWinFormsView(myMapper::MapControl::typeid) 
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
{
	 m_GeometryType = safe_cast<CMapData::ShpfileType>(0);
	 m_SelExtents = nullptr;
}

CTopoXGISView::~CTopoXGISView()
{
}

int CTopoXGISView::OnCreate(LPCREATESTRUCT lpCreateStruct)
    {
    if (CWinFormsView::OnCreate(lpCreateStruct) == -1)
        return -1;


    return 0;
    }

void CTopoXGISView::DoDataExchange(CDataExchange* pDX)
{
    CWinFormsView::DoDataExchange(pDX);
 //   DDX_Control(pDX, IDC_MAP_CTRL, m_map);
}

void CTopoXGISView::OnInitialUpdate()
{
	CWinFormsView::OnInitialUpdate();
	m_pApp = (CTopoGraphicxGISApp*)AfxGetApp();	
	m_pDoc = (CTopoXGISDoc*)GetDocument();
	
	m_pWnd = (CMainFrame*)AfxGetMainWnd();
    m_pWnd->m_DWHandle = this->m_hWnd;
	m_pointCollect.SetSize(0);
	CMapObject::m_map = &m_map;
//	EmbedTopoGraphicxGIS(this->m_hWnd);
#pragma region measuringSettings
//	CLSID clsid;
//	LPDISPATCH pdisp = NULL;
//	HRESULT hr = CLSIDFromProgID(L"MapWinGIS.Measuring.1", &clsid);
//	hr = CoCreateInstance(clsid, NULL, CLSCTX_SERVER, IID_IUnknown, (void**)&pdisp)
//	IMeasuringPtr m_Measuring;
//	m_Measuring.CreateInstance(__uuidof(Measuring));
//	m_Measuring = m_map.GetMeasuring();
#pragma endregion
}
void CTopoXGISView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	ClientToScreen(&point);
	OnContextMenu(this, point);
	CWinFormsView::OnLButtonDblClk(nFlags, point);
}

void CTopoXGISView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
//	AfxMessageBox("Here");
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CTopoXGISView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
//	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_MEASURING, point.x, point.y, this, TRUE);
#endif
}


// CTopoGraphicxGISView diagnostics

#ifdef _DEBUG
void CTopoXGISView::AssertValid() const
{
	CView::AssertValid();
}

void CTopoXGISView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CTopoXGISDoc* CTopoXGISView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTopoXGISDoc)));
	return (CTopoXGISDoc*)m_pDocument;
}
#endif //_DEBUG


// CTopoGraphicxGISView message handlers
void CTopoXGISView::OnFileOpen()
{
}
BOOL CTopoXGISView::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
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
	        else if (pWnd->m_hWnd == m_pWnd->m_DbHandle ||
			         pWnd->m_hWnd == m_pWnd->m_DWHandle)
		        {
			        if(ndataType == 0)// point
			        {
				        unsigned long colour = RGB(0,0,0);
				        OnDrawing(userData, nDrawType, nPoints, 1,colour, false);	// 
			        }
			        else if(ndataType == 1 )// line
			        {
				        unsigned long colour = RGB(0,0,0);
				        OnDrawingToMapD(userData, nDrawType, nPoints, 1,colour, false);	// 
			        }
			        else if(ndataType == 2 )// drawdirect
			        {
				        unsigned long colour = RGB(0,0,0);
				        OnDrawingToMap(userData, nDrawType, nPoints, 1,colour, false);	// 
			        }


		        }
	        else if(pWnd->m_hWnd ==  m_pWnd->m_leHandle)// from level
		        {
			        ;
		        }
         }
	return TRUE;

}

void  CTopoXGISView::OnDrawingToMap(CPoint3d* p3d, int PlotType, int nPoints, long pw, unsigned long colour,bool fill)
{

  	CLayerProperty* tLayer = new CLayerProperty;
	bool m_BorderRectangle = true;
	double  rGap = 14.0, lGap=24.0, tGap = 24.0, bGap=14.0;
	double  xMin, yMin, xMax, yMax;
	double x1, y1, x2, y2;
	CString ss = _T("");
	CString st = _T("");
	xMin = p3d[0].xx;
	yMin = p3d[0].yy;
	xMax = p3d[0].xx;
	yMax = p3d[0].yy;

	try
	{

		int rs = 0;
		while( rs < nPoints - 1)
			{
				{
				xMin = __min(xMin, p3d[rs].xx);
				yMin = __min(yMin, p3d[rs].yy);
				xMax = __max(xMax, p3d[rs].xx);
				yMax = __max(yMax, p3d[rs].yy);

				x1 = p3d[rs].xx;
				y1 = p3d[rs].yy;
				x2 = p3d[rs+1].xx;
				y2 = p3d[rs+1].yy;
                m_map.DrawLine(x1, y1, x2, y2, 0, (long)tkMapColor::Black);
				}
				rs++;
			}	

			if(m_BorderRectangle)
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

				mapBorder(m_map, xMin-lGap, yMin-bGap, xMax+rGap, yMax+tGap, (long)tkMapColor::Black);
				mapGridLines(m_map, xMin, yMin, xMax, yMax, (long)tkMapColor::Black);
			}
		}
		finally
		{
			;
		}

	switch (PlotType)
	{
	case 0:// points
		break;
	case 1:// lines
		break;
	case 2: // polygons
		{
			if(layerHandle >= 0)
			{
  				CLayerProperty* tLayer = new CLayerProperty;
				tLayer->m_LayerHandle=layerHandle;
				tLayer->m_LayerVisibility=true;
				tLayer->m_EditLock=false;
				tLayer->m_PrintLock=false;
				CString s0 = i2s(layerHandle);
				tLayer->m_LayerPath=m_strFilePath;
				int lastindex = m_strFilePath.ReverseFind('\\');
				CString s2 = m_strFilePath.Right(m_strFilePath.GetLength() - lastindex-1); 
				USES_CONVERSION;
				CString s = _T("0")+s0+_T(":") + s2;
				tLayer->m_LayerName= s2;
//				m_pDoc->m_Layers.Add(tLayer);
				m_map.AddLayerFromFilename(A2W(m_strFilePath), MapWinGIS::tkFileOpenStrategy::fosAutoDetect, true);
				m_pDoc->SetModifiedFlag();

		//		m_pWnd->m_wndLayerView.FillLegendView(&m_map, m_Layers);
			}
		}
		break;
		default:
		break;
	}
}
void CTopoXGISView::CreatePolyShapefile(String^ docpath, ArrayList^ pointID,  ArrayList^ bp, List<double>^ x, List<double>^ y)
        {
	 m_GeometryType = (CMapData::ShpfileType) CreatePlotsShapeFile(docpath, pointID, bp, x, y);

	 m_GeometryType = (CMapData::ShpfileType) CreatePointIDShapeFile(docpath, pointID, bp, x, y);

	 m_GeometryType = (CMapData::ShpfileType)  CreateAreaShapeFile(docpath, pointID, bp, x, y);

	 m_GeometryType = (CMapData::ShpfileType)  CreateDetailsShapeFile(docpath, pointID, bp, x, y);

/*
        IShapefilePtr sf;
		sf.CreateInstance(__uuidof(Shapefile));
        ILabelsPtr pLabels;
		pLabels.CreateInstance(__uuidof(Labels));

        IShapefilePtr PlotsShapeFile;
		PlotsShapeFile.CreateInstance(__uuidof(Shapefile));
        ILabelsPtr pPlotLabels;
		pPlotLabels.CreateInstance(__uuidof(Labels));

        IShapefilePtr PointIDShapeFile;
		PointIDShapeFile.CreateInstance(__uuidof(Shapefile));
        ILabelsPtr pPointIDLabels;
		pPointIDLabels.CreateInstance(__uuidof(Labels));
        
        IShapefilePtr AreaShapeFile;
		AreaShapeFile.CreateInstance(__uuidof(Shapefile));
        ILabelsPtr pAreaLabels;
		pAreaLabels.CreateInstance(__uuidof(Labels));

        IShapefilePtr DetailsShapeFile;
		DetailsShapeFile.CreateInstance(__uuidof(Shapefile));
		ILabelsPtr pDetailsLabels;
		pDetailsLabels.CreateInstance(__uuidof(Labels));
		
		IPointPtr pPoint;
		pPoint.CreateInstance(__uuidof(MapWinGIS::Point));

        int blockIDp=0;
            int plotIDp=0;
            int plotOwnerp=0;
            int fldAreap=0;

            CString shapefileStub = System::IO::Path::GetFileNameWithoutExtension(docpath);
            CString CombinedLayerFile = "";
            CString PlotLayerFile = "";
            CString PointIDLayerFile = "";
            CString AreaLayerFile = "";
            CString DetailsLayerFile = "";
            VARIANT vBlock;
            VARIANT_BOOL createFlag = true;
            VARIANT_BOOL cellFlag = true;
            VARIANT_BOOL vFlag = true;
            VARIANT_BOOL doptionsFlag = true;
            VARIANT_BOOL shapeFlag = true;
#pragma region DrawingOptions
            IShapeDrawingOptionsPtr pDrawingOptions;
            pDrawingOptions.CreateInstance(__uuidof(ShapeDrawingOptions));
            pDrawingOptions->put_DynamicVisibility(doptionsFlag);
            pDrawingOptions->put_FrameType(tkLabelFrameType::lfRectangle);
#pragma endregion

             bool bDetails = false;
             bool bPutPlotOnSeparateLayer = true;
             bool bPutPointIDOnSeparateLayer = true;
             bool bPutAreaOnSeparateLayer = true;
             bool bPutDetailsOnSeparateLayer = true;
             
			 USES_CONVERSION;
             CombinedLayerFile = shapefileStub + "Layer";
             HRESULT result = sf->CreateNew(A2W(CombinedLayerFile), ShpfileType::SHP_POLYLINE, &createFlag);

             sf->get_Labels(&pLabels);
             pLabels->put_AvoidCollisions(true);
             sf->put_DefaultDrawingOptions(pDrawingOptions);
             pLabels->put_Alignment(tkLabelAlignment::laCenterLeft);
             pLabels->put_AutoOffset(true);
             pLabels->put_FrameVisible(false);
             pLabels->put_RemoveDuplicates(true);

             long blockID = 0;
             long plotID = 1;
             long plotOwner = 2;
             long fldArea = 3;
             sf->EditAddField(_bstr_t("BlockNo"), FieldType::STRING_FIELD, 12, 12, &blockID);
             sf->EditAddField(_bstr_t("PlotNo"), FieldType::STRING_FIELD, 12, 12, &plotID);
             sf->EditAddField(_bstr_t("PlotOwner"), FieldType::STRING_FIELD, 42, 42, &plotOwner);
             sf->EditAddField(_bstr_t("Area"), FieldType::DOUBLE_FIELD, 22, 22, &fldArea);
             
             if (bPutPlotOnSeparateLayer)
             {

                 //  MessageBox.Show("Creating to Plot Shapefile");
                 PlotLayerFile = shapefileStub + "PlotLayer";
                 result = PlotsShapeFile->CreateNew(A2W(PlotLayerFile), ShpfileType::SHP_POLYLINE, &createFlag);
                 PlotsShapeFile->get_Labels(&pPlotLabels);
                 pPlotLabels->put_AvoidCollisions(true);
                 PlotsShapeFile->put_DefaultDrawingOptions(pDrawingOptions);
                 blockIDp = PlotsShapeFile->EditAddField(_bstr_t("BlockNo"), FieldType::STRING_FIELD, 12, 12, &blockID);
                 plotIDp = PlotsShapeFile->EditAddField(_bstr_t("PlotNo"), FieldType::STRING_FIELD, 12, 12, &plotID);
                 plotOwnerp = PlotsShapeFile->EditAddField(_bstr_t("PlotOwner"), FieldType::STRING_FIELD, 42, 42, &plotOwner);
                 fldAreap = PlotsShapeFile->EditAddField(_bstr_t("Area"), FieldType::DOUBLE_FIELD, 22, 22, &fldArea);

             }
             else
             {
                 PlotsShapeFile = sf;
             }

            if (bPutPointIDOnSeparateLayer)
            {

                //  MessageBox.Show("Creating to PointID Shapefile");
                PointIDShapeFile->get_Labels(&pPointIDLabels);
                PointIDLayerFile = shapefileStub + "PointIDLayer";
                result = PointIDShapeFile->CreateNew(A2W(PointIDLayerFile), ShpfileType::SHP_POLYLINE, &createFlag);
                pPointIDLabels->put_AvoidCollisions(true);
                pPointIDLabels->put_Alignment(tkLabelAlignment::laCenterLeft);
                pPointIDLabels->put_AutoOffset(true);
                pPointIDLabels->put_FrameVisible(false);
                pPointIDLabels->put_RemoveDuplicates(true);
                PointIDShapeFile->put_DefaultDrawingOptions(pDrawingOptions);
            }
            else
            {
                PointIDShapeFile = sf;
            }
            if (bPutAreaOnSeparateLayer)// as label
            {

                //  MessageBox.Show("Creating to Area Shapefile");
                AreaLayerFile = shapefileStub + "AreaLayer";
                AreaShapeFile->get_Labels(&pAreaLabels);
                result = AreaShapeFile->CreateNew(A2W(AreaLayerFile), ShpfileType::SHP_POLYLINE, &createFlag);
                pAreaLabels->put_AvoidCollisions(true);
                pAreaLabels->put_Alignment(tkLabelAlignment::laCenterLeft);
                pAreaLabels->put_AutoOffset(true);
                pAreaLabels->put_FrameVisible(false);
                pAreaLabels->put_RemoveDuplicates(false);
                AreaShapeFile->put_DefaultDrawingOptions(pDrawingOptions);
            }
            else
            {
                AreaShapeFile = sf;
            }
            if (bPutDetailsOnSeparateLayer)
            {
             //     MessageBox.Show("Creating to Details Shapefile");

                DetailsLayerFile = shapefileStub + "DetailsLayer";
                result = DetailsShapeFile->CreateNew(A2W(DetailsLayerFile), ShpfileType::SHP_POLYLINE, &createFlag);
                DetailsShapeFile->put_DefaultDrawingOptions(pDrawingOptions);
            }
            else
            {
                DetailsShapeFile = sf;
            }


 //           if (!result)
 //           {
 //               MessageBox.Show(sf.get_ErrorMsg(sf.LastErrorCode));
 //               return null;
  //          }
  //          else
       //     {

                int nPoints = 0, nStart = 0, nEnd = 0;
                bool bnewShape = false;
                long shpIndex = 0;
                long dtlIndex = 0;
                long NumShapes;
                CString Block = "", Plot = "", Area = "";
                int ArealRotation = 0, rotation = 45;
                double dis = 0.0, distance = 0.0;
                IShapePtr shp;
                shp.CreateInstance(__uuidof(Shape));
                shp->Create(ShpfileType::SHP_POLYLINE, &shapeFlag);
                for (int i = 0; i < x->Count; i++)
                {

                   IPointPtr pnt;
                    pnt.CreateInstance(__uuidof(MapWinGIS::Point));
                    VARIANT_BOOL sflag = true;

                    pnt->put_x(x[i]);
                    pnt->put_y(y[i]);
                    long index;
                    shp->get_numPoints(&index);
                    shp->InsertPoint(pnt, &index, &sflag);
                    if (nPoints > 0)
                    {
                        bnewShape = pointID[nStart]->Equals(pointID[nEnd]);
                    }
                    nPoints++; nEnd++;

                    if (i > 0)
                    {
                        ;
                        CGeometry geom;
                        CDms dms(geom.BearingFromXY(x[i - 1], y[i - 1], x[i], y[i]));
                        rotation = dms.degree + 45;
                        if ((dis = geom.DistanceFromXY(x[i - 1], y[i - 1], x[i], y[i])) > distance)
                        {
                            distance = dis;
                            ArealRotation = dms.degree;
                        }
                    }
                    
                    CString tmp = pointID[i]->ToString();
                    pPointIDLabels->AddLabel( tmp.AllocSysString(), x[i], y[i], rotation, 1);
                    String^ s = gcnew String(bp[i]->ToString());
                    if (s->Contains("Block"))
                        Block = s;
                    else if (s->Contains("Plot"))
                        Plot = s;
                    else if (s->Contains("Area"))
                        Area = s;
                    else if (s->Contains("Details"))
                        bDetails = true;


                    if (bnewShape)
                    {
                        if (bDetails)
                        {// only to plot hatched shape
                        DetailsShapeFile->EditInsertShape(shp, &dtlIndex, &createFlag);
                            DetailsShapeFile->get_NumShapes(&NumShapes);
                            bDetails = false;
                        }
                        else
                        {
                          //  MessageBox.Show("Adding to Plot Shapefile");
                            cellFlag = true;
                            PlotsShapeFile->EditInsertShape(shp, &shpIndex, &cellFlag);
                            double area;
                            shp->get_Area(&area);
                            BSTR bstr = Block.AllocSysString();
                            vBlock.pbstrVal = &bstr;
                            PlotsShapeFile->EditCellValue(blockIDp, shpIndex, vBlock, &cellFlag);
                            PlotsShapeFile->EditCellValue(plotIDp, shpIndex, s2v(Plot), &cellFlag);
                            CString tmp = shpIndex.ToString();
                            PlotsShapeFile->EditCellValue(plotOwnerp, shpIndex, s2v(tmp), &cellFlag);
                            PlotsShapeFile->EditCellValue(fldAreap, shpIndex, s2v(Area), &cellFlag);
						//	CPoint Centre();
							MapWinGIS::IPoint** Center;
							shp->get_Center(Center); 
							IPoint* pt = *Center; 
                            double xx; pt->get_x(&xx); 
							double yy; pt->get_y(&yy);
                            pAreaLabels->AddLabel(A2W(Area), xx, yy, ArealRotation, 2);
                            PlotsShapeFile->get_NumShapes(&NumShapes);
                            shpIndex = NumShapes+1;
                        }
                        bnewShape = false;
                        shp->Create(ShpfileType::SHP_POLYLINE, &createFlag);
                        nStart = i + 1; nEnd = i + 1; nPoints = 0;
                    }
                }


                long layerHandle;
                layerHandle = m_map.AddLayer(PlotsShapeFile,true);
                layerHandle = m_map.AddLayer(PointIDShapeFile, true);
                layerHandle = m_map.AddLayer(AreaShapeFile, true);
                long nIDShapes; DetailsShapeFile->get_NumShapes(&nIDShapes);
                if(nIDShapes > 0)
                    layerHandle = m_map.AddLayer(DetailsShapeFile ,true);
                
                m_map.Redraw();

                return layerHandle;
				*/
        }

int CTopoXGISView::CreateGerericShapefile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y)
{
	IShapefilePtr sf;
	sf.CreateInstance(__uuidof(Shapefile));
	ILabelsPtr pLabels;
	pLabels.CreateInstance(__uuidof(Labels));

	CString shapefileStub = System::IO::Path::GetFileNameWithoutExtension(docpath);
	CString CombinedLayerFile = "";

//	VARIANT vBlock;
	VARIANT_BOOL createFlag = true;
	VARIANT_BOOL cellFlag = true;
	VARIANT_BOOL vFlag = true;
	VARIANT_BOOL doptionsFlag = true;
	VARIANT_BOOL shapeFlag = true;

#pragma region DrawingOptions
	IShapeDrawingOptionsPtr pDrawingOptions;
	pDrawingOptions.CreateInstance(__uuidof(ShapeDrawingOptions));
	pDrawingOptions->put_DynamicVisibility(doptionsFlag);
	pDrawingOptions->put_FrameType(tkLabelFrameType::lfRectangle);
#pragma endregion

	USES_CONVERSION;
	CombinedLayerFile = shapefileStub + "Layer";
	HRESULT result = sf->CreateNew(A2W(CombinedLayerFile), ShpfileType::SHP_POLYLINE, &createFlag);

	sf->get_Labels(&pLabels);
	pLabels->put_AvoidCollisions(true);
	sf->put_DefaultDrawingOptions(pDrawingOptions);
	pLabels->put_Alignment(tkLabelAlignment::laCenterLeft);
	pLabels->put_AutoOffset(true);
	pLabels->put_FrameVisible(false);
	pLabels->put_RemoveDuplicates(true);

	long blockID = 0;
	long plotID = 1;
	long plotOwner = 2;
	long fldArea = 3;
	sf->EditAddField(_bstr_t("BlockNo"), FieldType::STRING_FIELD, 12, 12, &blockID);
	sf->EditAddField(_bstr_t("PlotNo"), FieldType::STRING_FIELD, 12, 12, &plotID);
	sf->EditAddField(_bstr_t("PlotOwner"), FieldType::STRING_FIELD, 42, 42, &plotOwner);
	sf->EditAddField(_bstr_t("Area"), FieldType::DOUBLE_FIELD, 22, 22, &fldArea);

	int nPoints = 0, nStart = 0, nEnd = 0;
	bool bnewShape = false;
	long shpIndex = 0;
	long dtlIndex = 0;
//	long NumShapes;
	CString Block = "", Plot = "", Area = "";
	int ArealRotation = 0, rotation = 45;
	double dis = 0.0, distance = 0.0;
	IShapePtr shp;
	shp.CreateInstance(__uuidof(Shape));
	shp->Create(ShpfileType::SHP_POLYLINE, &shapeFlag);
	for (int i = 0; i < x->Count; i++)
	{

		IPointPtr pnt;
		pnt.CreateInstance(__uuidof(MapWinGIS::Point));
		VARIANT_BOOL sflag = true;

		pnt->put_x(x[i]);
		pnt->put_y(y[i]);
		long index;
		shp->get_numPoints(&index);
		shp->InsertPoint(pnt, &index, &sflag);
		if (nPoints > 0)
		{
			bnewShape = pointID[nStart]->Equals(pointID[nEnd]);
		}
		nPoints++; nEnd++;


	}
	long layerHandle = m_map.AddLayer(sf, true);

	m_map.Redraw();

	return (int)ShpfileType::SHP_POLYLINE;

}

int CTopoXGISView::CreatePlotsShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y)
{
	IShapefilePtr PlotsShapeFile;
	PlotsShapeFile.CreateInstance(__uuidof(Shapefile));
	ILabelsPtr pPlotLabels;
	pPlotLabels.CreateInstance(__uuidof(Labels));

	CString shapefileStub = System::IO::Path::GetFileNameWithoutExtension(docpath);
	CString PlotLayerFile = "";

	int blockIDp = 0;
	int plotIDp = 0;
	int plotOwnerp = 0;
	int fldAreap = 0;

	VARIANT vBlock;
	VARIANT_BOOL createFlag = true;
	VARIANT_BOOL cellFlag = true;
	VARIANT_BOOL vFlag = true;
	VARIANT_BOOL doptionsFlag = true;
	VARIANT_BOOL shapeFlag = true;

#pragma region DrawingOptions
	IShapeDrawingOptionsPtr pDrawingOptions;
	pDrawingOptions.CreateInstance(__uuidof(ShapeDrawingOptions));
	pDrawingOptions->put_DynamicVisibility(doptionsFlag);
	pDrawingOptions->put_FrameType(tkLabelFrameType::lfRectangle);
#pragma endregion

	USES_CONVERSION;
	PlotLayerFile = shapefileStub + "Layer";
	HRESULT result = PlotsShapeFile->CreateNew(A2W(PlotLayerFile), ShpfileType::SHP_POLYLINE, &createFlag);
	PlotsShapeFile->put_Key(A2W(PlotLayerFile));
	PlotsShapeFile->get_Labels(&pPlotLabels);
	pPlotLabels->put_AvoidCollisions(true);
	PlotsShapeFile->put_DefaultDrawingOptions(pDrawingOptions);
	pPlotLabels->put_Alignment(tkLabelAlignment::laCenterLeft);
	pPlotLabels->put_AutoOffset(true);
	pPlotLabels->put_FrameVisible(false);
	pPlotLabels->put_RemoveDuplicates(true);

	long blockID = 0;
	long plotID = 1;
	long plotOwner = 2;
	long fldArea = 3;
	PlotsShapeFile->EditAddField(_bstr_t("BlockNo"), FieldType::STRING_FIELD, 12, 12, &blockID);
	PlotsShapeFile->EditAddField(_bstr_t("PlotNo"), FieldType::STRING_FIELD, 12, 12, &plotID);
	PlotsShapeFile->EditAddField(_bstr_t("PlotOwner"), FieldType::STRING_FIELD, 42, 42, &plotOwner);
	PlotsShapeFile->EditAddField(_bstr_t("Area"), FieldType::DOUBLE_FIELD, 22, 22, &fldArea);
	int nPoints = 0, nStart = 0, nEnd = 0;
	bool bnewShape = false;
	long shpIndex = 0;
	long dtlIndex = 0;
	long NumShapes;
	CString Block = "", Plot = "", Area = "";
	int ArealRotation = 0, rotation = 45;
	double dis = 0.0, distance = 0.0;
	IShapePtr shp;
	shp.CreateInstance(__uuidof(Shape));
	shp->Create(ShpfileType::SHP_POLYGON, &shapeFlag);
	for (int i = 0; i < x->Count; i++)
	{

		IPointPtr pnt;
		pnt.CreateInstance(__uuidof(MapWinGIS::Point));
		VARIANT_BOOL sflag = true;

		pnt->put_x(x[i]);
		pnt->put_y(y[i]);
		long index;
		shp->get_numPoints(&index);
		shp->InsertPoint(pnt, &index, &sflag);
		if (nPoints > 0)
		{
			bnewShape = pointID[nStart]->Equals(pointID[nEnd]);
		}
		nPoints++; nEnd++;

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

		String^ s = gcnew String(bp[i]->ToString());
		if (s->Contains("Block"))
			Block = s;
		else if (s->Contains("Plot"))
			Plot = s;


		if (bnewShape)
		{
			{
				//  MessageBox.Show("Adding to Plot Shapefile");
				cellFlag = true;
				PlotsShapeFile->EditInsertShape(shp, &shpIndex, &cellFlag);
				double area;
				shp->get_Area(&area);
				BSTR bstr = Block.AllocSysString();
				vBlock.pbstrVal = &bstr;
				PlotsShapeFile->EditCellValue(blockIDp, shpIndex, vBlock, &cellFlag);
				PlotsShapeFile->EditCellValue(plotIDp, shpIndex, s2v(Plot), &cellFlag);
				CString tmp = shpIndex.ToString();
				PlotsShapeFile->EditCellValue(plotOwnerp, shpIndex, s2v(tmp), &cellFlag);
				PlotsShapeFile->EditCellValue(fldAreap, shpIndex, s2v(Area), &cellFlag);
				//	CPoint Centre();
				MapWinGIS::IPoint** Center = nullptr;
				shp->get_Center(Center);
				IPoint* pt = *Center;
				double xx; pt->get_x(&xx);
				double yy; pt->get_y(&yy);
				PlotsShapeFile->get_NumShapes(&NumShapes);
				shpIndex = NumShapes + 1;
			}
			bnewShape = false;
			shp->Create(ShpfileType::SHP_POLYGON, &createFlag);
			nStart = i + 1; nEnd = i + 1; nPoints = 0;
		}
	}
	long layerHandle = m_map.AddLayer(PlotsShapeFile, true);
	 
	return (int)ShpfileType::SHP_POLYGON;
}


int CTopoXGISView::CreatePointIDShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y)
{
	IShapefilePtr PointIDShapeFile;
	PointIDShapeFile.CreateInstance(__uuidof(Shapefile));
	ILabelsPtr pPointIDLabels;
	pPointIDLabels.CreateInstance(__uuidof(Labels));

	CString shapefileStub = System::IO::Path::GetFileNameWithoutExtension(docpath);
	CString PointIDLayerFile = "";
	IPointPtr pPoint;
	pPoint.CreateInstance(__uuidof(MapWinGIS::Point));

//	VARIANT vBlock;
	VARIANT_BOOL createFlag = true;
	VARIANT_BOOL cellFlag = true;
	VARIANT_BOOL vFlag = true;
	VARIANT_BOOL doptionsFlag = true;
	VARIANT_BOOL shapeFlag = true;

#pragma region DrawingOptions
	IShapeDrawingOptionsPtr pDrawingOptions;
	pDrawingOptions.CreateInstance(__uuidof(ShapeDrawingOptions));
	pDrawingOptions->put_DynamicVisibility(doptionsFlag);
	pDrawingOptions->put_FrameType(tkLabelFrameType::lfRectangle);
#pragma endregion

	USES_CONVERSION;
	PointIDShapeFile->get_Labels(&pPointIDLabels);
	PointIDLayerFile = shapefileStub + "PointIDLayer";
	HRESULT result = PointIDShapeFile->CreateNew(A2W(PointIDLayerFile), ShpfileType::SHP_POLYLINE, &createFlag);
	pPointIDLabels->put_AvoidCollisions(true);
	pPointIDLabels->put_Alignment(tkLabelAlignment::laCenterLeft);
	pPointIDLabels->put_AutoOffset(true);
	pPointIDLabels->put_FrameVisible(false);
	pPointIDLabels->put_RemoveDuplicates(true);
	PointIDShapeFile->put_DefaultDrawingOptions(pDrawingOptions);
	int nPoints = 0, nStart = 0, nEnd = 0;
	bool bnewShape = false;
	long shpIndex = 0;
	long NumShapes = 0;
	int ArealRotation = 0, rotation = 45;
	double dis = 0.0, distance = 0.0;
	IShapePtr shp;
	shp.CreateInstance(__uuidof(Shape));
	shp->Create(ShpfileType::SHP_POLYLINE, &shapeFlag);
	for (int i = 0; i < x->Count; i++)
	{

		IPointPtr pnt;
		pnt.CreateInstance(__uuidof(MapWinGIS::Point));
		VARIANT_BOOL sflag = true;

		pnt->put_x(x[i]);
		pnt->put_y(y[i]);
		long index;
		shp->get_numPoints(&index);
		shp->InsertPoint(pnt, &index, &sflag);
		if (nPoints > 0)
		{
			bnewShape = pointID[nStart]->Equals(pointID[nEnd]);
		}
		nPoints++; nEnd++;
		CString tmp = pointID[i]->ToString();
		pPointIDLabels->AddLabel(tmp.AllocSysString(), x[i], y[i], rotation, 1);
		if (bnewShape)
		{
			{
				//  MessageBox.Show("Adding to Plot Shapefile");
				cellFlag = true;
				PointIDShapeFile->EditInsertShape(shp, &shpIndex, &cellFlag);
				shpIndex = NumShapes + 1;
			}
	//	}
	//	if (bnewShape)
	//	{
			bnewShape = false;
			shp.CreateInstance(__uuidof(Shape));
			shp->Create(ShpfileType::SHP_POLYLINE, &createFlag);
			nStart = i + 1; nEnd = i + 1; nPoints = 0;
		}
	}
	long layerHandle = m_map.AddLayer(PointIDShapeFile, true);
	return (int)ShpfileType::SHP_POLYLINE;
}


int CTopoXGISView::CreateAreaShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y)
{
	IShapefilePtr AreaShapeFile;
	AreaShapeFile.CreateInstance(__uuidof(Shapefile));
	ILabelsPtr pAreaLabels;
	pAreaLabels.CreateInstance(__uuidof(Labels));
   
	CString shapefileStub = System::IO::Path::GetFileNameWithoutExtension(docpath);
	CString AreaLayerFile = "";

//	VARIANT vBlock;
	VARIANT_BOOL createFlag = true;
	VARIANT_BOOL cellFlag = true;
	VARIANT_BOOL vFlag = true;
	VARIANT_BOOL doptionsFlag = true;
	VARIANT_BOOL shapeFlag = true;

#pragma region DrawingOptions
	IShapeDrawingOptionsPtr pDrawingOptions;
	pDrawingOptions.CreateInstance(__uuidof(ShapeDrawingOptions));
	pDrawingOptions->put_DynamicVisibility(doptionsFlag);
	pDrawingOptions->put_FrameType(tkLabelFrameType::lfRectangle);
#pragma endregion
	USES_CONVERSION;
	//  MessageBox.Show("Creating to Area Shapefile");
	AreaLayerFile = shapefileStub + "AreaLayer";
	AreaShapeFile->get_Labels(&pAreaLabels);
	HRESULT result = AreaShapeFile->CreateNew(A2W(AreaLayerFile), ShpfileType::SHP_POLYLINE, &createFlag);
	pAreaLabels->put_AvoidCollisions(true);
	pAreaLabels->put_Alignment(tkLabelAlignment::laCenterLeft);
	pAreaLabels->put_AutoOffset(true);
	pAreaLabels->put_FrameVisible(false);
	pAreaLabels->put_RemoveDuplicates(false);
	AreaShapeFile->put_DefaultDrawingOptions(pDrawingOptions);

	int nPoints = 0, nStart = 0, nEnd = 0;
	bool bnewShape = false;
	long shpIndex = 0;
	long NumShapes = 0;
	CString Block = "", Plot = "", Area = "";
	int ArealRotation = 0, rotation = 45;
	double dis = 0.0, distance = 0.0;
	IShapePtr shp;
	shp.CreateInstance(__uuidof(Shape));
	shp->Create(ShpfileType::SHP_POLYLINE, &shapeFlag);
	for (int i = 0; i < x->Count; i++)
	{

		IPointPtr pnt;
		pnt.CreateInstance(__uuidof(MapWinGIS::Point));
		VARIANT_BOOL sflag = true;

		pnt->put_x(x[i]);
		pnt->put_y(y[i]);
		long index;
		shp->get_numPoints(&index);
		shp->InsertPoint(pnt, &index, &sflag);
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
				MapWinGIS::IPoint** Center = nullptr;
				shp->get_Center(Center);
				IPoint* pt = *Center;
				double xx; pt->get_x(&xx);
				double yy; pt->get_y(&yy);
				pAreaLabels->AddLabel(A2W(Area), xx, yy, ArealRotation, 2);
				shpIndex = NumShapes + 1;
			}
			bnewShape = false;
			shp->Create(ShpfileType::SHP_POLYLINE, &createFlag);
			nStart = i + 1; nEnd = i + 1; nPoints = 0;
		}
	}
		long layerHandle = m_map.AddLayer(AreaShapeFile, true);
		return (int)ShpfileType::SHP_POLYLINE;
}


int CTopoXGISView::CreateDetailsShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y)
{
	IShapefilePtr DetailsShapeFile;
	DetailsShapeFile.CreateInstance(__uuidof(Shapefile));
	ILabelsPtr pDetailsLabels;
	pDetailsLabels.CreateInstance(__uuidof(Labels));

	CString shapefileStub = System::IO::Path::GetFileNameWithoutExtension(docpath);
	CString DetailsLayerFile = "";
//	VARIANT vBlock;
	VARIANT_BOOL createFlag = true;
	VARIANT_BOOL cellFlag = true;
	VARIANT_BOOL vFlag = true;
	VARIANT_BOOL doptionsFlag = true;
	VARIANT_BOOL shapeFlag = true;
	bool bDetails = false;

#pragma region DrawingOptions
	IShapeDrawingOptionsPtr pDrawingOptions;
	pDrawingOptions.CreateInstance(__uuidof(ShapeDrawingOptions));
	pDrawingOptions->put_DynamicVisibility(doptionsFlag);
	pDrawingOptions->put_FrameType(tkLabelFrameType::lfRectangle);
#pragma endregion

	USES_CONVERSION;
	DetailsLayerFile = shapefileStub + "DetailsLayer";
	HRESULT result = DetailsShapeFile->CreateNew(A2W(DetailsLayerFile), ShpfileType::SHP_POLYLINE, &createFlag);
	DetailsShapeFile->put_DefaultDrawingOptions(pDrawingOptions);
	int nPoints = 0, nStart = 0, nEnd = 0;
	bool bnewShape = false;
	long shpIndex = 0;
	long dtlIndex = 0;
	long NumShapes;

	IShapePtr shp;
	shp.CreateInstance(__uuidof(Shape));
	shp->Create(ShpfileType::SHP_POLYLINE, &shapeFlag);
	for (int i = 0; i < x->Count; i++)
	{

		IPointPtr pnt;
		pnt.CreateInstance(__uuidof(MapWinGIS::Point));
		VARIANT_BOOL sflag = true;

		pnt->put_x(x[i]);
		pnt->put_y(y[i]);
		long index;
		shp->get_numPoints(&index);
		shp->InsertPoint(pnt, &index, &sflag);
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
				DetailsShapeFile->EditInsertShape(shp, &dtlIndex, &createFlag);
				DetailsShapeFile->get_NumShapes(&NumShapes);
				bDetails = false;
			}
			bnewShape = false;
			shp->Create(ShpfileType::SHP_POLYLINE, &createFlag);
			nStart = i + 1; nEnd = i + 1; nPoints = 0;
		}
	}
	long layerHandle = m_map.AddLayer(DetailsShapeFile, true);
	return ShpfileType::SHP_POLYLINE;

}



std::wstring s2ws(const std::string& s)
{
    int len;
    int slength = (int)s.length() + 1;
    len = MultiByteToWideChar(CP_ACP, 0, s.c_str(), slength, 0, 0); 
    wchar_t* buf = new wchar_t[len];
    MultiByteToWideChar(CP_ACP, 0, s.c_str(), slength, buf, len);
    std::wstring r(buf);
    delete[] buf;
    return r;
}
void  CTopoXGISView::OnDrawingToMapD(CPoint3d* p3d, int PlotType, int nPoints, long pw, unsigned long colour,bool fill)
	{
		System::Collections::ArrayList^ pid = gcnew System::Collections::ArrayList();
		System::Collections::ArrayList^ bp = gcnew System::Collections::ArrayList();
		System::Collections::Generic::List<double>^ x = gcnew System::Collections::Generic::List<double>;
		System::Collections::Generic::List<double>^ y = gcnew System::Collections::Generic::List<double>;
  		CLayerProperty* tLayer = new CLayerProperty;
		bool /*tLayer->*/m_BorderRectangle = true;
		double  rGap = 14.0, lGap=24.0, tGap = 24.0, bGap=14.0;
		double  xMin, yMin, xMax, yMax;
		double lon, lat;

        String^ docPath = gcnew String(OpenLayerFile());

		xMin = p3d[0].xx;
		yMin = p3d[0].yy;
		xMax = p3d[0].xx;
		yMax = p3d[0].yy;
		if(m_ConvertToLatLon)
		{
			lat = p3d[0].yy;
			lon = p3d[0].xx;
			ConversionsToGeo(lat, lon, 1);
			xMin = lat;
			yMin = lon;
			xMax = lat;
			yMax = lon;
		}

		for(int i = 0; i < nPoints; i++)
			{
				if(m_ConvertToLatLon)
				{
				lat = p3d[i].yy;
				lon = p3d[i].xx;
				ConversionsToGeo(lat, lon, 1);
				xMin = __min(xMin, lat);
				yMin = __min(yMin, lon);
				xMax = __max(xMax, lat);
				yMax = __max(yMax, lon);
				y->Add(lat);
				x->Add(lon);
				System::String^ str = gcnew System::String(p3d[i].pointId);
				pid->Add(str);
				str = gcnew System::String(p3d[i].extraData1);
				bp->Add(str);
				}
				else
				{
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
		}	

		if(/*tLayer->*/m_BorderRectangle)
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
        CreatePolyShapefile(docPath, pid, bp, x, y);

		switch (PlotType)
		{
		case 0:// points
			//	layerHandle = m_ViewControl->CreatePointShapefile(pid, x, y);
			break;
		case 1:// lines
			//	layerHandle = m_ViewControl->CreateLineShapefile(pid, x, y);
			break;
		case 2: // polygons
			{
	// TODO: Add your command handler code here
//            m_ViewControl->MakeShapefiles(pid,bp, x, y);
				if(layerHandle >= 0)
				{
  					CLayerProperty* tLayer = new CLayerProperty;
					tLayer->m_LayerHandle=layerHandle;
					tLayer->m_LayerVisibility=true;
					tLayer->m_EditLock=false;
					tLayer->m_PrintLock=false;
					CString s0 = i2s(layerHandle);
//					CString fp(m_ViewControl->polyShapefileName);
//					m_strFilePath = fp;
					tLayer->m_LayerPath=m_strFilePath;
					int lastindex = m_strFilePath.ReverseFind('\\');
					CString s2 = m_strFilePath.Right(m_strFilePath.GetLength() - lastindex-1); 
					CString s = _T("0")+s0+_T(":") + s2;
					tLayer->m_LayerName= s2;
					USES_CONVERSION;
					m_map.AddLayerFromFilename(A2W(m_strFilePath), tkFileOpenStrategy::fosAutoDetect, true);
			//		m_pDoc->m_Layers.Add(tLayer);
					m_pDoc->SetModifiedFlag();

//					m_layerAtribute.Add(s);
//					m_pWnd->m_wndLayerView.FillLegendView(m_layerAtribute);
				}
			}
			break;
			default:
			break;
		}
	}

void  CTopoXGISView::OnDrawing(CPoint3d* p3d, int PlotType, int nPoints, long pw, unsigned long colour,bool fill)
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


  		CLayerProperty* tLayer = new CLayerProperty;
		bool /*tLayer->*/m_BorderRectangle = true;
		double  rGap = 14.0, lGap=24.0, tGap = 24.0, bGap=14.0;
		double  xMin, yMin, xMax, yMax;
		double lon, lat;
		CString ss = _T("");
		CString st = _T("");

		xMin = p3d[0].xx;
		yMin = p3d[0].yy;
		xMax = p3d[0].xx;
		yMax = p3d[0].yy;

		// Create a file to write to.
		StreamWriter^ outfile = File::CreateText( mydoc );
		try
		{

				if(m_ConvertToLatLon)
				{
					lat = p3d[0].yy;
					lon = p3d[0].xx;
					ConversionsToGeo(lat, lon, 1);
					xMin = lat;
					yMin = lon;
					xMax = lat;
					yMax = lon;
				}

			for(int i = 0; i < nPoints; i++)
				{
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

			if(/*tLayer->*/m_BorderRectangle)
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

		switch (PlotType)
		{
		case 0:// points
			break;
		case 1:// lines
			break;
		case 2: // polygons
			{
				if(layerHandle >= 0)
				{
  					CLayerProperty* tLayer = new CLayerProperty;
					tLayer->m_LayerHandle=layerHandle;
					tLayer->m_LayerVisibility=true;
					tLayer->m_EditLock=false;
					tLayer->m_PrintLock=false;
					CString s0 = i2s(layerHandle);
					tLayer->m_LayerPath=m_strFilePath;
					int lastindex = m_strFilePath.ReverseFind('\\');
					CString s2 = m_strFilePath.Right(m_strFilePath.GetLength() - lastindex-1); 
					CString s = _T("0")+s0+_T(":") + s2;
					tLayer->m_LayerName= s2;
//					m_pDoc->m_Layers.Add(tLayer);
					m_pDoc->SetModifiedFlag();

//					m_layerAtribute.Add(s);
//					m_pWnd->m_wndLayerView.FillLegendView(m_layerAtribute);
				}
			}
			break;
			default:
			break;
	}
}

int CTopoXGISView::mapGridLines(CDMap& map, float x1, float y1, float x2, float y2, int nColor)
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

int CTopoXGISView::mapBorder(CDMap& map, double x1, double y1, double x2, double y2, int nColor)
{

    map.DrawLine(x1, y1, x1, y2, 0, nColor);
    map.DrawLine(x1, y2, x2, y2, 0, nColor);
    map.DrawLine(x2, y2, x2, y1, 0, nColor);
    map.DrawLine(x1, y1, x2, y1, 0, nColor);

	CString Title1 = "Shapefile Plotting Of TogoGraphicxGIS Output ";
	double size = 2.0;
	map.DrawLabel(Title1, x1, y2+25.0, 0.0);
	CString Title2 = "CopyRight: Kehinde O. A. Isijola, 2015";
	double yDelta = y1 - 30;
	map.DrawLabel(Title2, x1, y2+20.0, 0.0);
	CString datePatt = _T("d/M/yyyy hh:mm:ss tt  UTC");
	CTime currentTime = CTime::GetCurrentTime(); 
	CString Title3;
	Date2Str(currentTime, Title3);
	map.DrawLabel(Title3, x1, y2+15.0, 0.0);
	CString Title4 = "Eastings";
	size = 4.0;
	map.DrawLabel(Title4, x1+6, y2-6.0, 0.0);
	CString Title7 = "Northings";
	map.DrawLabel(Title7, x1+2, y2-3.0, -90.0);

	return 5;
}

void CTopoXGISView::OnToolCalculator()
{
	CString s;
	Calculator(s, NULL);
}


void CTopoXGISView::OnFilePrint()
{
//	BOOL success;
	IExtentsPtr _extents;
	_extents.CreateInstance(__uuidof(Extents));
	_extents = m_map.get_Extents();
	VARIANT_BOOL vBool = true;
	IImagePtr _image;
	_image.CreateInstance(__uuidof(Extents));
//	success = m_map.SnapShotToDC(printerDC,_extents, 100);
	CString bmFile = _T("C:\\Legacy.bmp");
	_image->Save(bmFile.AllocSysString(), True, MapWinGIS::ImageType::BITMAP_FILE, NULL, &vBool);
	PrintBitmap(bmFile);
}

void CTopoXGISView::OnExportToexcelworkshop()
{
//	m_ViewControl->ExportAttributeTableToExcel();
	// TODO: Add your command handler code here
}

void CTopoXGISView::OnUpdateExportToexcelworkshop(CCmdUI *pCmdUI)
{
//	pCmdUI->Enable(m_ViewControl->ControlVisible);
	// TODO: Add your command update UI handler code here
}

void CTopoXGISView::OnHelpKeyboardmap()
{
	((CMainFrame*)AfxGetMainWnd())->SendMessage(ID_HELP_KEYBOARDMAP);
}

void CTopoXGISView::OnSize(UINT nType, int cx, int cy)
{
	CWinFormsView::OnSize(nType, cx, cy);

		if(m_map.m_hWnd == NULL)return;
		if(IsWindow(m_map.m_hWnd))
		{
			CRect rect;
			GetClientRect(&rect);
			m_map.MoveWindow(rect,FALSE);
			m_map.ZoomToPrev();
		}
}


void CTopoXGISView::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	theApp.OnHelpProductvalidation();
	//CWinFormsView::OnTimer(nIDEvent);
}


void CTopoXGISView::OnZoomPan()
{
	m_map.SetCursorMode((long)MapWinGIS::tkCursorMode::cmPan);
//	Invalidate();
	m_map.Redraw();
	// TODO: Add your command handler code here
}


void CTopoXGISView::OnZoomOut()
{
//	m_map.ZoomIn(0.5);
	m_map.SetCursorMode((long)MapWinGIS::tkCursorMode::cmZoomOut);
//	Invalidate();
//	m_map.Redraw();
	// TODO: Add your command handler code here
}


void CTopoXGISView::OnZoomIn()
{
//	m_map.ZoomOut(0.5);
	m_map.SetCursorMode((long)MapWinGIS::tkCursorMode::cmZoomIn);
//	Invalidate();
//	m_map.Redraw();
	// TODO: Add your command handler code here
}


void CTopoXGISView::OnZoomExtent()
{
	m_map.ZoomToMaxExtents();
	// TODO: Add your command handler code here
}


void CTopoXGISView::OnZoomSelected()
{
	HTREEITEM hItem;
	//Check if there is an item selected in the treeview
	if( (hItem = (m_pWnd->m_wndLayerView.m_wndLegendTreeView.GetSelectedItem())) != NULL)
	{
		//Get the layer handle for the selected treeview item
		long layerHandle = (int)m_pWnd->m_wndLayerView.m_wndLegendTreeView.GetItemData(hItem);
		//Remove the selected shapefile layer from the map
    	m_map.ZoomToSelected(layerHandle);
	}
//	m_map.Redraw();
	// TODO: Add your command handler code here
}


void CTopoXGISView::OnZoomPrevious()
{
	m_map.ZoomToPrev();
//	m_map.Redraw();
	// TODO: Add your command handler code here
}


void CTopoXGISView::OnZoomNext()
{
        m_map.ZoomToNext();
//	m_map.Redraw();
}


void CTopoXGISView::OnZoomLayer()
{
	HTREEITEM hItem;
	//Check if there is an item selected in the treeview
	if( (hItem = (m_pWnd->m_wndLayerView.m_wndLegendTreeView.GetSelectedItem())) != NULL)
	{
		//Get the layer handle for the selected treeview item
		long layerHandle = (int)m_pWnd->m_wndLayerView.m_wndLegendTreeView.GetItemData(hItem);
		//Remove the selected shapefile layer from the map
	    m_map.ZoomToLayer(layerHandle);
	}
	// TODO: Add your command handler code here
}


void CTopoXGISView::OnZoomSelect()
{
	m_map.SetCursorMode((long)MapWinGIS::tkCursorMode::cmSelection);
/*
	HTREEITEM hItem;
	//Check if there is an item selected in the treeview
	if( (hItem = (m_pWnd->m_wndLayerView.m_wndLegendTreeView.GetSelectedItem())) != NULL)
	{
		//Get the layer handle for the selected treeview item
		long layerHandle = (int)m_pWnd->m_wndLayerView.m_wndLegendTreeView.GetItemData(hItem);
		//Remove the selected shapefile layer from the map
	    m_map.ZoomToLayer(layerHandle);
	}
	*/
}


void CTopoXGISView::OnZoomTopoint()
{
//	m_myMap.zo
//	m_map.Redraw();
	// TODO: Add your command handler code here
}


void CTopoXGISView::OnZoomArrow()
{
    m_map.SetCursorMode((long)MapWinGIS::tkCursorMode::cmNone);
	m_map.Redraw();
	// TODO: Add your command handler code here
}

void CTopoXGISView::OnZoomNone()
{
	m_map.SetCursorMode((long)MapWinGIS::tkCursorMode::cmNone);
	m_map.Redraw();
}


void CTopoXGISView::OnUpdateZoomNone(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}

void CTopoXGISView::OnMeasureDistance()
{
	IMeasuringPtr m_Measuring;
	m_Measuring.CreateInstance(__uuidof(Measuring));
	m_Measuring = m_map.GetMeasuring();
	m_Measuring->put_MeasuringType(tkMeasuringType::MeasureDistance);
	m_map.SetCursorMode((long)MapWinGIS::tkCursorMode::cmMeasure);
}


void CTopoXGISView::OnMeasureArea()
{

	IMeasuringPtr m_Measuring;
	m_Measuring.CreateInstance(__uuidof(Measuring));
	m_Measuring = m_map.GetMeasuring();
	m_Measuring->put_MeasuringType(tkMeasuringType::MeasureArea);
	m_map.SetCursorMode((long)MapWinGIS::tkCursorMode::cmMeasure);
    
	// TODO: Add your command handler code here
}


void CTopoXGISView::OnToolsLoadparceldata()
{
	// TODO: Add your command handler code here
}

/*
int CTopoXGISView::mapGridLines(CDMap& map, float x1, float y1, float x2, float y2, int nColor)
{
	int m_GridIntervalX = 100.0, m_GridIntervalY = 100.0;
	map.DrawLine(x1, y1, x1, y2, 0, _MapWinGIS::tkMapColor::Black);
	map.DrawLine(x1, y2, x2, y2, 0, _MapWinGIS::tkMapColor::Black);
	map.DrawLine(x2, y2, x2, y1, 0, _MapWinGIS::tkMapColor::Black);
	map.DrawLine(x1, y1, x2, y1, 0, _MapWinGIS::tkMapColor::Black);
	int nSpacesX = (x2 - x1)/m_GridIntervalX + 0.5;
	int nSpacesY = (y2 - y1)/m_GridIntervalY + 0.5;
			
	for (int i = 1; i <= nSpacesY; i++)
	{
		double nn = double(i);
		double y3 = y1 + (m_GridIntervalY * nn);
		map.DrawLine(x1, y3, x2, y3, 0, _MapWinGIS::tkMapColor::Black);
	}

	for (int i = 1; i <= nSpacesX; i++)
	{
		double nn = double(i);
		double x3 = x1 + (m_GridIntervalX * nn);
		map.DrawLine(x3, y1, x3, y2, 0, _MapWinGIS::tkMapColor::Black);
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

int CTopoXGISView::mapBorder(CDMap& map, double x1, double y1, double x2, double y2, int nColor)
{

	map.DrawLine(x1, y1, x1, y2, 0, _MapWinGIS::tkMapColor::Black);
	map.DrawLine(x1, y2, x2, y2, 0, _MapWinGIS::tkMapColor::Black);
	map.DrawLine(x2, y2, x2, y1, 0, _MapWinGIS::tkMapColor::Black);
	map.DrawLine(x1, y1, x2, y1, 0, _MapWinGIS::tkMapColor::Black);

	CString Title1 = "AutoCad Plotting Of TogoGraphicxGIS Output ";
	double size = 2.0;
	map.DrawLabel(Title1, x1, y2+25.0, 0.0);
	CString Title2 = "CopyRight: Kehinde O. A. Isijola, 2015";
	double yDelta = y1 - 30;
	map.DrawLabel(Title2, x1, y2+20.0, 0.0);
	CString datePatt = _T("d/M/yyyy hh:mm:ss tt  UTC");
	CTime currentTime = CTime::GetCurrentTime(); 
	CString Title3;
	Date2Str(currentTime, Title3);
	map.DrawLabel(Title3, x1, y2+15.0, 0.0);
	CString Title4 = "Eastings";
	size = 4.0;
	map.DrawLabel(Title4, x1+6, y2-6.0, 0.0);
	CString Title7 = "Northings";
	map.DrawLabel(Title7, x1+2, y2-3.0, -90.0);

	return 5;
}
*/
CString  CTopoXGISView::OpenLayerFile()
{
	// TODO: Add your command handler code here
     TCHAR szFilters[]= _T("SHP Files (*.shp)|*.shp|ALL Files (*.*)|*.*||");  
     CFileDialog fileDlg (TRUE,_T("shp"),_T("*.shp"),  
     OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, szFilters, this);  
  
    if( fileDlg.DoModal ()==IDOK )  
    {  
        m_strFilePath = fileDlg.GetPathName(); 

  }  
    return m_strFilePath;
}
CString  CTopoXGISView::OpenGridFile()
{
	// TODO: Add your command handler code here
     TCHAR szFilters[]= _T("GRID Files (*.grd)|*.grd|ALL Files (*.*)|*.*||");  
     CFileDialog fileDlg (TRUE,_T("grd"),_T("*.grd"),  
     OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, szFilters, this);  
  
    if( fileDlg.DoModal ()==IDOK )  
    {  
        m_strFilePath = fileDlg.GetPathName(); 
  }  
    return m_strFilePath;
}
CString  CTopoXGISView::OpenImageFile()
{
	// TODO: Add your command handler code here
     TCHAR szFilters[]= _T("TIFF Files (*.tif)|*.tif|BITMAP Files (*.bmp)|*.bmp|JPEG Files (*.jpeg)|*.jpeg|ALL Files (*.*)|*.*||");  
     CFileDialog fileDlg (TRUE,_T("bmp"),_T("*.bmp"),  
     OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, szFilters, this);  
  
    if( fileDlg.DoModal ()==IDOK )  
    {  
        m_strFilePath = fileDlg.GetPathName(); 
  }  
    return m_strFilePath;
}

void CTopoXGISView::OnMapobjectAddlayer()
{
	// TODO: Add your command handler code here
	;
   USES_CONVERSION;
   m_map.AddLayerFromFilename(A2W(OpenLayerFile()), (long)MapWinGIS::tkFileOpenStrategy::fosAutoDetect, true);
   m_map.Redraw();

   /*
   if(layerHandle >= 0)
	{
  		CLayerProperty* tLayer = new CLayerProperty;
		tLayer->m_LayerPath=m_strFilePath;
		tLayer->m_LayerHandle=layerHandle;
		tLayer->m_LayerVisibility=true;
		tLayer->m_EditLock=false;
		tLayer->m_PrintLock=false;
		CString s0= i2s(layerHandle);
		int lastindex = m_strFilePath.ReverseFind('\\');
		CString s2 = m_strFilePath.Right(m_strFilePath.GetLength() - lastindex-1); 
		CString s = _T("0")+s0+_T(":") + s2;
		tLayer->m_LayerName= s2;
		m_pDoc->m_Layers.Add(tLayer);
		m_pDoc->SetModifiedFlag();

		m_layerAtribute.Add(s);
		m_pWnd->m_wndLayerView.FillLegendView(m_layerAtribute);
	}
    */
}
void CTopoXGISView::OnMapobjectRemlayer()
{

	HTREEITEM hItem;
	//Check if there is an item selected in the treeview
	if( (hItem = (m_pWnd->m_wndLayerView.m_wndLegendTreeView.GetSelectedItem())) != NULL)
	{
		//Get the layer handle for the selected treeview item
		long layerHandle = (int)m_pWnd->m_wndLayerView.m_wndLegendTreeView.GetItemData(hItem);
		//Remove the selected shapefile layer from the map
		m_map.RemoveLayer(layerHandle);
		//Remove the selected shapefile layer from the treeview
		m_pWnd->m_wndLayerView.m_wndLegendTreeView.DeleteItem(hItem);
	}
}
void CTopoXGISView::OnMapobjectAddgrid()
{
	// TODO: Add your command handler code here
    USES_CONVERSION;
	m_map.AddLayerFromFilename(A2W(OpenGridFile()), (long)MapWinGIS::tkFileOpenStrategy::fosAutoDetect, true);
    m_map.Redraw();
    }
void CTopoXGISView::OnMapobjectAddimage()
{

	// TODO: Add your command handler code here

   USES_CONVERSION;
	m_map.AddLayerFromFilename(A2W(OpenImageFile()), (long)MapWinGIS::tkFileOpenStrategy::fosAutoDetect, true);
    m_map.Redraw();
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
		m_pWnd->m_wndLayerView.FillLegendView(m_layerAtribute);
	}
    */
}
// Layer operation
void CTopoXGISView::LoadLayers()
{
	int nLayer = m_pDoc->m_Layers.GetCount();
	CLayerProperty* tLayer;


	if(nLayer > 0)
	{
		for(int i=0; i < nLayer; i++)
		{
  			tLayer=m_pDoc->m_Layers.GetAt(i);
			LPWSTR lpSTR= (LPWSTR)tLayer->m_LayerPath.GetBuffer();
			m_map.AddLayerFromFilename(lpSTR, tkFileOpenStrategy::fosAutoDetect, true);
		}
//		m_pWnd->m_wndLayerView.FillLegendView(&m_map, &m_pDoc->m_Layers);
	}

}
void CTopoXGISView::AddLayerLegend(CString filePath)
{
	;
}
void CTopoXGISView::OnMapobjectSetmapscale()
{
	long m_nMapScale = 100;
	m_map.put_CurrentScale(m_nMapScale);
	// TODO: Add your command handler code here
}
void CTopoXGISView::OnMapobjectAddrasterlayer()
{
	;
//	m_ViewControl->LoadDEM();
	// TODO: Add your command handler code here
}
void CTopoXGISView::OnProjectionSetparameters()
	{
           m_pWnd->OnToolsProjectionSetparameters();
/*
	CProjectionControl pc(this);
	if(pc.DoModal() == IDOK)
		{
			CString projFile = "ProjectionText.proj";
			VARIANT_BOOL retVal = false;
			IGeoProjectionPtr pProj; 
			pProj.CreateInstance(__uuidof(GeoProjection));
            int epsgCode = pc.m_epsgCode;
            m_WKT = pc.m_WKT;
//            BSTR bstrProj;
			if(!pProj->ReadFromFile(projFile.AllocSysString(), &retVal))
                pProj->TryAutoDetectEpsg(&epsgCode, &retVal);
//            pProj->ImportFromAutoDetect(bstrProj, &retVal);
            BSTR name;
            double *dValue = nullptr;
            VARIANT_BOOL bVar;pProj->get_IsLocal(&bVar);
            CString str, buffer;
            int index;
           if(!bVar)// change properties
                {

                index = theApp.m_nLocalGrid;
                pProj->get_Name(&name);
                str = name;
                buffer.Format("%d", index);
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, (WPARAM)(LPTSTR)str.GetBuffer(), (LPARAM)(LPTSTR)buffer.GetBuffer());

                buffer.Format("%d", ++index);
                pProj->get_ProjectionParam(MapWinGIS::tkProjectionParameter::CentralMeridian, dValue, &bVar);
                str.Format(_T("%f"), *dValue);
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, (WPARAM)(LPTSTR)str.GetBuffer(), (LPARAM)(LPTSTR)buffer.GetBuffer());

                buffer.Format("%d", ++index);
                pProj->get_ProjectionParam(MapWinGIS::tkProjectionParameter::FalseEasting, dValue, &bVar);
                str.Format(_T("%f"), *dValue);
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, (WPARAM)(LPTSTR)str.GetBuffer(), (LPARAM)(LPTSTR)buffer.GetBuffer());

                buffer.Format("%d", ++index);
                pProj->get_ProjectionParam(MapWinGIS::tkProjectionParameter::FalseNorthing, dValue, &bVar);
                str.Format(_T("%f"), *dValue);
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, (WPARAM)(LPTSTR)str.GetBuffer(), (LPARAM)(LPTSTR)buffer.GetBuffer());

                buffer.Format("%d", ++index);
                pProj->get_ProjectionParam(MapWinGIS::tkProjectionParameter::CentralMeridian, dValue, &bVar);
                str.Format(_T("%f"), *dValue);
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, (WPARAM)(LPTSTR)str.GetBuffer(), (LPARAM)(LPTSTR)buffer.GetBuffer());
                }
            else
                {
                index = theApp.m_nUTMGrid;
                pProj->get_Name(&name);
                str = name;
                buffer.Format("%d", index);
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, (WPARAM)(LPTSTR)str.GetBuffer(), (LPARAM)(LPTSTR)buffer.GetBuffer());

                buffer.Format("%d", ++index);
                pProj->get_ProjectionParam(MapWinGIS::tkProjectionParameter::CentralMeridian, dValue, &bVar);
                str.Format(_T("%f"), *dValue);
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, (WPARAM)(LPTSTR)str.GetBuffer(), (LPARAM)(LPTSTR)buffer.GetBuffer());

                buffer.Format("%d", ++index);
                pProj->get_ProjectionParam(MapWinGIS::tkProjectionParameter::FalseEasting, dValue, &bVar);
                str.Format(_T("%f"), *dValue);
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, (WPARAM)(LPTSTR)str.GetBuffer(), (LPARAM)(LPTSTR)buffer.GetBuffer());

                buffer.Format("%d", ++index);
                pProj->get_ProjectionParam(MapWinGIS::tkProjectionParameter::FalseNorthing, dValue, &bVar);
                str.Format(_T("%f"), *dValue);
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, (WPARAM)(LPTSTR)str.GetBuffer(), (LPARAM)(LPTSTR)buffer.GetBuffer());

                buffer.Format("%d", ++index);
                pProj->get_ProjectionParam(MapWinGIS::tkProjectionParameter::CentralMeridian, dValue, &bVar);
                str.Format(_T("%f"), *dValue);
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, (WPARAM)(LPTSTR)str.GetBuffer(), (LPARAM)(LPTSTR)buffer.GetBuffer());
                }
                buffer.Format("%d", theApp.m_nWKTIndex);
                m_pWnd->m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, (WPARAM)(LPTSTR)m_WKT.GetBuffer(), (LPARAM)(LPTSTR)buffer.GetBuffer());
            };
    m_pDoc->SetModifiedFlag();
    */
	}


BEGIN_EVENTSINK_MAP(CTopoXGISView, CWinFormsView)
    ON_EVENT(CTopoXGISView, IDC_MAP1, 30, CTopoXGISView::LayerAddedMap1, VTS_I4)
    ON_EVENT(CTopoXGISView, IDC_MAP1, 31, CTopoXGISView::LayerRemovedMap1, VTS_I4 VTS_BOOL)
	ON_EVENT(CTopoXGISView, IDC_MAP1, 1, CTopoXGISView::MouseDownMap1, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CTopoXGISView, IDC_MAP1, 3, CTopoXGISView::MouseMoveMap1, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CTopoXGISView, IDC_MAP1, 2, CTopoXGISView::MouseUpMap1, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CTopoXGISView, IDC_MAP1, 5, CTopoXGISView::SelectBoxFinalMap1, VTS_I4 VTS_I4 VTS_I4 VTS_I4)
	ON_EVENT(CTopoXGISView, IDC_MAP1, 38, CTopoXGISView::AfterLayersMap1, VTS_I4 VTS_I4 VTS_I4 VTS_I4 VTS_I4 VTS_PI4)
	ON_EVENT(CTopoXGISView, IDC_MAP1, 7, CTopoXGISView::ExtentsChangedMap1, VTS_NONE)
	ON_EVENT(CTopoXGISView, IDC_MAP1, 4, CTopoXGISView::FileDroppedMap1, VTS_BSTR)
END_EVENTSINK_MAP()

#pragma region Map Operations
	void CTopoXGISView::OnToolsProjection()
	{
			CProjectionControl pc(this);
			if (pc.DoModal() == IDOK)
			{
				if (m_map.get_Projection() != CMapObject::m_epsgCode)
				{
					CString projFile = "ProjectionText.proj";
					VARIANT_BOOL retVal = true;
				//	IGeoProjection * proj = nullptr;
					IGeoProjectionPtr pProj; 
					pProj.CreateInstance(__uuidof(GeoProjection));
					int epsgCode;
					pProj->ReadFromFile(projFile.AllocSysString(), &retVal);
                    pProj->TryAutoDetectEpsg(&epsgCode, &retVal);
					CMapObject::m_epsgCode = epsgCode;
			//		m_map.put_Projection(epsgCode);
					m_WKT = pc.m_WKT;
					m_map.Redraw();
				}
			}

	}
	void CTopoXGISView::OnUpdateToolsProjection(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
	void CTopoXGISView::ConversionsToGeo(double& easting, double& northing, int To)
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
	void CTopoXGISView::ConversionsToProj(double& lat, double& lon, double& easting, double& northing)
	{
		CString projFile = "ProjectionText.proj";
		VARIANT_BOOL retVal = true;
	//	IGeoProjection * proj = nullptr;
		IGeoProjectionPtr pProj;
		pProj.CreateInstance(__uuidof(GeoProjection));
		int epsgCode;
		pProj->ReadFromFile(projFile.AllocSysString(), &retVal);
		pProj->TryAutoDetectEpsg(&epsgCode, &retVal);

		double cm = 0.0, sf = 0.0, fe = 0.0, fn = 0.0;
		HRESULT hresult = pProj->get_IsGeographic(&retVal);
		hresult = pProj->get_ProjectionParam(tkProjectionParameter::CentralMeridian, &cm, &retVal);
		hresult = pProj->get_ProjectionParam(tkProjectionParameter::FalseEasting, &fe, &retVal);
		hresult = pProj->get_ProjectionParam(tkProjectionParameter::FalseNorthing, &fn, &retVal);
		hresult = pProj->get_ProjectionParam(tkProjectionParameter::ScaleFactor, &sf, &retVal);
		CUGNconversions ugnc;
		ugnc.SetpConstants(sf, cm, fn, fe);
	//	MessageBox(d2s(sf));
	//	MessageBox(d2s(cm));
	//	MessageBox(d2s(fn));
	//	MessageBox(d2s(fe));
		ugnc.Setgeo(lat, lon);
		ugnc.GeoToUtm();
		northing = ugnc.m_UtmNorthing;
		easting = ugnc.m_UtmEasting;

	}
	void CTopoXGISView::OnToolsTileprovider()
		{
		m_map.put_TileProvider(m_pWnd->m_TileProvider);
		m_map.Redraw();
		// TODO: Add your command handler code here
		}
	void CTopoXGISView::OnUpdateToolsTileprovider(CCmdUI *pCmdUI)
		{
	//	m_map.put_TileProvider(m_pWnd->m_TileProvider);
	}
	void CTopoXGISView::OnPanelLegend()
	{
					// TODO: Add your command handler code here
	}
	void CTopoXGISView::OnUpdatePanelLegend(CCmdUI *pCmdUI)
	{
		pCmdUI->SetCheck(m_pWnd->bItemChecked ? true : false);
	}
	void CTopoXGISView::OnPanelMappreview()
	{
		// TODO: Add your command handler code here
	}
	void CTopoXGISView::OnUpdatePanelMappreview(CCmdUI *pCmdUI)
	{
		pCmdUI->SetCheck(m_pWnd->bItemChecked ? true : false);
	}
	void CTopoXGISView::OnPanelScalebar()
	{
		// TODO: Add your command handler code here
	}
	void CTopoXGISView::OnUpdatePanelScalebar(CCmdUI *pCmdUI)
	{
		pCmdUI->SetCheck(m_pWnd->bItemChecked ? true : false);
	}
	void CTopoXGISView::OnMeasuringUndopoint()
{
	// TODO: Add your command handler code here
}
#pragma endregion

#pragma region Drawings
	void CTopoXGISView::OnDrawLine()
		{
		// TODO: Add your command handler code here
		}


	void CTopoXGISView::OnDrawRectangle()
		{
		// TODO: Add your command handler code here
		}


	void CTopoXGISView::OnDrawCircle()
		{
		// TODO: Add your command handler code here
		}


	void CTopoXGISView::OnDrawPolyline()
		{
		// TODO: Add your command handler code here
		}


	void CTopoXGISView::OnDrawPoint()
		{
		// TODO: Add your command handler code here
		}
#pragma endregion

#pragma region MapSettings
	void CTopoXGISView::OnMeasShowlength()
	{
		IMeasuringPtr m_Measuring;
		m_Measuring.CreateInstance(__uuidof(Measuring));
		m_Measuring = m_map.GetMeasuring();
		m_Measuring->put_ShowLength(m_chkShowLength=!m_chkShowLength);
		m_map.Redraw();
		// TODO: Add your command handler code here
	}
	void CTopoXGISView::OnUpdateMeasShowlength(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
	void CTopoXGISView::OnMeasShowbrg()
	{
	
		IMeasuringPtr m_Measuring;
		m_Measuring.CreateInstance(__uuidof(Measuring));
		m_Measuring = m_map.GetMeasuring();
		m_Measuring->put_ShowBearing(m_chkShowBearing = !m_chkShowBearing);
		m_map.Redraw();
		// TODO: Add your command handler code here
	}
	void CTopoXGISView::OnUpdateMeasShowbrg(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
	void CTopoXGISView::OnUnitLength()
	{
		IMeasuringPtr m_Measuring;
		m_Measuring.CreateInstance(__uuidof(Measuring));
		m_Measuring = m_map.GetMeasuring();
		m_Measuring->put_LengthUnits((tkLengthDisplayMode) m_cboLengthUnits);
		m_map.Redraw();
			// TODO: Add your command handler code here
	}
	void CTopoXGISView::OnUpdateUnitLength(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
	void CTopoXGISView::OnAngleformat()
	{
		IMeasuringPtr m_Measuring;
		m_Measuring.CreateInstance(__uuidof(Measuring));
		m_Measuring = m_map.GetMeasuring();
		m_Measuring->put_AngleFormat((tkAngleFormat) m_cboAngleFormat);
		m_map.Redraw();
		// TODO: Add your command handler code here
	}
	void CTopoXGISView::OnUpdateAngleformat(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
	void CTopoXGISView::OnMeasuringPersistence()
	{
		IMeasuringPtr m_Measuring;
		m_Measuring.CreateInstance(__uuidof(Measuring));
		m_Measuring = m_map.GetMeasuring();
		m_Measuring->put_Persistent((tkAngleFormat)m_cboAngleFormat);
		m_map.Redraw();
	//	(VARIANT_BOOL retVal)	// TODO: Add your command handler code here
	}
	void CTopoXGISView::OnUpdateMeasuringPersistence(CCmdUI *pCmdUI)
	{
		// TODO: Add your command update UI handler code here
	}
	void CTopoXGISView::OnMeasuringSettings()
	{
		CMapData tmp;
		CMyPropertySheet *pPropSheet = new CMyPropertySheet(CMFCPropertySheet::PropSheetLook_OutlookBar, IDB_ICONS_LARGE, 32);
		m_pMapData = new CMapData();
		pPropSheet->SetMapData(m_pMapData);
	//	pPropSheet->EnablePageHeader(m_bHeader ? HEADER_HEIGHT : 0);
		pPropSheet->DoModal();


		delete pPropSheet;
	}
#pragma endregion

#pragma region MapMouse Events
	void CTopoXGISView::MouseDownMap1(short Button, short Shift, long x, long y)
	{
		//MapWinGIS::GeoProjection^ gep_pro = gcnew GeoProjection();


		if (Button == 1)// left button down
		{
			if (Shift == 2)//Ctrl Key + leftbutton
			{//use to pick points
				double Lat, Lon, East, North, xx = 0.0, yy = 0.0, zz = 0.0;
				Lat = m_map.get_Latitude(); //MessageBox(d2s(Lat));
				Lon = m_map.get_Longitude(); //MessageBox(d2s(Lon));
				m_map.PixelToProj((double)x, (double)y, &xx, &yy);
				ConversionsToProj(Lat, Lon, xx, yy);
				East = xx; North = yy;
				CPointDataObj* po = new CPointDataObj();
				po->PointId.Format(_T("%5d"), m_pointCollect.GetSize() + 1);
				po->Easting.Format(_T("%12.3f"), East);
				po->Northing.Format(_T("%12.3f"), North);
				po->Height.Format(_T("%12.3f"), zz);
				m_pointCollect.Add(po);
			}
		}
	}
	void CTopoXGISView::MouseMoveMap1(short Button, short Shift, long x, long y)
	{
		double Lat, Lon, East, North, xx = 0.0, yy = 0.0;
		Lat = m_map.get_Latitude(); //MessageBox(d2s(Lat));
		Lon = m_map.get_Longitude(); //MessageBox(d2s(Lon));
		m_map.PixelToProj((double)x, (double)y, &xx, &yy);
		m_map.PixelToDegrees((double)x, (double)y, &Lat, &Lon);
		ConversionsToProj(Lat, Lon, East, North);
	//	CString strX, strY;
	//	strX = (x < -180.000) ? "<180.0" : (x > 180.0) ? ">180.0" : strX.Format("x = f", xx);
	//	strY = (y < -90.0) ? "<90.0" : (y > 90.0) ? ">90.0" : strY.Format("x = f", yy);
		m_pWnd->XPos.Format("E: %12.3f", East);
		m_pWnd->YPos.Format("N: %12.3f", North);
	}
	void CTopoXGISView::MouseUpMap1(short Button, short Shift, long x, long y)
	{
	//	AfxMessageBox("Here1");
		if (Button == WM_RBUTTONUP)
		{
			/*
			CMenu mUnit;
			CMenu mFormat;
			m_menuPopup.CreatePopupMenu();
			//to transfer to drawing platform
			m_menuPopup.AppendMenu(MF_ENABLED, ID_MEASURING_UNDOPOINT, "U&ndo Point\tCtrl+Z");
			m_menuPopup.AppendMenu(MF_ENABLED, ID_MEAS_SHOWLENGTH, "Show Distance");
			m_menuPopup.AppendMenu(MF_ENABLED, ID_MEAS_SHOWBRG, "Show Bearing");
			m_menuPopup.AppendMenu(MF_SEPARATOR);
			mUnit.CreatePopupMenu();
			mUnit.AppendMenu(MF_POPUP, (UINT_PTR)mUnit.m_hMenu, "Unit");
			mUnit.AppendMenu(MF_ENABLED, ID_UNIT_METRIC, "Metric");
			mUnit.AppendMenu(MF_ENABLED, ID_UNIT_AMERICAN, "American");
			mFormat.CreatePopupMenu();
			mFormat.AppendMenu(MF_POPUP, (UINT_PTR)mFormat.m_hMenu, "Angle Format");
			mFormat.AppendMenu(MF_ENABLED, ID_UNIT_METRIC, "Degrees");
			mFormat.AppendMenu(MF_ENABLED, ID_UNIT_AMERICAN, "Minutes");
			mFormat.AppendMenu(MF_ENABLED, ID_UNIT_AMERICAN, "Seconds");
			m_menuPopup.AppendMenu(MF_SEPARATOR);
			m_menuPopup.AppendMenu(MF_ENABLED, ID_MEASURING_PERSISTENCE, "Persistence");
			m_menuPopup.AppendMenu(MF_SEPARATOR);
			m_menuPopup.AppendMenu(MF_ENABLED, ID_MEASURING_SETTINGS, "Settings");
			}
		*/
			CPoint point;
			point.x = x; point.y = y;
			ClientToScreen(&point);
			OnContextMenu(this, point);
		}
		// TODO: Add your message handler code here
	}
	void CTopoXGISView::SelectBoxFinalMap1(long left, long right, long bottom, long top)
	{
		double pxMax, pxMin, pyMax, pyMin;
		CMapObject::m_mapSelection = m_pDoc->m_mapSelection = CRect(left, top, right, bottom);
		IExtents *box = nullptr; 
		m_SelExtents->QueryInterface(IID_IExtents, (void**)&box);
		if (box == nullptr)
		{
		return;
		}
	//Check if the map is in selection mode
		   if(m_map.GetCursorMode() == MapWinGIS::tkCursorMode::cmSelection)
			   {
	// Convert the boundaries of the selection box from pixel units to projected map coordinates
			   m_map.PixelToProj(left, bottom, &pxMin, &pyMin);
			   m_map.PixelToProj(right, top, &pxMax, &pyMax);
	//Set the extents object to be used to find shapes that have been selected in the shapefile
			   box->SetBounds(pxMin, pyMin, 0, pxMax, pyMax, 0);
			   }	// TODO: Add your message handler code here
	//	   m_SelExtents->Release();
	}
	void CTopoXGISView::AfterLayersMap1(long hDC, long xMin, long xMax, long yMin, long yMax, long* Handled)
	{
		// TODO: Add your message handler code here
		m_pWnd->m_wndLayerView.FillLegendView(&m_map, &(m_pDoc->m_Layers));

	}
	void CTopoXGISView::ExtentsChangedMap1()
	{
		// TODO: Add your message handler code here
	}
	void CTopoXGISView::FileDroppedMap1(LPCTSTR Filename)
	{
		m_map.AddLayerFromFilename(LPWSTR(Filename), tkFileOpenStrategy::fosAutoDetect, true);
			// TODO: Add your message handler code here
	}
	void CTopoXGISView::LayerAddedMap1(long LayerHandle)
	{
		CLayerProperty *lprop = new CLayerProperty();
		lprop->m_LayerKey = m_map.get_LayerKey(LayerHandle);
		lprop->m_LayerName = m_map.get_LayerName(LayerHandle);
		lprop->m_LayerPath = m_map.get_LayerFilename(LayerHandle);
		lprop->m_LayerVisibility = (bool)m_map.get_LayerVisible(LayerHandle);
		//	lprop->m_useDynamicVisibility;
		lprop->m_GeometryType = m_GeometryType;
		lprop->m_dynamicVisibilityWidth = m_map.get_LayerDynamicVisibility(LayerHandle);
		// TODO: Add your message handler code here
		m_pDoc->m_Layers.Add(lprop);

	}
	void CTopoXGISView::LayerRemovedMap1(long LayerHandle, BOOL fromRemoveAllLayers)
	{
		// TODO: Add your message handler code here
	}
#pragma endregion

#pragma region Coordinates Extraction
// works with MouseDownMap1
void CTopoXGISView::OnCollectpointxyz()
{
	//	m_collectPointsXYZ = true;
		// TODO: Add your command handler code here
}


void CTopoXGISView::OnBtnListxyz()
{
	Type^ object = System::String::typeid;
	CXYZCollector xyzc(object, m_pointCollect);
	const int NumPoints = xyzc.m_pa.GetSize();
	if (xyzc.DoModal() == IDOK)
	{
		m_pointCollect.RemoveAll();
		m_pointCollect.SetSize(0);
	}
	m_collectPointsXYZ = false;
}

void CTopoXGISView::OnUpdateBtnListxyz(CCmdUI *pCmdUI)
{
	//	pCmdUI->Enable(m_pointCollect.GetSize());
		// TODO: Add your command update UI handler code here
}


void CTopoXGISView::OnUpdateCollectpointxyz(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(!m_pointCollect.GetSize());
}


void CTopoXGISView::OnBtnPointlistMode()
{
	m_collectPointsXYZ = true;
}


void CTopoXGISView::OnBtnCoordinates()
{
	gcroot<Type^> myEnum = nullptr;
	CXYZCollector xyzc(myEnum, m_pointCollect);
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


LRESULT CTopoXGISView::OnChangeObjectProps(WPARAM, LPARAM)
{
	// The user-defined WM_USER_CHANGE_OBJECT_PROPS message is sent
	// by the modal CModalShapePropSheet when the user chooses Apply Now,
	// or by the modeless CModelessShapePropSheet when the user
	// changes any setting in a property page.


	return 0;
}

LRESULT CTopoXGISView::OnTableProcess(WPARAM wParam, LPARAM lParam)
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

void CTopoXGISView::OnMapobjectAddshape()
{
	CPointArray pa;
	gcroot<System::Type^> myEnum (CMapData::ShpfileType::typeid);
	CXYZCollector xyzc(myEnum, pa);

	long pixelSize = 1;
	long Color = 0;
	BOOL fill = FALSE;
	const int NumPoints = xyzc.m_pa.GetSize();
	int hHandle = m_map.NewDrawing((long)tkDrawReferenceList::dlSpatiallyReferencedList);
	//FillLegendView(CStringArray& sa);
	if (xyzc.DoModal() == IDOK)
	{
		switch (xyzc.m_enumNumber)
		{
		case CMapData::ShpfileType::SHP_NULLSHAPE:
			;
			break;
		case CMapData::ShpfileType::SHP_POINT:
		{
			CPointDataObj * po;
			for (int i = 0; i < NumPoints; i++)
			{
				po = xyzc.m_pa[i];
				double y = s2d(po->Northing);
				double x = s2d(po->Easting);
				m_map.DrawPoint(x, y, pixelSize, Color);
			}
		}
		break;
		case CMapData::ShpfileType::SHP_POLYLINE:
		case CMapData::ShpfileType::SHP_POLYGON:
		break;
		{
			CPointDataObj * po;
			VARIANT *xPoints = new VARIANT();
			VARIANT *yPoints = new VARIANT();

			if (NumPoints != 0)
			{
				xPoints->vt = VT_ARRAY | VT_VARIANT;
				yPoints->vt = VT_ARRAY | VT_VARIANT;
				{
					SAFEARRAYBOUND sab[1];
					sab[0].lLbound = 1; sab[0].cElements = NumPoints;
					xPoints->parray = SafeArrayCreate(VT_VARIANT, 1, sab);
					yPoints->parray = SafeArrayCreate(VT_VARIANT, 1, sab);
				}

				// Fill safearray with some values...
				for (int i = 0; i<NumPoints; i++) {// Title headers first
					// Create entry value for (i)
					po = xyzc.m_pa[i];
					VARIANT tmp;
					tmp.vt = VT_R8;// will always come as double
					tmp.dblVal = s2d(po->Easting);
					// Add to safearray...
					long index = i + 1;
					SafeArrayPutElement(xPoints->parray, &index, (void *)&tmp);
					
					tmp.vt = VT_R8;// will always come as double
					tmp.dblVal = s2d(po->Northing);
					// Add to safearray...
					index = i + 1;
					SafeArrayPutElement(yPoints->parray, &index, (void *)&tmp);
				}
			}
			m_map.DrawPolygon (xPoints, yPoints, NumPoints, Color, fill);
			VariantClear(xPoints);
			VariantClear(yPoints);
		}
		break;
		case CMapData::ShpfileType::SHP_MULTIPOINT:
			;
			break;
		case CMapData::ShpfileType::SHP_POINTZ:
			;
			break;
		case CMapData::ShpfileType::SHP_POLYLINEZ:
			;
			break;
		case CMapData::ShpfileType::SHP_POLYGONZ:;
			;
			break;
		case CMapData::ShpfileType::SHP_POINTM:
			;
			break;
		case CMapData::ShpfileType::SHP_POLYLINEM:
			;
			break;
		case CMapData::ShpfileType::SHP_POLYGONM:
			;
			break;
		case CMapData::ShpfileType::SHP_MULTIPOINTM:
			;
			break;
		case CMapData::ShpfileType::SHP_MULTIPATCH:
			;
			break;
		}
	}
	// TODO: Add your command handler code here
}


void CTopoXGISView::OnUpdateMapobjectAddshape(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}


void CTopoXGISView::OnMapobjectRemshape()
{
	// TODO: Add your command handler code here
}


void CTopoXGISView::OnUpdateMapobjectRemshape(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}


void CTopoXGISView::OnMapobjectCreatenew()
{
	// TODO: Add your command handler code here
}

void CTopoXGISView::OnUpdateMapobjectCreatenew(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}

void CTopoXGISView::OnMapobjectInsertshape()
{
	// TODO: Add your command handler code here
}

void CTopoXGISView::OnUpdateMapobjectInsertshape(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}
/*
int CTopoXGISView::AddNamesFromEnum(Type^ myenum, CComboBox& box)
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

void CTopoXGISView::OnClearAllLayers()
{
	// TODO: Add your command handler code here
}

void CTopoXGISView::OnUpdateClearAllLayers(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}

void CTopoXGISView::OnPrintmap()
{
		// TODO: Add your command handler code here
		CTopoGraphicxGISApp* pApp = static_cast<CTopoGraphicxGISApp*>(::AfxGetApp());

		CDrawDoc* pLoutDoc = static_cast<CDrawDoc*>(pApp->m_pLoutTemplate->CreateNewDocument());
		pLoutDoc->SetTitle(_T("TopoLoutDoc.tLT"));
		CFrameWnd* pFrame = pApp->m_pLoutTemplate->CreateNewFrame(pLoutDoc, NULL);
		pApp->m_pLoutTemplate->InitialUpdateFrame(pFrame, pLoutDoc);
		if (pLoutDoc)
		{
			pLoutDoc->m_loutMap = &m_map;
			pLoutDoc->m_SelExtents = m_SelExtents;
		}
//		m_SelExtents->Release();

		//		m_pApp->OpenMapLayout(&m_map);
/*
	LPDISPATCH extents = m_map.get_Extents();
	IExtents ^box = nullptr;
	extents->QueryInterface(IID_IExtents, (void**)&box);
	if (box == nullptr)
	{
	}
	double *left, *right, *bottom, *top, *nv;
	box->GetBounds(left, bottom, nv, right, top, nv);
	extents->Release();
	*/
	// TODO: Add your command handler code here
}

BOOL CTopoXGISView::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add your specialized code here and/or call the base class

	return CWinFormsView::OnNotify(wParam, lParam, pResult);
}

void CTopoXGISView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	// TODO: Add your specialized code here and/or call the base class
	CWinFormsView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}
