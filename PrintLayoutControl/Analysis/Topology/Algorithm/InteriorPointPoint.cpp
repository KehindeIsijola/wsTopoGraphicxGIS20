#include "InteriorPointPoint.h"

using namespace System;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				InteriorPointPoint::InteriorPointPoint(IGeometry ^g)
				{
					_centroid = gcnew Coordinate(g->Centroid);
					Add(g);
				}

				void InteriorPointPoint::Add(IGeometry ^geom)
				{
					if (dynamic_cast<Point^>(geom) != nullptr)
					{
						Add(geom->Coordinate);
					}
					else if (dynamic_cast<GeometryCollection^>(geom) != nullptr)
					{
						GeometryCollection ^gc = safe_cast<GeometryCollection^>(geom);
						for each (Geometry ^geometry in gc->Geometries)
						{
							Add(geometry);
						}
					}
				}

				void InteriorPointPoint::Add(Coordinate ^point)
				{
					double dist = point->Distance(_centroid);
					if (dist < _minDistance)
					{
						_interiorPoint = gcnew Coordinate(point);
						_minDistance = dist;
					}
				}

				Coordinate ^InteriorPointPoint::InteriorPoint::get()
				{
					return _interiorPoint;
				}
			}
		}
	}
}
