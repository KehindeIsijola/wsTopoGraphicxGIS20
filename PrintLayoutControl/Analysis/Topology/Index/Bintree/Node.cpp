#include "Node.h"
#include "Interval.h"
#include "Key.h"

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
				namespace Bintree
				{

					Node ^Node::CreateNode(MapWindow::Analysis::Topology::Index::Bintree::Interval ^itemInterval)
					{
						Key ^key = gcnew Key(itemInterval);

						Node ^node = gcnew Node(key->Interval, key->Level);
						return node;
					}

					Node ^Node::CreateExpanded(Node ^node, MapWindow::Analysis::Topology::Index::Bintree::Interval ^addInterval)
					{
						MapWindow::Analysis::Topology::Index::Bintree::Interval ^expandInt = gcnew Interval(addInterval);
						if (node != nullptr)
						{
							expandInt->ExpandToInclude(node->interval);
						}
						Node ^largerNode = CreateNode(expandInt);
						if (node != nullptr)
						{
							largerNode->Insert(node);
						}
						return largerNode;
					}

					Node::Node(MapWindow::Analysis::Topology::Index::Bintree::Interval ^interval, int level)
					{
						this->interval = interval;
						this->level = level;
						centre = (interval->Min + interval->Max) / 2;
					}

					MapWindow::Analysis::Topology::Index::Bintree::Interval ^Node::Interval::get()
					{
						return interval;
					}

					bool Node::IsSearchMatch(MapWindow::Analysis::Topology::Index::Bintree::Interval ^itemInterval)
					{
						return itemInterval->Overlaps(interval);
					}

					Node ^Node::GetNode(MapWindow::Analysis::Topology::Index::Bintree::Interval ^searchInterval)
					{
						int subnodeIndex = GetSubnodeIndex(searchInterval, centre);
						// if index is -1 searchEnv is not contained in a subnode
						if (subnodeIndex != -1)
						{
							// create the node if it does not exist
							Node ^node = GetSubnode(subnodeIndex);
							// recursively search the found/created node
							return node->GetNode(searchInterval);
						}
						else
						{
							return this;
						}
					}

					NodeBase ^Node::Find(MapWindow::Analysis::Topology::Index::Bintree::Interval ^searchInterval)
					{
						int subnodeIndex = GetSubnodeIndex(searchInterval, centre);
						if (subnodeIndex == -1)
						{
							return this;
						}
						if (Nodes[subnodeIndex] != nullptr)
						{
							// query lies in subnode, so search it
							Node ^node = Nodes[subnodeIndex];
							return node->Find(searchInterval);
						}
						// no existing subnode, so return this one anyway
						return this;
					}

					void Node::Insert(Node ^node)
					{
						Assert::IsTrue(interval == nullptr || interval->Contains(node->Interval));
						int index = GetSubnodeIndex(node->interval, centre);
						if (node->level == level - 1)
						{
							Nodes[index] = node;
						}
						else
						{
							// the node is not a direct child, so make a new child node to contain it
							// and recursively insert the node
							Node ^childNode = CreateSubnode(index);
							childNode->Insert(node);
							Nodes[index] = childNode;
						}
					}

					Node ^Node::GetSubnode(int index)
					{
						if (Nodes[index] == nullptr)
						{
							Nodes[index] = CreateSubnode(index);
						}
						return Nodes[index];
					}

					Node ^Node::CreateSubnode(int index)
					{
						// create a new subnode in the appropriate interval
						double min = 0.0;
						double max = 0.0;

						switch (index)
						{
							case 0:
								min = interval->Min;
								max = centre;
								break;
							case 1:
								min = centre;
								max = interval->Max;
								break;
							default:
								break;
						}
						MapWindow::Analysis::Topology::Index::Bintree::Interval ^subInt = gcnew Interval(min, max);
						Node ^node = gcnew Node(subInt, level - 1);
						return node;
					}
				}
			}
		}
	}
}
