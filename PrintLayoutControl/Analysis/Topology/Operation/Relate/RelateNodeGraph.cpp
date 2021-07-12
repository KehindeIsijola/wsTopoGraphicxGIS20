#include "RelateNodeGraph.h"
#include "EdgeEndBuilder.h"
#include "RelateNode.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Relate
				{

					RelateNodeGraph::RelateNodeGraph()
					{
					}

					IEnumerator ^RelateNodeGraph::GetNodeEnumerator()
					{
						return nodes->GetEnumerator();
					}

					void RelateNodeGraph::Build(GeometryGraph ^geomGraph)
					{
						// compute nodes for intersections between previously noded edges
						ComputeIntersectionNodes(geomGraph, 0);
						/*
						* Copy the labelling for the nodes in the parent Geometry.  These override
						* any labels determined by intersections.
						*/
						CopyNodesAndLabels(geomGraph, 0);

						/*
						* Build EdgeEnds for all intersections.
						*/
						EdgeEndBuilder ^eeBuilder = gcnew EdgeEndBuilder();
						IList ^eeList = eeBuilder->ComputeEdgeEnds(geomGraph->GetEdgeEnumerator());
						InsertEdgeEnds(eeList);
					}

					void RelateNodeGraph::ComputeIntersectionNodes(GeometryGraph ^geomGraph, int argIndex)
					{
						for (IEnumerator ^edgeIt = geomGraph->GetEdgeEnumerator(); edgeIt->MoveNext();)
						{
							Edge ^e = safe_cast<Edge^>(edgeIt->Current);
							Locations ^eLoc = e->Label->GetLocation(argIndex);
							for (IEnumerator ^eiIt = e->EdgeIntersectionList->GetEnumerator(); eiIt->MoveNext();)
							{
								EdgeIntersection ^ei = safe_cast<EdgeIntersection^>(eiIt->Current);
								RelateNode ^n = safe_cast<RelateNode^>(nodes->AddNode(ei->Coordinate));
								if (eLoc == Locations::Boundary)
								{
									n->SetLabelBoundary(argIndex);
								}
								else if (n->Label->IsNull(argIndex))
								{
									n->SetLabel(argIndex, Locations::Interior);
								}
							}
						}
					}

					void RelateNodeGraph::CopyNodesAndLabels(GeometryGraph ^geomGraph, int argIndex)
					{
						for (IEnumerator ^nodeIt = geomGraph->GetNodeEnumerator(); nodeIt->MoveNext();)
						{
							Node ^graphNode = safe_cast<Node^>(nodeIt->Current);
							Node ^newNode = nodes->AddNode(graphNode->Coordinate);
							newNode->SetLabel(argIndex, graphNode->Label->GetLocation(argIndex));
						}
					}

					void RelateNodeGraph::InsertEdgeEnds(IList ^ee)
					{
						for (IEnumerator ^i = ee->GetEnumerator(); i->MoveNext();)
						{
							EdgeEnd ^e = safe_cast<EdgeEnd^>(i->Current);
							nodes->Add(e);
						}
					}
				}
			}
		}
	}
}
