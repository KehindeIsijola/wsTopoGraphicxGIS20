using namespace System;

#include "SimpleLayerEventArgs.h"
#include "ILayer.h"

namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		SimpleLayerEventArgs::SimpleLayerEventArgs(ILayer ^layer)
		{
			_layer = layer;
		}

		ILayer ^SimpleLayerEventArgs::Layer::get()
		{
			return _layer;
		}
	}
}
