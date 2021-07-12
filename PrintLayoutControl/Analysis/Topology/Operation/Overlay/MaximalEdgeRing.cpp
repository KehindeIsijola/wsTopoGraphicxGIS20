#include "MaximalEdgeRing.h"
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

					MaximalEdgeRing::MaximalEdgeRing(DirectedEdge ^start, IGeometryFactory ^geometryFactory) : EdgeRing(start, geometryFactory)
					{
					}

					DirectedEdge ^MaximalEdgeRing::GetNext(DirectedEdge ^de)
					{
						return de->Next;
					}

					void MaximalEdgeRing::SetEdgeRing(DirectedEdge ^de, EdgeRing ^er)
					{
						de->EdgeRing = er;
					}

					void MaximalEdgeRing::LinkDirectedEdgesForMinimalEdgeRings()
					{
						DirectedEdge ^de = StartDe;
						do
						{
							Node ^node = de->Node;
							(safe_cast<DirectedEdgeStar^>(node->Edges))->LinkMinimalDirectedEdges(this);
							de = de->Next;
						} while (de != StartDe);
					}

					IList ^MaximalEdgeRing::BuildMinimalRings()
					{
						IList ^minEdgeRings = gcnew ArrayList();
						DirectedEdge ^de = StartDe;
						do
						{
							if (de->MinEdgeRing == nullptr)
							{
								EdgeRing ^minEr = gcnew MinimalEdgeRing(de, InnerGeometryFactory);
								minEdgeRings->Add(minEr);
							}
							de = de->Next;
						} while (de != StartDe);
						return minEdgeRings;
					}
				}
			}
		}
	}
}
