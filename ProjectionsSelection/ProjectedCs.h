using namespace System;

	/// <summary>
	/// Structure to hold information about PCS
	/// </summary>
	public ref class ProjectedCs : CoordinateSystem, IProjectedCs
	{
		/// <summary>
		/// EPSG code of source geographic coordinate system
		/// </summary>
	public:
		property int SourceCode;

		/// <summary>
		/// The type of projection (custom clasification for particular systems)
		/// </summary>
		property String ^ProjectionType;

		/// <summary>
		/// Units of measure
		/// </summary>
		property int Units;

		/// <summary>
		/// Marks local projection, that should be shown under country node only
		/// </summary>
		property bool Local;
	};