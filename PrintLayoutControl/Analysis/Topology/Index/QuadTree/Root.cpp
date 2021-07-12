#include "Root.h"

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

					Root::Root()
					{
					}

					void Root::Insert(Envelope ^itemEnv, Object ^item)
					{
						int index = GetSubnodeIndex(itemEnv, origin);
						// if index is -1, itemEnv must cross the X or Y axis.
						if (index == -1)
						{
							Add(item);
							return;
						}
						/*
						* the item must be contained in one quadrant, so insert it into the
						* tree for that quadrant (which may not yet exist)
						*/
						Node ^node = Nodes[index];
						/*
						*  If the subquad doesn't exist or this item is not contained in it,
						*  have to expand the tree upward to contain the item.
						*/
						if (node == nullptr || !node->Envelope->Contains(itemEnv))
						{
							Node ^largerNode = Node::CreateExpanded(node, itemEnv);
							Nodes[index] = largerNode;
						}
						/*
						* At this point we have a subquad which exists and must contain
						* contains the env for the item.  Insert the item into the tree.
						*/
						InsertContained(Nodes[index], itemEnv, item);
					}

					void Root::InsertContained(Node ^tree, Envelope ^itemEnv, Object ^item)
					{
						Assert::IsTrue(tree->Envelope->Contains(itemEnv));
						/*
						* Do NOT create a new quad for zero-area envelopes - this would lead
						* to infinite recursion. Instead, use a heuristic of simply returning
						* the smallest existing quad containing the query
						*/
						bool isZeroX = IntervalSize::IsZeroWidth(itemEnv->Minimum.X, itemEnv->Maximum.X);
						bool isZeroY = IntervalSize::IsZeroWidth(itemEnv->Minimum.X, itemEnv->Maximum.X);
						NodeBase ^node;
						if (isZeroX || isZeroY)
						{
							 node = tree->Find(itemEnv);
						}
						else
						{
							node = tree->GetNode(itemEnv);
						}
						node->Add(item);
					}

					bool Root::IsSearchMatch(Envelope ^searchEnv)
					{
						return true;
					}
				}
			}
		}
	}
}
