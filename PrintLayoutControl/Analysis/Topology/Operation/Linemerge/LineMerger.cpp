#include "LineMerger.h"
#include "LineMergeGraph.h"
#include "EdgeString.h"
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

					LineMerger::AnonymousGeometryComponentFilterImpl::AnonymousGeometryComponentFilterImpl(LineMerger ^container)
					{
						this->container = container;
					}

					void LineMerger::AnonymousGeometryComponentFilterImpl::Filter(IGeometry ^component)
					{
						if (dynamic_cast<LineString^>(component) != nullptr)
						{
							container->Add(safe_cast<LineString^>(component));
						}
					}

					void LineMerger::Add(IList ^geometries)
					{
						IEnumerator ^i = geometries->GetEnumerator();
						while (i->MoveNext())
						{
							Geometry ^geometry = safe_cast<Geometry^>(i->Current);
							Add(geometry);
						}
					}

					void LineMerger::Add(Geometry ^geometry)
					{
						geometry->Apply(gcnew AnonymousGeometryComponentFilterImpl(this));
					}

					void LineMerger::Add(LineString ^lineString)
					{
						if (factory == nullptr)
						{
							this->factory = lineString->Factory;
						}
						graph->AddEdge(lineString);
					}

					void LineMerger::Merge()
					{
						if (mergedLineStrings != nullptr)
						{
							return;
						}
						edgeStrings = gcnew ArrayList();
						BuildEdgeStringsForObviousStartNodes();
						BuildEdgeStringsForIsolatedLoops();
						mergedLineStrings = gcnew ArrayList();
						for (IEnumerator ^i = edgeStrings->GetEnumerator(); i->MoveNext();)
						{
							EdgeString ^edgeString = safe_cast<EdgeString^>(i->Current);
							mergedLineStrings->Add(edgeString->ToLineString());
						}
					}

					void LineMerger::BuildEdgeStringsForObviousStartNodes()
					{
						BuildEdgeStringsForNonDegree2Nodes();
					}

					void LineMerger::BuildEdgeStringsForIsolatedLoops()
					{
						BuildEdgeStringsForUnprocessedNodes();
					}

					void LineMerger::BuildEdgeStringsForUnprocessedNodes()
					{
						IEnumerator ^i = graph->Nodes->GetEnumerator();
						while (i->MoveNext())
						{
							Node ^node = safe_cast<Node^>(i->Current);
							if (!node->IsMarked)
							{
								Assert::IsTrue(node->Degree == 2);
								BuildEdgeStringsStartingAt(node);
								node->IsMarked = true;
							}
						}
					}

					void LineMerger::BuildEdgeStringsForNonDegree2Nodes()
					{
						IEnumerator ^i = graph->Nodes->GetEnumerator();
						while (i->MoveNext())
						{
							Node ^node = safe_cast<Node^>(i->Current);
							if (node->Degree != 2)
							{
								BuildEdgeStringsStartingAt(node);
								node->IsMarked = true;
							}
						}
					}

					void LineMerger::BuildEdgeStringsStartingAt(Node ^node)
					{
						IEnumerator ^i = node->OutEdges->GetEnumerator();
						while (i->MoveNext())
						{
							LineMergeDirectedEdge ^directedEdge = safe_cast<LineMergeDirectedEdge^>(i->Current);
							if (directedEdge->Edge->IsMarked)
							{
								continue;
							}
							edgeStrings->Add(BuildEdgeStringStartingWith(directedEdge));
						}
					}

					EdgeString ^LineMerger::BuildEdgeStringStartingWith(LineMergeDirectedEdge ^start)
					{
						EdgeString ^edgeString = gcnew EdgeString(factory);
						LineMergeDirectedEdge ^current = start;
						do
						{
							edgeString->Add(current);
							current->Edge->IsMarked = true;
							current = current->Next;
						} while (current != nullptr && current != start);
						return edgeString;
					}

					IList ^LineMerger::MergedLineStrings::get()
					{
						Merge();
						return mergedLineStrings;
					}
				}
			}
		}
	}
}
