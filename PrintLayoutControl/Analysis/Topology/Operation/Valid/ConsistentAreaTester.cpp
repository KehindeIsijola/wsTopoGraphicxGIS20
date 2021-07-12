#include "ConsistentAreaTester.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::GeometriesGraph::Index;
using namespace MapWindow::Analysis::Topology::Operation;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Operation::Relate;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Valid
				{

					ConsistentAreaTester::ConsistentAreaTester(GeometryGraph ^geomGraph)
					{
						this->geomGraph = geomGraph;
					}

					Coordinate ^ConsistentAreaTester::InvalidPoint::get()
					{
						return invalidPoint;
					}

					bool ConsistentAreaTester::IsNodeConsistentArea::get()
					{
						/*
						* To fully check validity, it is necessary to
						* compute ALL intersections, including self-intersections within a single edge.
						*/
						SegmentIntersector ^intersector = geomGraph->ComputeSelfNodes(li, true);
						if (intersector->HasProperIntersection)
						{
							invalidPoint = intersector->ProperIntersectionPoint;
							return false;
						}
						nodeGraph->Build(geomGraph);
						return IsNodeEdgeAreaLabelsConsistent;
					}

					bool ConsistentAreaTester::IsNodeEdgeAreaLabelsConsistent::get()
					{
						for (IEnumerator ^nodeIt = nodeGraph->GetNodeEnumerator(); nodeIt->MoveNext();)
						{
							RelateNode ^node = safe_cast<RelateNode^>(nodeIt->Current);
							if (!node->Edges->IsAreaLabelsConsistent)
							{
								invalidPoint = safe_cast<Coordinate^>(node->Coordinate->Clone());
								return false;
							}
						}
						return true;
					}

					bool ConsistentAreaTester::HasDuplicateRings::get()
					{
						for (IEnumerator ^nodeIt = nodeGraph->GetNodeEnumerator(); nodeIt->MoveNext();)
						{
							RelateNode ^node = safe_cast<RelateNode^>(nodeIt->Current);
							for (IEnumerator ^i = node->Edges->GetEnumerator(); i->MoveNext();)
							{
								EdgeEndBundle ^eeb = safe_cast<EdgeEndBundle^>(i->Current);
								if (eeb->EdgeEnds->Count > 1)
								{
									invalidPoint = eeb->Edge->GetCoordinate(0);
									return true;
								}
							}
						}
						return false;
					}
				}
			}
		}
	}
}
