#include "PlanarGraph.h"
#include "NodeMap.h"
#include "Node.h"
#include "Edge.h"
#include "DirectedEdge.h"

using namespace System;
using namespace System::Collections;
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

				PlanarGraph::PlanarGraph()
				{
				}

				Node ^PlanarGraph::FindNode(Coordinate ^pt)
				{
					return safe_cast<Node^>(_nodeMap->Find(pt));
				}

				void PlanarGraph::Add(Node ^node)
				{
					_nodeMap->Add(node);
				}

				void PlanarGraph::Add(Edge ^edge)
				{
					_edges->Add(edge);
					Add(edge->GetDirEdge(0));
					Add(edge->GetDirEdge(1));
				}

				void PlanarGraph::Add(DirectedEdge ^dirEdge)
				{
					_dirEdges->Add(dirEdge);
				}

				IEnumerator ^PlanarGraph::GetNodeEnumerator()
				{
					return _nodeMap->GetEnumerator();
				}

				IList ^PlanarGraph::DirectedEdges::get()
				{
					return _dirEdges;
				}

				void PlanarGraph::DirectedEdges::set(IList ^value)
				{
					_dirEdges = value;
				}

				ICollection ^PlanarGraph::Nodes::get()
				{
					return _nodeMap->Values;
				}

				IEnumerator ^PlanarGraph::GetDirEdgeEnumerator()
				{
					return _dirEdges->GetEnumerator();
				}

				IEnumerator ^PlanarGraph::GetEdgeEnumerator()
				{
					return _edges->GetEnumerator();
				}

				IList ^PlanarGraph::Edges::get()
				{
					return _edges;
				}

				void PlanarGraph::Remove(Edge ^edge)
				{
					Remove(edge->GetDirEdge(0));
					Remove(edge->GetDirEdge(1));
					_edges->Remove(edge);
					edge->Remove();
				}

				void PlanarGraph::Remove(DirectedEdge ^de)
				{
					DirectedEdge ^sym = de->Sym;
					if (sym != nullptr)
					{
						sym->Sym = nullptr;
					}
					de->FromNode->OutEdges->Remove(de);
					de->Remove();
					_dirEdges->Remove(de);
				}

				void PlanarGraph::Remove(Node ^node)
				{
					// unhook all directed edges
					IList ^outEdges = node->OutEdges->Edges;
					for (IEnumerator ^i = outEdges->GetEnumerator(); i->MoveNext();)
					{
						DirectedEdge ^de = safe_cast<DirectedEdge^>(i->Current);
						DirectedEdge ^sym = de->Sym;
						// remove the diredge that points to this node
						if (sym != nullptr)
						{
							Remove(sym);
						}
						// remove this diredge from the graph collection
						_dirEdges->Remove(de);

						Edge ^edge = de->Edge;
						if (edge != nullptr)
						{
							_edges->Remove(edge);
						}
					}
					// remove the node from the graph
					_nodeMap->Remove(node->Coordinate);
					node->Remove();
				}

				IList ^PlanarGraph::FindNodesOfDegree(int degree)
				{
					IList ^nodesFound = gcnew ArrayList();
					for (IEnumerator ^i = this->GetNodeEnumerator(); i->MoveNext();)
					{
						Node ^node = safe_cast<Node^>(i->Current);
						if (node->Degree == degree)
						{
							nodesFound->Add(node);
						}
					}
					return nodesFound;
				}
			}
		}
	}
}
