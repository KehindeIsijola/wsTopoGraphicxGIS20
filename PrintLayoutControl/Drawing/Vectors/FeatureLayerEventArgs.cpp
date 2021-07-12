#include "FeatureLayerEventArgs.h"
#include "IFeatureLayer.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureLayerEventArgs::FeatureLayerEventArgs(IFeatureLayer ^featureLayer)
		{
			_featureLayer = featureLayer;
		}

		IFeatureLayer ^FeatureLayerEventArgs::FeatureLayer::get()
		{
			return _featureLayer;
		}

		void FeatureLayerEventArgs::FeatureLayer::set(IFeatureLayer ^value)
		{
			_featureLayer = value;
		}
	}
}
