
// TopoXGISView.h : interface of the CTopoXGISView class
//

#pragma once

#include "resource.h"
#include "afxcoll.h"
#include "CDMap.h"
#include "MapData.h"


using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWinGIS;
using namespace System;
using namespace System::Runtime::InteropServices;


class CTopoXGISView : public CWinFormsView
{
protected: // create from serialization only
	DECLARE_DYNCREATE(CTopoXGISView)

	CTopoXGISView();

public:
//	enum{ IDD = IDD_TOPOGRAPHICXVIEW };
// Attributes
public:
	CMainFrame* m_pWnd;
	CTopoGraphicxGISApp* m_pApp;
	CTopoXGISDoc* m_pDoc;
	CTopoXGISDoc* GetDocument() const;

	CString m_strFilePath;
    CDMap m_map;
	CMenu m_menuPopup;
	CMapData* m_pMapData;
	IDispatch *pMapWinGISOcx;
	CMapData::ShpfileType m_GeometryType;
	LPDISPATCH m_SelExtents;

	int CreateGerericShapefile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y);

	int CreatePlotsShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y);

	int CreatePointIDShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y);

	int CreateAreaShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y);

	int CreateDetailsShapeFile(String^ docpath, ArrayList^ pointID, ArrayList^ bp, List<double>^ x, List<double>^ y);

	//LPDISPATCH m_Measuring;
//	static IMeasuringPtr m_Measuring;
	VARIANT_BOOL m_chkShowLength;
	VARIANT_BOOL m_chkShowTotalLength;
	VARIANT_BOOL m_chkShowPoints;
	VARIANT_BOOL m_chkShowPointLabels;
	VARIANT_BOOL m_chkShowBearing;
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
	int layerHandle;
	void LoadLayers();
	CString  OpenLayerFile();
	CString  OpenGridFile();
	CString  OpenImageFile();
	void AddLayerLegend(CString filePath);
	void OnDrawing(CPoint3d* p3d, int PlotType, int nPoints, long pw,  unsigned long colour,bool fill);
	void OnDrawingToMapD(CPoint3d* p3d, int PlotType, int nPoints, long pw,  unsigned long colour,bool fill);
	void OnDrawingToMap(CPoint3d* p3d, int PlotType, int nPoints, long pw,  unsigned long colour,bool fill);
    int mapGridLines(CDMap& map, float x1, float y1, float x2, float y2, int nColor);
    int mapBorder(CDMap& map, double x1, double y1, double x2, double y2, int nColor);
//	int AddNamesFromEnum(Type^ myenum, CComboBox& box);

public:

// Overrides
public:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

public:
	afx_msg void OnFileOpen();
	virtual void OnInitialUpdate(); // called first time after construct
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);

	afx_msg void OnToolCalculator();
	afx_msg void OnFilePrint();
	afx_msg void OnExportToexcelworkshop();
	afx_msg void OnUpdateExportToexcelworkshop(CCmdUI *pCmdUI);
protected:
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnHelpKeyboardmap();
	afx_msg void OnMapobjectAddgrid();
	afx_msg void OnMapobjectAddimage();
	afx_msg void OnMapobjectAddlayer();
	afx_msg void OnMapobjectRemlayer();
	afx_msg void OnMapobjectSetmapscale();
	afx_msg void OnMapobjectAddrasterlayer();

// Implementation
public:
//virtual void OnProjectionSetparameters( System::Object^ sender, System::EventArgs^ e );
void OnProjectionSetparameters( );


virtual ~CTopoXGISView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	void ConversionsToGeo(double& easting, double& northing, int To);
	void ConversionsToProj(double& lat, double& lon, double& easting, double& northing);
	void CreatePolyShapefile(System::String^ docpath, ArrayList^ pointID,  ArrayList^ bp, List<double>^ x, List<double>^ y);

