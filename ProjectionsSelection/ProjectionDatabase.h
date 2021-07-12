using namespace System;

	/// <summary>
	/// Encapsulates all the interaction with modified EPSG projections database
	/// </summary>
	public ref class ProjectionDatabase : IProjectionDatabase
	{
	private:
		initonly Hashtable ^_dctCountries = gcnew Hashtable();
		initonly Hashtable ^_dctGcs = gcnew Hashtable();

		// return GCS structure by its code
		initonly Hashtable ^_dctRegions = gcnew Hashtable();
		initonly Dictionary<String^, int> ^_dialects = gcnew Dictionary<String^, int>();

		initonly IDataProvider ^_provider;
		// The filename of the database 
		String ^_dbname = "";
		bool _initialized = false;
		List<ICountry^> ^_listCountries = gcnew List<ICountry^>();
		List<IGeographicCs^> ^_listGcs = gcnew List<IGeographicCs^>();
		List<IProjectedCs^> ^_listPcs = gcnew List<IProjectedCs^>();

		// list of geographic CS
		List<IRegion^> ^_listRegions = gcnew List<IRegion^>();

		/// <summary>
		/// Constructor. Sets SqLite provider
		/// </summary>
	public:
		ProjectionDatabase();

		#pragma region Fill country by area

		/// <summary>
		/// Utility function to fill one of the tables fo modified EPSG database
		/// </summary>
		/// <param name="dbName">The filename of database to work with</param>
		void FillCountryByArea(String ^dbName);

		#pragma endregion

		/// <summary>
		/// Creates a new instance of the EpsgDatabase class
		/// </summary>
		bool Init(String ^databaseName);

		#pragma region Coordinate system searching

		/// <summary>
		/// Gets coordinate system by EPSG code
		/// </summary>
		/// <param name="epsgCode">EPSG code of the projection</param>
		ICoordinateSystem ^GetCoordinateSystem(int epsgCode);

		/// <summary>
		/// Gets coordinate system from database for specified projection string. Any projection format can be used.
		/// </summary>
		ICoordinateSystem ^GetCoordinateSystem(String ^str, ProjectionSearchType ^searchType);

		/// <summary>
		/// Returns coordinate system object associated with given GeoProjection.
		/// This property is computationally expensive.
		/// </summary>
		ICoordinateSystem ^GetCoordinateSystem(ISpatialReference ^projection, ProjectionSearchType ^searchType);

		/// <summary>
		/// Searches for the coordinate system
		/// </summary>
	private:
		ICoordinateSystem ^GetCoordinateSystemCore(ISpatialReference ^proj);

		ICoordinateSystem ^GetCoordinateSystemCore(IEnumerable<ICoordinateSystem^> ^list, String ^name, String ^esriName);

		#pragma endregion

		#pragma region Properties

		/// <summary>
		/// Gets databass name
		/// </summary>
	public:
		property String ^Name
		{
			String ^get();
		}

		/// <summary>
		/// Returns list of regions
		/// </summary>
		property List<IRegion^> ^Regions
		{
			List<IRegion^> ^get();
		}

		/// <summary>
		/// Returns list of regions
		/// </summary>
		property List<ICountry^> ^Countries
		{
			List<ICountry^> ^get();
		}

		/// <summary>
		/// Returns list of regions
		/// </summary>
		property List<IGeographicCs^> ^GeographicCs
		{
			List<IGeographicCs^> ^get();
		}

		/// <summary>
		/// Returns list of regions
		/// </summary>
		property List<IProjectedCs^> ^ProjectedCs
		{
			List<IProjectedCs^> ^get();
		}

		/// <summary>
		/// Gets the unified list of geographical and projected ccordinate systems
		/// </summary>
		property IEnumerable<ICoordinateSystem^> ^CoordinateSystems
		{
			IEnumerable<ICoordinateSystem^> ^get();
		}

		#pragma endregion

		#pragma region Dialects

		/// <summary>
		/// Save dialects to the database
		/// </summary>
		void SaveDialects(ICoordinateSystem ^cs);

		/// <summary>
		/// Reads dialects for a given coordinate system
		/// </summary>
		void ReadDialects(ICoordinateSystem ^cs);

		/// <summary>
		/// Refreshes the dictionary with the complete list of dialects. Should be called a single time before EpsgCodeByDialectString call.
		/// </summary>
		void RefreshDialects();

		/// <summary>
		/// Returns code that correspnds to the given dialect string
		/// </summary>
		/// <param name="proj">Projection string in either proj4 or WKT format</param>
		/// <returns>EPSG code</returns>
		int EpsgCodeByDialectString(String ^proj);

		/// <summary>
		/// Returns code that correspnds to the given dialect string
		/// </summary>
		/// <param name="proj">Projection object; WKT, proj4 formats will be tested</param>
		/// <returns>EPSG code</returns>
		int EpsgCodeByDialectString(ISpatialReference ^proj);

		#pragma endregion

		#pragma region Reading

		/// <summary>
		/// Reads the database
		/// </summary>
		/// <param name="executablePath">The path to MapWindow.exe</param>
		/// <returns></returns>
		bool ReadFromExecutablePath(String ^executablePath);

		/// <summary>
		/// Queries database and fill the list of GCS
		/// There are 4 levels in hierarchy: Regions->Countries->GCS->PCS
		/// The linking inforation:
		/// Regions->Countries (Countries.REGION_CODE on Region.REGION_cODE)
		/// Regions->GCS (mwGCSByRegion)
		/// Countries->GCS (mwGCSByCountry)
		/// GCS->PCS (PCS.SOUCRCE_CODE on GCS.CODE)
		/// </summary>
		bool Read(String ^dbName);

		/// <summary>
		/// Links geographic CS to countries
		/// </summary>
	private:
		void LinkGcsToRegion();

		/// <summary>
		/// Links geographic CS to countries
		/// </summary>
		void LinkGcsToCountry();

//C# TO C++ CONVERTER TODO TASK: The return type of this anonymous method could not be determined by C# to C++ Converter:
Object ^AnonymousMethod2(Object ^gcs);

		/// <summary>
		/// Reads region from database and 
		/// </summary>
		/// <returns></returns>
		bool ReadRegions();

		/// <summary>
		/// Returns index of the field by its name and -1 in case none field with such name exists
		/// </summary>
		int ColumnIndexByName(DbDataReader ^reader, String ^name);

		/// <summary>
		/// Reading countries
		/// </summary>
		bool ReadCountries();

		/// <summary>
		/// Reads list of geographic CS
		/// </summary>
		bool ReadGcs();

		/// <summary>
		/// Reads list of Projected CS
		/// </summary>
		/// <returns></returns>
		bool ReadPcs();

		#pragma endregion

		#pragma region Utilities

		/// <summary>
		/// Parses double value.
		/// </summary>
		/// <param name="val"></param>
		/// <returns>0.0 on failure.</returns>
		double ParseDouble(Object ^val);

		/// <summary>
		/// Returns selected table form the database
		/// </summary>
		/// <param name="commandText"></param>
		/// <param name="tableDirect"></param>
	internal:
		DataTable ^get_Table(String ^commandText, bool tableDirect);

		#pragma endregion

		#pragma region UpdateProj4

		/// <summary>
		/// Updates proj4 strings in the proj4 column of coordinate reference systems table
		/// Assumes that there is Coordinate Reference System table in the database (was removed from Sqlite).
		/// </summary>
		/// <returns></returns>
	public:
		void UpdateProj4Strings(String ^dbName);

		bool UpdateEsriName(String ^dbName);

		#pragma endregion
	};