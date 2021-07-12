#include "Root.h"
#include "Interval.h"
#include "Node.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Analysis::Topology::Index::Quadtree;
using namespace MapWindow::Analysis::Topology::Utilities;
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

					Root::Root()
					{
					}

					void Root::Insert(Interval ^itemInterval, Object ^item)
					{
						int index = GetSubnodeIndex(itemInterval, origin);
						// if index is -1, itemEnv must contain the origin.
						if (index == -1)
						{
							Add(item);
							return;
						}
						/*
						* the item must be contained in one interval, so insert it into the
						* tree for that interval (which may not yet exist)
						*/
						Node ^node = Nodes[index];
						/*
						*  If the subnode doesn't exist or this item is not contained in it,
						*  have to expand the tree upward to contain the item.
						*/

						if (node == nullptr || !node->Interval->Contains(itemInterval))
						{
							Node ^largerNode = Node::CreateExpanded(node, itemInterval);
							Nodes[index] = largerNode;
						}
						/*
						* At this point we have a subnode which exists and must contain
						* contains the env for the item.  Insert the item into the tree.
						*/
						InsertContained(Nodes[index], itemInterval, item);
					}

					void Root::InsertContained(Node ^tree, Interval ^itemInterval, Object ^item)
					{
						Assert::IsTrue(tree->Interval->Contains(itemInterval));
						/*
						* Do NOT create a new node for zero-area intervals - this would lead
						* to infinite recursion. Instead, use a heuristic of simply returning
						* the smallest existing node containing the query
						*/
						bool isZeroArea = IntervalSize::IsZeroWidth(itemInterval->Min, itemInterval->Max);
						NodeBase ^node;
						if (isZeroArea)
						{
							node = tree->Find(itemInterval);
						}
						else
						{
							node = tree->GetNode(itemInterval);
						}
						node->Add(item);
					}

					bool Root::IsSearchMatch(Interval ^interval)
					{
						return true;
					}
				}
			}
		}
	}
}
