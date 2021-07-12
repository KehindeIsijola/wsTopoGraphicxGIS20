#include "FarthestNeighborList.h"

using namespace System;
using namespace System::Collections;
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

				FarthestNeighborList::FarthestNeighborList(int capacity)
				{
					_list = gcnew SortedList<double, Object^>(capacity);
				}

				double FarthestNeighborList::MinimumPriority::get()
				{
					if (_list->Count == 0)
					{
						return 0;
					}
					return _list->Keys[0];
				}

				bool FarthestNeighborList::Insert(Object ^obj, double priority)
				{
					if (_list->Count < _list->Capacity)
					{
						// capacity not reached
						_list->Add(priority, obj);
						return true;
					}
					//if (priority > m_Queue.getMaxPriority())
					//{
					//    // do not insert - all elements in queue have lower priority
					//    return false;
					//}

					if (priority < _list->Keys[0])
					{
						// do not insert, all elements in queue have higher priority
						return false;
					}

					//// remove object with highest priority
					//m_Queue.remove();

					_list->RemoveAt(0);
					//m_Queue.remove();
					// add new object
					_list->Add(priority, obj);
					// m_Queue.add(_object, priority);
					return true;
				}

				bool FarthestNeighborList::IsCapacityReached::get()
				{
				  //   return m_Queue.length() >= m_Capacity;
					return _list->Count == _list->Capacity;
				}

				Object ^FarthestNeighborList::Farthest::get()
				{
					//return m_Queue.front();
					if (_list->Count == 0)
					{
						return nullptr;
					}
					return _list->Values[_list->Count - 1];
				}

				bool FarthestNeighborList::IsEmpty::get()
				{
				   //return m_Queue.length() == 0;
					return _list->Count == 0;
				}

				int FarthestNeighborList::Size::get()
				{
				   // return m_Queue.length();
					return _list->Count;
				}

				Object ^FarthestNeighborList::RemoveFarthest()
				{
					// remove object with highest priority
					//return m_Queue.remove();
					if (_list->Count > 0)
					{
						int i = _list->Count - 1;
						Object ^result = _list->Values[i];
						_list->RemoveAt(i);
						return result;
					}
					return nullptr;
				}
			}
		}
	}
}