public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	bool m_ConvertToLatLon;
	CStringArray m_layerAtribute;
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
	afx_msg void OnToolsProjection();
    afx_msg void OnToolsTileprovider();
    afx_msg void OnUpdateToolsTileprovider(CCmdUI *pCmdUI);
	afx_msg void OnPanelLegend();
	afx_msg void OnUpdatePanelLegend(CCmdUI *pCmdUI);
	afx_msg void OnPanelMappreview();
	afx_msg void OnUpdatePanelMappreview(CCmdUI *pCmdUI);
	afx_msg void OnPanelScalebar();
	afx_msg void OnUpdatePanelScalebar(CCmdUI *pCmdUI);
	afx_msg void OnMeasureDistance();
	afx_msg void OnMeasureArea();
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnDrawLine();
    afx_msg void OnDrawRectangle();
    afx_msg void OnDrawCircle();
    afx_msg void OnDrawPolyline();
    afx_msg void OnDrawPoint();
    DECLARE_EVENTSINK_MAP()
    void LayerAddedMap1(long LayerHandle);
    void LayerRemovedMap1(long LayerHandle, BOOL fromRemoveAllLayers);
	afx_msg void OnMeasuringUndopoint();
	afx_msg void OnMeasShowlength();
	afx_msg void OnUpdateMeasShowlength(CCmdUI *pCmdUI);
	afx_msg void OnMeasShowbrg();
	afx_msg void OnUpdateMeasShowbrg(CCmdUI *pCmdUI);
	afx_msg void OnUnitLength();
	afx_msg void OnUpdateUnitLength(CCmdUI *pCmdUI);
//	afx_msg void OnUnitAmerican();
//	afx_msg void OnUpdateUnitAmerican(CCmdUI *pCmdUI);
	afx_msg void OnAngleformat();
	afx_msg void OnUpdateAngleformat(CCmdUI *pCmdUI);
	afx_msg void OnAngleformatMinutes();
	afx_msg void OnUpdateAngleformatMinutes(CCmdUI *pCmdUI);
	afx_msg void OnAngleformatSeconds();
	afx_msg void OnUpdateAngleformatSeconds(CCmdUI *pCmdUI);
	afx_msg void OnMeasuringPersistence();
	afx_msg void OnUpdateMeasuringPersistence(CCmdUI *pCmdUI);
	afx_msg void OnMeasuringSettings();
	void MouseDownMap1(short Button, short Shift, long x, long y);
	void MouseMoveMap1(short Button, short Shift, long x, long y);
	void MouseUpMap1(short Button, short Shift, long x, long y);
	afx_msg void OnZoomNone();
	afx_msg void OnUpdateZoomNone(CCmdUI *pCmdUI);
	afx_msg LRESULT OnChangeObjectProps(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnPropertyGroup(WPARAM wParam, LPARAM lParam);
	afx_msg void OnMapobjectAddshape();
	afx_msg void OnUpdateMapobjectAddshape(CCmdUI *pCmdUI);
	afx_msg void OnMapobjectRemshape();
	afx_msg void OnUpdateMapobjectRemshape(CCmdUI *pCmdUI);
	afx_msg void OnMapobjectCreatenew();
	afx_msg void OnUpdateMapobjectCreatenew(CCmdUI *pCmdUI);
	afx_msg void OnMapobjectInsertshape();
	afx_msg void OnUpdateMapobjectInsertshape(CCmdUI *pCmdUI);
	afx_msg LRESULT OnTableProcess(WPARAM wParam, LPARAM lParam);
	afx_msg void OnClearAllLayers();
	afx_msg void OnUpdateClearAllLayers(CCmdUI *pCmdUI);
	afx_msg void OnUpdateToolsProjection(CCmdUI *pCmdUI);
	afx_msg void OnPrintmap();
	void SelectBoxFinalMap1(long left, long right, long bottom, long top);
	afx_msg void OnCollectpointxyz();
	afx_msg void OnBtnListxyz();
	afx_msg void OnUpdateBtnListxyz(CCmdUI *pCmdUI);
	afx_msg void OnUpdateCollectpointxyz(CCmdUI *pCmdUI);
	afx_msg void OnBtnPointlistMode();
	afx_msg void OnBtnCoordinates();
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	void AfterLayersMap1(long hDC, long xMin, long xMax, long yMin, long yMax, long* Handled);
	void ExtentsChangedMap1();
	void FileDroppedMap1(LPCTSTR Filename);
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
};

#ifndef _DEBUG  // debug version in TopoGraphicxGISView.cpp
inline CTopoXGISDoc* CTopoXGISView::GetDocument() const
   { return reinterpret_cast<CTopoXGISDoc*>(m_pDocument); }
#endif
