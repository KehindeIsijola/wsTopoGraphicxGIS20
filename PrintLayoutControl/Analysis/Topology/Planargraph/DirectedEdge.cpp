#include "DirectedEdge.h"
#include "Edge.h"
#include "Node.h"

using namespace System;
using namespace System::Collections;
using namespace System::Diagnostics;
using namespace System::Text;
using namespace System::IO;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{

				IList ^DirectedEdge::ToEdges(IList ^dirEdges)
				{
					IList ^edges = gcnew ArrayList();
					for (IEnumerator ^i = dirEdges->GetEnumerator(); i->MoveNext();)
					{
						edges->Add((safe_cast<DirectedEdge^>(i->Current))->Edge);
					}
					return edges;
				}

				DirectedEdge::DirectedEdge(Node ^inFrom, Node ^inTo, Coordinate ^directionPt, bool inEdgeDirection)
				{
					_from = inFrom;
					_to = inTo;
					_edgeDirection = inEdgeDirection;
					_p0 = _from->Coordinate;
					_p1 = directionPt;
					double dx = _p1->X - _p0->X;
					double dy = _p1->Y - _p0->Y;
					_quadrant = QuadrantOp::Quadrant(dx, dy);
					_angle = Math::Atan2(dy, dx);
				}

				MapWindow::Analysis::Topology::Planargraph::Edge ^DirectedEdge::Edge::get()
				{
					return _parentEdge;
				}

				void DirectedEdge::Edge::set(MapWindow::Analysis::Topology::Planargraph::Edge ^value)
				{
					_parentEdge = value;
				}

				int DirectedEdge::Quadrant::get()
				{
					return _quadrant;
				}

				Coordinate ^DirectedEdge::StartPoint::get()
				{
					return _p0;
				}

				Coordinate ^DirectedEdge::EndPoint::get()
				{
					return _p1;
				}

				bool DirectedEdge::EdgeDirection::get()
				{
					return _edgeDirection;
				}

				Node ^DirectedEdge::FromNode::get()
				{
					return _from;
				}

				Node ^DirectedEdge::ToNode::get()
				{
					return _to;
				}

				Coordinate ^DirectedEdge::Coordinate::get()
				{
					return _from->Coordinate;
				}

				double DirectedEdge::Angle::get()
				{
					return _angle;
				}

				DirectedEdge ^DirectedEdge::Sym::get()
				{
					return _sym;
				}

				void DirectedEdge::Sym::set(DirectedEdge ^value)
				{
					_sym = value;
				}

				int DirectedEdge::CompareTo(Object ^obj)
				{
					DirectedEdge ^de = safe_cast<DirectedEdge^>(obj);
					return CompareDirection(de);
				}

				int DirectedEdge::CompareDirection(DirectedEdge ^e)
				{
					int i = 0;
					// if the rays are in different quadrants, determining the ordering is trivial
					if (_quadrant > e->Quadrant)
					{
						i = 1;
					}
					if (_quadrant < e->Quadrant)
					{
						i = -1;
					}
					// vectors are in the same quadrant - check relative orientation of direction vectors
					// this is > e if it is CCW of e
					i = CGAlgorithms::ComputeOrientation(e->StartPoint, e->EndPoint, _p1);
					return i;
				}

				void DirectedEdge::Write(StreamWriter ^outstream)
				{
					String ^className = GetType()->FullName;
					int lastDotPos = className->LastIndexOf('.');
					String ^name = className->Substring(lastDotPos + 1);
					outstream->Write("  " + name + ": " + _p0 + " - " + _p1 + " " + _quadrant + ":" + _angle);
				}

				bool DirectedEdge::IsRemoved::get()
				{
					return _parentEdge == nullptr;
				}

				void DirectedEdge::Remove()
				{
					_sym = nullptr;
					_parentEdge = nullptr;
				}

				String ^DirectedEdge::ToString()
				{
					return "DirectedEdge: " + _p0 + " - " + _p1 + " " + _quadrant + ":" + _angle;
				}
			}
		}
	}
}
