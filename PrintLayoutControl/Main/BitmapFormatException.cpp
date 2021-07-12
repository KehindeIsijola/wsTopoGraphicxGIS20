#include "BitmapFormatException.h"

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

		BitmapFormatException::BitmapFormatException()
		{
			Log();
		}

		void BitmapFormatException::Log()
		{
			TopoGraphicxGIS::Components->LogManager.DefaultLogManager.Exception(this);
		}
	}
}
