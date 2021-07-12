#include "PolygonizeDirectedEdge.h"
#include "EdgeRing.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Planargraph;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Polygonize
				{

					PolygonizeDirectedEdge::PolygonizeDirectedEdge(Node ^from, Node ^to, Coordinate ^directionPt, bool edgeDirection) : DirectedEdge(from, to, directionPt, edgeDirection)
					{
					}

					Int64 PolygonizeDirectedEdge::Label::get()
					{
						return label;
					}

					void PolygonizeDirectedEdge::Label::set(Int64 value)
					{
						label = value;
					}

					PolygonizeDirectedEdge ^PolygonizeDirectedEdge::Next::get()
					{
						return next;
					}

					void PolygonizeDirectedEdge::Next::set(PolygonizeDirectedEdge ^value)
					{
						next = value;
					}

					bool PolygonizeDirectedEdge::IsInRing::get()
					{
						return Ring != nullptr;
					}

					EdgeRing ^PolygonizeDirectedEdge::Ring::get()
					{
						return this->edgeRing;
					}

					void PolygonizeDirectedEdge::Ring::set(EdgeRing ^value)
					{
						edgeRing = value;
					}
				}
			}
		}
	}
}
