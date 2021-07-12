#include "NodeBase.h"

namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Quadtree
				{

					NodeBase::NodeBase()
					{
					}

					void NodeBase::Add(Object ^item)
					{
						_items->Add(item);
					}

					Collections::IList ^NodeBase::AddAllItems(Collections::IList ^%resultItems)
					{
						// this node may have items as well as subnodes (since items may not
						// be wholely contained in any single subnode
						// resultItems.addAll(this.items);
						for each (Object ^o in _items)
						{
							resultItems->Add(o);
						}
						for (int i = 0; i < 4; i++)
						{
							if (_subnode[i] != nullptr)
							{
								_subnode[i]->AddAllItems(resultItems);
							}
						}
						return resultItems;
					}

					void NodeBase::AddAllItemsFromOverlapping(Geometries::Envelope ^searchEnv, Collections::IList ^%resultItems)
					{
						if (!IsSearchMatch(searchEnv))
						{
							return;
						}

						// this node may have items as well as subnodes (since items may not
						// be wholely contained in any single subnode
						// resultItems.addAll(items);
						for each (Object ^o in _items)
						{
							resultItems->Add(o);
						}

						for (int i = 0; i < 4; i++)
						{
							if (_subnode[i] != nullptr)
							{
								_subnode[i]->AddAllItemsFromOverlapping(searchEnv, resultItems);
							}
						}
					}

					bool NodeBase::Remove(Envelope ^itemEnv, Object ^item)
					{
						// use envelope to restrict nodes scanned
						if (!IsSearchMatch(itemEnv))
						{
							return false;
						}

						bool found = false;
						for (int i = 0; i < 4; i++)
						{
							if (_subnode[i] != nullptr)
							{
								found = _subnode[i]->Remove(itemEnv, item);
								if (found)
								{
									// trim subtree if empty
									if (_subnode[i]->IsPrunable)
									{
										_subnode[i] = nullptr;
									}
									break;
								}
							}
						}

						// if item was found lower down, don't need to search for it here
						if (found)
						{
							return found;
						}

						// otherwise, try and remove the item from the list of items in this node
						if (_items->Contains(item))
						{
							_items->Remove(item);
							found = true;
						}
						return found;
					}

					void NodeBase::Visit(Envelope ^searchEnv, IItemVisitor ^visitor)
					{
						if (!IsSearchMatch(searchEnv))
						{
							return;
						}

						// this node may have items as well as subnodes (since items may not
						// be wholely contained in any single subnode
						VisitItems(searchEnv, visitor);

						for (int i = 0; i < 4; i++)
						{
							if (_subnode[i] != nullptr)
							{
								_subnode[i]->Visit(searchEnv, visitor);
							}
						}
					}

					int NodeBase::Count::get()
					{
						int subSize = 0;
						for (int i = 0; i < 4; i++)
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
						for (int i = 0; i < 4; i++)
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

					array<Node^> ^NodeBase::Nodes::get()
					{
						return _subnode;
					}

					void NodeBase::Nodes::set(array<Node^> ^value)
					{
						_subnode = value;
					}

					bool NodeBase::HasChildren::get()
					{
						for (int i = 0; i < 4; i++)
						{
							if (_subnode[i] != nullptr)
							{
								return true;
							}
						}
						return false;
					}

					bool NodeBase::HasItems::get()
					{
						// return !items.IsEmpty; 
						if (_items->Count == 0)
						{
							return false;
						}
						return true;
					}

					bool NodeBase::IsPrunable::get()
					{
						return !(HasChildren || HasItems);
					}

					bool NodeBase::IsEmpty::get()
					{
						bool isEmpty = true;
						// if (!items.isEmpty()) 
						if (_items->Count != 0)
						{
							isEmpty = false;
						}
						for (int i = 0; i < 4; i++)
						{
							if (_subnode[i] != nullptr)
							{
								if (!_subnode[i]->IsEmpty)
								{
									isEmpty = false;
								}
							}
						}
						return isEmpty;
					}

					Collections::IList ^NodeBase::Items::get()
					{
						return _items;
					}

					void NodeBase::Items::set(Collections::IList ^value)
					{
						_items = value;
					}

					int NodeBase::NodeCount::get()
					{
						int subSize = 0;
						for (int i = 0; i < 4; i++)
						{
							if (_subnode[i] != nullptr)
							{
								subSize += _subnode[i]->NodeCount;
							}
						}
						return subSize + 1;
					}

					void NodeBase::VisitItems(Envelope ^searchEnv, IItemVisitor ^visitor)
					{
						// would be nice to filter items based on search envelope, but can't until they contain an envelope
						for (Collections::IEnumerator ^i = _items->GetEnumerator(); i->MoveNext();)
						{
							visitor->VisitItem(i->Current);
						}
					}

					int NodeBase::GetSubnodeIndex(Envelope ^env, Coordinate ^centre)
					{
						int subnodeIndex = -1;
						if (env->Minimum->X >= centre->X)
						{
							if (env->Minimum->Y >= centre->Y)
							{
								subnodeIndex = 3;
							}
							if (env->Maximum->Y <= centre->Y)
							{
								subnodeIndex = 1;
							}
						}
						if (env->Maximum->X <= centre->X)
						{
							if (env->Minimum->Y >= centre->Y)
							{
								subnodeIndex = 2;
							}
							if (env->Maximum->Y <= centre->Y)
							{
								subnodeIndex = 0;
							}
						}
						return subnodeIndex;
					}
				}
			}
		}
	}
}
