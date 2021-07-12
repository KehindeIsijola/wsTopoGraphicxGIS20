#include "SimplePointInAreaLocator.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/GeometryCollectionEnumerator.h"

namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				SimplePointInAreaLocator::SimplePointInAreaLocator()
				{
				}

				Locations ^SimplePointInAreaLocator::Locate(Coordinate ^p, IGeometry ^geom)
				{
					if (geom->IsEmpty)
					{
						return Locations::Exterior;
					}

					if (ContainsPoint(p, geom))
					{
						return Locations::Interior;
					}
					return Locations::Exterior;
				}

				bool SimplePointInAreaLocator::ContainsPoint(Coordinate ^p, IGeometry ^geom)
				{
					if (dynamic_cast<Polygon^>(geom) != nullptr)
					{
						return ContainsPointInPolygon(p, safe_cast<Polygon^>(geom));
					}
					else if (dynamic_cast<GeometryCollection^>(geom) != nullptr)
					{
						Collections::IEnumerator ^geomi = gcnew GeometryCollectionEnumerator(safe_cast<GeometryCollection^>(geom));
						while (geomi->MoveNext())
						{
							Geometry ^g2 = safe_cast<Geometry^>(geomi->Current);
							// if(g2 != geom)  --- Diego Guidi say's: Java code tests reference equality: in C# with operator overloads we tests the object.equals()... more slower!                    
							if (!Object::ReferenceEquals(g2, geom))
							{
								if (ContainsPoint(p, g2))
								{
									return true;
								}
							}
						}
					}
					return false;
				}

				bool SimplePointInAreaLocator::ContainsPointInPolygon(Coordinate ^p, IPolygon ^poly)
				{
					if (poly->IsEmpty)
					{
						return false;
					}
					LinearRing ^shell = safe_cast<LinearRing^>(poly->Shell);
					if (!CGAlgorithms::IsPointInRing(p, shell->Coordinates))
					{
						return false;
					}
					// now test if the point lies in or on the holes
					for (int i = 0; i < poly->NumHoles; i++)
					{
						LinearRing ^hole = safe_cast<LinearRing^>(poly->GetInteriorRingN(i));
						if (CGAlgorithms::IsPointInRing(p, hole->Coordinates))
						{
							return false;
						}
					}
					return true;
				}
			}
		}
	}
}
