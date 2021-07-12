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

				PriorityQueue::PriorityQueue()
				{
					init(20);
				}

				PriorityQueue::PriorityQueue(int capacity)
				{
					init(capacity);
				}

				PriorityQueue::PriorityQueue(int capacity, double maxPriority)
				{
					this->maxPriority = maxPriority;
					init(capacity);
				}

				void PriorityQueue::init(int size)
				{
					capacity = size;
					data = gcnew array<Object^>(capacity + 1);
					value = gcnew array<double>(capacity + 1);
					value[0] = maxPriority;
					data[0] = nullptr;
				}

				void PriorityQueue::add(Object ^element, double priority)
				{
					if (count++ >= capacity)
					{
						expandCapacity();
					}
					/* put this as the last element */
					value[count] = priority;
					data[count] = element;
					bubbleUp(count);
				}

				Object ^PriorityQueue::remove()
				{
					if (count == 0)
					{
						return nullptr;
					}
					Object ^element = data[1];
					/* swap the last element into the first */
					data[1] = data[count];
					value[1] = value[count];
					/* let the GC clean up */
					data[count] = nullptr;
					value[count] = 0LL;
					count--;
					bubbleDown(1);
					return element;
				}

				Object ^PriorityQueue::front()
				{
					return data[1];
				}

				double PriorityQueue::getMaxPriority()
				{
					return value[1];
				}

				void PriorityQueue::bubbleDown(int pos)
				{
					Object ^element = data[pos];
					double priority = value[pos];
					int child;
					/* hole is position '1' */
					for (; pos * 2 <= count; pos = child)
					{
						child = pos * 2;
						/* if 'child' equals 'count' then there
						   is only one leaf for this parent */
						if (child != count)
						{

							/* left_child > right_child */
							if (value[child] < value[child + 1])
							{
								child++; // choose the biggest child
							}
						}
						/* percolate down the data at 'pos', one level
						   i.e biggest child becomes the parent */
						if (priority < value[child])
						{
							value[pos] = value[child];
							data[pos] = data[child];
						}
						else
						{
							break;
						}
					}
					value[pos] = priority;
					data[pos] = element;
				}

				void PriorityQueue::bubbleUp(int pos)
				{
					Object ^element = data[pos];
					double priority = value[pos];
					/* when the parent is not less than the child, end*/
					while (value[pos / 2] < priority)
					{
						/* overwrite the child with the parent */
						value[pos] = value[pos / 2];
						data[pos] = data[pos / 2];
						pos /= 2;
					}
					value[pos] = priority;
					data[pos] = element;
				}

				void PriorityQueue::expandCapacity()
				{
					capacity = count * 2;
					array<Object^> ^elements = gcnew array<Object^>(capacity + 1);
					array<double> ^prioritys = gcnew array<double>(capacity + 1);
					Array::Copy(data, 0, elements, 0, data->Length);
					Array::Copy(value, 0, prioritys, 0, data->Length);
					data = elements;
					value = prioritys;
				}

				void PriorityQueue::clear()
				{
					for (int i = 1; i < count; i++)
					{
						data[i] = nullptr; // help gc
					}
					count = 0;
				}

				int PriorityQueue::length()
				{
					return count;
				}
			}
		}
	}
}
