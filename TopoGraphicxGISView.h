//namespace TopoGraphicxGIS {

// TopoGraphicxGISView.h : interface of the CTopoGraphicxGISView class
//

#pragma once

#include "resource.h"
#include "afxcoll.h"
#include "CDMap.h"
#include "MapData.h"
#include "CoorInput.h"
#include "PointDataInput.h"
#include "BingAPIKey.h"
#include <vector>
enum SURVEYPOINTMARKERS { zeroth_order, second_order, third_order, pb_points, rs_pillars, trig_points, local_origin_pillars, constr_pillars };


#ifdef _DEBUG
#import "C:\\TopoGraphicxGIS20\\Debug\\ProjectionViewerLib.tlb"  
#elif NDEBUG
#import "C:\\TopoGraphicxGIS20\\Release\\ProjectionViewerLib.tlb"
#endif

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace _MapWinGIS;
using namespace System;
using namespace System::Runtime::InteropServices;
using namespace ProjectionViewerLib;

class CAttributeTable;
class CMainFrame;
class CTopoGraphicxGISDoc;
class CPoint3d;

class CTopoGraphicxGISView : public CFormView
{
protected: // create from serialization only
	DECLARE_DYNCREATE(CTopoGraphicxGISView)

	CTopoGraphicxGISView();

public:
	enum{ IDD = IDD_TOPOGRAPHICXVIEW };
// Attributes
private:
	bool m_ProjectionLibActive;
	/// <summary>
	/// Reprojects the specified vector layer.
	/// </summary>
IShapefilePtr Reproject(IShapefilePtr fsSource, IGeoProjectionPtr newProjection, CString saveAsFilename);

	/// <summary>
	/// Reprojects a grid
	/// </summary>
IGridPtr Reproject(IGridPtr grid, IGeoProjectionPtr newProjection, CString saveAsFilename);

	/// <summary>
	/// Reprojects image
	/// </summary>
IImagePtr Reproject(IImagePtr image, IGeoProjectionPtr newProjection, CString saveAsFilename);

	/// <summary>
	/// Returns new filename and ensures that such file doesn't exist. Adds postfix if necessary.
	/// </summary>
static CString GetSafeNewName(CString filename);

/// <summary>
/// Gets filename with correct projection suffix included in it.
/// </summary>
/// <remarks>It's used to search for substitute file, or to create reprojected file</remarks>
static System::String^ FilenameWithProjectionSuffix(System::String^ filename, IGeoProjectionPtr oldProjection, IGeoProjectionPtr newProjection);
/// <summary>
/// Projection name is written as suffix to the filename in case of reprojection.
/// Let's try to find file with the same name, but correct suffix for projection.
/// It's assumed here that projection for the layer passed doesn't match the project one.
/// </summary>
//static bool SeekSubstituteFile(IShapefilePtr layer, IGeoProjectionPtr targetProjection, IShapefilePtr newLayer);

IShapefilePtr CreateLines(POINTF p1, POINTF p2);
public:
	CMainFrame* m_pWnd;
	CTopoGraphicxGISApp* m_pApp;
	CTopoGraphicxGISDoc* m_pDoc;
	CTopoGraphicxGISDoc* GetDocument() const;

	CString m_strFilePath;
    CDMap m_map;
	CMenu m_menuPopup;
	CMenu m_tileMenu;
    CMFCMenuButton m_btnMenu;
	UINT m_nMenuID;
	CArray<CPoint3d, CPoint3d&> ArrayP3d;

	CMapData* m_pMapData;
	IDispatch *pMapWinGISOcx;
	_MapWinGIS::ShpfileType m_ShapefileType;
	int m_GeometryType;
	int m_nProjectionType;
	CStringArray m_Prompts;
	LPDISPATCH m_SelExtents;
//	_MapWinGIS::IExtentsPtr extents;
	// coordinates of layer extent
	double m_pxMax, m_pxMin, m_pyMax, m_pyMin;
	// no of added layers
	long m_NumberOfLayers;
	// Array of field IDs
	CWordArray m_fldID;
	CStringArray m_FieldTypes;
	CStringArray m_FieldNames;
	CWordArray m_Precision;
	CWordArray m_FieldWidth;
	IShapeDrawingOptionsPtr m_options;
	IShapeEditorPtr m_shapeEditor;
	IMeasuringPtr m_Measuring;
	bool m_useProjViewLib;
	bool m_ShowArea, m_ShowBearing, m_ShowDistance;
	int m_nAngleFormat, m_DistanceUnit;
	CMFCShellListCtrl m_wndList;
    IShapefilePtr _sf;
    IGlobalSettingsPtr m_globalSettings;
	LPDISPATCH m_tiles;
	BOOL	m_bHeader;
	long m_measuringType;
	bool m_IsDistanceMeasuring;
	bool m_IsAreaMeasuring;
	long m_nTileProvider;
	ITileProvidersPtr m_TileProviders;
	void AddShapes(CArray<CPoint3d, CPoint3d&> *ArrayP3d);
	int CreateGerericShapefile(System::String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType = 1, bool ToExistingShapeFile = false);
	void CTopoGraphicxGISView::CreateShapeFileFD(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType, bool ToExistingShapeFile = false);

