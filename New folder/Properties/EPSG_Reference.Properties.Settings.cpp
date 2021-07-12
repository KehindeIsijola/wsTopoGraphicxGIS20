#include "EPSG_Reference.Properties.Settings.h"

namespace EPSG_Reference
{
	namespace Properties
	{

Settings *Settings::defaultInstance = (static_cast<Settings*>(System::Configuration::ApplicationSettingsBase::Synchronized(new Settings())));

		Settings *Settings::getDefault()
		{
			return defaultInstance;
		}

		std::wstring Settings::getEPSGConnectionString() const
		{
			return (std::any_cast<std::wstring>(this->operator[](L"EPSGConnectionString")));
		}
	}
}
