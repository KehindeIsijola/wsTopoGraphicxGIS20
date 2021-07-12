	public ref class GeographicCs : CoordinateSystem, IGeographicCs
	{
	private:
		Hashtable ^_dctProjections = nullptr;

	public:
		GeographicCs();

		/// <summary>
		/// List of projections for geographical coordinate system
		/// </summary>
		property List<IProjectedCs^> ^Projections;

		/// <summary>
		/// The type of geogrphical coordinate system
		/// </summary>
		property GeographicalCsType ^Type;

		/// <summary>
		/// The code area from EPSG database
		/// </summary>
		property int AreaCode;

		/// <summary>
		/// The code of region coordinate system belongs to (for regional systems only)
		/// </summary>
		property int RegionCode;

		/// <summary>
		/// Fast search for projection by it's code (hashtable)
		/// </summary>
		/// <param name="pcsCode"></param>
		ProjectedCs ^ProjectionByCode(int pcsCode);
	};