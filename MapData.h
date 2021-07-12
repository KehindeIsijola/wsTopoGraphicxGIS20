#pragma once
//using namespace MapWinGIS;
//using namespace System;

public enum LayerType
{
	ltInvalid = -1,
	ltUndefined = 0,
	ltVector = 1,
	ltRaster = 2,
	ltShapefile = 3,
	ltWmsLayer = 4,
	ltImage = 5
};

class CMapData
{
	public:
		CMapData();
		CMapWordToPtr enumStringsMap;

	struct SHOW {   // Declare SHOW struct type
			static bool ShowPoints;
			static bool ShowPointLabels;
			static bool ShowBearing;
			static bool ShowLength;
			static bool ShowTotalLength;
			static bool ShowArea;
			static bool ShowMapCoordinates;
			static /*MapWinGIS::tkCoordinatesDisplay*/ long _coordinatesDisplay;
			static bool ShowEditorCoordinates;
			static bool ShowScaleBar;
			static bool ShowZoombar;
			static bool ShowRedrawTime;
	} Show;
/*
	struct VISIBILITY {   // Declare visible field
		static bool PointsIsVisible;
		static bool PointLabelsIsVisible;
		 static bool BearingIsVisible;
		 static bool LengthIsVisible;
		 static bool TotalLengthIsVisible;
		 static bool AreaIsVisible;
		 static bool EditorCoordinatesIsVisible;
		 static bool ScaleBarIsVisible;
		 static bool ZoombarIsVisible;
		 static bool RedrawTimeIsVisible;
		 static bool MapCoordinatesIsVisible;
	} Visible;
	*/
	struct ANGLE {  

		static int AngleFormat;
		static int BearingType;

	} Angle;
  
	struct UNITS {
		static int AreaUnit;
		static int LengthUnit;
		static int AngleUnit;
		static int MapAngleUnit;
		static int ScalebarUnit;
	} Units;

public:
	struct PRECISION {   // Declare precision bit field
		static int AnglePrecision;
		static int LengthPrecision;
		static int AreaPrecision;
		static int MapAnglePrecision;
	} Precision;

	struct PROXYADD {
		static DWORD ProxyAdd;
		static DWORD Port;
	} Address;

	struct COLOR {   // Declare Color field
		static COLORREF FillColor;
		static COLORREF LineColor;
		static COLORREF FillTransparency;
		static COLORREF BackColour;
	} Color;

	struct STYLES {   // Declare styles field
		static int LineWidth;
		static int LineStyle;
		static int ZoomBehaviour;
		static int AnimationOnZooming;
		static int InertiaOnPanning;
		static int ReuseTileBuffer;
		static int ZoomBoxStyle;
		static int MouseWheelDirection;
		static int ResizeBehaviour;
	// projection
	    static int ProjectionMismatch;
		static int ProjectionAbsence;
	} Styles;
public:
	static CString BingApiKey;
	static CString GetBingApiKey();
	void SetBingApiKey(CString key);
	static LONGLONG GetIPAdd(int i0 = 127, int i1 = 0, int i2 = 0, int i3 = 1, int i4 = 8080);

	int /*const*/ m_AngleFormat;
	int /*const*/ m_FillType;
	int /*const*/ m_RasterRendering;
	int /*const*/ m_GradientType;
	int /*const*/ m_PointSymbolType;
	int /*const*/ m_GradientBounds;
	int /*const*/ m_VertexType;
	int /*const*/ m_LineStyle;
	int /*const*/ m_LineType;
	int /*const*/ m_LineWidth;
	int /*const*/ m_DefaultPointSymbol;
	int /*const*/ m_PointReflectionType;
	int /*const*/ m_AreaDisplayMode;
	int /*const*/ m_BearingType;
	int /*const*/ m_LayerSelection;
	int /*const*/ m_EditorState;
	int /*const*/ m_LengthDisplayMode;
	int /*const*/ m_EditorValidation;
	int /*const*/ m_EditorOverlay;
	int /*const*/ m_EditorBehavior;
	int /*const*/ m_UnitsOfMeasure;
	int /*const*/ m_VectorDrawingMode;
	int /*const*/ m_GDIPlusHatchStyle;
	int m_DashStyle;
	int m_cLineStyle;
	int /*const*/ m_PointShapeType;
	int /*const*/ m_cPointShapeType;
	/*
		enum class __declspec(uuid("cdf57781-4fe1-46ed-ac51-59cd3c89b4c8"))
			ShpfileType
		{
			SHP_NULLSHAPE = 0,
			SHP_POINT = 1,
			SHP_POLYLINE = 3,
			SHP_POLYGON = 5,
			SHP_MULTIPOINT = 8,
			SHP_POINTZ = 11,
			SHP_POLYLINEZ = 13,
			SHP_POLYGONZ = 15,
			SHP_MULTIPOINTZ = 18,
			SHP_POINTM = 21,
			SHP_POLYLINEM = 23,
			SHP_POLYGONM = 25,
			SHP_MULTIPOINTM = 28,
			SHP_MULTIPATCH = 31
		};*/
    int m_ShpfileType;
	int m_ResizeBehaviour;
	int m_ZoomBehaviour;
	int m_ZoomBoxStyle;
	int m_CustomState;
	int m_MouseWheelDirection;
	int m_ZoomBarVerbosity;
	int m_ScalebarUnits;
	int m_CoordinatesDisplay;
	// counts
	int m_cResizeBehaviour;
	int m_cZoomBehaviour;
	int m_cZoomBoxStyle;
	int m_cCustomState;
	int m_cMouseWheelDirection;
	int m_cZoomBarVerbosity;
	int m_cScalebarUnits;
	int m_cCoordinatesDisplay;
	int /*const*/ m_cAngleFormat;
	int /*const*/ m_cFillType;
	int /*const*/ m_cRasterRendering;
	int /*const*/ m_cGradientType;
	int /*const*/ m_cPointSymbolType;
	int /*const*/ m_cGradientBounds;
	int /*const*/ m_cVertexType;
	int /*const*/ m_cLineType;
	int /*const*/ m_cLineWidth;
	int /*const*/ m_cDefaultPointSymbol;
	int /*const*/ m_cPointReflectionType;
	int /*const*/ m_cAreaDisplayMode;
	int /*const*/ m_cBearingType;
	int /*const*/ m_cLayerSelection;
	int /*const*/ m_cEditorState;
	int /*const*/ m_cLengthDisplayMode;
	int /*const*/ m_cEditorValidation;
	int /*const*/ m_cEditorOverlay;
	int /*const*/ m_cEditorBehavior;
	int /*const*/ m_cUnitsOfMeasure;
	int /*const*/ m_cVectorDrawingMode;
	int /*const*/ m_cGDIPlusHatchStyle;
	int m_cDashStyle;
	int /*const*/ m_cShpfileType;

};

