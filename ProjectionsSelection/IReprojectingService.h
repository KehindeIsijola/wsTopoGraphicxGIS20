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
	public interface class IReprojectingService
	{
		TestingResult Reproject(ILayerSource ^layer, [System::Runtime::InteropServices::Out] ILayerSource ^%newLayer, ISpatialReference ^projection, TesterReportForm ^report);
	};