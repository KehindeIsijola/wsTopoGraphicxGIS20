#include "Subgraph.h"
#include "PlanarGraph.h"
#include "Edge.h"
#include "DirectedEdge.h"
#include "NodeMap.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace Iesi::Collections;
using namespace Iesi::Collections::Generic;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{

				Subgraph::Subgraph(PlanarGraph ^parentGraph)
				{
					this->parentGraph = parentGraph;
				}

				PlanarGraph ^Subgraph::GetParent()
				{
					return parentGraph;
				}

				void Subgraph::Add(Edge ^e)
				{
					if (edges->Contains(e))
					{
						return;
					}

					edges->Add(e);

					dirEdges->Add(e->GetDirEdge(0));
					dirEdges->Add(e->GetDirEdge(1));

					nodeMap->Add(e->GetDirEdge(0)->FromNode);
					nodeMap->Add(e->GetDirEdge(1)->FromNode);
				}

				IEnumerator ^Subgraph::GetDirEdgeEnumerator()
				{
					return dirEdges->GetEnumerator();
				}

				IEnumerator ^Subgraph::GetEdgeEnumerator()
				{
					return edges->GetEnumerator();
				}

				IEnumerator ^Subgraph::GetNodeEnumerator()
				{
					return nodeMap->GetEnumerator();
				}

				bool Subgraph::Contains(Edge ^e)
				{
					return edges->Contains(e);
				}
			}
		}
	}
}
