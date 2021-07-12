using namespace System;

#include "DirectedEdgeStar.h"
#include "Label.h"
#include "EdgeEnd.h"
#include "DirectedEdge.h"
#include "EdgeRing.h"
#include "QuadrantOp.h"
#include "GeometryGraph.h"
#include "Edge.h"
#include "EdgeList.h"
#include "Position.h"

using namespace System::Collections;
using namespace System::IO;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		void DirectedEdgeStar::Insert(EdgeEnd ^ee)
		{
			DirectedEdge ^de = safe_cast<DirectedEdge^>(ee);
			InsertEdgeEnd(de, de);
		}

		TopoGraphicxGIS::GeometriesGraph::Label ^DirectedEdgeStar::Label::get()
		{
			return _label;
		}

		int DirectedEdgeStar::GetOutgoingDegree()
		{
			int degree = 0;
			for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
				if (de->IsInResult)
				{
					degree++;
				}
			}
			return degree;
		}

		int DirectedEdgeStar::GetOutgoingDegree(EdgeRing ^er)
		{
			int degree = 0;
			for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
				if (de->EdgeRing == er)
				{
					degree++;
				}
			}
			return degree;
		}

		DirectedEdge ^DirectedEdgeStar::GetRightmostEdge()
		{
			IList ^edges = Edges;
			int size = edges->Count;
			if (size < 1)
			{
				return nullptr;
			}
			DirectedEdge ^de0 = safe_cast<DirectedEdge^>(edges[0]);
			if (size == 1)
			{
				return de0;
			}
			DirectedEdge ^deLast = safe_cast<DirectedEdge^>(edges[size - 1]);

			int quad0 = de0->Quadrant;
			int quad1 = deLast->Quadrant;
			if (QuadrantOp::IsNorthern(quad0) && QuadrantOp::IsNorthern(quad1))
			{
				return de0;
			}
			if (!QuadrantOp::IsNorthern(quad0) && !QuadrantOp::IsNorthern(quad1))
			{
				return deLast;
			}
			// edges are in different hemispheres - make sure we return one that is non-horizontal                        
			if (de0->Dy != 0)
			{
				return de0;
			}
			if (deLast->Dy != 0)
			{
				return deLast;
			}
			Assert::ShouldNeverReachHere("found two horizontal edges incident on node");
			return nullptr;
		}

		void DirectedEdgeStar::ComputeLabelling(array<GeometryGraph^> ^geom)
		{
			EdgeEndStar::ComputeLabelling(geom);

			// determine the overall labelling for this DirectedEdgeStar
			// (i.e. for the node it is based at)
			_label = gcnew Label(Locations::Null);
			IEnumerator ^it = GetEnumerator();
			while (it->MoveNext())
			{
				EdgeEnd ^ee = safe_cast<EdgeEnd^>(it->Current);
				Edge ^e = ee->Edge;
				TopoGraphicxGIS::GeometriesGraph::Label ^eLabel = e->Label;
				for (int i = 0; i < 2; i++)
				{
					Locations ^eLoc = eLabel->GetLocation(i);
					if (eLoc == Locations::Interior || eLoc == Locations::Boundary)
					{
						_label->SetLocation(i, Locations::Interior);
					}
				}
			}
		}

		void DirectedEdgeStar::MergeSymLabels()
		{
			for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
				TopoGraphicxGIS::GeometriesGraph::Label ^label = de->Label;
				label->Merge(de->Sym->Label);
			}
		}

		void DirectedEdgeStar::UpdateLabelling(TopoGraphicxGIS::GeometriesGraph::Label ^nodeLabel)
		{
			for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
				TopoGraphicxGIS::GeometriesGraph::Label ^label = de->Label;
				label->SetAllLocationsIfNull(0, nodeLabel->GetLocation(0));
				label->SetAllLocationsIfNull(1, nodeLabel->GetLocation(1));
			}
		}

		void DirectedEdgeStar::GetResultAreaEdges()
		{
			if (_resultAreaEdgeList != nullptr)
			{
				return;
			}
			_resultAreaEdgeList = gcnew ArrayList();
			for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
				if (de->IsInResult || de->Sym->IsInResult)
				{
					_resultAreaEdgeList->Add(de);
				}
			}
			return;
		}

		void DirectedEdgeStar::LinkResultDirectedEdges()
		{
			// make sure edges are copied to resultAreaEdges list
			GetResultAreaEdges();
			// find first area edge (if any) to start linking at
			DirectedEdge ^firstOut = nullptr;
			DirectedEdge ^incoming = nullptr;
			int state = ScanningForIncoming;
			// link edges in CCW order
			for (int i = 0; i < _resultAreaEdgeList->Count; i++)
			{
				DirectedEdge ^nextOut = safe_cast<DirectedEdge^>(_resultAreaEdgeList[i]);
				DirectedEdge ^nextIn = nextOut->Sym;

				// skip de's that we're not interested in
				if (!nextOut->Label->IsArea())
				{
					continue;
				}

				// record first outgoing edge, in order to link the last incoming edge
				if (firstOut == nullptr && nextOut->IsInResult)
				{
					firstOut = nextOut;
				}

				switch (state)
				{
					case ScanningForIncoming:
						if (!nextIn->IsInResult)
						{
							continue;
						}
						incoming = nextIn;
						state = LinkingToOutgoing;
						break;
					case LinkingToOutgoing:
						if (!nextOut->IsInResult)
						{
							continue;
						}
						if (incoming != nullptr)
						{
							incoming->Next = nextOut;
						}
						state = ScanningForIncoming;
						break;
					default:
						break;
				}
			}
			if (state == LinkingToOutgoing)
			{
				if (firstOut == nullptr)
				{
					throw gcnew TopologyException("no outgoing dirEdge found", Coordinate);
				}
				Assert::IsTrue(firstOut->IsInResult, "unable to link last incoming dirEdge");
				if (incoming != nullptr)
				{
					incoming->Next = firstOut;
				}
			}
		}

		void DirectedEdgeStar::LinkMinimalDirectedEdges(EdgeRing ^er)
		{
			// find first area edge (if any) to start linking at
			DirectedEdge ^firstOut = nullptr;
			DirectedEdge ^incoming = nullptr;
			int state = ScanningForIncoming;
			// link edges in CW order
			for (int i = _resultAreaEdgeList->Count - 1; i >= 0; i--)
			{
				DirectedEdge ^nextOut = safe_cast<DirectedEdge^>(_resultAreaEdgeList[i]);
				DirectedEdge ^nextIn = nextOut->Sym;

				// record first outgoing edge, in order to link the last incoming edge
				if (firstOut == nullptr && nextOut->EdgeRing == er)
				{
					firstOut = nextOut;
				}

				switch (state)
				{
					case ScanningForIncoming:
						if (nextIn->EdgeRing != er)
						{
							continue;
						}
						incoming = nextIn;
						state = LinkingToOutgoing;
						break;
					case LinkingToOutgoing:
						if (nextOut->EdgeRing != er)
						{
							continue;
						}
						if (incoming != nullptr)
						{
							incoming->NextMin = nextOut;
						}
						state = ScanningForIncoming;
						break;
					default:
						break;
				}
			}
			if (state == LinkingToOutgoing)
			{
				Assert::IsTrue(firstOut != nullptr, "found null for first outgoing dirEdge");
				if (firstOut != nullptr)
				{
					Assert::IsTrue(firstOut->EdgeRing == er, "unable to link last incoming dirEdge");
					if (incoming != nullptr)
					{
						incoming->NextMin = firstOut;
					}
				}
			}
		}

		void DirectedEdgeStar::LinkAllDirectedEdges()
		{
			InitializeEdges();
			// find first area edge (if any) to start linking at
			DirectedEdge ^prevOut = nullptr;
			DirectedEdge ^firstIn = nullptr;
			// link edges in CW order
			for (int i = EdgeList->Count - 1; i >= 0; i--)
			{
				DirectedEdge ^nextOut = safe_cast<DirectedEdge^>(EdgeList[i]);
				DirectedEdge ^nextIn = nextOut->Sym;
				if (firstIn == nullptr)
				{
					firstIn = nextIn;
				}
				if (prevOut != nullptr)
				{
					nextIn->Next = prevOut;
				}
				// record outgoing edge, in order to link the last incoming edge
				prevOut = nextOut;
			}
			if (firstIn != nullptr)
			{
				firstIn->Next = prevOut;
			}
		}

		void DirectedEdgeStar::FindCoveredLineEdges()
		{
			// Since edges are stored in CCW order around the node,
			// as we move around the ring we move from the right to the left side of the edge

			/*
			* Find first DirectedEdge of result area (if any).
			* The interior of the result is on the RHS of the edge,
			* so the start location will be:
			* - Interior if the edge is outgoing
			* - Exterior if the edge is incoming
			*/
			Locations ^startLoc = Locations::Null;
			for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				DirectedEdge ^nextOut = safe_cast<DirectedEdge^>(it->Current);
				DirectedEdge ^nextIn = nextOut->Sym;
				if (!nextOut->IsLineEdge)
				{
					if (nextOut->IsInResult)
					{
						startLoc = Locations::Interior;
						break;
					}
					if (nextIn->IsInResult)
					{
						startLoc = Locations::Exterior;
						break;
					}
				}
			}
			// no A edges found, so can't determine if Curve edges are covered or not
			if (startLoc == Locations::Null)
			{
				return;
			}

			/*
			* move around ring, keeping track of the current location
			* (Interior or Exterior) for the result area.
			* If Curve edges are found, mark them as covered if they are in the interior
			*/
			Locations ^currLoc = startLoc;
			for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				DirectedEdge ^nextOut = safe_cast<DirectedEdge^>(it->Current);
				DirectedEdge ^nextIn = nextOut->Sym;
				if (nextOut->IsLineEdge)
				{
					nextOut->Edge->IsCovered = (currLoc == Locations::Interior);
				}
				else
				{
					// edge is an Area edge
					if (nextOut->IsInResult)
					{
						currLoc = Locations::Exterior;
					}
					if (nextIn->IsInResult)
					{
						currLoc = Locations::Interior;
					}
				}
			}
		}

		void DirectedEdgeStar::ComputeDepths(DirectedEdge ^de)
		{
			int edgeIndex = FindIndex(de);
			int startDepth = de->GetDepth(Positions::Left);
			int targetLastDepth = de->GetDepth(Positions::Right);
			// compute the depths from this edge up to the end of the edge array
			int nextDepth = ComputeDepths(edgeIndex + 1, EdgeList->Count, startDepth);
			// compute the depths for the initial part of the array
			int lastDepth = ComputeDepths(0, edgeIndex, nextDepth);
			if (lastDepth != targetLastDepth)
			{
				throw gcnew TopologyException("depth mismatch at " + de->Coordinate);
			}
		}

		int DirectedEdgeStar::ComputeDepths(int startIndex, int endIndex, int startDepth)
		{
			int currDepth = startDepth;
			for (int i = startIndex; i < endIndex ; i++)
			{
				DirectedEdge ^nextDe = safe_cast<DirectedEdge^>(EdgeList[i]);
				nextDe->SetEdgeDepths(Positions::Right, currDepth);
				currDepth = nextDe->GetDepth(Positions::Left);
			}
			return currDepth;
		}

		void DirectedEdgeStar::Write(StreamWriter ^outstream)
		{
			for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
				outstream->Write("out ");
				de->Write(outstream);
				outstream->WriteLine();
				outstream->Write("in ");
				de->Sym->Write(outstream);
				outstream->WriteLine();
			}
		}
	}
}
