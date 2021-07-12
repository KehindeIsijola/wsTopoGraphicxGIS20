#include "Dimension.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Dimension::Dimension()
		{
		}

		Char Dimension::ToDimensionSymbol(Dimensions dimensionValue)
		{
			switch (dimensionValue)
			{
				case Dimensions::False:
					return 'F';
				case Dimensions::True:
					return 'T';
				case Dimensions::Dontcare:
					return '*';
				case Dimensions::Point:
					return '0';
				case Dimensions::Curve:
					return '1';
				case Dimensions::Surface:
					return '2';
				default:
					throw gcnew ArgumentOutOfRangeException("Unknown dimension value: " + dimensionValue);
			}
		}

		Dimensions Dimension::ToDimensionValue(Char dimensionSymbol)
		{
			switch (Char::ToUpper(dimensionSymbol))
			{
				case 'F':
					return Dimensions::False;
				case 'T':
					return Dimensions::True;
				case '*':
					return Dimensions::Dontcare;
				case '0':
					return Dimensions::Point;
				case '1':
					return Dimensions::Curve;
				case '2':
					return Dimensions::Surface;
				default:
					throw gcnew ArgumentOutOfRangeException("Unknown dimension symbol: " + dimensionSymbol);
			}
		}
	}
}
