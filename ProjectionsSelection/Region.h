using namespace System;

	 /// <summary>
	/// Structure to hold information about region
	/// </summary>
	public ref class Region : IRegion
	{
	public:
		Region();

		/// <summary>
		/// The name of the region
		/// </summary>
		property String ^Name;

		/// <summary>
		/// The code of the region
		/// </summary>
		property int Code;

		/// <summary>
		/// The code of the parent region
		/// </summary>
		property int ParentCode;

		/// <summary>
		/// The list of countries belonging to the region
		/// </summary>
		property List<ICountry^> ^Countries;
	};