	int CreatePlotsShapeFile(System::String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType=1, bool ToExistingShapeFile = false);

	int CreatePointIDShapeFile(System::String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType = 1, bool ToExistingShapeFile = false);

	int CreateAreaShapeFile(System::String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType = 1, bool ToExistingShapeFile = false);

	int CreateDetailsShapeFile(System::String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType = 1, bool ToExistingShapeFile = false);

	//void CreatePolyShapefile(System::String^ docpath, ArrayList^ pointID,  ArrayList^ bp, List<double>^ x, List<double>^ y, int shapeType=1, bool ToExistingShapeFile = false);

	void OnDrawing(CPoint3d* p3d, int nPoints,  unsigned long colour,bool fill, bool ToExistingShapeFile = false);
	void OnDrawingToMapD(std::vector<CPoint3d>& input, int nPoints, unsigned long colour, bool fill, bool ToExistingShapeFile = false);
	void OnDrawingToMapD(CPoint3d* p3d, int nPoints, unsigned long colour, bool ToExistingShapeFile = false);
	void OnDrawingToMap(CPoint3d* p3d, int nPoints, unsigned long colour, bool fill, bool ToExistingShapeFile = false);
	int mapGridLines(CDMap& map, float x1, float y1, float x2, float y2, int nColor);
    int mapBorder(CDMap& map, double x1, double y1, double x2, double y2, int nColor);
	UINT DoMouseDownEvent(double x, double y);
	void DoKeyboardEvent(UINT16 code);
	BOOL GetUtmCoords(double lat, double lon);
	VARIANT_BOOL m_chkShowLength;
	VARIANT_BOOL m_chkShowTotalLength;
	VARIANT_BOOL m_chkShowPoints;
	VARIANT_BOOL m_chkShowPointLabels;
	VARIANT_BOOL m_chkShowBearing;
    VARIANT_BOOL m_Persistence;
	int m_inputNo;
    BOOL m_markPoints;
	BOOL m_collectPointsXYZ;
	long m_cboLengthUnits;
	long m_udLengthPrecision;
	long m_cboAreaUnits;
	long m_udAreaPrecision;
	long m_cboBearingType;
	long m_udBearingPrecision;
	long m_cboAngleFormat;
	UINT m_clpLineColor;
	UINT m_clpFillColor;
	UINT m_fillTransparency;
	UINT m_cboLineStyle;

	long m_epsgCode;
	CString m_WKT;
	long m_layerHandle;
	IUndoListPtr m_udList;
	void LoadLayers();
	LayerType get();
	void* OpenLayerObject(CString Filename);
	CString  OpenLayerFile(BOOL filemustExist = true);
	CString  OpenGridFile(BOOL filemustExist = true);
	CString  OpenImageFile(BOOL filemustExist = true);
    long m_pointNameID;
    long m_pointDescID;
    long m_pointXID;
    long m_pointYID;
    CAttributeTable* m_attributeTable;
    CCoorInput* m_coorInput;
	CPointDataInput* m_dpInput;
	void MarkPoints();
 //   void MarkPoints2();
    IImagePtr OpenMarker(CString dataPath);
    void ZoomToValues();
    void OnButtonClick();
    void OnItemClicked(Object^ sender, EventArgs^ e);

	void AddLayerLegend(CString filePath);

public:

// Overrides
public:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
public:

//virtual void OnProjectionSetparameters( System::Object^ sender, System::EventArgs^ e );
void OnProjectionSetparameters( );


virtual ~CTopoGraphicxGISView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	void PopulateProvidersMenu();
	long SafeCursor(long newCursor);
	void RestoreCursor();
	long m_oldCursor;
	long m_curCursor;

