#include "SweepLineEvent.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{

			SweepLineEvent::SweepLineEvent(Object ^edgeSet, double x, SweepLineEvent ^insertEvent, Object ^obj)
			{
				this->edgeSet = edgeSet;
				xValue = x;
				this->insertEvent = insertEvent;
				this->eventType = Insert;
				if (insertEvent != nullptr)
				{
					eventType = Delete;
				}
				this->obj = obj;
			}

			Object ^SweepLineEvent::EdgeSet::get()
			{
				return this->edgeSet;
			}

			void SweepLineEvent::EdgeSet::set(Object ^value)
			{
				this->edgeSet = value;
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

			Object ^SweepLineEvent::Object::get()
			{
				return obj;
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
