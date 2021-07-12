#include "Node.h"
#include "DirectedEdge.h"
#include "DirectedEdgeStar.h"
#include "Edge.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace Iesi::Collections;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{

				IList ^Node::getEdgesBetween(Node ^node0, Node ^node1)
				{
					IList ^edges0 = DirectedEdge::ToEdges(node0->OutEdges->Edges);
					ISet ^commonEdges = gcnew HashedSet(edges0);
					IList ^edges1 = DirectedEdge::ToEdges(node1->OutEdges->Edges);
					commonEdges->RetainAll(edges1);
					return gcnew ArrayList(commonEdges);
				}

				Node::Node(Coordinate ^pt) : Node(pt, gcnew DirectedEdgeStar())
				{
				}

				Node::Node(Coordinate ^pt, DirectedEdgeStar ^deStar)
				{
					this->pt = pt;
					this->deStar = deStar;
				}

				Coordinate ^Node::Coordinate::get()
				{
					return pt;
				}

				void Node::AddOutEdge(DirectedEdge ^de)
				{
					deStar->Add(de);
				}

				DirectedEdgeStar ^Node::OutEdges::get()
				{
					return deStar;
				}

				int Node::Degree::get()
				{
					return deStar->Degree;
				}

				int Node::GetIndex(Edge ^edge)
				{
					return deStar->GetIndex(edge);
				}

				void Node::Remove()
				{
					pt = nullptr;
				}

				bool Node::IsRemoved::get()
				{
					return pt == nullptr;
				}

				String ^Node::ToString()
				{
					return "NODE: " + pt->ToString() + ": " + Degree;
				}
			}
		}
	}
}
