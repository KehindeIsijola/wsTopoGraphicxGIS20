#include "ZoneEventArgs.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace GeoMap
	{

		ZoneEventArgs::ZoneEventArgs(Zones inZone)
		{
			_zone = inZone;
		}

		Zones ZoneEventArgs::Zone::get()
		{
			return _zone;
		}

		void ZoneEventArgs::Zone::set(Zones value)
		{
			_zone = value;
		}
	}
}
