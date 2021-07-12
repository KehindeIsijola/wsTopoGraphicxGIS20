#include "Edge.h"

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		void Edge::UpdateIM(TopoGraphicxGIS::GeometriesGraph::Label ^label, IntersectionMatrix ^im)
		{
			im->SetAtLeastIfValid(label->GetLocation(0, Positions::On), label->GetLocation(1, Positions::On), Dimensions::Curve);
			if (label->IsArea())
			{
				im->SetAtLeastIfValid(label->GetLocation(0, Positions::Left), label->GetLocation(1, Positions::Left), Dimensions::Surface);
				im->SetAtLeastIfValid(label->GetLocation(0, Positions::Right), label->GetLocation(1, Positions::Right), Dimensions::Surface);
			}
		}

		Edge::Edge(IList<Coordinate^> ^pts, TopoGraphicxGIS::GeometriesGraph::Label ^label)
		{
			_eiList = gcnew EdgeIntersectionList(this);

			_pts = pts;
			GraphComponent::Label = label;
		}

		Edge::Edge(IList<Coordinate^> ^pts) : Edge(pts, nullptr)
		{
		}

		IList<Coordinate^> ^Edge::Points::get()
		{
			return _pts;
		}

		void Edge::Points::set(IList<Coordinate^> ^value)
		{
			_pts = value;
		}

		int Edge::NumPoints::get()
		{
			return _pts->Count;
		}

		String ^Edge::Name::get()
		{
			return _name;
		}

		void Edge::Name::set(String ^value)
		{
			_name = value;
		}

		IList<Coordinate^> ^Edge::Coordinates::get()
		{
			return _pts;
		}

		Coordinate ^Edge::GetCoordinate(int i)
		{
			return Points[i];
		}

		Coordinate ^Edge::Coordinate::get()
		{
			return Points->Count > 0 ? Points[0] : Coordinate->Empty;
		}

		void Edge::Coordinate::set(Coordinate ^value)
		{
			if (Points->Count > 0)
			{
				Points[0] = value;
			}
		}

		Envelope ^Edge::Envelope::get()
		{
			// compute envelope lazily
			if (_env == nullptr)
			{
				_env = gcnew Envelope();
				for (int i = 0; i < Points->Count; i++)
				{
					_env->ExpandToInclude(Points[i]);
				}
			}
			return _env;
		}

		TopoGraphicxGIS::GeometriesGraph::Depth ^Edge::Depth::get()
		{
			return _depth;
		}

		int Edge::DepthDelta::get()
		{
			return _depthDelta;
		}

		void Edge::DepthDelta::set(int value)
		{
			_depthDelta = value;
		}

		int Edge::MaximumSegmentIndex::get()
		{
			return Points->Count - 1;
		}

		TopoGraphicxGIS::GeometriesGraph::EdgeIntersectionList ^Edge::EdgeIntersectionList::get()
		{
			return _eiList;
		}

		MonotoneChainEdge ^Edge::MonotoneChainEdge::get()
		{
			if (_mce == nullptr)
			{
				_mce = gcnew MonotoneChainEdge(this);
			}
			return _mce;
		}

		bool Edge::IsClosed::get()
		{
			return Points[0]->Equals(Points[Points->Count - 1]);
		}

		bool Edge::IsCollapsed::get()
		{
			if (!Label->IsArea())
			{
				return false;
			}
			if (Points->Count != 3)
			{
				return false;
			}
			if (Points[0]->Equals(Points[2]))
			{
				return true;
			}
			return false;
		}

		Edge ^Edge::CollapsedEdge::get()
		{
			array<Coordinate^> ^newPts = gcnew array<Coordinate^>(2);
			newPts[0] = Points[0];
			newPts[1] = Points[1];
			Edge ^newe = gcnew Edge(newPts, Label::ToLineLabel(Label));
			return newe;
		}

		bool Edge::Isolated::get()
		{
			return _isIsolated;
		}

		void Edge::Isolated::set(bool value)
		{
			_isIsolated = value;
		}

		bool Edge::IsIsolated::get()
		{
			return _isIsolated;
		}

		void Edge::AddIntersections(LineIntersector ^li, int segmentIndex, int geomIndex)
		{
			for (int i = 0; i < li->IntersectionNum; i++)
			{
				AddIntersection(li, segmentIndex, geomIndex, i);
			}
		}

		void Edge::AddIntersection(LineIntersector ^li, int segmentIndex, int geomIndex, int intIndex)
		{
			Coordinate ^intPt = gcnew Coordinate(li->GetIntersection(intIndex));
			int normalizedSegmentIndex = segmentIndex;
			double dist = li->GetEdgeDistance(geomIndex, intIndex);

			// normalize the intersection point location
			int nextSegIndex = normalizedSegmentIndex + 1;
			if (nextSegIndex < Points->Count)
			{
				Coordinate ^nextPt = Points[nextSegIndex];

				// Normalize segment index if intPt falls on vertex
				// The check for point equality is 2D only - Z values are ignored
				if (intPt->Equals2D(nextPt))
				{
					normalizedSegmentIndex = nextSegIndex;
					dist = 0.0;
				}
				// Add the intersection point to edge intersection list.                
				EdgeIntersectionList->Add(intPt, normalizedSegmentIndex, dist);
			}
		}

		void Edge::ComputeIM(IntersectionMatrix ^im)
		{
			UpdateIM(Label, im);
		}

		bool Edge::Equals(Object ^o)
		{
			if (o == nullptr)
			{
				return false;
			}
			if (!(dynamic_cast<Edge^>(o) != nullptr))
			{
				return false;
			}
			return Equals(dynamic_cast<Edge^>(o));
		}

		bool Edge::Equals(Edge ^e)
		{
			if (Points->Count != e->Points->Count)
			{
				return false;
			}

			bool isEqualForward = true;
			bool isEqualReverse = true;
			int iRev = Points->Count;
			for (int i = 0; i < Points->Count; i++)
			{
				if (!Points[i]->Equals2D(e->Points[i]))
				{
					isEqualForward = false;
				}
				if (!Points[i]->Equals2D(e->Points[--iRev]))
				{
					isEqualReverse = false;
				}
				if (!isEqualForward && !isEqualReverse)
				{
					return false;
				}
			}
			return true;
		}

		bool Edge::operator == (Edge ^obj1, Edge ^obj2)
		{
			return Equals(obj1, obj2);
		}

		bool Edge::operator != (Edge ^obj1, Edge ^obj2)
		{
			return !(obj1 == obj2);
		}

		int Edge::GetHashCode()
		{
			return GraphComponent::GetHashCode();
		}

		bool Edge::IsPointwiseEqual(Edge ^e)
		{
			if (Points->Count != e->Points->Count)
			{
				return false;
			}
			for (int i = 0; i < Points->Count; i++)
			{
				if (!Points[i]->Equals2D(e->Points[i]))
				{
					return false;
				}
			}
			return true;
		}

		void Edge::Write(StreamWriter ^outstream)
		{
			outstream->Write("edge " + _name + ": ");
			outstream->Write("LINESTRING (");
			for (int i = 0; i < Points->Count; i++)
			{
				if (i > 0)
				{
					outstream->Write(",");
				}
				outstream->Write(Points[i]->X + " " + Points[i]->Y);
			}
			outstream->Write(")  " + Label + " " + _depthDelta);
		}

		void Edge::WriteReverse(StreamWriter ^outstream)
		{
			outstream->Write("edge " + _name + ": ");
			for (int i = Points->Count - 1; i >= 0; i--)
			{
				outstream->Write(Points[i] + " ");
			}
			outstream->WriteLine(String::Empty);
		}

		String ^Edge::ToString()
		{
			StringBuilder ^sb = gcnew StringBuilder();
			sb->Append("edge " + _name + ": ");
			sb->Append("LINESTRING (");
			for (int i = 0; i < Points->Count; i++)
			{
				if (i > 0)
				{
					sb->Append(",");
				}
				sb->Append(Points[i]->X + " " + Points[i]->Y);
			}
			sb->Append(")  " + Label + " " + _depthDelta);
			return sb->ToString();
		}
	}
}
