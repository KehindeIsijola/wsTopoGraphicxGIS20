#pragma once
#include "dl_dxf.h"

using namespace System;
using namespace System::IO;
using namespace System::Windows::Forms;
using namespace System::Collections;
using namespace System::Data;
using namespace System::Collections::Generic;
/// <summary>
/// 
/// </summary>
enum class LAYERSTYPE
{
	/// <summary>
	/// 
	/// </summary>
	layer_none = 0,
	/// <summary>
	/// 
	/// </summary>
	layer_border,
	/// <summary>
	/// 
	/// </summary>
	layer_bearingsDistances,// distance and bearing
	/// <summary>
	/// 
	/// </summary>
	layer_boundaryLine,
	/// <summary>
	/// 
	/// </summary>
	layer_connection,
	/// <summary>
	/// 
	/// </summary>
	layer_titleText,// texts of titles
	/// <summary>
	/// 
	/// </summary>
	layer_signature,// surveyors signture
	/// <summary>
	/// 
	/// </summary>
	layer_planNo,// plan number, dates, etc
	/// <summary>
	/// 
	/// </summary>
	layer_externalDetails,// details 
	/// <summary>
	/// 
	/// </summary>
	layer_gridLines,// gridlines
	/// <summary>
	/// 
	/// </summary>
	layer_beaconId,
	/// <summary>
	/// 
	/// </summary>
	layer_coordinates,
	/// <summary>
	/// 
	/// </summary>
	layer_CoordinatesOrigin,
	/// <summary>
	/// 
	/// </summary>
	layer_area,
	/// <summary>
	/// 
	/// </summary>
	layer_areaListing,
	/// <summary>
	/// 
	/// </summary>
	layer_AreaInsidePlots,
	/// <summary>
	/// 
	/// </summary>
	layer_plotIds,
	/// <summary>
	/// 
	/// </summary>
	layer_plotIdsInsidePlots,
	/// <summary>
	/// 
	/// </summary>
	layer_PointMarker,
	/// <summary>
	/// 
	/// </summary>
	layer_orientaion,
	/// <summary>
	/// 
	/// </summary>
	layer_Scaletext,
	/// <summary>
	/// 
	/// </summary>
	layer_Scalegraphics,
	/// <summary>
	/// 
	/// </summary>
	layer_RefrencePlanNo,
	/// <summary>
	/// 
	/// </summary>
	layer_SurName,
	/// <summary>
	/// 
	/// </summary>
	layer_SurveyorsAddress,
	/// <summary>
	/// 
	/// </summary>
	layer_ExistingRoads,
	/// <summary>
	/// 
	/// </summary>
	layer_ProposedRoads,
	/// <summary>
	/// 
	/// </summary>
	layer_ExpressRoads,
	/// <summary>
	/// 
	/// </summary>
	layer_OtherRoads,
	/// <summary>
	/// 
	/// </summary>
	layer_Drainages,
	/// <summary>
	/// 
	/// </summary>
	layer_OItemsLayer,
	/// <summary>
	/// 
	/// </summary>
	layer_PointFeturesLayer,
	/// <summary>
	/// 
	/// </summary>
	layer_SurveyBeaconLayers,
	/// <summary>
	/// 
	/// </summary>
	layer_ToBeImplemented9
};

enum class ACADIndices
{
	/// <summary>
	/// 
	/// </summary>
	BorderGap = 0,
	/// <summary>
	/// 
	/// </summary>
	PlanNo,
	/// <summary>
	/// 
	/// </summary>
	SurName,
	/// <summary>
	/// 
	/// </summary>
	TitleOfSurvey,
	/// <summary>
	/// 
	/// </summary>
	Locality,
	/// <summary>
	/// 
	/// </summary>
	LGA,
	/// <summary>
	/// 
	/// </summary>
	StateProvinceRegion,
	/// <summary>
	/// 
	/// </summary>
	DateOfSurvey,
	/// <summary>
	/// 
	/// </summary>
	Scale,
	/// <summary>
	/// 
	/// </summary>
	dbTextSize,
	/// <summary>
	/// 
	/// </summary>
	beaconIdTextSize,
	/// <summary>
	/// 
	/// </summary>
	coordTextSize,
	/// <summary>
	/// 
	/// </summary>
	PlanNoTextSize,
	/// <summary>
	/// 
	/// </summary>
	SurNameTextSize,
	/// <summary>
	/// 
	/// </summary>
	DateTextSize,
	/// <summary>
	/// 
	/// </summary>
	TitleTextSize,
	/// <summary>
	/// 
	/// </summary>
	TitleBuddyTextSize,
	/// <summary>
	/// 
	/// </summary>
	PointStyle,
	/// <summary>
	/// 
	/// </summary>
	OrientTextSize,
	/// <summary>
	/// 
	/// </summary>
	ScaleTextSize,
	/// <summary>
	/// 
	/// </summary>
	BlockPlotTextSize,
	/// <summary>
	/// 
	/// </summary>
	GridIntervalY,
	/// <summary>
	/// 
	/// </summary>
	GridIntervalX,
	/// <summary>
	/// 
	/// </summary>
	ShowArea,
	/// <summary>
	/// 
	/// </summary>
	ShowAreaList,
	/// <summary>
	/// 
	/// </summary>
	AreaListingTextSize,
	/// <summary>
	/// 
	/// </summary>
	AreaTextSize,
	/// <summary>
	/// 
	/// </summary>
	OrPlanItemsTextSize,
	/// <summary>
	/// 
	/// </summary>
	RefPlanNo,
	/// <summary>
	/// 
	/// </summary>
	Designation,
	/// <summary>
	/// 
	/// </summary>
	DistanceUnit,
	/// <summary>
	/// 
	/// </summary>
	CoordinatesOrigin,
	/// <summary>
	/// 
	/// </summary>
	SurveyorsAddress,
	/// <summary>
	/// 
	/// </summary>
	VergePlot,
	/// <summary>
	/// 
	/// </summary>
	VergeGap
};
/// <summary>
/// Structure for AutoCad Header initialization
/// </summary>
struct AutoCadHeader
{
	/// <summary>
	/// Structure for AutoCad Header initialization
	/// </summary>
public:
	int pointShape;
	/// <summary>
	/// AutoCad version of AutoCad Header structure
	/// </summary>
	int ACadVsersion;
	/// <summary>
	/// pointsize of AutoCad Header structure
	/// </summary>
	double pointSize;

	/// <summary>
	/// ininializes Structure for AutoCad Header with 
	/// values of pointShape, version number and pointsize
	/// </summary>
	struct AutoCadHeader(int pShape, int acadVersion, double pSize)
	{
		pointShape = pShape;
		ACadVsersion = acadVersion;
		pointSize = pSize;
	}
};

class CDxfMaker
{
	CDxfMaker();
	~CDxfMaker();

public:
	int CreateDxfFile();
	void WriteAutoCadDXF(DataTable^ dataIable, int& iStartRow, int& iEndRow, Dictionary<String^, Object^>^ objectList, AutoCadHeader ah);

private:
	DL_Dxf dxf;
	DialogResult IsFileInUse(String^ filePath);
	void DxfBegin(DL_Dxf dxf);


};