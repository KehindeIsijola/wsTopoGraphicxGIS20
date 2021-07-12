using namespace System;

#include "LineSymbolizerEventArgs.h"
#include "ILineSymbolizer.h"

namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LineSymbolizerEventArgs::LineSymbolizerEventArgs(ILineSymbolizer ^symbolizer) : FeatureSymbolizerEventArgs(symbolizer)
		{

		}

		ILineSymbolizer ^LineSymbolizerEventArgs::Symbolizer::get()
		{
			return dynamic_cast<ILineSymbolizer^>(FeatureSymbolizerEventArgs::Symbolizer);
		}

		void LineSymbolizerEventArgs::Symbolizer::set(ILineSymbolizer ^value)
		{
			FeatureSymbolizerEventArgs::Symbolizer = value;
		}
	}
}
