using namespace System;

#include "PointSymbolizerEventArgs.h"
#include "IPointSymbolizer.h"

namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PointSymbolizerEventArgs::PointSymbolizerEventArgs(IPointSymbolizer ^symbolizer) : FeatureSymbolizerEventArgs(symbolizer)
		{

		}

		IPointSymbolizer ^PointSymbolizerEventArgs::Symbolizer::get()
		{
			return dynamic_cast<IPointSymbolizer^>(FeatureSymbolizerEventArgs::Symbolizer);
		}

		void PointSymbolizerEventArgs::Symbolizer::set(IPointSymbolizer ^value)
		{
			FeatureSymbolizerEventArgs::Symbolizer = value;
		}
	}
}
