#include "LayerEventArgs.h"
#include "/TopoGraphicxGIS20/Drawing/ILayer.h"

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
	namespace Main
	{

		LayerEventArgs::LayerEventArgs(ILayer ^layer)
		{
			_layer = layer;
		}

		ILayer ^LayerEventArgs::Layer::get()
		{
			return _layer;
		}
	}
}
