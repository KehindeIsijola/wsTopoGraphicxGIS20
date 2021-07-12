#include "Placemark.h"
#include "Point2D.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Geocoding
		{

			std::wstring Placemark::getAddress() const
			{
				return address;
			}

			void Placemark::setAddress(const std::wstring &value)
			{
				address = value;
			}

			Point2D *Placemark::getLocation() const
			{
				return privateLocation;
			}

			void Placemark::setLocation(Point2D *value)
			{
				privateLocation = value;
			}

			Placemark::Placemark(const std::wstring &address)
			{
				this->address = address;
				setLocation(nullptr);
			}

			std::wstring Placemark::ToString()
			{
				if (getLocation() != nullptr)
				{
					if (this->LocalityName != L"" && this->AdministrativeAreaName != L"" && StringHelper::trim(this->LocalityName)->Length > 0 && StringHelper::trim(this->AdministrativeAreaName)->Length > 0)
					{
						return std::wstring::Format(L"{0,18} {1}, {2}, {3}", getLocation()->ToShortString(), this->LocalityName, this->AdministrativeAreaName, this->CountryName);
					}
					else
					{
						return std::wstring::Format(L"{0,18} {1}", getLocation()->ToShortString(), this->CountryName);
					}
				}
				else
				{
					return address;
				}
			}
		}
	}
}
