	   /// <summary>
	/// Structure to hold information about country
	/// </summary>
	public ref class Country : Territory, ICountry
	{
	public:
		Country();

		/// <summary>
		/// A code of region, the country belong to
		/// </summary>
		property int RegionCode;

		/// <summary>
		/// List of Geographical coordinate systems for the country
		/// </summary>
		property List<IGeographicCs^> ^GeographicCs;

		/// <summary>
		/// EPSG codes of projetcted coordinate systems for the region (references can be obtained through GCS list)
		/// </summary>
		property List<int> ^ProjectedCs;
	};