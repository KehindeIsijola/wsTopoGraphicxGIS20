using namespace System;

	public ref class CoordinateSystem : Territory, ICoordinateSystem
	{
		/// <summary>
		/// A string describing the scope from EPSG database, typically names of countries
		/// </summary>
	public:
		property String ^Scope;

		/// <summary>
		/// Text description of the area coordinate system applies to
		/// </summary>
		property String ^AreaName;

		/// <summary>
		/// Remarks on coordinate system
		/// </summary>
		property String ^Remarks;

		/// <summary>
		/// Settings name as string representation
		/// </summary>
		virtual String ^ToString() override;

		/// <summary>
		/// Proj4 string for the coordinate system
		/// </summary>
		property String ^Proj4;

		/// <summary>
		/// List of alternative proj4 formulations of the given projection
		/// </summary>
		property List<String^> ^Dialects;

		/// <summary>
		/// Creates a new instance of the CoordinateSystem class
		/// </summary>
		CoordinateSystem();

		/// <summary>
		/// Gets the extents where coordinate system is applicable (decimal degrees)
		/// </summary>
		property IEnvelope ^Extents
		{
			IEnvelope ^get();
		}

		bool Filter(String ^token);

		/// <summary>
		/// Gets or sets ESRI name of the projected obtained by using SpatialReference.ExportToEsri.
		/// </summary>
		property String ^EsriName;
	};