#include "NearestNeighborList.h"
#include "PriorityQueue.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace KDTree
			{

				NearestNeighborList::NearestNeighborList(int capacity)
				{
					m_Capacity = capacity;
					m_Queue = gcnew PriorityQueue(m_Capacity, Double::PositiveInfinity);
				}

				double NearestNeighborList::MaxPriority::get()
				{
					if (m_Queue->length() == 0)
					{
						return Double::PositiveInfinity;
					}
					return m_Queue->getMaxPriority();
				}

				bool NearestNeighborList::Insert(Object ^_object, double priority)
				{
					if (m_Queue->length() < m_Capacity)
					{
						// capacity not reached
						m_Queue->add(_object, priority);
						return true;
					}
					if (priority > m_Queue->getMaxPriority())
					{
						// do not insert - all elements in queue have lower priority
						return false;
					}
					// remove object with highest priority
					m_Queue->remove();
					// add new object
					m_Queue->add(_object, priority);
					return true;
				}

				bool NearestNeighborList::IsCapacityReached::get()
				{
					return m_Queue->length() >= m_Capacity;
				}

				Object ^NearestNeighborList::Highest::get()
				{
					return m_Queue->front();
				}

				bool NearestNeighborList::IsEmpty::get()
				{
					return m_Queue->length() == 0;
				}

				int NearestNeighborList::Size::get()
				{
					return m_Queue->length();
				}

				Object ^NearestNeighborList::RemoveHighest()
				{
					// remove object with highest priority
					return m_Queue->remove();
				}
			}
		}
	}
}
