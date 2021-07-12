#include "SimpleMCSweepLineIntersector.h"
#include "SegmentIntersector.h"
#include "../Edge.h"
#include "MonotoneChainEdge.h"
#include "MonotoneChain.h"
#include "SweepLineEvent.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{

			SimpleMCSweepLineIntersector::SimpleMCSweepLineIntersector()
			{
			}

			void SimpleMCSweepLineIntersector::ComputeIntersections(IList ^edges, SegmentIntersector ^si, bool testAllSegments)
			{
				if (testAllSegments)
				{
					 Add(edges, nullptr);
				}
				else
				{
					Add(edges);
				}
				ComputeIntersections(si);
			}

			void SimpleMCSweepLineIntersector::ComputeIntersections(IList ^edges0, IList ^edges1, SegmentIntersector ^si)
			{
				Add(edges0, edges0);
				Add(edges1, edges1);
				ComputeIntersections(si);
			}

			void SimpleMCSweepLineIntersector::Add(IList ^edges)
			{
				for (IEnumerator ^i = edges->GetEnumerator(); i->MoveNext();)
				{
					Edge ^edge = safe_cast<Edge^>(i->Current);
					// edge is its own group
					Add(edge, edge);
				}
			}

			void SimpleMCSweepLineIntersector::Add(IList ^edges, Object ^edgeSet)
			{
				for (IEnumerator ^i = edges->GetEnumerator(); i->MoveNext();)
				{
					Edge ^edge = safe_cast<Edge^>(i->Current);
					Add(edge, edgeSet);
				}
			}

			void SimpleMCSweepLineIntersector::Add(Edge ^edge, Object ^edgeSet)
			{
				MonotoneChainEdge ^mce = edge->MonotoneChainEdge;
				array<int> ^startIndex = mce->StartIndexes;
				for (int i = 0; i < startIndex->Length - 1; i++)
				{
					MonotoneChain ^mc = gcnew MonotoneChain(mce, i);
					SweepLineEvent ^insertEvent = gcnew SweepLineEvent(edgeSet, mce->GetMinX(i), nullptr, mc);
					events->Add(insertEvent);
					events->Add(gcnew SweepLineEvent(edgeSet, mce->GetMaxX(i), insertEvent, mc));
				}
			}

			void SimpleMCSweepLineIntersector::PrepareEvents()
			{
				events->Sort();
				for (int i = 0; i < events->Count; i++)
				{
					SweepLineEvent ^ev = safe_cast<SweepLineEvent^>(events[i]);
					if (ev->IsDelete)
					{
						ev->InsertEvent->DeleteEventIndex = i;
					}
				}
			}

			void SimpleMCSweepLineIntersector::ComputeIntersections(SegmentIntersector ^si)
			{
				nOverlaps = 0;
				PrepareEvents();

				for (int i = 0; i < events->Count; i++)
				{
					SweepLineEvent ^ev = safe_cast<SweepLineEvent^>(events[i]);
					if (ev->IsInsert)
					{
						// Console.WriteLine("Processing event " + i);
						ProcessOverlaps(i, ev->DeleteEventIndex, ev, si);
					}
				}
			}

			void SimpleMCSweepLineIntersector::ProcessOverlaps(int start, int end, SweepLineEvent ^ev0, SegmentIntersector ^si)
			{
				MonotoneChain ^mc0 = safe_cast<MonotoneChain^>(ev0->Object);

				/*
				* Since we might need to test for self-intersections,
				* include current insert event object in list of event objects to test.
				* Last index can be skipped, because it must be a Delete event.
				*/
				for (int i = start; i < end; i++)
				{
					SweepLineEvent ^ev1 = safe_cast<SweepLineEvent^>(events[i]);
					if (ev1->IsInsert)
					{
						MonotoneChain ^mc1 = safe_cast<MonotoneChain^>(ev1->Object);
						// don't compare edges in same group
						// null group indicates that edges should be compared
						if (ev0->EdgeSet == nullptr)
						{
							// This null situation is problematic
						}
						if (ev0->EdgeSet == nullptr || (ev0->EdgeSet != ev1->EdgeSet))
						{
							mc0->ComputeIntersections(mc1, si);
							nOverlaps++;
						}
					}
				}
			}
		}
	}
}
