using namespace System;

#include "PolygonizeGraph.h"
#include "PolygonizeDirectedEdge.h"
#include "PolygonizeEdge.h"
#include "EdgeRing.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace Iesi::Collections;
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
				namespace Polygonize
				{

					int PolygonizeGraph::GetDegreeNonDeleted(Node ^node)
					{
						IList ^edges = node->OutEdges->Edges;
						int degree = 0;
						for (IEnumerator ^i = edges->GetEnumerator(); i->MoveNext();)
						{
							PolygonizeDirectedEdge ^de = safe_cast<PolygonizeDirectedEdge^>(i->Current);
							if (!de->IsMarked)
							{
								degree++;
							}
						}
						return degree;
					}

					int PolygonizeGraph::GetDegree(Node ^node, Int64 label)
					{
						IList ^edges = node->OutEdges->Edges;
						int degree = 0;
						for (IEnumerator ^i = edges->GetEnumerator(); i->MoveNext();)
						{
							PolygonizeDirectedEdge ^de = safe_cast<PolygonizeDirectedEdge^>(i->Current);
							if (de->Label == label)
							{
								degree++;
							}
						}
						return degree;
					}

					void PolygonizeGraph::DeleteAllEdges(Node ^node)
					{
						IList ^edges = node->OutEdges->Edges;
						for (IEnumerator ^i = edges->GetEnumerator(); i->MoveNext();)
						{
							PolygonizeDirectedEdge ^de = safe_cast<PolygonizeDirectedEdge^>(i->Current);
							de->IsMarked = true;
							PolygonizeDirectedEdge ^sym = safe_cast<PolygonizeDirectedEdge^>(de->Sym);
							if (sym != nullptr)
							{
								sym->IsMarked = true;
							}
						}
					}

					PolygonizeGraph::PolygonizeGraph(IGeometryFactory ^factory)
					{
						_factory = factory;
					}

					void PolygonizeGraph::AddEdge(LineString ^line)
					{
						if (line->IsEmpty)
						{
							return;
						}
						IList<Coordinate^> ^linePts = CoordinateArrays::RemoveRepeatedPoints(line->Coordinates);
						Coordinate ^startPt = linePts[0];
						Coordinate ^endPt = linePts[linePts->Count - 1];

						Node ^nStart = GetNode(startPt);
						Node ^nEnd = GetNode(endPt);

						DirectedEdge ^de0 = gcnew PolygonizeDirectedEdge(nStart, nEnd, linePts[1], true);
						DirectedEdge ^de1 = gcnew PolygonizeDirectedEdge(nEnd, nStart, linePts[linePts->Count - 2], false);
						Edge ^edge = gcnew PolygonizeEdge(line);
						edge->SetDirectedEdges(de0, de1);
						Add(edge);
					}

					Node ^PolygonizeGraph::GetNode(Coordinate ^pt)
					{
						Node ^node = FindNode(pt);
						if (node == nullptr)
						{
							node = gcnew Node(pt);
							// ensure node is only added once to graph
							Add(node);
						}
						return node;
					}

					void PolygonizeGraph::ComputeNextCWEdges()
					{
						// set the next pointers for the edges around each node
						for (IEnumerator ^iNode = GetNodeEnumerator(); iNode->MoveNext();)
						{
							Node ^node = safe_cast<Node^>(iNode->Current);
							ComputeNextCWEdges(node);
						}
					}

					void PolygonizeGraph::ConvertMaximalToMinimalEdgeRings(IEnumerable ^ringEdges)
					{
						for (IEnumerator ^i = ringEdges->GetEnumerator(); i->MoveNext();)
						{
							PolygonizeDirectedEdge ^de = safe_cast<PolygonizeDirectedEdge^>(i->Current);
							Int64 label = de->Label;
							IList ^intNodes = FindIntersectionNodes(de, label);

							if (intNodes == nullptr)
							{
								continue;
							}
							// flip the next pointers on the intersection nodes to create minimal edge rings
							for (IEnumerator ^iNode = intNodes->GetEnumerator(); iNode->MoveNext();)
							{
								Node ^node = safe_cast<Node^>(iNode->Current);
								ComputeNextCCWEdges(node, label);
							}
						}
					}

					IList ^PolygonizeGraph::FindIntersectionNodes(PolygonizeDirectedEdge ^startDE, Int64 label)
					{
						PolygonizeDirectedEdge ^de = startDE;
						IList ^intNodes = nullptr;
						do
						{
							if (de == nullptr)
							{
								continue;
							}
							Node ^node = de->FromNode;
							if (GetDegree(node, label) > 1)
							{
								if (intNodes == nullptr)
								{
									intNodes = gcnew ArrayList();
								}
								intNodes->Add(node);
							}
							de = de->Next;
							Assert::IsTrue(de != nullptr, "found null DE in ring");
							Assert::IsTrue(de == startDE || !de->IsInRing, "found DE already in ring");
						} while (de != startDE);
						return intNodes;
					}

					IList ^PolygonizeGraph::GetEdgeRings()
					{
						// maybe could optimize this, since most of these pointers should be set correctly already by deleteCutEdges()
						ComputeNextCWEdges();
						// clear labels of all edges in graph
						Label(DirectedEdges, -1);
						IList ^maximalRings = FindLabeledEdgeRings(DirectedEdges);
						ConvertMaximalToMinimalEdgeRings(maximalRings);

						// find all edgerings
						IList ^edgeRingList = gcnew ArrayList();
						for (IEnumerator ^i = DirectedEdges->GetEnumerator(); i->MoveNext();)
						{
							PolygonizeDirectedEdge ^de = safe_cast<PolygonizeDirectedEdge^>(i->Current);
							if (de->IsMarked)
							{
								continue;
							}
							if (de->IsInRing)
							{
								continue;
							}

							EdgeRing ^er = FindEdgeRing(de);
							edgeRingList->Add(er);
						}
						return edgeRingList;
					}

					IList ^PolygonizeGraph::FindLabeledEdgeRings(IEnumerable ^dirEdges)
					{
						IList ^edgeRingStarts = gcnew ArrayList();
						// label the edge rings formed
						Int64 currLabel = 1;
						for (IEnumerator ^i = dirEdges->GetEnumerator(); i->MoveNext();)
						{
							PolygonizeDirectedEdge ^de = safe_cast<PolygonizeDirectedEdge^>(i->Current);
							if (de->IsMarked)
							{
								continue;
							}
							if (de->Label >= 0)
							{
								continue;
							}

							edgeRingStarts->Add(de);
							IList ^edges = FindDirEdgesInRing(de);

							Label(edges, currLabel);
							currLabel++;
						}
						return edgeRingStarts;
					}

					IList ^PolygonizeGraph::DeleteCutEdges()
					{
						ComputeNextCWEdges();
						// label the current set of edgerings
						FindLabeledEdgeRings(DirectedEdges);
						/*
						* Cut Edges are edges where both dirEdges have the same label.
						* Delete them, and record them
						*/
						IList ^cutLines = gcnew ArrayList();
						for (IEnumerator ^i = DirectedEdges->GetEnumerator(); i->MoveNext();)
						{
							PolygonizeDirectedEdge ^de = safe_cast<PolygonizeDirectedEdge^>(i->Current);
							if (de->IsMarked)
							{
								continue;
							}

							PolygonizeDirectedEdge ^sym = safe_cast<PolygonizeDirectedEdge^>(de->Sym);
							if (de->Label == sym->Label)
							{
								de->IsMarked = true;
								sym->IsMarked = true;

								// save the line as a cut edge
								PolygonizeEdge ^e = safe_cast<PolygonizeEdge^>(de->Edge);
								cutLines->Add(e->Line);
							}
						}
						return cutLines;
					}

					void PolygonizeGraph::Label(IEnumerable ^dirEdges, Int64 label)
					{
						for (IEnumerator ^i = dirEdges->GetEnumerator(); i->MoveNext();)
						{
							PolygonizeDirectedEdge ^de = safe_cast<PolygonizeDirectedEdge^>(i->Current);
							de->Label = label;
						}
					}

					void PolygonizeGraph::ComputeNextCWEdges(Node ^node)
					{
						DirectedEdgeStar ^deStar = node->OutEdges;
						PolygonizeDirectedEdge ^startDE = nullptr;
						PolygonizeDirectedEdge ^prevDE = nullptr;

						// the edges are stored in CCW order around the star
						for (IEnumerator ^i = deStar->Edges->GetEnumerator(); i->MoveNext();)
						{
							PolygonizeDirectedEdge ^outDE = safe_cast<PolygonizeDirectedEdge^>(i->Current);
							if (outDE->IsMarked)
							{
								continue;
							}

							if (startDE == nullptr)
							{
								startDE = outDE;
							}
							if (prevDE != nullptr)
							{
								PolygonizeDirectedEdge ^sym = safe_cast<PolygonizeDirectedEdge^>(prevDE->Sym);
								sym->Next = outDE;
							}
							prevDE = outDE;
						}
						if (prevDE != nullptr)
						{
							PolygonizeDirectedEdge ^sym = safe_cast<PolygonizeDirectedEdge^>(prevDE->Sym);
							sym->Next = startDE;
						}
					}

					void PolygonizeGraph::ComputeNextCCWEdges(Node ^node, Int64 label)
					{
						DirectedEdgeStar ^deStar = node->OutEdges;
						//PolyDirectedEdge lastInDE = null;
						PolygonizeDirectedEdge ^firstOutDE = nullptr;
						PolygonizeDirectedEdge ^prevInDE = nullptr;

						// the edges are stored in CCW order around the star
						IList ^edges = deStar->Edges;
						//for (IEnumerator i = deStar.Edges.GetEnumerator(); i.MoveNext(); ) {
						for (int i = edges->Count - 1; i >= 0; i--)
						{
							PolygonizeDirectedEdge ^de = safe_cast<PolygonizeDirectedEdge^>(edges[i]);
							PolygonizeDirectedEdge ^sym = safe_cast<PolygonizeDirectedEdge^>(de->Sym);

							PolygonizeDirectedEdge ^outDE = nullptr;
							if (de->Label == label)
							{
								outDE = de;
							}

							PolygonizeDirectedEdge ^inDE = nullptr;
							if (sym->Label == label)
							{
								inDE = sym;
							}

							if (outDE == nullptr && inDE == nullptr)
							{
								continue; // this edge is not in edgering
							}

							if (inDE != nullptr)
							{
								prevInDE = inDE;
							}

							if (outDE != nullptr)
							{
								if (prevInDE != nullptr)
								{
									prevInDE->Next = outDE;
									prevInDE = nullptr;
								}
								if (firstOutDE == nullptr)
								{
									firstOutDE = outDE;
								}
							}
						}
						if (prevInDE != nullptr)
						{
							Assert::IsTrue(firstOutDE != nullptr);
							prevInDE->Next = firstOutDE;
						}
					}

					IList ^PolygonizeGraph::FindDirEdgesInRing(PolygonizeDirectedEdge ^startDE)
					{
						PolygonizeDirectedEdge ^de = startDE;
						IList ^edges = gcnew ArrayList();
						do
						{
							edges->Add(de);
							de = de->Next;
							Assert::IsTrue(de != nullptr, "found null DE in ring");
							Assert::IsTrue(de == startDE || !de->IsInRing, "found DE already in ring");
						} while (de != startDE);
						return edges;
					}

					EdgeRing ^PolygonizeGraph::FindEdgeRing(PolygonizeDirectedEdge ^startDE)
					{
						PolygonizeDirectedEdge ^de = startDE;
						EdgeRing ^er = gcnew EdgeRing(_factory);
						do
						{
							er->Add(de);
							de->Ring = er;
							de = de->Next;
							Assert::IsTrue(de != nullptr, "found null DE in ring");
							Assert::IsTrue(de == startDE || !de->IsInRing, "found DE already in ring");
						} while (de != startDE);
						return er;
					}

					IList ^PolygonizeGraph::DeleteDangles()
					{
						IList ^nodesToRemove = FindNodesOfDegree(1);
						ISet ^dangleLines = gcnew HashedSet();

						Stack ^nodeStack = gcnew Stack();
						for (IEnumerator ^i = nodesToRemove->GetEnumerator(); i->MoveNext();)
						{
							nodeStack->Push(i->Current);
						}

						while (nodeStack->Count != 0)
						{
							Node ^node = safe_cast<Node^>(nodeStack->Pop());

							DeleteAllEdges(node);
							IList ^nodeOutEdges = node->OutEdges->Edges;
							for (IEnumerator ^i = nodeOutEdges->GetEnumerator(); i->MoveNext();)
							{
								PolygonizeDirectedEdge ^de = safe_cast<PolygonizeDirectedEdge^>(i->Current);
								// delete this edge and its sym
								de->IsMarked = true;
								PolygonizeDirectedEdge ^sym = safe_cast<PolygonizeDirectedEdge^>(de->Sym);
								if (sym != nullptr)
								{
									sym->IsMarked = true;
								}

								// save the line as a dangle
								PolygonizeEdge ^e = safe_cast<PolygonizeEdge^>(de->Edge);
								dangleLines->Add(e->Line);

								Node ^toNode = de->ToNode;
								// add the toNode to the list to be processed, if it is now a dangle
								if (GetDegreeNonDeleted(toNode) == 1)
								{
									nodeStack->Push(toNode);
								}
							}
						}
						return gcnew ArrayList(dangleLines);
					}
				}
			}
		}
	}
}
