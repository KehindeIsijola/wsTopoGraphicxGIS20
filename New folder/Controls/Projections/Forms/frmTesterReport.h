#pragma once

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			enum class ProjectionOperaion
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
			enum class ReportType
			{
				Loading = 0,
				Assignment = 1,
			};

		}
	}
}
