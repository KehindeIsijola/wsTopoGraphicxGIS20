#include "MinimalEdgeRing.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Overlay
				{

					MinimalEdgeRing::MinimalEdgeRing(DirectedEdge ^start, IGeometryFactory ^geometryFactory) : EdgeRing(start, geometryFactory)
					{
					}

					DirectedEdge ^MinimalEdgeRing::GetNext(DirectedEdge ^de)
					{
						return de->NextMin;
					}

					void MinimalEdgeRing::SetEdgeRing(DirectedEdge ^de, EdgeRing ^er)
					{
						de->MinEdgeRing = er;
					}
				}
			}
		}
	}
}
