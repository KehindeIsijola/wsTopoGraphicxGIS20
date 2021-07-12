#include "DirectedEdge.h"
#include "EdgeRing.h"
#include "Edge.h"
#include "Label.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace System::IO;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		DirectedEdge::DirectedEdge(TopoGraphicxGIS::GeometriesGraph::Edge ^inEdge, bool inIsForward) : EdgeEnd(inEdge)
		{
			_isForward = inIsForward;
			if (_isForward)
			{
				Init(inEdge->GetCoordinate(0), inEdge->GetCoordinate(1));
			}
			else
			{
				int n = inEdge->NumPoints - 1;
				Init(inEdge->GetCoordinate(n), inEdge->GetCoordinate(n - 1));
			}
			ComputeDirectedLabel();
		}

		void DirectedEdge::ComputeDirectedLabel()
		{
			Label = gcnew Label(Edge->Label);
			if (!_isForward)
			{
				Label->Flip();
			}
		}

		int DirectedEdge::GetDepth(Positions position)
		{
			return _depth[safe_cast<int>(position)];
		}

		void DirectedEdge::OLDSetEdgeDepths(Positions position, int depth)
		{
			int depthDelta = Edge->DepthDelta;
			Locations ^loc = Label->GetLocation(0, position);
			Positions oppositePos = Position::Opposite(position);
			Locations ^oppositeLoc = Label->GetLocation(0, oppositePos);
			int delta = Math::Abs(depthDelta) * DirectedEdge::DepthFactor(loc, oppositeLoc);
			int oppositeDepth = depth + delta;
			SetDepth(position, depth);
			SetDepth(oppositePos, oppositeDepth);
		}

		void DirectedEdge::SetDepth(Positions position, int depthVal)
		{
			if (_depth[safe_cast<int>(position)] != -999)
			{
				if (_depth[safe_cast<int>(position)] != depthVal)
				{
					throw gcnew TopologyException(MessageStrings::TopologyException_Depth, Coordinate);
				}
			}
			_depth[safe_cast<int>(position)] = depthVal;
		}

		void DirectedEdge::SetEdgeDepths(Positions position, int depth)
		{
			// get the depth transition delta from R to Curve for this directed Edge
			int depthDelta = Edge->DepthDelta;
			if (!_isForward)
			{
				depthDelta = -depthDelta;
			}

			// if moving from Curve to R instead of R to Curve must change sign of delta
			int directionFactor = 1;
			if (position == Positions::Left)
			{
				directionFactor = -1;
			}

			Positions oppositePos = Position::Opposite(position);
			int delta = depthDelta * directionFactor;
			int oppositeDepth = depth + delta;
			SetDepth(position, depth);
			SetDepth(oppositePos, oppositeDepth);
		}

		void DirectedEdge::Write(StreamWriter ^outstream)
		{
			EdgeEnd::Write(outstream);
			outstream->Write(" " + _depth[safe_cast<int>(Positions::Left)] + "/" + _depth[safe_cast<int>(Positions::Right)]);
			outstream->Write(" (" + DepthDelta + ")");
			if (_isInResult)
			{
				outstream->Write(" inResult");
			}
		}

		void DirectedEdge::WriteEdge(StreamWriter ^outstream)
		{
			Write(outstream);
			outstream->Write(" ");
			if (_isForward)
			{
				Edge->Write(outstream);
			}
			else
			{
				Edge->WriteReverse(outstream);
			}
		}

		int DirectedEdge::DepthDelta::get()
		{
			int depthDelta = Edge->DepthDelta;
			if (!_isForward)
			{
				depthDelta = -depthDelta;
			}
			return depthDelta;
		}

		TopoGraphicxGIS::GeometriesGraph::EdgeRing ^DirectedEdge::EdgeRing::get()
		{
			return _edgeRing;
		}

		void DirectedEdge::EdgeRing::set(TopoGraphicxGIS::GeometriesGraph::EdgeRing ^value)
		{
			_edgeRing = value;
		}

		bool DirectedEdge::IsForward::get()
		{
			return _isForward;
		}

		void DirectedEdge::IsForward::set(bool value)
		{
			_isForward = value;
		}

		bool DirectedEdge::IsInResult::get()
		{
			return _isInResult;
		}

		void DirectedEdge::IsInResult::set(bool value)
		{
			_isInResult = value;
		}

		bool DirectedEdge::IsInteriorAreaEdge::get()
		{
			bool isInteriorAreaEdge = true;
			for (int i = 0; i < 2; i++)
			{
				if (!(Label->IsArea(i) && Label->GetLocation(i, Positions::Left) == Locations::Interior && Label->GetLocation(i, Positions::Right) == Locations::Interior))
				{
					isInteriorAreaEdge = false;
				}
			}
			return isInteriorAreaEdge;
		}

		bool DirectedEdge::IsLineEdge::get()
		{
			bool isLine = Label->IsLine(0) || Label->IsLine(1);
			bool isExteriorIfArea0 = !Label->IsArea(0) || Label->AllPositionsEqual(0, Locations::Exterior);
			bool isExteriorIfArea1 = !Label->IsArea(1) || Label->AllPositionsEqual(1, Locations::Exterior);
			return isLine && isExteriorIfArea0 && isExteriorIfArea1;
		}

		bool DirectedEdge::IsVisited::get()
		{
			return _isVisited;
		}

		void DirectedEdge::IsVisited::set(bool value)
		{
			_isVisited = value;
		}

		TopoGraphicxGIS::GeometriesGraph::EdgeRing ^DirectedEdge::MinEdgeRing::get()
		{
			return _minEdgeRing;
		}

		void DirectedEdge::MinEdgeRing::set(TopoGraphicxGIS::GeometriesGraph::EdgeRing ^value)
		{
			_minEdgeRing = value;
		}

		DirectedEdge ^DirectedEdge::Next::get()
		{
			return _next;
		}

		void DirectedEdge::Next::set(DirectedEdge ^value)
		{
			_next = value;
		}

		DirectedEdge ^DirectedEdge::NextMin::get()
		{
			return _nextMin;
		}

		void DirectedEdge::NextMin::set(DirectedEdge ^value)
		{
			_nextMin = value;
		}

		DirectedEdge ^DirectedEdge::Sym::get()
		{
			return _sym;
		}

		void DirectedEdge::Sym::set(DirectedEdge ^value)
		{
			_sym = value;
		}

		bool DirectedEdge::VisitedEdge::get()
		{
			return _isVisited && _sym->IsVisited;
		}

		void DirectedEdge::VisitedEdge::set(bool value)
		{
			_isVisited = value;
			_sym->IsVisited = value;
		}

		int DirectedEdge::DepthFactor(Locations ^currLocation, Locations ^nextLocation)
		{
			if (currLocation == Locations::Exterior && nextLocation == Locations::Interior)
			{
				return 1;
			}
			else if (currLocation == Locations::Interior && nextLocation == Locations::Exterior)
			{
				return -1;
			}
			return 0;
		}
	}
}
