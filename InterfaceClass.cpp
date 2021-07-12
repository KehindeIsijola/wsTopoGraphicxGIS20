#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "InterfaceClass.h"
#include "TopoGraphicxGISView.h"
#include "CDMap.h"

using namespace MapWinGIS;
using namespace System;


// implement interface and base interface
public ref class Layer :ILayer, IDynamicVisibilityTarget {
protected: 
	int LayerHandle;
	CDMap* map;
public:
	property LayerType _LayerType
	{
		virtual LayerType get()
		{
			if (map->get_OgrLayer(LayerHandle) != nullptr)
			{
				return LayerType::VectorLayer;
			}

			if (map->get_Shapefile(LayerHandle) != nullptr)
			{
				return LayerType::Shapefile;
			}

			if (map->get_Image(LayerHandle) != nullptr)
			{
				return LayerType::Image;
			}

			if (map->get_WmsLayer(LayerHandle) != nullptr)
			{
				return LayerType::WmsLayer;
			}

			return LayerType::Invalid;
		}
	};
}
