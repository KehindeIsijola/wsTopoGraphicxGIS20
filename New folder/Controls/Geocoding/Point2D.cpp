#include "Point2D.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Geocoding
		{

			double Point2D::getLat() const
			{
				return Y;
			}

			double Point2D::getLng() const
			{
				return X;
			}

			Point2D::Point2D(double Lat, double Lng)
			{
				Y = Lat;
				X = Lng;
			}

			std::wstring Point2D::ToString()
			{
				return StringHelper::formatSimple(L"({0}; {1})", Y, X);
			}

			std::wstring Point2D::ToShortString()
			{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
				return std::wstring::Format(L"({0,7};{1,8})", Y.ToString(L"0.000"), X.ToString(L"0.000"));
			}
		}
	}
}
