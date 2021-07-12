using namespace System;

#include "PolygonSymbolizerEventArgs.h"
#include "IPolygonSymbolizer.h"

namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PolygonSymbolizerEventArgs::PolygonSymbolizerEventArgs(IPolygonSymbolizer ^symbolizer) : FeatureSymbolizerEventArgs(symbolizer)
		{

		}

		IPolygonSymbolizer ^PolygonSymbolizerEventArgs::Symbolizer::get()
		{
			return dynamic_cast<IPolygonSymbolizer^>(FeatureSymbolizerEventArgs::Symbolizer);
		}

		void PolygonSymbolizerEventArgs::Symbolizer::set(IPolygonSymbolizer ^value)
		{
			FeatureSymbolizerEventArgs::Symbolizer = value;
		}
	}
}
