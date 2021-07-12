#include "ConnectedSubgraphFinder.h"
#include "../PlanarGraph.h"
#include "../GraphComponent.h"
#include "../Edge.h"
#include "../Node.h"
#include "../Subgraph.h"
#include "../DirectedEdgeStar.h"
#include "../DirectedEdge.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Analysis::Topology::Algorithm;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{
				namespace Algorithm
				{

					ConnectedSubgraphFinder::ConnectedSubgraphFinder(PlanarGraph ^graph)
					{
						this->graph = graph;
					}

					IList ^ConnectedSubgraphFinder::GetConnectedSubgraphs()
					{
						IList ^subgraphs = gcnew ArrayList();

						GraphComponent::SetVisited(graph->GetNodeEnumerator(), false);
						IEnumerator ^ienum = graph->GetEdgeEnumerator();
						while (ienum->MoveNext())
						{
							Edge ^e = dynamic_cast<Edge^>(ienum->Current);
							Node ^node = e->GetDirEdge(0)->FromNode;
							if (!node->IsVisited)
							{
								subgraphs->Add(FindSubgraph(node));
							}
						}
						return subgraphs;
					}

					Subgraph ^ConnectedSubgraphFinder::FindSubgraph(Node ^node)
					{
						Subgraph ^subgraph = gcnew Subgraph(graph);
						AddReachable(node, subgraph);
						return subgraph;
					}

					void ConnectedSubgraphFinder::AddReachable(Node ^startNode, Subgraph ^subgraph)
					{
						Stack ^nodeStack = gcnew Stack();
						nodeStack->Push(startNode);
						while (!(nodeStack->Count == 0))
						{
							Node ^node = safe_cast<Node^>(nodeStack->Pop());
							AddEdges(node, nodeStack, subgraph);
						}
					}

					void ConnectedSubgraphFinder::AddEdges(Node ^node, Stack ^nodeStack, Subgraph ^subgraph)
					{
						node->IsVisited = true;
						IEnumerator ^i = (safe_cast<DirectedEdgeStar^>(node->OutEdges))->GetEnumerator();
						while (i->MoveNext())
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(i->Current);
							subgraph->Add(de->Edge);
							Node ^toNode = de->ToNode;
							if (!toNode->IsVisited)
							{
								nodeStack->Push(toNode);
							}
						}
					}
				}
			}
		}
	}
}
