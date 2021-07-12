using namespace System;

#include "GeoDrawVerifyArgs.h"

namespace TopoGraphicxGIS
{
	namespace GeoMap
	{

		GeoDrawVerifyArgs::GeoDrawVerifyArgs(MapDrawArgs ^args) : MapDrawArgs(args->Graphics, args->ClipRectangle, args->GeoGraphics)
		{

		}

		bool GeoDrawVerifyArgs::Handled::get()
		{
			return _handled;
		}

		void GeoDrawVerifyArgs::Handled::set(bool value)
		{
			_handled = value;
		}
	}
}
