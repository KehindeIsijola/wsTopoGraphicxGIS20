using namespace System;

#include "GeometryGraph.h"
#include "Node.h"
#include "Edge.h"
#include "Label.h"
#include "Position.h"
#include "EdgeIntersection.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::GeometriesGraph::Index;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		bool GeometryGraph::IsInBoundary(int boundaryCount)
		{
			// the "Mod-2 Rule"
			return boundaryCount % 2 == 1;
		}

		Locations ^GeometryGraph::DetermineBoundary(int boundaryCount)
		{
			return IsInBoundary(boundaryCount) ? Locations::Boundary : Locations::Interior;
		}

		EdgeSetIntersector ^GeometryGraph::CreateEdgeSetIntersector()
		{

			// various options for computing intersections, from slowest to fastest      
			return gcnew SimpleMCSweepLineIntersector();
		}

		GeometryGraph::GeometryGraph(int argIndex, IGeometry ^parentGeom)
		{
			_argIndex = argIndex;
			_parentGeom = parentGeom;
			if (parentGeom != nullptr)
			{
				Add(parentGeom);
			}

		}

		bool GeometryGraph::HasTooFewPoints::get()
		{
			return _hasTooFewPoints;
		}

		Coordinate ^GeometryGraph::InvalidPoint::get()
		{
			return _invalidPoint;
		}

		IGeometry ^GeometryGraph::Geometry::get()
		{
			return _parentGeom;
		}

		ICollection ^GeometryGraph::BoundaryNodes::get()
		{
			if (_boundaryNodes == nullptr)
			{
				_boundaryNodes = Nodes->GetBoundaryNodes(_argIndex);
			}
			return _boundaryNodes;
		}

		array<Coordinate^> ^GeometryGraph::GetBoundaryPoints()
		{
			ICollection ^coll = BoundaryNodes;
			array<Coordinate^> ^pts = gcnew array<Coordinate^>(coll->Count);
			int i = 0;
			for (IEnumerator ^it = coll->GetEnumerator(); it->MoveNext();)
			{
				Node ^node = safe_cast<Node^>(it->Current);
				pts[i++] = safe_cast<Coordinate^>(node->Coordinate->Clone());
			}
			return pts;
		}

		Edge ^GeometryGraph::FindEdge(ILineString ^line)
		{
			return safe_cast<Edge^>(_lineEdgeMap[line]);
		}

		void GeometryGraph::ComputeSplitEdges(IList ^edgelist)
		{
			for (IEnumerator ^i = Edges->GetEnumerator(); i->MoveNext();)
			{
				Edge ^e = safe_cast<Edge^>(i->Current);
				e->EdgeIntersectionList->AddSplitEdges(edgelist);
			}
		}

		void GeometryGraph::Add(IGeometry ^g)
		{
			if (g->IsEmpty)
			{
				return;
			}

			// check if this Geometry should obey the Boundary Determination Rule
			// all collections except MultiPolygons obey the rule
			if (dynamic_cast<GeometryCollection^>(g) != nullptr && !(dynamic_cast<MultiPolygon^>(g) != nullptr))
			{
				_useBoundaryDeterminationRule = true;
			}

			if (dynamic_cast<Polygon^>(g) != nullptr)
			{
				AddPolygon(safe_cast<Polygon^>(g));
			}
			// LineString also handles LinearRings
			else if (dynamic_cast<LineString^>(g) != nullptr)
			{
				AddLineString(g);
			}
			else if (dynamic_cast<Point^>(g) != nullptr)
			{
				AddPoint(g->Coordinate);
			}
			else
			{
				AddCollection(g);
			}
		}

		void GeometryGraph::AddCollection(IGeometry ^gc)
		{
			for (int i = 0; i < gc->NumGeometries; i++)
			{
				IGeometry ^g = gc->GetGeometryN(i);
				Add(g);
			}
		}

		void GeometryGraph::AddPolygonRing(IBasicGeometry ^lr, Locations ^cwLeft, Locations ^cwRight)
		{
			IList<Coordinate^> ^coord = CoordinateArrays::RemoveRepeatedPoints(lr->Coordinates);
			if (coord->Count < 4)
			{
				_hasTooFewPoints = true;
				_invalidPoint = coord[0];
				return;
			}
			Locations ^left = cwLeft;
			Locations ^right = cwRight;
			if (CGAlgorithms::IsCounterClockwise(coord))
			{
				left = cwRight;
				right = cwLeft;
			}
			Edge ^e = gcnew Edge(coord, gcnew Label(_argIndex, Locations::Boundary, left, right));
			_lineEdgeMap->Add(lr, e);
			InsertEdge(e);
			// insert the endpoint as a node, to mark that it is on the boundary
			InsertPoint(_argIndex, coord[0], Locations::Boundary);
		}

		void GeometryGraph::AddPolygon(Polygon ^p)
		{
			AddPolygonRing(p->ExteriorRing, Locations::Exterior, Locations::Interior);

			for (int i = 0; i < p->NumHoles; i++)
			{
				// Holes are topologically labelled opposite to the shell, since
				// the interior of the polygon lies on their opposite side
				// (on the left, if the hole is oriented CW)
				AddPolygonRing(p->GetInteriorRingN(i), Locations::Interior, Locations::Exterior);
			}
		}

		void GeometryGraph::AddLineString(IBasicGeometry ^line)
		{
			IList<Coordinate^> ^coord = CoordinateArrays::RemoveRepeatedPoints(line->Coordinates);

			if (coord->Count < 2)
			{
				_hasTooFewPoints = true;
				_invalidPoint = coord[0];
				return;
			}

			// add the edge for the LineString
			// line edges do not have locations for their left and right sides
			Edge ^e = gcnew Edge(coord, gcnew Label(_argIndex, Locations::Interior));
			_lineEdgeMap->Add(line, e);
			InsertEdge(e);

			/*
			* Add the boundary points of the LineString, if any.
			* Even if the LineString is closed, add both points as if they were endpoints.
			* This allows for the case that the node already exists and is a boundary point.
			*/
			Assert::IsTrue(coord->Count >= 2, "found LineString with single point");
			InsertBoundaryPoint(_argIndex, coord[0]);
			InsertBoundaryPoint(_argIndex, coord[coord->Count - 1]);

		}

		void GeometryGraph::AddEdge(Edge ^e)
		{
			InsertEdge(e);
			IList<Coordinate^> ^coord = e->Coordinates;
			// insert the endpoint as a node, to mark that it is on the boundary
			InsertPoint(_argIndex, coord[0], Locations::Boundary);
			InsertPoint(_argIndex, coord[coord->Count - 1], Locations::Boundary);
		}

		void GeometryGraph::AddPoint(Coordinate ^pt)
		{
			InsertPoint(_argIndex, pt, Locations::Interior);
		}

		SegmentIntersector ^GeometryGraph::ComputeSelfNodes(LineIntersector ^li, bool computeRingSelfNodes)
		{
			SegmentIntersector ^si = gcnew SegmentIntersector(li, true, false);
			EdgeSetIntersector ^esi = CreateEdgeSetIntersector();
			// optimized test for Polygons and Rings
			if (!computeRingSelfNodes && (dynamic_cast<ILinearRing^>(_parentGeom) != nullptr || dynamic_cast<IPolygon^>(_parentGeom) != nullptr || dynamic_cast<IMultiPolygon^>(_parentGeom) != nullptr))
			{
				esi->ComputeIntersections(Edges, si, false);
			}
			else
			{
				esi->ComputeIntersections(Edges, si, true);
			}
			AddSelfIntersectionNodes(_argIndex);
			return si;
		}

		SegmentIntersector ^GeometryGraph::ComputeEdgeIntersections(GeometryGraph ^g, LineIntersector ^li, bool includeProper)
		{
			SegmentIntersector ^si = gcnew SegmentIntersector(li, includeProper, true);
			si->SetBoundaryNodes(BoundaryNodes, g->BoundaryNodes);
			EdgeSetIntersector ^esi = CreateEdgeSetIntersector();
			esi->ComputeIntersections(Edges, g->Edges, si);
			return si;
		}

		void GeometryGraph::InsertPoint(int argIndex, Coordinate ^coord, Locations ^onLocation)
		{
			Node ^n = Nodes->AddNode(coord);
			Label ^lbl = n->Label;
			if (lbl == nullptr)
			{
				 n->Label = gcnew Label(argIndex, onLocation);
			}
			else
			{
				lbl->SetLocation(argIndex, onLocation);
			}
		}

		void GeometryGraph::InsertBoundaryPoint(int argIndex, Coordinate ^coord)
		{
			Node ^n = Nodes->AddNode(coord);
			Label ^lbl = n->Label;
			// the new point to insert is on a boundary
			int boundaryCount = 1;
			// determine the current location for the point (if any)
			Locations ^loc = Locations::Null;
			if (lbl != nullptr)
			{
				loc = lbl->GetLocation(argIndex, Positions::On);
			}
			if (loc == Locations::Boundary)
			{
				boundaryCount++;
			}

			// determine the boundary status of the point according to the Boundary Determination Rule
			Locations ^newLoc = DetermineBoundary(boundaryCount);
			if (lbl != nullptr)
			{
				lbl->SetLocation(argIndex, newLoc);
			}
		}

		void GeometryGraph::AddSelfIntersectionNodes(int argIndex)
		{
			for (IEnumerator ^i = Edges->GetEnumerator(); i->MoveNext();)
			{
				Edge ^e = safe_cast<Edge^>(i->Current);
				Locations ^eLoc = e->Label->GetLocation(argIndex);
				for (IEnumerator ^eiIt = e->EdgeIntersectionList->GetEnumerator(); eiIt->MoveNext();)
				{
					EdgeIntersection ^ei = safe_cast<EdgeIntersection^>(eiIt->Current);
					AddSelfIntersectionNode(argIndex, ei->Coordinate, eLoc);
				}
			}
		}

		void GeometryGraph::AddSelfIntersectionNode(int argIndex, Coordinate ^coord, Locations ^loc)
		{
			// if this node is already a boundary node, don't change it
			if (IsBoundaryNode(argIndex, coord))
			{
				return;
			}
			if (loc == Locations::Boundary && _useBoundaryDeterminationRule)
			{
				 InsertBoundaryPoint(argIndex, coord);
			}
			else
			{
				InsertPoint(argIndex, coord, loc);
			}
		}
	}
}
