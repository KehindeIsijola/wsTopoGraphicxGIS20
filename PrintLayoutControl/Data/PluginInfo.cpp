#include "PluginInfo.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		PluginInfo::PluginInfo()
		{

		}

		PluginInfo::PluginInfo(String ^inSettings, String ^inKey)
		{
			_settings = inSettings;
			_key = inKey;
		}

		String ^PluginInfo::Settings::get()
		{
			return _settings;
		}

		void PluginInfo::Settings::set(String ^value)
		{
			_settings = value;
		}

		String ^PluginInfo::Key::get()
		{
			return _key;
		}

		void PluginInfo::Key::set(String ^value)
		{
			_key = value;
		}
	}
}
