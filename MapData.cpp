#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "MapData.h"
#include "tpms\tpms.h"

using namespace System;
using namespace _MapWinGIS;

CMapData::CMapData()
{

	Show.ShowBearing = true;
	Show.ShowLength = true;
	Show.ShowTotalLength = true;
	Show.ShowArea = true;

	Angle.AngleFormat = 0;
	Angle.BearingType = 0;
  
	Units.AreaUnit = 0;
	Units.LengthUnit = 0;
	Units.AngleUnit = 0;

	Precision.AnglePrecision = 3;
	Precision.LengthPrecision = 3;
	Precision.AreaPrecision = 3;
	Address.ProxyAdd;
	Address.Port;


	Color.FillColor = 0;
	Color.LineColor = 0;
	Color.FillTransparency = 0;
	Color.BackColour = RGB(255, 255, 255);

	Styles.LineWidth = 0;
	Styles.LineStyle = 0;
	Styles.ZoomBehaviour = 0;
	Styles.AnimationOnZooming = 0;
	Styles.InertiaOnPanning = 0;
	Styles.ReuseTileBuffer = 0;
	Styles.ZoomBoxStyle = 0;
	Styles.MouseWheelDirection = 0;
	Styles.ResizeBehaviour = 0;
	Styles.ProjectionMismatch = 1;
	Styles.ProjectionAbsence = 1;

	m_AngleFormat = /*enumStringsMap.GetCount()*/ 0;
	enumStringsMap.SetAt((WORD)tkAngleFormat::afDegrees, _T("Degrees"));
	enumStringsMap.SetAt((WORD)tkAngleFormat::afMinutes, _T("Minutes"));
	enumStringsMap.SetAt((WORD)tkAngleFormat::afSeconds, _T("Seconds"));
	enumStringsMap.SetAt((WORD)tkAngleFormat::afRadians, _T("Radians"));
	m_cAngleFormat = 4;

	m_FillType = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkFillType::ftStandard + m_FillType, "Standard");
	enumStringsMap.SetAt(tkFillType::ftHatch + m_FillType, "Hatch");
	enumStringsMap.SetAt(tkFillType::ftGradient + m_FillType, "Gradient");
	enumStringsMap.SetAt(tkFillType::ftPicture + m_FillType, "Picture");
	m_cFillType = 4;

	m_RasterRendering = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkRasterRendering::rrUnknown + m_RasterRendering, _T("Unknown"));
	enumStringsMap.SetAt(tkRasterRendering::rrSingleBand + m_RasterRendering, _T("SingleBand"));
	enumStringsMap.SetAt(tkRasterRendering::rrRGB + m_RasterRendering, _T("RGB"));
	enumStringsMap.SetAt(tkRasterRendering::rrColorScheme + m_RasterRendering, _T("ColorScheme"));
	enumStringsMap.SetAt(tkRasterRendering::rrBuiltInColorTable + m_RasterRendering, _T("BuiltInColorTable"));
	m_cRasterRendering = 5;

	m_GradientType = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkGradientType::gtLinear + m_GradientType, _T("Linear"));
	enumStringsMap.SetAt(tkGradientType::gtRectangular + m_GradientType, _T("Rectangular"));
	enumStringsMap.SetAt(tkGradientType::gtCircle + m_GradientType, _T("Circle"));
	m_cGradientType = 3;

	m_PointSymbolType = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkPointSymbolType::ptSymbolStandard + m_PointSymbolType, _T("SymbolStandard"));
	enumStringsMap.SetAt(tkPointSymbolType::ptSymbolFontCharacter + m_PointSymbolType, _T("SymbolFontCharacter"));
	enumStringsMap.SetAt(tkPointSymbolType::ptSymbolPicture + m_PointSymbolType, _T("SymbolPicture"));
	m_cPointSymbolType =3;

	m_GradientBounds = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkGradientBounds::gbWholeLayer + m_GradientBounds, _T("WholeLayer"));
	enumStringsMap.SetAt(tkGradientBounds::gbPerShape + m_GradientBounds, _T("PerShape"));
	m_cGradientBounds = 2;

	m_VertexType = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkVertexType::vtSquare + m_VertexType, _T("Square"));
	enumStringsMap.SetAt(tkVertexType::vtCircle + m_VertexType, _T("Circle"));
	m_cVertexType = 2;

	m_LineType = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkLineType::lltSimple + m_LineType, _T("Simple"));
	enumStringsMap.SetAt(tkLineType::lltMarker + m_LineType, _T("Marker"));
	m_cLineType = 2;

	m_DefaultPointSymbol = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsSquare + m_DefaultPointSymbol, _T("Square"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsCircle + m_DefaultPointSymbol, _T("Circle"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsDiamond + m_DefaultPointSymbol, _T("Diamond"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsTriangleUp + m_DefaultPointSymbol, _T("TriangleUp"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsTriangleDown + m_DefaultPointSymbol, _T("TriangleDown"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsTriangleLeft + m_DefaultPointSymbol, _T("TriangleLeft"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsTriangleRight + m_DefaultPointSymbol, _T("TriangleRight"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsCross + m_DefaultPointSymbol, _T("Cross"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsXCross + m_DefaultPointSymbol, _T("XCross"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsStar + m_DefaultPointSymbol, _T("Star"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsPentagon + m_DefaultPointSymbol, _T("Pentagon"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsArrowUp + m_DefaultPointSymbol, _T("ArrowUp"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsArrowDown + m_DefaultPointSymbol, _T("ArrowDown"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsArrowLeft + m_DefaultPointSymbol, _T("ArrowLeft"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsArrowRight + m_DefaultPointSymbol, _T("ArrowRight"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsAsterisk + m_DefaultPointSymbol, _T("Asterisk"));
	enumStringsMap.SetAt(tkDefaultPointSymbol::dpsFlag + m_DefaultPointSymbol, _T("Flag"));
	m_cDefaultPointSymbol = 17;

	m_PointReflectionType = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkPointReflectionType::prtNone + m_PointReflectionType, _T("None"));
	enumStringsMap.SetAt(tkPointReflectionType::prtLeftToRight + m_PointReflectionType, _T("LeftToRight"));
	enumStringsMap.SetAt(tkPointReflectionType::prtTopToBottom + m_PointReflectionType, _T("TopToBottom"));
	m_cPointReflectionType = 3;

	m_AreaDisplayMode = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkAreaDisplayMode::admMetric + m_AreaDisplayMode, _T("Metric"));
	enumStringsMap.SetAt(tkAreaDisplayMode::admHectars + m_AreaDisplayMode, _T("Hectars"));
	enumStringsMap.SetAt(tkAreaDisplayMode::admAmerican + m_AreaDisplayMode, _T("American"));
	m_cAreaDisplayMode = 3;

	m_BearingType = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkBearingType::btAbsolute + m_BearingType, _T("Absolute"));
	enumStringsMap.SetAt(tkBearingType::btReducedNDE + m_BearingType, _T("ReducedNDE"));
	enumStringsMap.SetAt(tkBearingType::btReducedNED + m_BearingType, _T("ReducedNED"));
	enumStringsMap.SetAt(tkBearingType::btRelative + m_BearingType, _T("Relative"));
	enumStringsMap.SetAt(tkBearingType::btLeftAngle + m_BearingType, _T("LeftAngle"));
	enumStringsMap.SetAt(tkBearingType::btRightAngle + m_BearingType, _T("RightAngle"));
	m_cBearingType = 6;

	m_LayerSelection = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkLayerSelection::lsAllLayers + m_LayerSelection, _T("AllLayers"));
	enumStringsMap.SetAt(tkLayerSelection::lsNoLayer + m_LayerSelection, _T("NoLayers"));
	enumStringsMap.SetAt(tkLayerSelection::lsActiveLayer + m_LayerSelection, _T("ActiveLayer"));
	m_cLayerSelection = 3;

	m_EditorState = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkEditorState::esNone + m_EditorState, _T("None"));
	enumStringsMap.SetAt(tkEditorState::esDigitize + m_EditorState, _T("Digitize"));
	enumStringsMap.SetAt(tkEditorState::esEdit + m_EditorState, _T("Edit"));
	enumStringsMap.SetAt(tkEditorState::esDigitizeUnbound + m_EditorState, _T("DigitizeUnbound"));
	enumStringsMap.SetAt(tkEditorState::esOverlay + m_EditorState, _T("Overlay"));
	m_cEditorState = 5;

	m_LengthDisplayMode = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkLengthDisplayMode::ldmMetric + m_LengthDisplayMode, _T("Metric"));
	enumStringsMap.SetAt(tkLengthDisplayMode::ldmAmerican + m_LengthDisplayMode, _T("American"));
	m_cLengthDisplayMode = 2;

	m_EditorValidation = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkEditorValidation::evBasic + m_EditorValidation, _T("Basic"));
	enumStringsMap.SetAt(tkEditorValidation::evCheckWithGeos + m_EditorValidation, _T("CheckWithGeos"));
	enumStringsMap.SetAt(tkEditorValidation::evFixWithGeos + m_EditorValidation, _T("FixWithGeos"));
	m_cEditorValidation = 3;

	m_EditorOverlay = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkEditorOverlay::eoAddPart + m_EditorOverlay, _T("AddPart"));
	enumStringsMap.SetAt(tkEditorOverlay::eoRemovePart + m_EditorOverlay, _T("RemovePart"));
	m_cEditorOverlay = 2;

	m_EditorBehavior = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkEditorBehavior::ebVertexEditor + m_EditorBehavior, _T("VertexEditor"));
	enumStringsMap.SetAt(tkEditorBehavior::ebPartEditor + m_EditorBehavior, _T("PartEditor"));
	m_cEditorBehavior = 2;

	m_UnitsOfMeasure = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkUnitsOfMeasure::umDecimalDegrees + m_UnitsOfMeasure, _T("DecimalDegrees"));
	enumStringsMap.SetAt(tkUnitsOfMeasure::umMiliMeters + m_UnitsOfMeasure, _T("MiliMeters"));
	enumStringsMap.SetAt(tkUnitsOfMeasure::umCentimeters + m_UnitsOfMeasure, _T("Centimeters"));
	enumStringsMap.SetAt(tkUnitsOfMeasure::umInches + m_UnitsOfMeasure, _T("Inches"));
	enumStringsMap.SetAt(tkUnitsOfMeasure::umFeets + m_UnitsOfMeasure, _T("DecimalDegrees"));
	enumStringsMap.SetAt(tkUnitsOfMeasure::umYards + m_UnitsOfMeasure, _T("Yards"));
	enumStringsMap.SetAt(tkUnitsOfMeasure::umMeters + m_UnitsOfMeasure, _T("Meters"));
	enumStringsMap.SetAt(tkUnitsOfMeasure::umMiles + m_UnitsOfMeasure, _T("Miles"));
	enumStringsMap.SetAt(tkUnitsOfMeasure::umKilometers + m_UnitsOfMeasure, _T("Kilometers"));
	m_cUnitsOfMeasure = 9;

	m_VectorDrawingMode = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkVectorDrawingMode::vdmGDI + m_VectorDrawingMode, _T("GDI"));
	enumStringsMap.SetAt(tkVectorDrawingMode::vdmGDIMixed + m_VectorDrawingMode, _T("GDIMixed"));
	enumStringsMap.SetAt(tkVectorDrawingMode::vdmGDIPlus + m_VectorDrawingMode, _T("GDIPlus"));
	m_cVectorDrawingMode = 3;

	m_GDIPlusHatchStyle = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsNone + m_GDIPlusHatchStyle, _T("None"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsHorizontal + m_GDIPlusHatchStyle, _T("Horizontal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsVertical + m_GDIPlusHatchStyle, _T("Vertical"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsForwardDiagonal + m_GDIPlusHatchStyle, _T("ForwardDiagonal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsBackwardDiagonal + m_GDIPlusHatchStyle, _T("BackwardDiagonal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsCross + m_GDIPlusHatchStyle, _T("Cross"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDiagonalCross + m_GDIPlusHatchStyle, _T("DiagonalCross"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent05 + m_GDIPlusHatchStyle, _T("5Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent10 + m_GDIPlusHatchStyle, _T("10Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent20 + m_GDIPlusHatchStyle, _T("20Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent25 + m_GDIPlusHatchStyle, _T("25Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent30 + m_GDIPlusHatchStyle, _T("30Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent40 + m_GDIPlusHatchStyle, _T("40Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent50 + m_GDIPlusHatchStyle, _T("50Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent60 + m_GDIPlusHatchStyle, _T("60Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent70 + m_GDIPlusHatchStyle, _T("70Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent75 + m_GDIPlusHatchStyle, _T("75Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent80 + m_GDIPlusHatchStyle, _T("80Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPercent90 + m_GDIPlusHatchStyle, _T("90Percent"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsLightDownwardDiagonal + m_GDIPlusHatchStyle, _T("LightDownwardDiagonal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsLightUpwardDiagonal + m_GDIPlusHatchStyle, _T("LightUpwardDiagonal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDarkDownwardDiagonal + m_GDIPlusHatchStyle, _T("DarkDownwardDiagonal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDarkUpwardDiagonal + m_GDIPlusHatchStyle, _T("DarkUpwardDiagonal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsWideDownwardDiagonal + m_GDIPlusHatchStyle, _T("WideDownwardDiagonal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsWideUpwardDiagonal + m_GDIPlusHatchStyle, _T("WideUpwardDiagonal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsLightVertical + m_GDIPlusHatchStyle, _T("LightVertical"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsLightHorizontal + m_GDIPlusHatchStyle, _T("LightHorizontal"));
	enumStringsMap.SetAt(hsNarrowVertical + m_GDIPlusHatchStyle, _T("NarrowVertical"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsNarrowHorizontal + m_GDIPlusHatchStyle, _T("NarrowHorizontal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDarkVertical + m_GDIPlusHatchStyle, _T("DarkVertical"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDarkHorizontal + m_GDIPlusHatchStyle, _T("DarkHorizontal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDashedDownwardDiagonal + m_GDIPlusHatchStyle, _T("DashedDownwardDiagonal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDashedUpwardDiagonal + m_GDIPlusHatchStyle, _T("DashedUpwardDiagonal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDashedHorizontal + m_GDIPlusHatchStyle, _T("DashedHorizontal"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDashedVertical + m_GDIPlusHatchStyle, _T("DashedVertical"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsSmallConfetti + m_GDIPlusHatchStyle, _T("SmallConfetti"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsLargeConfetti + m_GDIPlusHatchStyle, _T("LargeConfetti"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsZigZag + m_GDIPlusHatchStyle, _T("ZigZag"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsWave + m_GDIPlusHatchStyle, _T("Wave"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDiagonalBrick + m_GDIPlusHatchStyle, _T("DiagonalBrick"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsHorizontalBrick + m_GDIPlusHatchStyle, _T("HorizontalBrick"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsWeave + m_GDIPlusHatchStyle, _T("Weave"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsPlaid + m_GDIPlusHatchStyle, _T("Plaid"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDivot + m_GDIPlusHatchStyle, _T("Divot"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDottedGrid + m_GDIPlusHatchStyle, _T("DottedGrid"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsDottedDiamond + m_GDIPlusHatchStyle, _T("DottedDiamond"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsShingle + m_GDIPlusHatchStyle, _T("Shingle"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsTrellis + m_GDIPlusHatchStyle, _T("Trellis"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsSphere + m_GDIPlusHatchStyle, _T("Sphere"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsSmallGrid + m_GDIPlusHatchStyle, _T("SmallGrid"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsSmallCheckerBoard + m_GDIPlusHatchStyle, _T("SmallCheckerBoard"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsLargeCheckerBoard + m_GDIPlusHatchStyle, _T("LargeCheckerBoard"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsOutlinedDiamond + m_GDIPlusHatchStyle, _T("OutlinedDiamond"));
	enumStringsMap.SetAt(tkGDIPlusHatchStyle::hsSolidDiamond + m_GDIPlusHatchStyle, _T("SolidDiamond"));
	m_cGDIPlusHatchStyle = 53;

	m_LineStyle = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkDashStyle::dsSolid + m_LineStyle, _T("Solid"));
	enumStringsMap.SetAt(tkDashStyle::dsDash + m_LineStyle, _T("Dash"));
	enumStringsMap.SetAt(tkDashStyle::dsDot + m_LineStyle, _T("Dot"));
	enumStringsMap.SetAt(tkDashStyle::dsDashDot + m_LineStyle, _T("DashDot"));
	enumStringsMap.SetAt(tkDashStyle::dsDashDotDot + m_LineStyle, _T("DashDotDot"));
	enumStringsMap.SetAt(tkDashStyle::dsCustom + m_LineStyle, _T("Custom"));
	m_cLineStyle = 6;

	m_LineWidth = enumStringsMap.GetCount();
	enumStringsMap.SetAt(m_LineWidth + 0, "1/4 pt");
	enumStringsMap.SetAt(m_LineWidth + 1, "1/2 pt");
	enumStringsMap.SetAt(m_LineWidth + 2, "3/4 pt");
	enumStringsMap.SetAt(m_LineWidth + 3, "1 pt");
	enumStringsMap.SetAt(m_LineWidth + 4, "1 1/2 pt");
	enumStringsMap.SetAt(m_LineWidth + 5, "2 1/4 pt");
	enumStringsMap.SetAt(m_LineWidth + 6, "3 1/2 pt");
	enumStringsMap.SetAt(m_LineWidth + 7, "4 1/2 pt");
	enumStringsMap.SetAt(m_LineWidth + 8, "6 pt");
	enumStringsMap.SetAt(m_LineWidth + 9, "8 pt");
	enumStringsMap.SetAt(m_LineWidth + 10, "More Lines...");
	m_cLineWidth = 11;

	m_PointShapeType = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkPointShapeType::ptShapeRegular + m_PointShapeType, _T("ShapeRegular"));
	enumStringsMap.SetAt(tkPointShapeType::ptShapeCross + m_PointShapeType, _T("ShapeCross"));
	enumStringsMap.SetAt(tkPointShapeType::ptShapeStar + m_PointShapeType, _T("ShapeStar"));
	enumStringsMap.SetAt(tkPointShapeType::ptShapeCircle + m_PointShapeType, _T("ShapeCircle"));
	enumStringsMap.SetAt(tkPointShapeType::ptShapeArrow + m_PointShapeType, _T("ShapeArrow"));
	enumStringsMap.SetAt(tkPointShapeType::ptShapeFlag + m_PointShapeType, _T("ShapeFlag"));
	m_cPointShapeType = 6;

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

    m_ShpfileType = enumStringsMap.GetCount();
	enumStringsMap.SetAt(0 + m_ShpfileType, _T("NULLSHAPE"));
	enumStringsMap.SetAt(1 + m_ShpfileType, _T("POINT"));
	enumStringsMap.SetAt(2 + m_ShpfileType, _T("POLYLINE"));
	enumStringsMap.SetAt(3 + m_ShpfileType, _T("POLYGON"));
	enumStringsMap.SetAt(4 + m_ShpfileType, _T("MULTIPOINT"));
	enumStringsMap.SetAt(5 + m_ShpfileType, _T("POINTZ"));
	enumStringsMap.SetAt(6 + m_ShpfileType, _T("POLYLINEZ"));
	enumStringsMap.SetAt(7 + m_ShpfileType, _T("POLYGONZ"));
	enumStringsMap.SetAt(8 + m_ShpfileType, _T("MULTIPOINTZ"));
	enumStringsMap.SetAt(9 + m_ShpfileType, _T("POINTM"));
	enumStringsMap.SetAt(10 + m_ShpfileType, _T("POLYLINEM"));
	enumStringsMap.SetAt(11 + m_ShpfileType, _T("POLYGONM"));
	enumStringsMap.SetAt(12 + m_ShpfileType, _T("MULTIPOINTM"));
	enumStringsMap.SetAt(13 + m_ShpfileType, _T("MULTIPATCH"));
	m_cShpfileType = 14;

	m_ResizeBehaviour = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkResizeBehavior::rbClassic + m_ResizeBehaviour, _T("Classic"));
	enumStringsMap.SetAt(tkResizeBehavior::rbModern + m_ResizeBehaviour, _T("Modern"));
	enumStringsMap.SetAt(tkResizeBehavior::rbIntuitive + m_ResizeBehaviour, _T("Intuitive"));
	enumStringsMap.SetAt(tkResizeBehavior::rbWarp + m_ResizeBehaviour, _T("Warp"));
	enumStringsMap.SetAt(tkResizeBehavior::rbKeepScale + m_ResizeBehaviour, _T("KeepScale"));
	m_cResizeBehaviour = 5;

	m_ZoomBehaviour = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkZoomBehavior::zbDefault + m_ZoomBehaviour, _T("Default (no discrete levels)"));
	enumStringsMap.SetAt(tkZoomBehavior::zbUseTileLevels + m_ZoomBehaviour, _T("SnapToTileLevels"));
	m_cZoomBehaviour = 2;

	m_ZoomBoxStyle = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkZoomBoxStyle::zbsRubberBand + m_ZoomBoxStyle, _T("RubberBand"));
	enumStringsMap.SetAt(tkZoomBoxStyle::zbsGray + m_ZoomBoxStyle, _T("Gray"));
	enumStringsMap.SetAt(tkZoomBoxStyle::zbsGrayInverted + m_ZoomBoxStyle, _T("GrayInverted"));
	enumStringsMap.SetAt(tkZoomBoxStyle::zbsOrange + m_ZoomBoxStyle, _T("Orange"));
	enumStringsMap.SetAt(tkZoomBoxStyle::zbsBlue + m_ZoomBoxStyle, _T("Blue"));
	m_cZoomBoxStyle = 5;

	m_CustomState = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkCustomState::csAuto + m_CustomState, _T("Auto"));
	enumStringsMap.SetAt(tkCustomState::csTrue + m_CustomState, _T("True"));
	enumStringsMap.SetAt(tkCustomState::csFalse + m_CustomState, _T("False"));
	m_cCustomState = 3;

	m_MouseWheelDirection = enumStringsMap.GetCount();
	enumStringsMap.SetAt(0 + m_MouseWheelDirection, _T("Forward"));
	enumStringsMap.SetAt(1 + m_MouseWheelDirection, _T("Reverse"));
	enumStringsMap.SetAt(2 + m_MouseWheelDirection, _T("None"));
	m_cMouseWheelDirection = 3;

	m_ZoomBarVerbosity = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkZoomBarVerbosity::zbvZoomOnly + m_ZoomBarVerbosity, _T("ZoomOnly"));
	enumStringsMap.SetAt(tkZoomBarVerbosity::zbvFull + m_ZoomBarVerbosity, _T("Full"));
	enumStringsMap.SetAt(tkZoomBarVerbosity::zbvNone + m_ZoomBarVerbosity, _T("None"));
	m_cZoomBarVerbosity = 3;

	m_ScalebarUnits = enumStringsMap.GetCount();
	enumStringsMap.SetAt(tkScalebarUnits::Metric + m_ScalebarUnits, _T("Metric"));
	enumStringsMap.SetAt(tkScalebarUnits::American + m_ScalebarUnits, _T("American"));
	enumStringsMap.SetAt(tkScalebarUnits::GoogleStyle + m_ScalebarUnits, _T("GoogleStyle"));
	m_cScalebarUnits = 3;

	m_CoordinatesDisplay = enumStringsMap.GetCount();
		enumStringsMap.SetAt(tkCoordinatesDisplay::cdmNone + m_CoordinatesDisplay, _T("None"));
	enumStringsMap.SetAt(tkCoordinatesDisplay::cdmAuto + m_CoordinatesDisplay, _T("Auto"));
	enumStringsMap.SetAt(tkCoordinatesDisplay::cdmDegrees + m_CoordinatesDisplay, _T("Degrees"));
	m_cCoordinatesDisplay = 3;

 }
 CString CMapData::GetBingApiKey()
 {
	 return BingApiKey;
 }
 void CMapData::SetBingApiKey(CString key)
 {
	 BingApiKey = key;
 }
 LONGLONG CMapData::GetIPAdd(int i0, int i1, int i2, int i3, int i4)
 {
	 EData ed;
	 ed.IPAdd.Field0 = i0;
	 ed.IPAdd.Field1 = i1;
	 ed.IPAdd.Field2 = i2;
	 ed.IPAdd.Field3 = i4;
	 ed.IPAdd.Field4 = i4;
	 return (LONGLONG)ed.ed;
 }
