#pragma once

#include <string>
#include "stringhelper.h"


namespace MapWindow
{
	namespace Controls
	{
		namespace Geocoding
		{
			/// <summary>
			/// Double precision point
			/// </summary>
			class Point2D
			{
			public:
				double X = 0;
				double Y = 0;

				double getLat() const;
				double getLng() const;

				Point2D(double Lat, double Lng);

				std::wstring ToString() override;

				std::wstring ToShortString();
			};
		}
	}
}
