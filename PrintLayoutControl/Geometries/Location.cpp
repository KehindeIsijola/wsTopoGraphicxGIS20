#include "Location.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Char Location::ToLocationSymbol(Locations locationValue)
		{
			switch (locationValue)
			{
				case Locations::Exterior:
					return 'e';
				case Locations::Boundary:
					return 'b';
				case Locations::Interior:
					return 'i';
				case Locations::Null:
					return '-';
			}
			throw gcnew ArgumentException("Unknown location value: " + locationValue);
		}
	}
}
