using namespace System;

	/// <summary>
	/// Possible results of testing
	/// </summary>
	public enum class TestingResult
	{
		/// <summary>
		/// Object is ok or user has ignored the mismatch
		/// </summary>
		Ok = 0,
		/// <summary>
		/// File should be skipped
		/// </summary>
		SkipFile = 1,
		/// <summary>
		/// Operatio should be canceled
		/// </summary>
		CancelOperation = 2,
		/// <summary>
		/// Error occured while processing
		/// </summary>
		Error = 3,
		/// <summary>
		/// The layer object was substituted by another file
		/// </summary>
		Substituted = 4
	};

	public enum class ProjectionOperation
	{
		Reprojected = 0,
		Assigned = 1,
		Skipped = 2,
		AbsenceIgnored = 3,
		MismatchIgnored = 4,
		Substituted = 5,
		FailedToReproject = 6,
		SameProjection = 7,
	};

	/// <summary>
	/// Types of projection report
	/// </summary>
	public enum class ReportType
	{
		Loading = 0,
		Assignment = 1,
	};

	/// <summary>
	 /// <summary>
	/// Reprojects shapefiles, images and grids from one coordinate system to another.
	/// </summary>
	public ref class ReprojectingService : IReprojectingService
	{
		/// <summary>
		/// Reprojects layer source, including shapefiles, images and grids.
		/// </summary>
	public:
		TestingResult Reproject(ILayerSource ^layer, ILayerSource ^%newLayer, ISpatialReference ^projection, TesterReportForm ^report);

		/// <summary>
		/// Reprojects the specified vector layer.
		/// </summary>
	private:
		IFeatureSet ^Reproject(IFeatureSet ^fsSource, ISpatialReference ^newProjection, String ^saveAsFilename);

		/// <summary>
		/// Reprojects a grid
		/// </summary>
	public:
		GridSource ^Reproject(GridSource ^grid, ISpatialReference ^newProjection, String ^saveAsFilename);

		/// <summary>
		/// Reprojects image
		/// </summary>
		IImageSource ^Reproject(IImageSource ^image, ISpatialReference ^projection, String ^saveAsFilename);

		/// <summary>
		/// Returns new filename and ensures that such file doesn't exist. Adds postfix if necessary.
		/// </summary>
		static String ^GetSafeNewName(String ^filename);
	};