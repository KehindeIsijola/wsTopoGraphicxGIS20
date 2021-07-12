#include "DataProviders.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::PluginInterfaces;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		DataProviders::DataProviders(List<IDataProvider^> ^providers)
		{
			_providers = providers;
		}

		List<IDataProvider^> ^DataProviders::Providers::get()
		{
			return _providers;
		}

		void DataProviders::Providers::set(List<IDataProvider^> ^value)
		{
			_providers = value;
		}
	}
}
