#pragma once

using namespace System;

#include "PlanarGraph.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class Edge; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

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
		/// <summary>
		/// A GeometryGraph is a graph that models a given Geometry.
		/// </summary>
		public ref class GeometryGraph : PlanarGraph
		{
			/// <summary> 
			/// This method implements the Boundary Determination Rule
			/// for determining whether
			/// a component (node or edge) that appears multiple times in elements
			/// of a MultiGeometry is in the boundary or the interior of the Geometry.
			/// The SFS uses the "Mod-2 Rule", which this function implements.
			/// An alternative (and possibly more intuitive) rule would be
			/// the "At Most One Rule":
			/// isInBoundary = (componentCount == 1)
			/// </summary>
		public:
			static bool IsInBoundary(int boundaryCount);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="boundaryCount"></param>
			/// <returns></returns>
			static Locations ^DetermineBoundary(int boundaryCount);

		private:
			initonly IGeometry ^_parentGeom;

			/// <summary>
			/// The lineEdgeMap is a map of the linestring components of the
			/// parentGeometry to the edges which are derived from them.
			/// This is used to efficiently perform findEdge queries
			/// </summary>
			initonly IDictionary ^_lineEdgeMap = gcnew Hashtable();

			/// <summary>
			/// If this flag is true, the Boundary Determination Rule will used when deciding
			/// whether nodes are in the boundary or not
			/// </summary>
			bool _useBoundaryDeterminationRule = false;

			initonly int _argIndex; // the index of this point as an argument to a spatial function (used for labelling)
			ICollection ^_boundaryNodes;
			bool _hasTooFewPoints = false;
			Coordinate ^_invalidPoint;

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			static EdgeSetIntersector ^CreateEdgeSetIntersector();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="argIndex"></param>
			/// <param name="parentGeom"></param>
		public:
			GeometryGraph(int argIndex, IGeometry ^parentGeom);

			/// <summary>
			/// 
			/// </summary>
			property bool HasTooFewPoints
			{
				virtual bool get();
			}

			/// <summary>
			/// 
			/// </summary>
			property Coordinate ^InvalidPoint
			{
				virtual Coordinate ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			property IGeometry ^Geometry
			{
				virtual IGeometry ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			property ICollection ^BoundaryNodes
			{
				virtual ICollection ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual array<Coordinate^> ^GetBoundaryPoints();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="line"></param>
			/// <returns></returns>
			virtual Edge ^FindEdge(ILineString ^line);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="edgelist"></param>
			virtual void ComputeSplitEdges(IList ^edgelist);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="g"></param>
		private:
			void Add(IGeometry ^g);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="gc"></param>
			void AddCollection(IGeometry ^gc);

			/// <summary> 
			/// The left and right topological location arguments assume that the ring is oriented CW.
			/// If the ring is in the opposite orientation,
			/// the left and right locations must be interchanged.
			/// </summary>
			/// <param name="lr"></param>
			/// <param name="cwLeft"></param>
			/// <param name="cwRight"></param>
			void AddPolygonRing(IBasicGeometry ^lr, Locations ^cwLeft, Locations ^cwRight);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="p"></param>
			void AddPolygon(Polygon ^p);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="line"></param>
			void AddLineString(IBasicGeometry ^line);

			/// <summary> 
			/// Add an Edge computed externally.  The label on the Edge is assumed
			/// to be correct.
			/// </summary>
			/// <param name="e"></param>
		public:
			virtual void AddEdge(Edge ^e);

			/// <summary>
			/// Add a point computed externally.  The point is assumed to be a
			/// Point Geometry part, which has a location of INTERIOR.
			/// </summary>
			/// <param name="pt"></param>
			virtual void AddPoint(Coordinate ^pt);

			/// <summary>
			/// Compute self-nodes, taking advantage of the Geometry type to
			/// minimize the number of intersection tests.  (E.g. rings are
			/// not tested for self-intersection, since they are assumed to be valid).
			/// </summary>
			/// <param name="li">The <c>LineIntersector</c> to use.</param>
			/// <param name="computeRingSelfNodes">If <c>false</c>, intersection checks are optimized to not test rings for self-intersection.</param>
			/// <returns>The SegmentIntersector used, containing information about the intersections found.</returns>
			virtual SegmentIntersector ^ComputeSelfNodes(LineIntersector ^li, bool computeRingSelfNodes);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="g"></param>
			/// <param name="li"></param>
			/// <param name="includeProper"></param>
			/// <returns></returns>
			virtual SegmentIntersector ^ComputeEdgeIntersections(GeometryGraph ^g, LineIntersector ^li, bool includeProper);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="argIndex"></param>
			/// <param name="coord"></param>
			/// <param name="onLocation"></param>
		private:
			void InsertPoint(int argIndex, Coordinate ^coord, Locations ^onLocation);

			/// <summary> 
			/// Adds points using the mod-2 rule of SFS.  This is used to add the boundary
			/// points of dim-1 geometries (Curves/MultiCurves).  According to the SFS,
			/// an endpoint of a Curve is on the boundary
			/// if it is in the boundaries of an odd number of Geometries.
			/// </summary>
			/// <param name="argIndex"></param>
			/// <param name="coord"></param>
			void InsertBoundaryPoint(int argIndex, Coordinate ^coord);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="argIndex"></param>
			void AddSelfIntersectionNodes(int argIndex);

			/// <summary>
			/// Add a node for a self-intersection.
			/// If the node is a potential boundary node (e.g. came from an edge which
			/// is a boundary) then insert it as a potential boundary node.
			/// Otherwise, just add it as a regular node.
			/// </summary>
			/// <param name="argIndex"></param>
			/// <param name="coord"></param>
			/// <param name="loc"></param>
			void AddSelfIntersectionNode(int argIndex, Coordinate ^coord, Locations ^loc);
		};
	}
}
