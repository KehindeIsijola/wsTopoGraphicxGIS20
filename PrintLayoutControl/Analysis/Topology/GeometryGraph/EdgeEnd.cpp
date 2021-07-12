#include "EdgeEnd.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace System::IO;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		EdgeEnd::EdgeEnd(TopoGraphicxGIS::GeometriesGraph::Edge ^inEdge)
		{
			_edge = inEdge;
		}

		EdgeEnd::EdgeEnd(TopoGraphicxGIS::GeometriesGraph::Edge ^edge, Geometries::Coordinate ^p0, Geometries::Coordinate ^p1) : EdgeEnd(edge, p0, p1, nullptr)
		{
		}

		EdgeEnd::EdgeEnd(TopoGraphicxGIS::GeometriesGraph::Edge ^edge, Geometries::Coordinate ^p0, Geometries::Coordinate ^p1, TopoGraphicxGIS::GeometriesGraph::Label ^inLabel) : EdgeEnd(edge)
		{
			Init(p0, p1);
			Label = inLabel;
		}

		void EdgeEnd::Init(Geometries::Coordinate ^p0, Geometries::Coordinate ^p1)
		{
			this->p0 = p0;
			this->p1 = p1;
			dx = p1->X - p0->X;
			dy = p1->Y - p0->Y;
			quadrant = QuadrantOp::Quadrant(dx, dy);
			Assert::IsTrue(!(dx == 0 && dy == 0), "EdgeEnd with identical endpoints found");
		}

		TopoGraphicxGIS::GeometriesGraph::Edge ^EdgeEnd::Edge::get()
		{
			return _edge;
		}

		void EdgeEnd::Edge::set(TopoGraphicxGIS::GeometriesGraph::Edge ^value)
		{
			_edge = value;
		}

		TopoGraphicxGIS::GeometriesGraph::Label ^EdgeEnd::Label::get()
		{
			return _label;
		}

		void EdgeEnd::Label::set(TopoGraphicxGIS::GeometriesGraph::Label ^value)
		{
			_label = value;
		}

		Geometries::Coordinate ^EdgeEnd::Coordinate::get()
		{
			return p0;
		}

		Geometries::Coordinate ^EdgeEnd::DirectedCoordinate::get()
		{
			return p1;
		}

		int EdgeEnd::Quadrant::get()
		{
			return quadrant;
		}

		double EdgeEnd::Dx::get()
		{
			return dx;
		}

		double EdgeEnd::Dy::get()
		{
			return dy;
		}

		TopoGraphicxGIS::GeometriesGraph::Node ^EdgeEnd::Node::get()
		{
			return node;
		}

		void EdgeEnd::Node::set(TopoGraphicxGIS::GeometriesGraph::Node ^value)
		{
			this->node = value;
		}

		int EdgeEnd::CompareTo(Object ^obj)
		{
			EdgeEnd ^e = safe_cast<EdgeEnd^>(obj);
			return CompareDirection(e);
		}

		int EdgeEnd::CompareDirection(EdgeEnd ^e)
		{
			if (dx == e->dx && dy == e->dy)
			{
				return 0;
			}
			// if the rays are in different quadrants, determining the ordering is trivial
			if (quadrant > e->quadrant)
			{
				return 1;
			}
			if (quadrant < e->quadrant)
			{
				return -1;
			}
			// vectors are in the same quadrant - check relative orientation of direction vectors
			// this is > e if it is CCW of e
			return CGAlgorithms::ComputeOrientation(e->p0, e->p1, p1);
		}

		void EdgeEnd::ComputeLabel()
		{
		}

		void EdgeEnd::Write(StreamWriter ^outstream)
		{
			double angle = Math::Atan2(dy, dx);
			String ^fullname = this->GetType()->FullName;
			int lastDotPos = fullname->LastIndexOf('.');
			String ^name = fullname->Substring(lastDotPos + 1);
			outstream->Write("  " + name + ": " + p0 + " - " + p1 + " " + quadrant + ":" + angle + "   " + Label);
		}

		String ^EdgeEnd::ToString()
		{
			StringBuilder ^sb = gcnew StringBuilder();
			sb->Append(('['));
			sb->Append(p0->X);
			sb->Append((' '));
			sb->Append(p1->Y);
			sb->Append((']'));
			return sb->ToString();
		}
	}
}
