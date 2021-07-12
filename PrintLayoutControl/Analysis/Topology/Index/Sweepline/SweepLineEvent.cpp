#include "SweepLineEvent.h"
#include "SweepLineInterval.h"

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

					SweepLineEvent::SweepLineEvent(double x, SweepLineEvent ^insertEvent, SweepLineInterval ^sweepInt)
					{
						xValue = x;
						this->insertEvent = insertEvent;
						if (insertEvent != nullptr)
						{
							 eventType = SweepLineEvents::Delete;
						}
						else
						{
							eventType = SweepLineEvents::Insert;
						}
						this->sweepInt = sweepInt;
					}

					bool SweepLineEvent::IsInsert::get()
					{
						return insertEvent == nullptr;
					}

					bool SweepLineEvent::IsDelete::get()
					{
						return insertEvent != nullptr;
					}

					SweepLineEvent ^SweepLineEvent::InsertEvent::get()
					{
						return insertEvent;
					}

					int SweepLineEvent::DeleteEventIndex::get()
					{
						return deleteEventIndex;
					}

					void SweepLineEvent::DeleteEventIndex::set(int value)
					{
						this->deleteEventIndex = value;
					}

					SweepLineInterval ^SweepLineEvent::Interval::get()
					{
						return sweepInt;
					}

					int SweepLineEvent::CompareTo(Object ^o)
					{
						SweepLineEvent ^pe = safe_cast<SweepLineEvent^>(o);
						if (xValue < pe->xValue)
						{
							return -1;
						}
						if (xValue > pe->xValue)
						{
							return 1;
						}
						if (eventType < pe->eventType)
						{
							return -1;
						}
						if (eventType > pe->eventType)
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
