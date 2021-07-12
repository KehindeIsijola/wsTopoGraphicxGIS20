#include "AbstractSTRtree.h"
#include "AbstractNode.h"
#include "IBoundable.h"
#include "ItemBoundable.h"
#include "../IItemVisitor.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Strtree
				{

					AbstractSTRtree::AbstractSTRtree(int nodeCapacity)
					{
						Assert::IsTrue(nodeCapacity > 1, "Node capacity must be greater than 1");
						this->nodeCapacity = nodeCapacity;
					}

					void AbstractSTRtree::Build()
					{
						Assert::IsTrue(!built);
						_root = (itemBoundables->Count == 0) ? CreateNode(0) : CreateHigherLevels(itemBoundables, -1);
						built = true;
					}

					IList ^AbstractSTRtree::CreateParentBoundables(IList ^childBoundables, int newLevel)
					{
						Assert::IsTrue(childBoundables->Count != 0);
						ArrayList ^parentBoundables = gcnew ArrayList();
						parentBoundables->Add(CreateNode(newLevel));
						ArrayList ^sortedChildBoundables = gcnew ArrayList(childBoundables);
						sortedChildBoundables->Sort(GetComparer());
						for (IEnumerator ^i = sortedChildBoundables->GetEnumerator(); i->MoveNext();)
						{
							IBoundable ^childBoundable = safe_cast<IBoundable^>(i->Current);
							if (LastNode(parentBoundables)->ChildBoundables->Count == NodeCapacity)
							{
								parentBoundables->Add(CreateNode(newLevel));
							}
							LastNode(parentBoundables)->AddChildBoundable(childBoundable);
						}
						return parentBoundables;
					}

					AbstractNode ^AbstractSTRtree::LastNode(IList ^nodes)
					{
						return safe_cast<AbstractNode^>(nodes[nodes->Count - 1]);
					}

					int AbstractSTRtree::CompareDoubles(double a, double b)
					{
						return a > b ? 1 : a < b ? -1 : 0;
					}

					AbstractNode ^AbstractSTRtree::CreateHigherLevels(IList ^boundablesOfALevel, int level)
					{
						Assert::IsTrue(boundablesOfALevel->Count != 0);
						IList ^parentBoundables = CreateParentBoundables(boundablesOfALevel, level + 1);
						if (parentBoundables->Count == 1)
						{
							return safe_cast<AbstractNode^>(parentBoundables[0]);
						}
						return CreateHigherLevels(parentBoundables, level + 1);
					}

					AbstractNode ^AbstractSTRtree::Root::get()
					{
						return _root;
					}

					void AbstractSTRtree::Root::set(AbstractNode ^value)
					{
						_root = value;
					}

					int AbstractSTRtree::NodeCapacity::get()
					{
						return nodeCapacity;
					}

					int AbstractSTRtree::Count::get()
					{
						if (!built)
						{
							Build();
						}
						if (itemBoundables->Count == 0)
						{
							return 0;
						}
						return GetSize(_root);
					}

					int AbstractSTRtree::GetSize(AbstractNode ^node)
					{
						int size = 0;
						for (IEnumerator ^i = node->ChildBoundables->GetEnumerator(); i->MoveNext();)
						{
							IBoundable ^childBoundable = safe_cast<IBoundable^>(i->Current);
							if (dynamic_cast<AbstractNode^>(childBoundable) != nullptr)
							{
								size += GetSize(safe_cast<AbstractNode^>(childBoundable));
							}
							else if (dynamic_cast<ItemBoundable^>(childBoundable) != nullptr)
							{
								size += 1;
							}
						}
						return size;
					}

					int AbstractSTRtree::Depth::get()
					{
						if (!built)
						{
							Build();
						}
						if (itemBoundables->Count == 0)
						{
							return 0;
						}
						return GetDepth(_root);
					}

					int AbstractSTRtree::GetDepth(AbstractNode ^node)
					{
						int maxChildDepth = 0;
						for (IEnumerator ^i = node->ChildBoundables->GetEnumerator(); i->MoveNext();)
						{
							IBoundable ^childBoundable = safe_cast<IBoundable^>(i->Current);
							if (dynamic_cast<AbstractNode^>(childBoundable) != nullptr)
							{
								int childDepth = GetDepth(safe_cast<AbstractNode^>(childBoundable));
								if (childDepth > maxChildDepth)
								{
									maxChildDepth = childDepth;
								}
							}
						}
						return maxChildDepth + 1;
					}

					void AbstractSTRtree::Insert(Object ^bounds, Object ^item)
					{
						Assert::IsTrue(!built, "Cannot insert items into an STR packed R-tree after it has been built.");
						itemBoundables->Add(gcnew ItemBoundable(bounds, item));
					}

					IList ^AbstractSTRtree::Query(Object ^searchBounds)
					{
						if (!built)
						{
							Build();
						}
						ArrayList ^matches = gcnew ArrayList();
						if (itemBoundables->Count == 0)
						{
							Assert::IsTrue(_root->Bounds == nullptr);
							return matches;
						}
						if (IntersectsOp->Intersects(_root->Bounds, searchBounds))
						{
							Query(searchBounds, _root, matches);
						}
						return matches;
					}

					void AbstractSTRtree::Query(Object ^searchBounds, IItemVisitor ^visitor)
					{
						if (!built)
						{
							Build();
						}

						if (itemBoundables->Count == 0)
						{
							Assert::IsTrue(_root->Bounds == nullptr);
						}

						if (IntersectsOp->Intersects(_root->Bounds, searchBounds))
						{
							Query(searchBounds, _root, visitor);
						}
					}

					void AbstractSTRtree::Query(Object ^searchBounds, AbstractNode ^node, IList ^matches)
					{
						for each (Object ^obj in node->ChildBoundables)
						{
							IBoundable ^childBoundable = safe_cast<IBoundable^>(obj);
							if (!IntersectsOp->Intersects(childBoundable->Bounds, searchBounds))
							{
								continue;
							}

							if (dynamic_cast<AbstractNode^>(childBoundable) != nullptr)
							{
								Query(searchBounds, safe_cast<AbstractNode^>(childBoundable), matches);
							}
							else if (dynamic_cast<ItemBoundable^>(childBoundable) != nullptr)
							{
								matches->Add((safe_cast<ItemBoundable^>(childBoundable))->Item);
							}
							else
							{
								Assert::ShouldNeverReachHere();
							}
						}
					}

					void AbstractSTRtree::Query(Object ^searchBounds, AbstractNode ^node, IItemVisitor ^visitor)
					{
						for each (Object ^obj in node->ChildBoundables)
						{
							IBoundable ^childBoundable = safe_cast<IBoundable^>(obj);
							if (!IntersectsOp->Intersects(childBoundable->Bounds, searchBounds))
							{
								continue;
							}
							if (dynamic_cast<AbstractNode^>(childBoundable) != nullptr)
							{
								Query(searchBounds, safe_cast<AbstractNode^>(childBoundable), visitor);
							}
							else if (dynamic_cast<ItemBoundable^>(childBoundable) != nullptr)
							{
								visitor->VisitItem((safe_cast<ItemBoundable^>(childBoundable))->Item);
							}
							else
							{
								Assert::ShouldNeverReachHere();
							}
						}
					}

					bool AbstractSTRtree::Remove(Object ^searchBounds, Object ^item)
					{
						if (!built)
						{
							Build();
						}
						if (itemBoundables->Count == 0)
						{
							Assert::IsTrue(_root->Bounds == nullptr);
						}
						if (IntersectsOp->Intersects(_root->Bounds, searchBounds))
						{
							return Remove(searchBounds, _root, item);
						}
						return false;
					}

					bool AbstractSTRtree::RemoveItem(AbstractNode ^node, Object ^item)
					{
						IBoundable ^childToRemove = nullptr;
						for (IEnumerator ^i = node->ChildBoundables->GetEnumerator(); i->MoveNext();)
						{
							IBoundable ^childBoundable = safe_cast<IBoundable^>(i->Current);
							if (dynamic_cast<ItemBoundable^>(childBoundable) != nullptr)
							{
								if ((safe_cast<ItemBoundable^>(childBoundable))->Item == item)
								{
									childToRemove = childBoundable;
								}
							}
						}
						if (childToRemove != nullptr)
						{
							node->ChildBoundables->Remove(childToRemove);
							return true;
						}
						return false;
					}

					bool AbstractSTRtree::Remove(Object ^searchBounds, AbstractNode ^node, Object ^item)
					{
						// first try removing item from this node
						bool found = RemoveItem(node, item);
						if (found)
						{
							return true;
						}
						AbstractNode ^childToPrune = nullptr;
						// next try removing item from lower nodes
						for (IEnumerator ^i = node->ChildBoundables->GetEnumerator(); i->MoveNext();)
						{
							IBoundable ^childBoundable = safe_cast<IBoundable^>(i->Current);
							if (!IntersectsOp->Intersects(childBoundable->Bounds, searchBounds))
							{
								continue;
							}
							if (dynamic_cast<AbstractNode^>(childBoundable) != nullptr)
							{
								found = Remove(searchBounds, safe_cast<AbstractNode^>(childBoundable), item);
								// if found, record child for pruning and exit
								if (found)
								{
									childToPrune = safe_cast<AbstractNode^>(childBoundable);
									break;
								}
							}
						}
						// prune child if possible
						if (childToPrune != nullptr)
						{
							if (childToPrune->ChildBoundables->Count == 0)
							{
								node->ChildBoundables->Remove(childToPrune);
							}
						}
						return found;
					}

					IList ^AbstractSTRtree::BoundablesAtLevel(int level)
					{
						IList ^boundables = gcnew ArrayList();
						BoundablesAtLevel(level, _root, boundables);
						return boundables;
					}

					void AbstractSTRtree::BoundablesAtLevel(int level, AbstractNode ^top, IList ^%boundables)
					{
						Assert::IsTrue(level > -2);
						if (top->Level == level)
						{
							boundables->Add(top);
							return;
						}
						for (IEnumerator ^i = top->ChildBoundables->GetEnumerator(); i->MoveNext();)
						{
							IBoundable ^boundable = safe_cast<IBoundable^>(i->Current);
							if (dynamic_cast<AbstractNode^>(boundable) != nullptr)
							{
								BoundablesAtLevel(level, safe_cast<AbstractNode^>(boundable), boundables);
							}
							else
							{
								Assert::IsTrue(dynamic_cast<ItemBoundable^>(boundable) != nullptr);
								if (level == -1)
								{
									boundables->Add(boundable);
								}
							}
						}
						return;
					}
				}
			}
		}
	}
}
