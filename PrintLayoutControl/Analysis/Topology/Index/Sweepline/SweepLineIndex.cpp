#include "SweepLineIndex.h"
#include "SweepLineInterval.h"
#include "SweepLineEvent.h"
#include "ISweepLineOverlapAction.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Sweepline
				{

					SweepLineIndex::SweepLineIndex()
					{
					}

					void SweepLineIndex::Add(SweepLineInterval ^sweepInt)
					{
						SweepLineEvent ^insertEvent = gcnew SweepLineEvent(sweepInt->Min, nullptr, sweepInt);
						events->Add(insertEvent);
						events->Add(gcnew SweepLineEvent(sweepInt->Max, insertEvent, sweepInt));
					}

					void SweepLineIndex::BuildIndex()
					{
						if (indexBuilt)
						{
							return;
						}
						events->Sort();
						for (int i = 0; i < events->Count; i++)
						{
							SweepLineEvent ^ev = safe_cast<SweepLineEvent^>(events[i]);
							if (ev->IsDelete)
							{
								ev->InsertEvent->DeleteEventIndex = i;
							}
						}
						indexBuilt = true;
					}

					void SweepLineIndex::ComputeOverlaps(ISweepLineOverlapAction ^action)
					{
						nOverlaps = 0;
						BuildIndex();

						for (int i = 0; i < events->Count; i++)
						{
							SweepLineEvent ^ev = safe_cast<SweepLineEvent^>(events[i]);
							if (ev->IsInsert)
							{
								ProcessOverlaps(i, ev->DeleteEventIndex, ev->Interval, action);
							}
						}
					}

					void SweepLineIndex::ProcessOverlaps(int start, int end, SweepLineInterval ^s0, ISweepLineOverlapAction ^action)
					{
						/*
						 * Since we might need to test for self-intersections,
						 * include current insert event object in list of event objects to test.
						 * Last index can be skipped, because it must be a Delete event.
						 */
						for (int i = start; i < end; i++)
						{
							SweepLineEvent ^ev = safe_cast<SweepLineEvent^>(events[i]);
							if (ev->IsInsert)
							{
								SweepLineInterval ^s1 = ev->Interval;
								action->Overlap(s0, s1);
								nOverlaps++;
							}
						}
					}
				}
			}
		}
	}
}
