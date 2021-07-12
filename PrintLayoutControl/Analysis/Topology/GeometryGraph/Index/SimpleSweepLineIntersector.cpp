using namespace System;

#include "SimpleSweepLineIntersector.h"
#include "SegmentIntersector.h"
#include "../Edge.h"
#include "SweepLineSegment.h"
#include "SweepLineEvent.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{

			void SimpleSweepLineIntersector::ComputeIntersections(IList ^edges, SegmentIntersector ^si, bool testAllSegments)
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

			void SimpleSweepLineIntersector::ComputeIntersections(IList ^edges0, IList ^edges1, SegmentIntersector ^si)
			{
				Add(edges0, edges0);
				Add(edges1, edges1);
				ComputeIntersections(si);
			}

			void SimpleSweepLineIntersector::Add(IEnumerable ^edges)
			{
				for (IEnumerator ^i = edges->GetEnumerator(); i->MoveNext();)
				{
					Edge ^edge = safe_cast<Edge^>(i->Current);
					// edge is its own group
					Add(edge, edge);
				}
			}

			void SimpleSweepLineIntersector::Add(IEnumerable ^edges, Object ^edgeSet)
			{
				for (IEnumerator ^i = edges->GetEnumerator(); i->MoveNext();)
				{
					Edge ^edge = safe_cast<Edge^>(i->Current);
					Add(edge, edgeSet);
				}
			}

			void SimpleSweepLineIntersector::Add(Edge ^edge, Object ^edgeSet)
			{
				IList<Coordinate^> ^pts = edge->Coordinates;
				for (int i = 0; i < pts->Count - 1; i++)
				{
					SweepLineSegment ^ss = gcnew SweepLineSegment(edge, i);
					SweepLineEvent ^insertEvent = gcnew SweepLineEvent(edgeSet, ss->MinX, nullptr, ss);
					_events->Add(insertEvent);
					_events->Add(gcnew SweepLineEvent(edgeSet, ss->MaxX, insertEvent, ss));
				}
			}

			void SimpleSweepLineIntersector::PrepareEvents()
			{
				_events->Sort();
				for (int i = 0; i < _events->Count; i++)
				{
					SweepLineEvent ^ev = safe_cast<SweepLineEvent^>(_events[i]);
					if (ev->IsDelete)
					{
						ev->InsertEvent->DeleteEventIndex = i;
					}
				}
			}

			void SimpleSweepLineIntersector::ComputeIntersections(SegmentIntersector ^si)
			{
				_nOverlaps = 0;
				PrepareEvents();

				for (int i = 0; i < _events->Count; i++)
				{
					SweepLineEvent ^ev = safe_cast<SweepLineEvent^>(_events[i]);
					if (ev->IsInsert)
					{
						ProcessOverlaps(i, ev->DeleteEventIndex, ev, si);
					}
				}
			}

			void SimpleSweepLineIntersector::ProcessOverlaps(int start, int end, SweepLineEvent ^ev0, SegmentIntersector ^si)
			{
				SweepLineSegment ^ss0 = safe_cast<SweepLineSegment^>(ev0->Object);
				/*
				* Since we might need to test for self-intersections,
				* include current insert event object in list of event objects to test.
				* Last index can be skipped, because it must be a Delete event.
				*/
				for (int i = start; i < end; i++)
				{
					SweepLineEvent ^ev1 = safe_cast<SweepLineEvent^>(_events[i]);
					if (ev1->IsInsert)
					{
						SweepLineSegment ^ss1 = safe_cast<SweepLineSegment^>(ev1->Object);
						if (ev0->EdgeSet == nullptr || (ev0->EdgeSet != ev1->EdgeSet))
						{
						ss0->ComputeIntersections(ss1, si);
						}
						_nOverlaps++;
					}
				}
			}
		}
	}
}
