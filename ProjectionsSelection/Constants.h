using namespace System;

	 private ref class Constants sealed abstract
	 {
		// names of columns in Regions table
	public:
		literal String ^CmnRegionCode = "Region_Code";
		literal String ^CmnRegionName = "Region_Name";
		literal String ^CmnRegionParent = "Parent_Region_Code";
		literal String ^CmnRegionIndex = "Index";

		// names of columns in Country table
		literal String ^CmnCountryCode = "Country_Code";
		literal String ^CmnCountryName = "Country_Name";
		literal String ^CmnCountryParent = "Region_Code";

		literal String ^CmnCountryXmin = "xMin";
		literal String ^CmnCountryXmax = "xMax";
		literal String ^CmnCountryYmin = "yMin";
		literal String ^CmnCountryYmax = "yMax";

		// names of columns for both GCS and PCS tables
		literal String ^CmnCsCode = "COORD_REF_SYS_CODE";
		literal String ^CmnCsName = "COORD_REF_SYS_NAME";
		literal String ^CmnCsAreaCode = "AREA_CODE";
		literal String ^CmnCsSouth = "AREA_SOUTH_BOUND_LAT";
		literal String ^CmnCsNorth = "AREA_NORTH_BOUND_LAT";
		literal String ^CmnCsLeft = "AREA_WEST_BOUND_LON";
		literal String ^CmnCsRight = "AREA_EAST_BOUND_LON";
		literal String ^CmnCsSource = "SOURCE_GEOGCRS_CODE";
		literal String ^CmnCsProjection = "PROJECTION_TYPE";
		literal String ^CmnCsScope = "CRS_SCOPE";
		literal String ^CmnCsLocal = "LOCAL";
		literal String ^CmnCsAreaName = "AREA_OF_USE";
		literal String ^CmnCsRemarks = "REMARKS";
		literal String ^CmnCsProj4 = "Proj4";
		literal String ^EsriName = "EsriName";

		// types of CS used
		literal String ^CsTypeGeographic_2D = "geographic 2D";
		literal String ^CsTypeGeographic_3D = "geographic 3D";
		literal String ^CsTypeProjected = "projected";

		// sql queries
		literal String ^SqlRegions = "SELECT * FROM [Countries] WHERE [Level] < 3"; //"SELECT * FROM [mwRegions] ORDER BY [Index]";
		literal String ^SqlCountries = "SELECT * FROM [Countries] WHERE [Level] = 3";
		literal String ^SqlGcs = "SELECT * FROM [Coordinate Systems] WHERE [COORD_REF_SYS_KIND] = " + "\"" + CsTypeGeographic_2D + "\"";
		literal String ^SqlPcs = "SELECT * FROM [Coordinate Systems] WHERE [COORD_REF_SYS_KIND] = " + "\"" + CsTypeProjected + "\"";
		literal String ^SqlCsByCountry = "SELECT * FROM [Country by Coordinate System] WHERE [REGION] = 0";
		literal String ^SqlGcsByRegion = "SELECT * FROM [Country by Coordinate System] WHERE [REGION] <> 0";

		static constexpr int CodeAreaWorld = 1262;
	 };