#pragma once

#include "GeoCoderStatusCode.h"
#include <string>
#include <vector>
#include <stdexcept>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Geocoding { class Point2D; } } }
namespace MapWindow { namespace Controls { namespace Geocoding { class Placemark; } } }

// This code is originally part of GMap.NET project: http://greatmaps.codeplex.com/

namespace MapWindow
{
	namespace Controls
	{
		namespace Geocoding
		{

			class GeoCoder
			{
		//		#region Declarations
			private:
				static std::wstring LanguageStr;
				static std::wstring Server;

				static std::wstring UserAgent;
				static std::wstring APIKey;
				static const std::wstring requestAccept;
				static int TimeoutMs;
		//		#endregion

		//		#region Public API
				/// <summary>
				/// Gets complete list of points for a given keyword
				/// </summary>
			public:
				static GeoCoderStatusCode GetPoints(const std::wstring &keywords, std::vector<Point2D*> &pointList);

				/// <summary>
				/// Returns the first point for the given keywords
				/// </summary>
				static Point2D *GetPoint(const std::wstring &keywords, GeoCoderStatusCode &status);

				/// <summary>
				/// Returns list of names (placemarks) for the given point
				/// </summary>
				static GeoCoderStatusCode GetPlacemarks(Point2D *location, std::vector<Placemark*> &placemarkList);

				/// <summary>
				/// Returns the first name for a given point
				/// </summary>
				static Placemark *GetPlacemark(Point2D *location, GeoCoderStatusCode &status);
		//		#endregion

		//		#region URL
			private:
				static const std::wstring ReverseGeocoderUrlFormat;
				static const std::wstring GeocoderUrlFormat;

				static std::wstring MakeGeocoderUrl(const std::wstring &keywords, const std::wstring &language);

				static std::wstring MakeReverseGeocoderUrl(Point2D *pt, const std::wstring &language);
		//		#endregion

		//		#region Internals
				/// <summary>
				/// Gets list of points by sending HTTP request with keywords
				/// </summary>
				static GeoCoderStatusCode GetLatLngFromGeocoderUrl(const std::wstring &url, std::vector<Point2D*> &pointList);

				/// <summary>
				/// Gets list of names by sending HTTP request with location
				/// </summary>
				static GeoCoderStatusCode GetPlacemarkFromReverseGeocoderUrl(const std::wstring &url, std::vector<Placemark*> &placemarkList);

				/// <summary>
				/// HTTP request-response routine
				/// </summary>
				/// <param name="url">Url to request</param>
				/// <returns>Http response string</returns>
				static std::wstring GetContentUsingHttp(const std::wstring &url);
		//		#endregion
			};
		}
	}
}
