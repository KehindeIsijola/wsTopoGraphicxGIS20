#include "FeatureSymbolizerEventArgs.h"
#include "IFeatureSymbolizer.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureSymbolizerEventArgs::FeatureSymbolizerEventArgs(IFeatureSymbolizer ^symbolizer)
		{
			_symbolizer = symbolizer;
		}

		IFeatureSymbolizer ^FeatureSymbolizerEventArgs::Symbolizer::get()
		{
			return _symbolizer;
		}

		void FeatureSymbolizerEventArgs::Symbolizer::set(IFeatureSymbolizer ^value)
		{
			_symbolizer = value;
		}
	}
}
