#include "Edge.h"
#include "DirectedEdge.h"
#include "Node.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{

				Edge::Edge()
				{
				}

				Edge::Edge(DirectedEdge ^de0, DirectedEdge ^de1)
				{
					SetDirectedEdges(de0, de1);
				}

				void Edge::SetDirectedEdges(DirectedEdge ^de0, DirectedEdge ^de1)
				{
					dirEdge = gcnew array<DirectedEdge^> {de0, de1};
					de0->Edge = this;
					de1->Edge = this;
					de0->Sym = de1;
					de1->Sym = de0;
					de0->FromNode->AddOutEdge(de0);
					de1->FromNode->AddOutEdge(de1);
				}

				DirectedEdge ^Edge::GetDirEdge(int i)
				{
					return dirEdge[i];
				}

				DirectedEdge ^Edge::GetDirEdge(Node ^fromNode)
				{
					if (dirEdge[0]->FromNode == fromNode)
					{
						return dirEdge[0];
					}
					if (dirEdge[1]->FromNode == fromNode)
					{
						return dirEdge[1];
					}
					// node not found
					// possibly should throw an exception here?
					return nullptr;
				}

				Node ^Edge::GetOppositeNode(Node ^node)
				{
					if (dirEdge[0]->FromNode == node)
					{
						return dirEdge[0]->ToNode;
					}
					if (dirEdge[1]->FromNode == node)
					{
						return dirEdge[1]->ToNode;
					}
					// node not found
					// possibly should throw an exception here?
					return nullptr;
				}

				void Edge::Remove()
				{
					this->dirEdge = nullptr;
				}

				bool Edge::IsRemoved::get()
				{
					return dirEdge == nullptr;
				}

				bool Edge::IsVisited::get()
				{
					return GraphComponent::IsVisited;
				}

				void Edge::IsVisited::set(bool value)
				{
					GraphComponent::IsVisited = value;
				}
			}
		}
	}
}
