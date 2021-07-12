#include "GeometryLocation.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Distance
				{

					GeometryLocation::GeometryLocation(Geometry ^component, int segIndex, Geometries::Coordinate ^pt)
					{
						this->component = component;
						this->segIndex = segIndex;
						this->pt = gcnew Geometries::Coordinate(pt);
					}

					GeometryLocation::GeometryLocation(Geometry ^component, Geometries::Coordinate ^pt) : GeometryLocation(component, InsideArea, pt)
					{
					}

					Geometry ^GeometryLocation::GeometryComponent::get()
					{
						return component;
					}

					int GeometryLocation::SegmentIndex::get()
					{
						return segIndex;
					}

					Coordinate ^GeometryLocation::Coordinate::get()
					{
						return pt;
					}

					bool GeometryLocation::IsInsideArea::get()
					{
						return segIndex == InsideArea;
					}
				}
			}
		}
	}
}
