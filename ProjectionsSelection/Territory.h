using namespace System;

	 public ref class Territory : ITerritory
	 {
		/// <summary>
		/// The code of territory (coordinate system , country or region)
		/// </summary>
	public:
		property int Code;

		/// <summary>
		/// The name of territory
		/// </summary>
		property String ^Name;

		/// <summary>
		/// The left bound
		/// </summary>
		property double Left;

		/// <summary>
		/// The right bound
		/// </summary>
		property double Right;

		/// <summary>
		/// The top bound
		/// </summary>
		property double Top;

		/// <summary>
		/// The bottom bound
		/// </summary>
		property double Bottom;

		property bool IsActive; // fall within bounds

		/// <summary>
		/// Settings name as string representation
		/// </summary>
		virtual String ^ToString() override;
	 };