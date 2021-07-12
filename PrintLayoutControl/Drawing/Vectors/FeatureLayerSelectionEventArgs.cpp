using namespace System;

#include "FeatureLayerSelectionEventArgs.h"
#include "ISelection.h"
#include "IFeatureLayer.h"

using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureLayerSelectionEventArgs::FeatureLayerSelectionEventArgs(IFeatureLayer ^fl, ISelection ^selection) : FeatureLayerEventArgs(fl)
		{
			_selection = selection;
		}

		ISelection ^FeatureLayerSelectionEventArgs::Selection::get()
		{
			return _selection;
		}

		void FeatureLayerSelectionEventArgs::Selection::set(ISelection ^value)
		{
			_selection = value;
		}
	}
}
