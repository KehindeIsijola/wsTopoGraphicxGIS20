#include "Position2D.h"

using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Position2D::Position2D()
		{

		}

		Position2D::Position2D(double x, double y)
		{
			X = x;
			Y = y;
		}

		void Position2D::OnRandomize(Random ^generator)
		{
			X = generator->NextDouble() * 2000 - 1000;
			Y = generator->NextDouble() * 2000 - 1000;
		}

		Coordinate ^Position2D::ToCoordinate()
		{
			return gcnew Coordinate(X, Y);
		}
	}
}
