#include "NodeMap.h"
#include "Node.h"

using namespace System;
using namespace System::Collections;
using namespace System::Diagnostics;
using namespace System::Text;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{

				NodeMap::NodeMap()
				{
				}

				Node ^NodeMap::Add(Node ^n)
				{
					Coordinate ^key = n->Coordinate;
					bool contains = nodeMap->Contains(key);
					if (!contains)
					{
						nodeMap->Add(key, n);
					}
					return n;
				}

				Node ^NodeMap::Remove(Coordinate ^pt)
				{
					Node ^node = safe_cast<Node^>(nodeMap[pt]);
					nodeMap->Remove(pt);
					return node;
				}

				Node ^NodeMap::Find(Coordinate ^coord)
				{
					return safe_cast<Node^>(nodeMap[coord]);
				}

				IEnumerator ^NodeMap::GetEnumerator()
				{
					return nodeMap->Values->GetEnumerator();
				}

				ICollection ^NodeMap::Values::get()
				{
					return nodeMap->Values;
				}
			}
		}
	}
}
