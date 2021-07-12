#include "LayerProviders.h"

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

		LayerProviders::LayerProviders(List<ILayerProvider^> ^providers)
		{
			_providers = providers;
		}

		List<ILayerProvider^> ^LayerProviders::Providers::get()
		{
			return _providers;
		}

		void LayerProviders::Providers::set(List<ILayerProvider^> ^value)
		{
			_providers = value;
		}
	}
}
