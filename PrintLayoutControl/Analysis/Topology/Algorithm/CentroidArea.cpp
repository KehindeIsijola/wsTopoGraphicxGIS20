using namespace System;

#include "CentroidArea.h"
#include "CGAlgorithms.h"

using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				void CentroidArea::Add(IGeometry ^geom)
				{
					if (dynamic_cast<Polygon^>(geom) != nullptr)
					{
						Polygon ^poly = dynamic_cast<Polygon^>(geom);
						BasePoint = poly->Shell.Coordinates[0];
						Add(poly);
					}
					else if (dynamic_cast<GeometryCollection^>(geom) != nullptr)
					{
						GeometryCollection ^gc = dynamic_cast<GeometryCollection^>(geom);
						for each (Geometry ^geometry in gc->Geometries)
						{
							Add(geometry);
						}
					}
				}

				void CentroidArea::Add(array<Coordinate^> ^ring)
				{
					BasePoint = ring[0];
					AddShell(ring);
				}

				Coordinate ^CentroidArea::Centroid::get()
				{
					Coordinate ^cent = gcnew Coordinate();
					cent->X = _cg3->X / 3 / _areasum2;
					cent->Y = _cg3->Y / 3 / _areasum2;
					return cent;
				}

				void CentroidArea::BasePoint::set(Coordinate ^value)
				{
					_basePt = value;
				}

				void CentroidArea::Add(IPolygon ^poly)
				{
					AddShell(poly->Shell.Coordinates);

					for each (LineString ^ls in poly->Holes)
					{
						AddHole(ls->Coordinates);
					}
				}

				void CentroidArea::AddShell(IList<Coordinate^> ^pts)
				{
					bool isPositiveArea = !CGAlgorithms::IsCounterClockwise(pts);
					for (int i = 0; i < pts->Count - 1; i++)
					{
						AddTriangle(_basePt, pts[i], pts[i + 1], isPositiveArea);
					}
				}

				void CentroidArea::AddHole(IList<Coordinate^> ^pts)
				{
					bool isPositiveArea = CGAlgorithms::IsCounterClockwise(pts);
					for (int i = 0; i < pts->Count - 1; i++)
					{
						AddTriangle(_basePt, pts[i], pts[i + 1], isPositiveArea);
					}
				}

				void CentroidArea::AddTriangle(Coordinate ^p0, Coordinate ^p1, Coordinate ^p2, bool isPositiveArea)
				{
					double sign = (isPositiveArea) ? 1.0 : -1.0;
					Coordinate ^triangleCent3; // temporary variable to hold centroid of triangle
					Centroid3(p0, p1, p2, triangleCent3);
					double area2 = Area2(p0, p1, p2);
					_cg3->X += sign * area2 * triangleCent3->X;
					_cg3->Y += sign * area2 * triangleCent3->Y;
					_areasum2 += sign * area2;
				}

				void CentroidArea::Centroid3(Coordinate ^p1, Coordinate ^p2, Coordinate ^p3, Coordinate ^%c)
				{
					c = gcnew Coordinate();
					c->X = p1->X + p2->X + p3->X;
					c->Y = p1->Y + p2->Y + p3->Y;
					return;
				}

				double CentroidArea::Area2(Coordinate ^p1, Coordinate ^p2, Coordinate ^p3)
				{
					return (p2->X - p1->X) * (p3->Y - p1->Y) - (p3->X - p1->X) * (p2->Y - p1->Y);
				}
			}
		}
	}
}