	void ToolsPrintLayoutlaunch();
	void ConversionsToGeo(double& easting, double& northing, int To);
	void ConversionsToProj(double& lat, double& lon, double& easting, double& northing);
	bool m_ConvertToLatLon;
	bool m_bEndMouseResponse;
	CStringArray m_layerAtribute;
	_MapWinGIS::ShpfileType GetShapeType(CString pointId);
	void AddingLayerLegend(long layerHandle);
	bool m_ProjectionIsSet;
	void MapobjectAddlayer(CString layerPath);
	bool isLoadingArchive;
	DECLARE_MESSAGE_MAP()
public:
	void SetPageSize(CSize size);
    void LayerAddedMap1(long LayerHandle);
    void LayerRemovedMap1(long LayerHandle, BOOL fromRemoveAllLayers);
    void BeforeLayersMap1(long hDC, long xMin, long xMax, long yMin, long yMax, long* Handled);
    void AfterShapeEditMap1(long Operation, long LayerHandle, long ShapeIndex);
    void BeforeDeleteShapeMap1(long target, long* Cancel);
    void BeforeShapeEditMap1(long LayerHandle, long ShapeIndex, long* Cancel);
    void ChooseLayerMap1(double xProj, double yProj, long* LayerHandle);
	void MouseDownMap1(short Button, short Shift, long x, long y);
	void MouseMoveMap1(short Button, short Shift, long x, long y);
	void MouseUpMap1(short Button, short Shift, long x, long y);
	void SelectBoxFinalMap1(long left, long right, long bottom, long top);
	void AfterLayersMap1(long hDC, long xMin, long xMax, long yMin, long yMax, long* Handled);
	void ExtentsChangedMap1();
	void SelectionWorks(long LayerHandle);
	void FileDroppedMap1(LPCTSTR Filename);
	void SelectionChangedMap1(long LayerHandle);
	void SelectBoxDragMap1(long left, long right, long bottom, long top);
	void GridOpenedMap1(long LayerHandle, LPCTSTR gridFilename, long bandIndex, BOOL isUsingProxy);
	void LayerReprojectedMap1(long LayerHandle, BOOL Success);
	void LayerReprojectedIncompleteMap1(long LayerHandle, long NumReprojected, long NumShapes);
	void ProjectionMismatchMap1(long LayerHandle, long* cancelAdding, long* Reproject);
	// Event Handlers
	afx_msg void OnFileOpen();
	virtual void OnInitialUpdate(); // called first time after construct
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
	afx_msg void OnSetMapExtents();
	afx_msg void OnUpdateSetMapExtents(CCmdUI* pCmdUI);
	afx_msg void OnToolCalculator();
	afx_msg void OnFilePrint();
	afx_msg void OnExportToexcelworkshop();
	afx_msg void OnUpdateExportToexcelworkshop(CCmdUI* pCmdUI);
	afx_msg void OnEditCopy();
	afx_msg void OnUpdateEditCopy(CCmdUI *pCmdUI);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnHelpKeyboardmap();
	afx_msg void OnMapobjectAddgrid();
	afx_msg void OnMapobjectAddimage();
	afx_msg void OnMapobjectAddlayer();
	afx_msg void OnMapobjectRemlayer();
	afx_msg void OnMapobjectSetmapscale();
	afx_msg void OnMapobjectAddrasterlayer();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnZoomPan();
	afx_msg void OnZoomOut();
	afx_msg void OnZoomIn();
	afx_msg void OnZoomExtent();
	afx_msg void OnZoomSelected();
	afx_msg void OnZoomPrevious();
	afx_msg void OnZoomNext();
	afx_msg void OnZoomLayer();
	afx_msg void OnZoomSelect();
	afx_msg void OnZoomTopoint();
	afx_msg void OnZoomArrow();
	afx_msg void OnToolsLoadparceldata();
    afx_msg LRESULT OnTilesProvider(WPARAM wParam, LPARAM lParam);
 //   afx_msg void OnUpdateTilesProvider(CCmdUI *pCmdUI);
	afx_msg void OnPanelLegend();
	afx_msg void OnUpdatePanelLegend(CCmdUI *pCmdUI);
	afx_msg void OnPanelMappreview();
	afx_msg void OnUpdatePanelMappreview(CCmdUI *pCmdUI);
	afx_msg void OnPanelScalebar();
	afx_msg void OnUpdatePanelScalebar(CCmdUI *pCmdUI);
	afx_msg void OnMeasureDistance();
	afx_msg void OnMeasureArea();
	afx_msg void OnUpdateMeasureDistance(CCmdUI *pCmdUI);
	afx_msg void OnUpdateMeasureArea(CCmdUI *pCmdUI);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnDrawLine();
    afx_msg void OnDrawRectangle();
    afx_msg void OnDrawCircle();
	afx_msg void OnDrawPolyline();
	afx_msg void OnDrawPolygon();
	afx_msg void OnDrawPoint();
	afx_msg void OnMeasuringUndopoint();
	afx_msg void OnMeasuringSettings();
	afx_msg void OnMeasShowlength();
	afx_msg void OnUpdateMeasShowlength(CCmdUI *pCmdUI);
	afx_msg void OnMeasShowbrg();
	afx_msg void OnUpdateMeasShowbrg(CCmdUI *pCmdUI);
	afx_msg void OnUnitLength();
	afx_msg void OnUpdateUnitLength(CCmdUI *pCmdUI);
	afx_msg void OnSelectByRect();
	afx_msg void OnSelectByPoly();
	afx_msg void OnUpdateSelectByRect(CCmdUI *pCmdUI);
	afx_msg void OnUpdateSelectByPoly(CCmdUI *pCmdUI);
	afx_msg void OnAngleformat();
	afx_msg void OnUpdateAngleformat(CCmdUI *pCmdUI);
//	afx_msg void OnAngleformatMinutes();
//	afx_msg void OnUpdateAngleformatMinutes(CCmdUI *pCmdUI);
	afx_msg LRESULT OnDataPlot(WPARAM wParam, LPARAM lParam);
	afx_msg void OnTilesProviderRange(UINT nID);
	afx_msg void OnUpdateTilesProviderRange(CCmdUI *pCmdUI);
	afx_msg void OnScaleSelection(UINT nID);
	afx_msg void OnUpdateScaleSelection(CCmdUI *pCmdUI);
	afx_msg void OnMeasuringPersistence();
	afx_msg void OnUpdateMeasuringPersistence(CCmdUI *pCmdUI);
	afx_msg void OnZoomNone();
	afx_msg void OnUpdateZoomNone(CCmdUI *pCmdUI);
	afx_msg LRESULT OnChangeObjectProps(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnZoomPercent(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnZoomSettings(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnShapePlotting(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT GeometriesPlotting(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT RoadTypesPlotting(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnPointZoomToPoint(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnApplyMapSettings(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnTransPlot(WPARAM wp, LPARAM lp);
	afx_msg void OnMapobjectAddshape();
	afx_msg void OnUpdateMapobjectAddshape(CCmdUI *pCmdUI);
	afx_msg void OnMapobjectRemshape();
	afx_msg void OnUpdateMapobjectRemshape(CCmdUI *pCmdUI);
	afx_msg void OnMapobjectCreatenew();
	afx_msg void OnUpdateMapobjectCreatenew(CCmdUI *pCmdUI);
	afx_msg void OnMapobjectInsertshape();
	afx_msg void OnUpdateMapobjectInsertshape(CCmdUI *pCmdUI);
	afx_msg void OnClearAllLayers();
	afx_msg void OnUpdateClearAllLayers(CCmdUI *pCmdUI);
	afx_msg void OnToolsProjection();
	afx_msg void OnUpdateToolsProjection(CCmdUI *pCmdUI);
	afx_msg void OnPrintmap();
	afx_msg void OnUpdatePrintmap(CCmdUI *pCmdUI);
	afx_msg void OnCollectpointxyz();
	afx_msg void OnBtnListxyz();
	afx_msg void OnUpdateBtnListxyz(CCmdUI *pCmdUI);
	afx_msg void OnUpdateCollectpointxyz(CCmdUI *pCmdUI);
	afx_msg void OnBtnPointlistMode();
	afx_msg void OnBtnCoordinates();
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
    afx_msg void OnUndo();
    afx_msg void OnMapobjMarkedPoints();
    afx_msg void OnMapobjectEditshape();
    afx_msg void OnRibShowAttributetable();
    afx_msg void OnDataPlot();
    afx_msg void OnUpdateDataPlot(CCmdUI *pCmdUI);
    afx_msg void OnBtnPlotpoint();
    afx_msg void OnUpdateBtnPlotpoint(CCmdUI *pCmdUI);
    afx_msg void OnUpdateMapobjectAddgrid(CCmdUI *pCmdUI);
    afx_msg void OnUpdateMapobjectAddimage(CCmdUI *pCmdUI);
    afx_msg void OnUpdateMapobjectAddrasterlayer(CCmdUI *pCmdUI);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnBtnIdentity();
    afx_msg void OnUpdateBtnIdentity(CCmdUI *pCmdUI);
    afx_msg void OnMapRedo();
    afx_msg void OnUpdateMapRedo(CCmdUI *pCmdUI);
    afx_msg void OnMapUndo();
    afx_msg void OnUpdateMapUndo(CCmdUI *pCmdUI);
    afx_msg void OnBtnTiles();
    afx_msg void OnUpdateBtnTiles(CCmdUI *pCmdUI);
	afx_msg void OnEditExitcursor();
	afx_msg void OnZoomMaxextent();
	afx_msg void OnMapobjectAddvectorlayer();
	afx_msg void OnMapobjectAddlayerFromdb();
	afx_msg void OnObjectFillColor();

    DECLARE_EVENTSINK_MAP()
	afx_msg LRESULT OnProjectionSelected(WPARAM wParam, LPARAM lParam);
	//void OnProjectionSelected(const _variant_t & sender, IProjectionEventArgs* e);

	afx_msg void OnLegopSavelayerStyle();
	afx_msg void OnLegopLoadlayerstyle();
	afx_msg void OnLegopOpenfilelocation();
	afx_msg void OnLayerProperties();
	afx_msg void OnEditormenuParalleltothis();
	afx_msg void OnEditormenuPerpendiculartothis();
	afx_msg void OnHighlightingAlllayers();
	afx_msg void OnHighlightingCurrentlayer();
	afx_msg void OnHighlightingNolayer();
	afx_msg void OnEditormenuFinishoperations();
	afx_msg void OnEditormenuClearsnaplines();
	afx_msg void OnEditormenuCancel();
	afx_msg void OnSnaptotargetsVertices();
	afx_msg void OnSnaptotargetsSegments();
	afx_msg void OnSnaptotargetsLinesandsegments();
	afx_msg void OnSnapsourcesAlllayers();
	afx_msg void OnSnapsourcesCurrentlayer();
	afx_msg void OnSnapsourcesNolayer();
	afx_msg void OnSnappingAutoclearsnaplines();
	afx_msg void OnEditormenuBearingfromthis();
	afx_msg void OnEditormenuDistancefromthis();
	afx_msg void OnEditormenuUndopoint();
	afx_msg void OnAddshapeShowbearing();
	afx_msg void OnAddshapeShowdistance();
	afx_msg void OnAngleformatDegrees33252();
	afx_msg void OnAngleformatMinutes33253();
	afx_msg void OnAngleformatSeconds33254();
	afx_msg void OnDistanceunitMetric();
	afx_msg void OnDistanceunitAmerican();
	afx_msg void OnAddshapeShowarea();
	afx_msg void OnAngleformatRadians33260();
	afx_msg void OnAngleformatRadians();
	afx_msg void OnUpdateAddshapeShowbearing(CCmdUI *pCmdUI);
	afx_msg void OnUpdateAddshapeShowdistance(CCmdUI *pCmdUI);
	afx_msg void OnUpdateAddshapeShowarea(CCmdUI *pCmdUI);
	afx_msg void OnUpdateAngleformatDegrees33252(CCmdUI *pCmdUI);
	afx_msg void OnUpdateAngleformatSeconds33254(CCmdUI *pCmdUI);
	afx_msg void OnUpdateAngleformatRadians(CCmdUI *pCmdUI);
	afx_msg void OnUpdateAngleformatMinutes33253(CCmdUI *pCmdUI);
	afx_msg void OnUpdateDistanceunitMetric(CCmdUI *pCmdUI);
	afx_msg void OnUpdateDistanceunitAmerican(CCmdUI *pCmdUI);
	void DblClickMap1();
	afx_msg void OnChkComlib();
	afx_msg void OnCheckSurface();
	afx_msg void OnUpdateChkComlib(CCmdUI *pCmdUI);
//	afx_msg void OnHelpTopographicxhelp();
	afx_msg void OnHelpTopographicxhelp();
	afx_msg void OnExportTokml();
	afx_msg void OnBtnTokml();
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrintPreview(CDC* pDC, CPrintInfo* pInfo, POINT point, CPreviewView* pView);
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnDraw(CDC* /*pDC*/);
	afx_msg void OnFilePrintPreview();
	afx_msg void OnFilePrintSetup();
	afx_msg void OnBtnExpress();
	afx_msg void OnBtnRuralroad();
	afx_msg void OnBtnImpfromcsv();
	afx_msg void OnZoomPoint();
	afx_msg void OnBtnPoint();
	afx_msg void OnBtnSelect();
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
};


#ifndef _DEBUG  // debug version in TopoGraphicxGISView.cpp
inline CTopoGraphicxGISDoc* CTopoGraphicxGISView::GetDocument() const
   { return reinterpret_cast<CTopoGraphicxGISDoc*>(m_pDocument); }
#endif
//}

