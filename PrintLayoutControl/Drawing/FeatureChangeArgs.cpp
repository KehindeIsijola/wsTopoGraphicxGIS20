#include "FeatureChangeArgs.h"

using namespace System;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureChangeArgs::FeatureChangeArgs(List<int> ^inChangedFeatures)
		{
			_changedFeatures = inChangedFeatures;
		}

		List<int> ^FeatureChangeArgs::ChangedFeatures::get()
		{
			return _changedFeatures;
		}

		void FeatureChangeArgs::ChangedFeatures::set(List<int> ^value)
		{
			_changedFeatures = value;
		}
	}
}
