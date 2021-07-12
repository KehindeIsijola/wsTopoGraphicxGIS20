
#include "EdgeEndStar.h"

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		Collections::IDictionary ^EdgeEndStar::EdgeMap::get()
		{
			return _edgeMap;
		}

		Collections::IList ^EdgeEndStar::EdgeList::get()
		{
			return _edgeList;
		}

		void EdgeEndStar::InsertEdgeEnd(EdgeEnd ^e, Object ^obj)
		{
			// Diego Guidi says: i have inserted this line because if i try to add an object already present
			// in the list, a System.ArgumentException was thrown.
			if (_edgeMap->Contains(e))
			{
				return;
			}
			_edgeMap->Add(e, obj);
			_edgeList = nullptr; // edge list has changed - clear the cache
		}

		Coordinate ^EdgeEndStar::Coordinate::get()
		{
			Collections::IEnumerator ^it = GetEnumerator();
			if (!it->MoveNext())
			{
				return Coordinate->Empty;
			}
			EdgeEnd ^e = safe_cast<EdgeEnd^>(it->Current);
			return e->Coordinate;
		}

		int EdgeEndStar::Degree::get()
		{
			return _edgeMap->Count;
		}

		Collections::IEnumerator ^EdgeEndStar::GetEnumerator()
		{
			return Edges->GetEnumerator();
		}

		Collections::IList ^EdgeEndStar::Edges::get()
		{
			InitializeEdges();
			return _edgeList;
		}

		void EdgeEndStar::InitializeEdges()
		{
			if (_edgeList == nullptr)
			{
				_edgeList = gcnew ArrayList(_edgeMap->Values);
			}
		}

		EdgeEnd ^EdgeEndStar::GetNextCw(EdgeEnd ^ee)
		{
			InitializeEdges();
			int i = _edgeList->IndexOf(ee);
			int iNextCw = i - 1;
			if (i == 0)
			{
				iNextCw = _edgeList->Count - 1;
			}
			return safe_cast<EdgeEnd^>(_edgeList[iNextCw]);
		}

		void EdgeEndStar::ComputeLabelling(array<GeometryGraph^> ^geom)
		{
			ComputeEdgeEndLabels();
			// Propagate side labels  around the edges in the star
			// for each parent Geometry        
			PropagateSideLabels(0);
			PropagateSideLabels(1);

			/*
			* If there are edges that still have null labels for a point
			* this must be because there are no area edges for that point incident on this node.
			* In this case, to label the edge for that point we must test whether the
			* edge is in the interior of the point.
			* To do this it suffices to determine whether the node for the edge is in the interior of an area.
			* If so, the edge has location Interior for the point.
			* In all other cases (e.g. the node is on a line, on a point, or not on the point at all) the edge
			* has the location Exterior for the point.
			* 
			* Notice that the edge cannot be on the Boundary of the point, since then
			* there would have been a parallel edge from the Geometry at this node also labelled Boundary
			* and this edge would have been labelled in the previous step.
			* 
			* This code causes a problem when dimensional collapses are present, since it may try and
			* determine the location of a node where a dimensional collapse has occurred.
			* The point should be considered to be on the Exterior
			* of the polygon, but locate() will return Interior, since it is passed
			* the original Geometry, not the collapsed version.
			*
			* If there are incident edges which are Line edges labelled Boundary,
			* then they must be edges resulting from dimensional collapses.
			* In this case the other edges can be labelled Exterior for this Geometry.
			*
			* MD 8/11/01 - NOT True!  The collapsed edges may in fact be in the interior of the Geometry,
			* which means the other edges should be labelled Interior for this Geometry.
			* Not sure how solve this...  Possibly labelling needs to be split into several phases:
			* area label propagation, symLabel merging, then finally null label resolution.
			*/
			array<bool> ^hasDimensionalCollapseEdge = {false, false};
			for (Collections::IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				EdgeEnd ^e = safe_cast<EdgeEnd^>(it->Current);
				Label ^label = e->Label;
				for (int geomi = 0; geomi < 2; geomi++)
				{
					if (label->IsLine(geomi) && (Locations)label->GetLocation(geomi) == Locations::Boundary)
					{
						hasDimensionalCollapseEdge[geomi] = true;
					}
				}
			}
			for (Collections::IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				EdgeEnd ^e = safe_cast<EdgeEnd^>(it->Current);
				Label ^label = e->Label;
				for (int geomi = 0; geomi < 2; geomi++)
				{
					if (label->IsAnyNull(geomi))
					{
						Locations ^loc;
						if (hasDimensionalCollapseEdge[geomi])
						{
							loc = Locations::Exterior;
						}
						else
						{
							Coordinate ^p = e->Coordinate;
							loc = GetLocation(geomi, p, geom);
						}
						label->SetAllLocationsIfNull(geomi, loc);
					}
				}
			}
		}

		void EdgeEndStar::ComputeEdgeEndLabels()
		{
			// Compute edge label for each EdgeEnd
			for (Collections::IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				EdgeEnd ^ee = safe_cast<EdgeEnd^>(it->Current);
				ee->ComputeLabel();
			}
		}

		Locations ^EdgeEndStar::GetLocation(int geomIndex, Geometries::Coordinate ^p, array<GeometryGraph^> ^geom)
		{
			// compute location only on demand
			if ((Locations)_ptInAreaLocation[geomIndex] == Locations::Null)
			{
				_ptInAreaLocation[geomIndex] = SimplePointInAreaLocator::Locate(p, geom[geomIndex]->Geometry);
			}
			return _ptInAreaLocation[geomIndex];
		}

		bool EdgeEndStar::IsAreaLabelsConsistent::get()
		{
			ComputeEdgeEndLabels();
			return CheckAreaLabelsConsistent(0);
		}

		bool EdgeEndStar::CheckAreaLabelsConsistent(int geomIndex)
		{
			// Since edges are stored in CCW order around the node,
			// As we move around the ring we move from the right to the left side of the edge
			Collections::IList ^edges = Edges;
			// if no edges, trivially consistent
			if (edges->Count <= 0)
			{
				return true;
			}
			// initialize startLoc to location of last Curve side (if any)
			int lastEdgeIndex = edges->Count - 1;
			Label ^startLabel = (safe_cast<EdgeEnd^>(edges[lastEdgeIndex]))->Label;
			Locations ^startLoc = startLabel->GetLocation(geomIndex, Positions::Left);
			Assert::IsTrue((Locations)startLoc != Locations::Null, "Found unlabelled area edge");

			Locations ^currLoc = startLoc;
			for (Collections::IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				EdgeEnd ^e = safe_cast<EdgeEnd^>(it->Current);
				Label ^label = e->Label;
				// we assume that we are only checking a area
				Assert::IsTrue(label->IsArea(geomIndex), "Found non-area edge");
				Locations ^leftLoc = label->GetLocation(geomIndex, Positions::Left);
				Locations ^rightLoc = label->GetLocation(geomIndex, Positions::Right);
				// check that edge is really a boundary between inside and outside!
				if (leftLoc == rightLoc)
				{
					return false;
				}
				// check side location conflict                 
				if (rightLoc != currLoc)
				{
					return false;
				}
				currLoc = leftLoc;
			}
			return true;
		}

		void EdgeEndStar::PropagateSideLabels(int geomIndex)
		{
			// Since edges are stored in CCW order around the node,
			// As we move around the ring we move from the right to the left side of the edge
			Locations ^startLoc = Locations::Null;
			// initialize loc to location of last Curve side (if any)
			for (Collections::IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				EdgeEnd ^e = safe_cast<EdgeEnd^>(it->Current);
				Label ^label = e->Label;
				if (label->IsArea(geomIndex) && (Locations)label->GetLocation(geomIndex, Positions::Left) != Locations::Null)
				{
					startLoc = label->GetLocation(geomIndex, Positions::Left);
				}
			}
			// no labelled sides found, so no labels to propagate
			if ((Locations)startLoc == Locations::Null)
			{
				return;
			}

			Locations ^currLoc = startLoc;
			for (Collections::IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				EdgeEnd ^e = safe_cast<EdgeEnd^>(it->Current);
				Label ^label = e->Label;
				// set null On values to be in current location
				if ((Locations)label->GetLocation(geomIndex, Positions::On) == Locations::Null)
				{
					label->SetLocation(geomIndex, Positions::On, currLoc);
				}
				// set side labels (if any)
				// if (label.IsArea())    //ORIGINAL
				if (label->IsArea(geomIndex))
				{
					Locations ^leftLoc = label->GetLocation(geomIndex, Positions::Left);
					Locations ^rightLoc = label->GetLocation(geomIndex, Positions::Right);
					// if there is a right location, that is the next location to propagate
					if ((Locations)rightLoc != Locations::Null)
					{
						if (rightLoc != currLoc)
						{
							throw gcnew TopologyException("side location conflict", e->Coordinate);
						}
						if ((Locations)leftLoc == Locations::Null)
						{
							Assert::ShouldNeverReachHere("found single null side (at " + e->Coordinate + ")");
						}
						currLoc = leftLoc;
					}
					else
					{
						/* RHS is null - LHS must be null too.
						*  This must be an edge from the other point, which has no location
						*  labelling for this point.  This edge must lie wholly inside or outside
						*  the other point (which is determined by the current location).
						*  Assign both sides to be the current location.
						*/
						Assert::IsTrue((Locations)label->GetLocation(geomIndex, Positions::Left) == Locations::Null, "found single null side");
						label->SetLocation(geomIndex, Positions::Right, currLoc);
						label->SetLocation(geomIndex, Positions::Left, currLoc);
					}
				}
			}
		}

		int EdgeEndStar::FindIndex(EdgeEnd ^eSearch)
		{
			GetEnumerator(); // force edgelist to be computed
			for (int i = 0; i < _edgeList->Count; i++)
			{
				EdgeEnd ^e = safe_cast<EdgeEnd^>(_edgeList[i]);
				if (e == eSearch)
				{
					return i;
				}
			}
			return -1;
		}

		void EdgeEndStar::Write(StreamWriter ^outstream)
		{
			for (Collections::IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				EdgeEnd ^e = safe_cast<EdgeEnd^>(it->Current);
				e->Write(outstream);
			}
		}
	}
}
