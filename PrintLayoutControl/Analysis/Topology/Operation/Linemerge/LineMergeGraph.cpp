using namespace System;

#include "LineMergeGraph.h"
#include "LineMergeDirectedEdge.h"
#include "LineMergeEdge.h"

using namespace System::Collections::Generic;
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
				namespace Linemerge
				{

					void LineMergeGraph::AddEdge(LineString ^lineString)
					{
						if (lineString->IsEmpty)
						{
							return;
						}
						IList<Coordinate^> ^coordinates = CoordinateArrays::RemoveRepeatedPoints(lineString->Coordinates);
						Coordinate ^startCoordinate = coordinates[0];
						Coordinate ^endCoordinate = coordinates[coordinates->Count - 1];
						Node ^startNode = GetNode(startCoordinate);
						Node ^endNode = GetNode(endCoordinate);
						DirectedEdge ^directedEdge0 = gcnew LineMergeDirectedEdge(startNode, endNode, coordinates[1], true);
						DirectedEdge ^directedEdge1 = gcnew LineMergeDirectedEdge(endNode, startNode, coordinates[coordinates->Count - 2], false);
						Edge ^edge = gcnew LineMergeEdge(lineString);
						edge->SetDirectedEdges(directedEdge0, directedEdge1);
						Add(edge);
					}

					Node ^LineMergeGraph::GetNode(Coordinate ^coordinate)
					{
						Node ^node = FindNode(coordinate);
						if (node == nullptr)
						{
							node = gcnew Node(coordinate);
							Add(node);
						}
						return node;
					}
				}
			}
		}
	}
}
