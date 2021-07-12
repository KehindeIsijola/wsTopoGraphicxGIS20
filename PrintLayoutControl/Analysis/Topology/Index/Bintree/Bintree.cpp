#include "Bintree.h"
#include "Interval.h"
#include "Root.h"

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
				namespace Bintree
				{

					Interval ^Bintree::EnsureExtent(Interval ^itemInterval, double minExtent)
					{
						double min = itemInterval->Min;
						double max = itemInterval->Max;
						// has a non-zero extent
						if (min != max)
						{
							return itemInterval;
						}
						// pad extent
						if (min == max)
						{
							min = min - minExtent / 2.0;
							max = min + minExtent / 2.0;
						}
						return gcnew Interval(min, max);
					}

					Bintree::Bintree()
					{
						root = gcnew Root();
					}

					int Bintree::Depth::get()
					{
						if (root != nullptr)
						{
							return root->Depth;
						}
						return 0;
					}

					int Bintree::Count::get()
					{
						if (root != nullptr)
						{
							return root->Count;
						}
						return 0;
					}

					int Bintree::NodeSize::get()
					{
						if (root != nullptr)
						{
							return root->NodeCount;
						}
						return 0;
					}

					void Bintree::Insert(Interval ^itemInterval, Object ^item)
					{
						CollectStats(itemInterval);
						Interval ^insertInterval = EnsureExtent(itemInterval, minExtent);
						root->Insert(insertInterval, item);
					}

					IEnumerator ^Bintree::GetEnumerator()
					{
						IList ^foundItems = gcnew ArrayList();
						root->AddAllItems(foundItems);
						return foundItems->GetEnumerator();
					}

					IList ^Bintree::Query(double x)
					{
						return Query(gcnew Interval(x, x));
					}

					IList ^Bintree::Query(Interval ^interval)
					{
						/*
						 * the items that are matched are all items in intervals
						 * which overlap the query interval
						 */
						IList ^foundItems = gcnew ArrayList();
						Query(interval, foundItems);
						return foundItems;
					}

					void Bintree::Query(Interval ^interval, IList ^foundItems)
					{
						root->AddAllItemsFromOverlapping(interval, foundItems);
					}

					void Bintree::CollectStats(Interval ^interval)
					{
						double del = interval->Width;
						if (del < minExtent && del > 0.0)
						{
							minExtent = del;
						}
					}
				}
			}
		}
	}
}
