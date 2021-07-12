#include "NodeBase.h"
#include "Node.h"
#include "Interval.h"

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

					NodeBase::NodeBase()
					{
					}

					void NodeBase::Add(Object ^item)
					{
						_items->Add(item);
					}

					IList ^NodeBase::AddAllItems(IList ^items)
					{
						// items.addAll(this.items);
						for each (Object ^o in _items)
						{
							items->Add(o);
						}
						for (int i = 0; i < 2; i++)
						{
							if (_subnode[i] != nullptr)
							{
								_subnode[i]->AddAllItems(items);
							}
						}
						return items;
					}

					IList ^NodeBase::AddAllItemsFromOverlapping(Interval ^interval, IList ^resultItems)
					{
						if (!IsSearchMatch(interval))
						{
							return _items;
						}
						// resultItems.addAll(items);
						for each (Object ^o in _items)
						{
							resultItems->Add(o);
						}
						for (int i = 0; i < 2; i++)
						{
							if (_subnode[i] != nullptr)
							{
								_subnode[i]->AddAllItemsFromOverlapping(interval, resultItems);
							}
						}
						return _items;
					}

					int NodeBase::Count::get()
					{
						int subSize = 0;
						for (int i = 0; i < 2; i++)
						{
							if (_subnode[i] != nullptr)
							{
								subSize += _subnode[i]->Count;
							}
						}
						return subSize + _items->Count;
					}

					int NodeBase::Depth::get()
					{
						int maxSubDepth = 0;
						for (int i = 0; i < 2; i++)
						{
							if (_subnode[i] != nullptr)
							{
								int sqd = _subnode[i]->Depth;
								if (sqd > maxSubDepth)
								{
									maxSubDepth = sqd;
								}
							}
						}
						return maxSubDepth + 1;
					}

					IList ^NodeBase::Items::get()
					{
						return _items;
					}

					int NodeBase::NodeCount::get()
					{
						int subCount = 0;
						for (int i = 0; i < 2; i++)
						{
							if (_subnode[i] != nullptr)
							{
								subCount += _subnode[i]->NodeCount;
							}
						}
						return subCount + 1;
					}

					array<Node^> ^NodeBase::Nodes::get()
					{
						return _subnode;
					}

					void NodeBase::Nodes::set(array<Node^> ^value)
					{
						_subnode = value;
					}

					int NodeBase::GetSubnodeIndex(Interval ^interval, double centre)
					{
						int subnodeIndex = -1;
						if (interval->Min >= centre)
						{
							subnodeIndex = 1;
						}
						if (interval->Max <= centre)
						{
							subnodeIndex = 0;
						}
						return subnodeIndex;
					}
				}
			}
		}
	}
}
