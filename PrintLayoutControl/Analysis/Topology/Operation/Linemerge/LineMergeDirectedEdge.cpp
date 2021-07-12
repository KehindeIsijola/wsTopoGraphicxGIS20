#include "LineMergeDirectedEdge.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Planargraph;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Linemerge
				{

					LineMergeDirectedEdge::LineMergeDirectedEdge(Node ^from, Node ^to, Coordinate ^directionPt, bool edgeDirection) : DirectedEdge(from, to, directionPt, edgeDirection)
					{
					}

					LineMergeDirectedEdge ^LineMergeDirectedEdge::Next::get()
					{
						if (ToNode->Degree != 2)
						{
							return nullptr;
						}
						if (ToNode->OutEdges->Edges[0] == Sym)
						{
							return safe_cast<LineMergeDirectedEdge^>(ToNode->OutEdges->Edges[1]);
						}
						Assert::IsTrue(ToNode->OutEdges->Edges[1] == Sym);
						return safe_cast<LineMergeDirectedEdge^>(ToNode->OutEdges->Edges[0]);
					}
				}
			}
		}
	}
}
