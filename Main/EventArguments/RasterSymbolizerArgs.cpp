#include "RasterSymbolizerArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		RasterSymbolizerArgs::RasterSymbolizerArgs(IRasterSymbolizer ^rasterSymbolizer)
		{
			_rasterSymbolizer = rasterSymbolizer;
		}

		IRasterSymbolizer ^RasterSymbolizerArgs::RasterSymbolizer::get()
		{
			return _rasterSymbolizer;
		}

		void RasterSymbolizerArgs::RasterSymbolizer::set(IRasterSymbolizer ^value)
		{
			_rasterSymbolizer = value;
		}
	}
}
