#include "InteriorPointLine.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				InteriorPointLine::InteriorPointLine(IGeometry ^g)
				{
					_centroid = gcnew Coordinate(g->Centroid);
					AddInterior(g);

					if (_interiorPoint == nullptr)
					{
						AddEndpoints(g);
					}
				}

				Coordinate ^InteriorPointLine::InteriorPoint::get()
				{
					return _interiorPoint;
				}

				void InteriorPointLine::AddInterior(IGeometry ^geom)
				{
					if (dynamic_cast<ILineString^>(geom) != nullptr)
					{
						AddInterior(geom->Coordinates);
					}
					else if (dynamic_cast<GeometryCollection^>(geom) != nullptr)
					{
						GeometryCollection ^gc = safe_cast<GeometryCollection^>(geom);
						for each (Geometry ^geometry in gc->Geometries)
						{
							AddInterior(geometry);
						}
					}
				}

				void InteriorPointLine::AddInterior(IEnumerable<Coordinate^> ^pts)
				{
					for each (Coordinate ^pt in pts)
					{
						Add(pt);
					}
				}

				void InteriorPointLine::AddEndpoints(IGeometry ^geom)
				{
					if (dynamic_cast<LineString^>(geom) != nullptr)
					{
						AddEndpoints(geom->Coordinates);
					}
					else if (dynamic_cast<GeometryCollection^>(geom) != nullptr)
					{
						GeometryCollection ^gc = safe_cast<GeometryCollection^>(geom);
						for each (Geometry ^geometry in gc->Geometries)
						{
							AddEndpoints(geometry);
						}
					}
				}

				void InteriorPointLine::AddEndpoints(IEnumerable<Coordinate^> ^pts)
				{
					Add(pts->First());
					Add(pts->Last());
				}

				void InteriorPointLine::Add(Coordinate ^point)
				{
					double dist = point->Distance(_centroid);
					if (dist < _minDistance)
					{
						_interiorPoint = gcnew Coordinate(point);
						_minDistance = dist;
					}
				}
			}
		}
	}
}
