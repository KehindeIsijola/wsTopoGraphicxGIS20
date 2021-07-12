using namespace System;

#include "EdgeRing.h"
#include "DirectedEdge.h"
#include "Label.h"
#include "Node.h"
#include "DirectedEdgeStar.h"
#include "Position.h"
#include "Edge.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Utilities;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{

		IGeometryFactory ^EdgeRing::InnerGeometryFactory::get()
		{
			return _innerGeometryFactory;
		}

		EdgeRing::EdgeRing(DirectedEdge ^start, IGeometryFactory ^geometryFactory)
		{
			_innerGeometryFactory = geometryFactory;
			ComputePoints(start);
			ComputeRing();
		}

		bool EdgeRing::IsIsolated::get()
		{
			return (_label->GeometryCount == 1);
		}

		bool EdgeRing::IsHole::get()
		{
			return _isHole;
		}

		Coordinate ^EdgeRing::GetCoordinate(int i)
		{
			return safe_cast<Coordinate^>(_pts[i]);
		}

		ILinearRing ^EdgeRing::LinearRing::get()
		{
			return _ring;
		}

		MapWindow::GeometriesGraph::Label ^EdgeRing::Label::get()
		{
			return _label;
		}

		bool EdgeRing::IsShell::get()
		{
			return _shell == nullptr;
		}

		EdgeRing ^EdgeRing::Shell::get()
		{
			return _shell;
		}

		void EdgeRing::Shell::set(EdgeRing ^value)
		{
			_shell = value;
			if (value != nullptr)
			{
				_shell->AddHole(this);
			}
		}

		void EdgeRing::AddHole(EdgeRing ^ring)
		{
			_holes->Add(ring);
		}

		IPolygon ^EdgeRing::ToPolygon(IGeometryFactory ^geometryFactory)
		{
			array<ILinearRing^> ^holeLR = gcnew array<LinearRing^>(_holes->Count);
			for (int i = 0; i < _holes->Count; i++)
			{
				holeLR[i] = (safe_cast<EdgeRing^>(_holes[i]))->LinearRing;
			}
			IPolygon ^poly = geometryFactory->CreatePolygon(LinearRing, holeLR);
			return poly;
		}

		void EdgeRing::ComputeRing()
		{
			if (_ring != nullptr)
			{
				return; // don't compute more than once
			}
			array<Coordinate^> ^coord = gcnew array<Coordinate^>(_pts->Count);
			for (int i = 0; i < _pts->Count; i++)
			{
				coord[i] = safe_cast<Coordinate^>(_pts[i]);
			}
			_ring = InnerGeometryFactory->CreateLinearRing(coord);
			_isHole = CGAlgorithms::IsCounterClockwise(_ring->Coordinates);
		}

		IList ^EdgeRing::Edges::get()
		{
			return _edges;
		}

		DirectedEdge ^EdgeRing::StartDe::get()
		{
			return _startDe;
		}

		void EdgeRing::StartDe::set(DirectedEdge ^value)
		{
			_startDe = value;
		}

		void EdgeRing::ComputePoints(DirectedEdge ^start)
		{
			StartDe = start;
			DirectedEdge ^de = start;
			bool isFirstEdge = true;
			do
			{
				Assert::IsTrue(de != nullptr, "found null Directed Edge");
				if (de == nullptr)
				{
					continue;
				}
				if (de->EdgeRing == this)
				{
					throw gcnew TopologyException("Directed Edge visited twice during ring-building at " + de->Coordinate);
				}

				_edges->Add(de);
				MapWindow::GeometriesGraph::Label ^label = de->Label;

				Assert::IsTrue(label->IsArea());
				MergeLabel(label);
				AddPoints(de->Edge, de->IsForward, isFirstEdge);
				isFirstEdge = false;
				SetEdgeRing(de, this);
				de = GetNext(de);
			} while (de != StartDe);
		}

		int EdgeRing::MaxNodeDegree::get()
		{
			if (_maxNodeDegree < 0)
			{
				ComputeMaxNodeDegree();
			}
			return _maxNodeDegree;
		}

		void EdgeRing::ComputeMaxNodeDegree()
		{
			_maxNodeDegree = 0;
			DirectedEdge ^de = StartDe;
			do
			{
				Node ^node = de->Node;
				int degree = (safe_cast<DirectedEdgeStar^>(node->Edges))->GetOutgoingDegree(this);
				if (degree > _maxNodeDegree)
				{
					_maxNodeDegree = degree;
				}
				de = GetNext(de);
			} while (de != StartDe);
			_maxNodeDegree *= 2;
		}

		void EdgeRing::SetInResult()
		{
			DirectedEdge ^de = StartDe;
			do
			{
				de->Edge->IsInResult = true;
				de = de->Next;
			} while (de != StartDe);
		}

		void EdgeRing::MergeLabel(MapWindow::GeometriesGraph::Label ^deLabel)
		{
			MergeLabel(deLabel, 0);
			MergeLabel(deLabel, 1);
		}

		void EdgeRing::MergeLabel(MapWindow::GeometriesGraph::Label ^deLabel, int geomIndex)
		{
			Locations ^loc = deLabel->GetLocation(geomIndex, Positions::Right);
			// no information to be had from this label
			if (loc == Locations::Null)
			{
				return;
			}
			// if there is no current RHS value, set it
			if (_label->GetLocation(geomIndex) == Locations::Null)
			{
				_label->SetLocation(geomIndex, loc);
				return;
			}
		}

		void EdgeRing::AddPoints(Edge ^edge, bool isForward, bool isFirstEdge)
		{
			IList<Coordinate^> ^edgePts = edge->Coordinates;
			if (isForward)
			{
				int startIndex = 1;
				if (isFirstEdge)
				{
					startIndex = 0;
				}
				for (int i = startIndex; i < edgePts->Count; i++)
				{
					_pts->Add(edgePts[i]);
				}
			}
			else
			{
				// is backward
				int startIndex = edgePts->Count - 2;
				if (isFirstEdge)
				{
					startIndex = edgePts->Count - 1;
				}
				for (int i = startIndex; i >= 0; i--)
				{
					_pts->Add(edgePts[i]);
				}
			}
		}

		bool EdgeRing::ContainsPoint(Coordinate ^p)
		{
			ILinearRing ^shell = LinearRing;
			IEnvelope ^env = shell->EnvelopeInternal;
			if (!env->Contains(p))
			{
				return false;
			}
			if (!CGAlgorithms::IsPointInRing(p, shell->Coordinates))
			{
				return false;
			}
			for (IEnumerator ^i = _holes->GetEnumerator(); i->MoveNext();)
			{
				EdgeRing ^hole = safe_cast<EdgeRing^>(i->Current);
				if (hole->ContainsPoint(p))
				{
					return false;
				}
			}
			return true;
		}
	}
}
