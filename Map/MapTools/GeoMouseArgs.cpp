using namespace System;

#include "GeoMouseArgs.h"
#include "../Components/IMap.h"

using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		GeoMouseArgs::GeoMouseArgs(MouseEventArgs ^e, IMap ^inMap) : MouseEventArgs(e->Button, e->Clicks, e->X, e->Y, e->Delta)
		{
			if (inMap != nullptr)
			{
				_geographicLocation = inMap->PixelToProj(e->Location);
				_map = inMap;
			}
		}

		Coordinate ^GeoMouseArgs::GeographicLocation::get()
		{
			return _geographicLocation;
		}

		void GeoMouseArgs::GeographicLocation::set(Coordinate ^value)
		{
			_geographicLocation = value;
		}

		IMap ^GeoMouseArgs::Map::get()
		{
			return _map;
		}

		void GeoMouseArgs::Map::set(IMap ^value)
		{
			_map = value;
		}

		bool GeoMouseArgs::Handled::get()
		{
			return _handled;
		}

		void GeoMouseArgs::Handled::set(bool value)
		{
			_handled = value;
		}
	}
}
