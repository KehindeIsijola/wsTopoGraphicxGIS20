#include "NodeMap.h"

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		NodeMap::NodeMap(NodeFactory ^nodeFact)
		{
			this->nodeFact = nodeFact;
		}

		Node ^NodeMap::AddNode(Coordinate ^coord)
		{
			Node ^node = safe_cast<Node^>(nodeMap[coord]);
			if (node == nullptr)
			{
				node = nodeFact->CreateNode(coord);
				nodeMap->Add(coord, node);
			}
			return node;
		}

		Node ^NodeMap::AddNode(Node ^n)
		{
			Node ^node = safe_cast<Node^>(nodeMap[n->Coordinate]);
			if (node == nullptr)
			{
				nodeMap->Add(n->Coordinate, n);
				return n;
			}
			node->MergeLabel(n);
			return node;
		}

		void NodeMap::Add(EdgeEnd ^e)
		{
			Coordinate ^p = e->Coordinate;
			Node ^n = AddNode(p);
			n->Add(e);
		}

		Node ^NodeMap::Find(Coordinate ^coord)
		{
			return safe_cast<Node^>(nodeMap[coord]);
		}

		Collections::IEnumerator ^NodeMap::GetEnumerator()
		{
			return nodeMap->Values->GetEnumerator();
		}

		IList ^NodeMap::Values::get()
		{
			return gcnew ArrayList(nodeMap->Values);
		}

		IList ^NodeMap::GetBoundaryNodes(int geomIndex)
		{
			IList ^bdyNodes = gcnew ArrayList();
			for (IEnumerator ^i = GetEnumerator(); i->MoveNext();)
			{
				Node ^node = safe_cast<Node^>(i->Current);
				if (node->Label->GetLocation(geomIndex) == Locations::Boundary)
				{
					bdyNodes->Add(node);
				}
			}
			return bdyNodes;
		}

		void NodeMap::Write(StreamWriter ^outstream)
		{
			for (IEnumerator ^i = GetEnumerator(); i->MoveNext();)
			{
				Node ^n = safe_cast<Node^>(i->Current);
				n->Write(outstream);
			}
		}
	}
}
