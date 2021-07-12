#include "FeatureEventArgs.h"
#include "IFeature.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		FeatureEventArgs::FeatureEventArgs(IFeature ^inFeature)
		{
			_feature = inFeature;
		}

		IFeature ^FeatureEventArgs::Feature::get()
		{
			return _feature;
		}

		void FeatureEventArgs::Feature::set(IFeature ^value)
		{
			_feature = value;
		}
	}
}
