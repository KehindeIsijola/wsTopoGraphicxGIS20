#pragma once

#include <string>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Geocoding { class Point2D; } } }

// This code is originally part of GMap.NET project: http://greatmaps.codeplex.com/


namespace MapWindow
{
	namespace Controls
	{
		namespace Geocoding
		{
			/// <summary>
			/// represents place info
			/// </summary>
			class Placemark
			{
			private:
				Point2D *privateLocation;

				std::wstring address;

				/// <summary>
				/// the address
				/// </summary>
			public:
				std::wstring getAddress() const;
				public:
				void setAddress(const std::wstring &value);

						Point2D *getLocation() const;
						void setLocation(Point2D *value);

				/// <summary>
				/// the accuracy of address
				/// </summary>
				int Accuracy = 0;

				// parsed values from address
				std::wstring ThoroughfareName;
				std::wstring LocalityName;
				std::wstring PostalCodeNumber;
				std::wstring CountryName;
				std::wstring CountryNameCode;
				std::wstring AdministrativeAreaName;
				std::wstring SubAdministrativeAreaName;

				Placemark(const std::wstring &address);

				std::wstring ToString() override;
			};
		}
	}
}
