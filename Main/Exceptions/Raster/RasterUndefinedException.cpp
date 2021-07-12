#include "RasterUndefinedException.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		RasterUndefinedException::RasterUndefinedException() : InvalidOperationException(ExceptionMessages::Raster_RasterUndefined)
		{
			Log();
		}

		void RasterUndefinedException::Log()
		{
			LogManager::DefaultLogManager::Exception(this);
		}
	}
}
