#include "BufferSubgraph.h"
#include "RightmostEdgeFinder.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace Iesi::Collections;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Buffer
				{

					BufferSubgraph::BufferSubgraph()
					{
						finder = gcnew RightmostEdgeFinder();
					}

					IList ^BufferSubgraph::DirectedEdges::get()
					{
						return dirEdgeList;
					}

					IList ^BufferSubgraph::Nodes::get()
					{
						return nodes;
					}

					Coordinate ^BufferSubgraph::RightMostCoordinate::get()
					{
						return rightMostCoord;
					}

					void BufferSubgraph::Create(Node ^node)
					{
						AddReachable(node);
						finder->FindEdge(dirEdgeList);
						rightMostCoord = finder->Coordinate;
					}

					void BufferSubgraph::AddReachable(Node ^startNode)
					{
						Stack ^nodeStack = gcnew Stack();
						nodeStack->Push(startNode);
						while (nodeStack->Count != 0)
						{
							Node ^node = safe_cast<Node^>(nodeStack->Pop());
							Add(node, nodeStack);
						}
					}

					void BufferSubgraph::Add(Node ^node, Stack ^nodeStack)
					{
						node->IsVisited = true;
						nodes->Add(node);
						for (IEnumerator ^i = (safe_cast<DirectedEdgeStar^>(node->Edges))->GetEnumerator(); i->MoveNext();)
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(i->Current);
							dirEdgeList->Add(de);
							DirectedEdge ^sym = de->Sym;
							Node ^symNode = sym->Node;
							/*
							* NOTE: this is a depth-first traversal of the graph.
							* This will cause a large depth of recursion.
							* It might be better to do a breadth-first traversal.
							*/
							if (!symNode->IsVisited)
							{
								nodeStack->Push(symNode);
							}
						}
					}

					void BufferSubgraph::ClearVisitedEdges()
					{
						for (IEnumerator ^it = dirEdgeList->GetEnumerator(); it->MoveNext();)
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
							de->IsVisited = false;
						}
					}

					void BufferSubgraph::ComputeDepth(int outsideDepth)
					{
						ClearVisitedEdges();
						// find an outside edge to assign depth to
						DirectedEdge ^de = finder->Edge;
						// right side of line returned by finder is on the outside
						de->SetEdgeDepths(Positions::Right, outsideDepth);
						CopySymDepths(de);
						ComputeDepths(de);
					}

					void BufferSubgraph::ComputeDepths(DirectedEdge ^startEdge)
					{
						ISet ^nodesVisited = gcnew HashedSet();
						Queue ^nodeQueue = gcnew Queue();
						Node ^startNode = startEdge->Node;
						nodeQueue->Enqueue(startNode);
						nodesVisited->Add(startNode);
						startEdge->IsVisited = true;
						while (nodeQueue->Count != 0)
						{
							Node ^n = safe_cast<Node^>(nodeQueue->Dequeue());
							nodesVisited->Add(n);
							// compute depths around node, starting at this edge since it has depths assigned
							ComputeNodeDepth(n);
							// add all adjacent nodes to process queue, unless the node has been visited already                
							IEnumerator ^i = (safe_cast<DirectedEdgeStar^>(n->Edges))->GetEnumerator();
							while (i->MoveNext())
							{
								DirectedEdge ^de = safe_cast<DirectedEdge^>(i->Current);
								DirectedEdge ^sym = de->Sym;
								if (sym->IsVisited)
								{
									continue;
								}
								Node ^adjNode = sym->Node;
								if (!(nodesVisited->Contains(adjNode)))
								{
									nodeQueue->Enqueue(adjNode);
									nodesVisited->Add(adjNode);
								}
							}
						}
					}

					void BufferSubgraph::ComputeNodeDepth(Node ^n)
					{
						// find a visited dirEdge to start at
						DirectedEdge ^startEdge = nullptr;
						IEnumerator ^i = (safe_cast<DirectedEdgeStar^>(n->Edges))->GetEnumerator();
						while (i->MoveNext())
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(i->Current);
							if (de->IsVisited || de->Sym->IsVisited)
							{
								startEdge = de;
								break;
							}
						}

						// MD - testing  Result: breaks algorithm
						Assert::IsTrue(startEdge != nullptr, "unable to find edge to compute depths at " + n->Coordinate);
						(safe_cast<DirectedEdgeStar^>(n->Edges))->ComputeDepths(startEdge);

						// copy depths to sym edges
						IEnumerator ^j = (safe_cast<DirectedEdgeStar^>(n->Edges))->GetEnumerator();
						while (j->MoveNext())
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(j->Current);
							de->IsVisited = true;
							CopySymDepths(de);
						}
					}

					void BufferSubgraph::CopySymDepths(DirectedEdge ^de)
					{
						DirectedEdge ^sym = de->Sym;
						sym->SetDepth(Positions::Left, de->GetDepth(Positions::Right));
						sym->SetDepth(Positions::Right, de->GetDepth(Positions::Left));
					}

					void BufferSubgraph::FindResultEdges()
					{
						for (IEnumerator ^it = dirEdgeList->GetEnumerator(); it->MoveNext();)
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
							/*
							* Select edges which have an interior depth on the RHS
							* and an exterior depth on the LHS.
							* Note that because of weird rounding effects there may be
							* edges which have negative depths!  Negative depths
							* count as "outside".
							*/
							// <FIX> - handle negative depths
							if (de->GetDepth(Positions::Right) >= 1 && de->GetDepth(Positions::Left) <= 0 && !de->IsInteriorAreaEdge)
							{
								de->IsInResult = true;
							}
						}
					}

					int BufferSubgraph::CompareTo(Object ^o)
					{
						BufferSubgraph ^graph = safe_cast<BufferSubgraph^>(o);
						if (this->RightMostCoordinate->X < graph->RightMostCoordinate->X)
						{
							return -1;
						}
						if (this->RightMostCoordinate->X > graph->RightMostCoordinate->X)
						{
							return 1;
						}
						return 0;
					}
				}
			}
		}
	}
}
