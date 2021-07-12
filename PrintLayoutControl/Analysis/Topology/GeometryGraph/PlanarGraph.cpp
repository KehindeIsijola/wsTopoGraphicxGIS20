
#include "PlanarGraph.h"

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		PlanarGraph::PlanarGraph(NodeFactory ^nodeFact)
		{
			_nodes = gcnew NodeMap(nodeFact);
		}

		PlanarGraph::PlanarGraph()
		{
			_nodes = gcnew NodeMap(gcnew NodeFactory());
		}

		void PlanarGraph::Add(EdgeEnd ^e)
		{
			_nodes->Add(e);
			_edgeEndList->Add(e);
		}

		void PlanarGraph::AddEdges(IList ^edgesToAdd)
		{
			// create all the nodes for the edges
			for (IEnumerator ^it = edgesToAdd->GetEnumerator(); it->MoveNext();)
			{
				Edge ^e = safe_cast<Edge^>(it->Current);
				_edges->Add(e);

				DirectedEdge ^de1 = gcnew DirectedEdge(e, true);
				DirectedEdge ^de2 = gcnew DirectedEdge(e, false);
				de1->Sym = de2;
				de2->Sym = de1;

				Add(de1);
				Add(de2);
			}
		}

		Node ^PlanarGraph::AddNode(Node ^node)
		{
			return _nodes->AddNode(node);
		}

		Node ^PlanarGraph::AddNode(Coordinate ^coord)
		{
			return _nodes->AddNode(coord);
		}

		Node ^PlanarGraph::Find(Coordinate ^coord)
		{
			return _nodes->Find(coord);
		}

		EdgeEnd ^PlanarGraph::FindEdgeEnd(Edge ^e)
		{
			for (IEnumerator ^i = EdgeEnds->GetEnumerator(); i->MoveNext();)
			{
				EdgeEnd ^ee = safe_cast<EdgeEnd^>(i->Current);
				if (ee->Edge == e)
				{
					return ee;
				}
			}
			return nullptr;
		}

		Edge ^PlanarGraph::FindEdge(Coordinate ^p0, Coordinate ^p1)
		{
			for (int i = 0; i < _edges->Count; i++)
			{
				Edge ^e = safe_cast<Edge^>(_edges[i]);
				IList<Coordinate^> ^eCoord = e->Coordinates;
				if (p0->Equals(eCoord[0]) && p1->Equals(eCoord[1]))
				{
					return e;
				}
			}
			return nullptr;
		}

		Edge ^PlanarGraph::FindEdgeInSameDirection(Coordinate ^p0, Coordinate ^p1)
		{
			for (int i = 0; i < _edges->Count; i++)
			{
				Edge ^e = safe_cast<Edge^>(_edges[i]);
				IList<Coordinate^> ^eCoord = e->Coordinates;
				if (MatchInSameDirection(p0, p1, eCoord[0], eCoord[1]))
				{
					return e;
				}
				if (MatchInSameDirection(p0, p1, eCoord[eCoord->Count - 1], eCoord[eCoord->Count - 2]))
				{
					return e;
				}
			}
			return nullptr;
		}

		IEnumerator ^PlanarGraph::GetNodeEnumerator()
		{
			return _nodes->GetEnumerator();
		}

		IEnumerator ^PlanarGraph::GetEdgeEnumerator()
		{
			return _edges->GetEnumerator();
		}

		void PlanarGraph::InsertEdge(Edge ^e)
		{
			_edges->Add(e);
		}

		void PlanarGraph::LinkResultDirectedEdges()
		{
			for (IEnumerator ^nodeit = _nodes->GetEnumerator(); nodeit->MoveNext();)
			{
				Node ^node = safe_cast<Node^>(nodeit->Current);
				(safe_cast<DirectedEdgeStar^>(node->Edges))->LinkResultDirectedEdges();
			}
		}

		void PlanarGraph::LinkAllDirectedEdges()
		{
			for (IEnumerator ^nodeit = _nodes->GetEnumerator(); nodeit->MoveNext();)
			{
				Node ^node = safe_cast<Node^>(nodeit->Current);
				(safe_cast<DirectedEdgeStar^>(node->Edges))->LinkAllDirectedEdges();
			}
		}

		bool PlanarGraph::MatchInSameDirection(Coordinate ^p0, Coordinate ^p1, Coordinate ^ep0, Coordinate ^ep1)
		{
			if (!p0->Equals(ep0))
			{
				return false;
			}
			if (CGAlgorithms::ComputeOrientation(p0, p1, ep1) == CGAlgorithms::Collinear && QuadrantOp::Quadrant(p0, p1) == QuadrantOp::Quadrant(ep0, ep1))
			{
				return true;
			}
			return false;
		}

		void PlanarGraph::WriteEdges(StreamWriter ^outstream)
		{
			outstream->WriteLine("Edges:");
			for (int i = 0; i < _edges->Count; i++)
			{
				outstream->WriteLine("edge " + i + ":");
				Edge ^e = safe_cast<Edge^>(_edges[i]);
				e->Write(outstream);
				e->EdgeIntersectionList->Write(outstream);
			}
		}

		IList ^PlanarGraph::EdgeEnds::get()
		{
			return _edgeEndList;
		}

		IList ^PlanarGraph::Edges::get()
		{
			return _edges;
		}

		void PlanarGraph::Edges::set(IList ^value)
		{
			_edges = value;
		}

		bool PlanarGraph::IsBoundaryNode(int geomIndex, Coordinate ^coord)
		{
			Node ^node = _nodes->Find(coord);
			if (node == nullptr)
			{
				return false;
			}
			Label ^label = node->Label;
			if (label != nullptr && label->GetLocation(geomIndex) == Locations::Boundary)
			{
				return true;
			}
			return false;
		}

		NodeMap ^PlanarGraph::Nodes::get()
		{
			return _nodes;
		}

		void PlanarGraph::Nodes::set(NodeMap ^value)
		{
			_nodes = value;
		}

		IList ^PlanarGraph::NodeValues::get()
		{
			return gcnew ArrayList(_nodes->Values);
		}

		void PlanarGraph::LinkResultDirectedEdges(IList ^nodes)
		{
			for (IEnumerator ^nodeit = nodes->GetEnumerator(); nodeit->MoveNext();)
			{
				Node ^node = safe_cast<Node^>(nodeit->Current);
				(safe_cast<DirectedEdgeStar^>(node->Edges))->LinkResultDirectedEdges();
			}
		}
	}
}
