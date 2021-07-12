#include "RepeatedPointTester.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Valid
				{

					Coordinate ^RepeatedPointTester::Coordinate::get()
					{
						return _repeatedCoord;
					}

					bool RepeatedPointTester::HasRepeatedPoint(IGeometry ^g)
					{
						if (g->IsEmpty)
						{
							return false;
						}
						if (dynamic_cast<Point^>(g) != nullptr)
						{
							return false;
						}
						if (dynamic_cast<MultiPoint^>(g) != nullptr)
						{
							return false;
						}
							// LineString also handles LinearRings
						if (dynamic_cast<LineString^>(g) != nullptr)
						{
							return HasRepeatedPoint(g->Coordinates);
						}
						if (dynamic_cast<Polygon^>(g) != nullptr)
						{
							return HasRepeatedPoint(safe_cast<IPolygon^>(g));
						}
						if (dynamic_cast<GeometryCollection^>(g) != nullptr)
						{
							return HasRepeatedPoint(safe_cast<IGeometryCollection^>(g));
						}
						throw gcnew NotSupportedException(g->GetType()->FullName);
					}

					bool RepeatedPointTester::HasRepeatedPoint(IList<Coordinate^> ^coord)
					{
						for (int i = 1; i < coord->Count; i++)
						{
							if (coord[i - 1]->Equals(coord[i]))
							{
								_repeatedCoord = coord[i];
								return true;
							}
						}
						return false;
					}

					bool RepeatedPointTester::HasRepeatedPoint(IPolygon ^p)
					{
						if (HasRepeatedPoint(p->Shell.Coordinates))
						{
							return true;
						}
						for (int i = 0; i < p->NumHoles; i++)
						{
							if (HasRepeatedPoint(p->GetInteriorRingN(i).Coordinates))
							{
								return true;
							}
						}
						return false;
					}

					bool RepeatedPointTester::HasRepeatedPoint(IGeometryCollection ^gc)
					{
						for (int i = 0; i < gc->NumGeometries; i++)
						{
							IGeometry ^g = gc->GetGeometryN(i);
							if (HasRepeatedPoint(g))
							{
								return true;
							}
						}
						return false;
					}
				}
			}
		}
	}
}
