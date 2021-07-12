#include "Node.h"

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		Node::Node(Geometries::Coordinate ^coord, EdgeEndStar ^edges)
		{
			_coord = coord;
			_edges = edges;
			Label = gcnew GeometriesGraph::Label(0, Locations::Null);
		}

		Geometries::Coordinate ^Node::Coordinate::get()
		{
			return _coord;
		}

		void Node::Coordinate::set(Geometries::Coordinate ^value)
		{
			_coord = value;
		}

		EdgeEndStar ^Node::Edges::get()
		{
			return _edges;
		}

		void Node::Edges::set(EdgeEndStar ^value)
		{
			_edges = value;
		}

		bool Node::IsIsolated::get()
		{
			return (Label->GeometryCount == 1);
		}

		void Node::ComputeIM(IntersectionMatrix ^im)
		{
		}

		void Node::Add(EdgeEnd ^e)
		{
			// Assert: start pt of e is equal to node point
			_edges->Insert(e);
			e->Node = this;
		}

		void Node::MergeLabel(Node ^n)
		{
			MergeLabel(n->Label);
		}

		void Node::MergeLabel(TopoGraphicxGIS::GeometriesGraph::Label ^label2)
		{
			for (int i = 0; i < 2; i++)
			{
				Locations ^loc = ComputeMergedLocation(label2, i);
				Locations thisLoc = (Locations)Label->GetLocation(i);
				if (thisLoc == Locations::Null)
				{
					Label->SetLocation(i, loc);
				}
			}
		}

		void Node::SetLabel(int argIndex, Locations ^onLocation)
		{
			if (Label == nullptr)
			{
				Label = gcnew GeometriesGraph::Label(argIndex, onLocation);
			}
			else
			{
				Label->SetLocation(argIndex, onLocation);
			}
		}

		void Node::SetLabelBoundary(int argIndex)
		{
			// determine the current location for the point (if any)
			Locations ^loc = Locations::Null;
			if (Label != nullptr)
			{
				loc = Label->GetLocation(argIndex);
			}
			// flip the loc
			Locations ^newLoc;
			switch ((Locations)loc)
			{
			case Locations::Boundary:
				newLoc = Locations::Interior;
				break;
			case Locations::Interior:
				newLoc = Locations::Boundary;
				break;
			default:
				newLoc = Locations::Boundary;
				break;
			}
			Label->SetLocation(argIndex, newLoc);
		}

		Locations ^Node::ComputeMergedLocation(TopoGraphicxGIS::GeometriesGraph::Label ^label2, int eltIndex)
		{
			Locations ^loc = Locations::Null;
			loc = Label->GetLocation(eltIndex);
			if (!label2->IsNull(eltIndex))
			{
				Locations ^nLoc = label2->GetLocation(eltIndex);
				if ((Locations)loc != Locations::Boundary)
				{
					loc = nLoc;
				}
			}
			return loc;
		}

		void Node::Write(StreamWriter ^outstream)
		{
			outstream->WriteLine("node " + _coord + " lbl: " + Label);
		}

		String ^Node::ToString()
		{
			return _coord + " " + _edges;
		}
	}
}
