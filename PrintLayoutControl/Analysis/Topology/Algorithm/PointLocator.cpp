using namespace System;

#include "PointLocator.h"
#include "CGAlgorithms.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::GeometriesGraph;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				PointLocator::PointLocator()
				{
				}

				bool PointLocator::Intersects(Coordinate ^p, IGeometry ^geom)
				{
					return Locate(p, geom) != Locations::Exterior;
				}

				Locations ^PointLocator::Locate(Coordinate ^p, Geometry ^geom)
				{
					if (geom->IsEmpty)
					{
						return Locations::Exterior;
					}
					if (dynamic_cast<ILineString^>(geom) != nullptr)
					{
						return LocateInLineString(p, safe_cast<ILineString^>(geom));
					}
					else if (dynamic_cast<IPolygon^>(geom) != nullptr)
					{
						return LocateInPolygon(p, safe_cast<IPolygon^>(geom));
					}

					isIn = false;
					numBoundaries = 0;
					ComputeLocation(p, geom);
					if (GeometryGraph::IsInBoundary(numBoundaries))
					{
						return Locations::Boundary;
					}
					if (numBoundaries > 0 || isIn)
					{
						return Locations::Interior;
					}
					return Locations::Exterior;
				}

				void PointLocator::ComputeLocation(Coordinate ^p, Geometry ^geom)
				{
					if (dynamic_cast<ILineString^>(geom) != nullptr)
					{
						UpdateLocationInfo(Locate(p, safe_cast<LineString^>(geom)));
					}
					else if (dynamic_cast<IPolygon^>(geom) != nullptr)
					{
						UpdateLocationInfo(Locate(p, safe_cast<Polygon^>(geom)));
					}
					else if (dynamic_cast<IMultiLineString^>(geom) != nullptr)
					{
						MultiLineString ^ml = safe_cast<MultiLineString^>(geom);
						for each (LineString ^l in ml->Geometries)
						{
							UpdateLocationInfo(Locate(p, l));
						}
					}
					else if (dynamic_cast<MultiPolygon^>(geom) != nullptr)
					{
						MultiPolygon ^mpoly = safe_cast<MultiPolygon^>(geom);
						for each (Polygon ^poly in mpoly->Geometries)
						{
							UpdateLocationInfo(Locate(p, poly));
						}
					}
					else if (dynamic_cast<IGeometryCollection^>(geom) != nullptr)
					{
						Generic::IEnumerator ^geomi = gcnew GeometryCollectionEnumerator(safe_cast<GeometryCollection^>(geom));
						while (geomi->MoveNext())
						{
							Geometry ^g2 = safe_cast<Geometry^>(geomi->Current);
							if (g2 != geom)
							{
								ComputeLocation(p, g2);
							}
						}
					}
				}

				void PointLocator::UpdateLocationInfo(Locations ^loc)
				{
					if (loc == Locations::Interior)
					{
						isIn = true;
					}
					if (loc == Locations::Boundary)
					{
						numBoundaries++;
					}
				}

				Locations ^PointLocator::LocateInLineString(Coordinate ^p, ILineString ^l)
				{
					IList<Coordinate^> ^pt = l->Coordinates;
					if (!l->IsClosed)
					{
						if (p->Equals(pt[0]) || p->Equals(pt[pt->Count - 1]))
						{
							return Locations::Boundary;
						}
					}
					if (CGAlgorithms::IsOnLine(p, pt))
					{
						return Locations::Interior;
					}
					return Locations::Exterior;
				}

				Locations ^PointLocator::LocateInPolygonRing(Coordinate ^p, IBasicGeometry ^ring)
				{
					// can this test be folded into IsPointInRing?
					if (CGAlgorithms::IsOnLine(p, ring->Coordinates))
					{
						return Locations::Boundary;
					}
					if (CGAlgorithms::IsPointInRing(p, ring->Coordinates))
					{
						return Locations::Interior;
					}
					return Locations::Exterior;
				}

				Locations ^PointLocator::LocateInPolygon(Coordinate ^p, IPolygon ^poly)
				{
					if (poly->IsEmpty)
					{
						return Locations::Exterior;
					}
					LinearRing ^shell = safe_cast<LinearRing^>(poly->Shell);
					Locations ^shellLoc = LocateInPolygonRing(p, shell);
					if (shellLoc == Locations::Exterior)
					{
						return Locations::Exterior;
					}
					if (shellLoc == Locations::Boundary)
					{
						return Locations::Boundary;
					}
					// now test if the point lies in or on the holes
					for each (LinearRing ^hole in poly->Holes)
					{
						Locations ^holeLoc = LocateInPolygonRing(p, hole);
						if (holeLoc == Locations::Interior)
						{
							return Locations::Exterior;
						}
						if (holeLoc == Locations::Boundary)
						{
							return Locations::Boundary;
						}
					}
					return Locations::Interior;
				}
			}
		}
	}
}
