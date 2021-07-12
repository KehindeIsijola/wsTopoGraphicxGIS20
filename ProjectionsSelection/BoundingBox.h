	/// <summary>
	/// Holds coordinates of bounding box for selected coordinate system
	/// </summary>
	public value class BoundingBox
	{
		/// <summary>
		/// Minimal value by X axis
		/// </summary>
	public:
		double xMin = 0;

		/// <summary>
		/// Maximum value by X axis
		/// </summary>
		double xMax = 0;

		/// <summary>
		/// Minimal value by Y axis
		/// </summary>
		double yMin = 0;

		/// <summary>
		/// Maximumm value by Y axis
		/// </summary>
		double yMax = 0;

		/// <summary>
		/// Creates a new instance of BoundingBox class with specified bounds
		/// </summary>
		BoundingBox(double minX, double maxX, double minY, double maxY);
	};