#include "Node.h"
#include "Key.h"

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

					Node ^Node::CreateNode(IEnvelope ^env)
					{
						Key ^key = gcnew Key(env);
						Node ^node = gcnew Node(key->Envelope, key->Level);
						return node;
					}

					Node ^Node::CreateExpanded(Node ^node, Geometries::Envelope ^addEnv)
					{
						Geometries::Envelope ^expandEnv = gcnew Geometries::Envelope(addEnv);
						if (node != nullptr)
						{
							expandEnv->ExpandToInclude(node->env);
						}

						Node ^largerNode = CreateNode(expandEnv);
						if (node != nullptr)
						{
							largerNode->InsertNode(node);
						}
						return largerNode;
					}

					Node::Node(IEnvelope ^env, int level)
					{
						this->env = env;
						this->level = level;
						centre = gcnew Coordinate();
						centre->X = (env->Minimum.X + env->Maximum.X) / 2;
						centre->Y = (env->Minimum.Y + env->Maximum.Y) / 2;
					}

					IEnvelope ^Node::Envelope::get()
					{
						return env;
					}

					bool Node::IsSearchMatch(IEnvelope ^searchEnv)
					{
						return env->Intersects(searchEnv);
					}

					Node ^Node::GetNode(IEnvelope ^searchEnv)
					{
						int subnodeIndex = GetSubnodeIndex(searchEnv, centre);
						// if subquadIndex is -1 searchEnv is not contained in a subquad
						if (subnodeIndex != -1)
						{
							// create the quad if it does not exist
							Node ^node = GetSubnode(subnodeIndex);
							// recursively search the found/created quad
							return node->GetNode(searchEnv);
						}
						else
						{
							return this;
						}
					}

					NodeBase ^Node::Find(IEnvelope ^searchEnv)
					{
						int subnodeIndex = GetSubnodeIndex(searchEnv, centre);
						if (subnodeIndex == -1)
						{
							return this;
						}
						if (Nodes[subnodeIndex] != nullptr)
						{
							// query lies in subquad, so search it
							Node ^node = Nodes[subnodeIndex];
							return node->Find(searchEnv);
						}
						// no existing subquad, so return this one anyway
						return this;
					}

					void Node::InsertNode(Node ^node)
					{
						Assert::IsTrue(env == nullptr || env->Contains(node->Envelope));
						int index = GetSubnodeIndex(node->env, centre);
						if (node->level == level - 1)
						{
							Nodes[index] = node;
						}
						else
						{
							// the quad is not a direct child, so make a new child quad to contain it
							// and recursively insert the quad
							Node ^childNode = CreateSubnode(index);
							childNode->InsertNode(node);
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
						// create a new subquad in the appropriate quadrant
						double minx = 0.0;
						double maxx = 0.0;
						double miny = 0.0;
						double maxy = 0.0;

						switch (index)
						{
							case 0:
								minx = env->Minimum.X;
								maxx = centre->X;
								miny = env->Minimum.Y;
								maxy = centre->Y;
								break;
							case 1:
								minx = centre->X;
								maxx = env->Maximum.X;
								miny = env->Minimum.Y;
								maxy = centre->Y;
								break;
							case 2:
								minx = env->Minimum.X;
								maxx = centre->X;
								miny = centre->Y;
								maxy = env->Maximum.Y;
								break;
							case 3:
								minx = centre->X;
								maxx = env->Maximum.X;
								miny = centre->Y;
								maxy = env->Maximum.Y;
								break;
							default:
								break;
						}
						Envelope ^sqEnv = gcnew Envelope(minx, maxx, miny, maxy);
						Node ^node = gcnew Node(sqEnv, level - 1);
						return node;
					}
				}
			}
		}
	}
}
