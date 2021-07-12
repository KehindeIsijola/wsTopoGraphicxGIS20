#pragma once

#include "../GeometryGraphOperation.h"

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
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
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Text;

using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::GeometriesGraph::Index;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Operation;
using namespace MapWindow::Analysis::Topology::Utilities;

using namespace MapWindow::Geometries;


namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Overlay
				{
					/// <summary>
					/// The spatial functions supported by this class.
					/// These operations implement various bool combinations of the resultants of the overlay.
					/// </summary>
					public enum class SpatialFunctions
					{
						/// <summary>
						/// 
						/// </summary>
						Intersection = 1,

						/// <summary>
						/// 
						/// </summary>
						Union = 2,

						/// <summary>
						/// 
						/// </summary>
						Difference = 3,

						/// <summary>
						/// 
						/// </summary>
						SymDifference = 4,
					};

					/// <summary>
					/// Computes the overlay of two <c>Geometry</c>s.  The overlay
					/// can be used to determine any bool combination of the geometries.
					/// </summary>
					public ref class OverlayOp : GeometryGraphOperation
					{
						/// <summary>
						/// 
						/// </summary>
						/// <param name="geom0"></param>
						/// <param name="geom1"></param>
						/// <param name="opCode"></param>
						/// <returns></returns>
					public:
						static IGeometry ^Overlay(IGeometry ^geom0, IGeometry ^geom1, SpatialFunctions opCode);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="label"></param>
						/// <param name="opCode"></param>
						/// <returns></returns>
						static bool IsResultOfOp(Label ^label, SpatialFunctions opCode);

						/// <summary>
						/// This method will handle arguments of Location.NULL correctly.
						/// </summary>
						/// <returns><c>true</c> if the locations correspond to the opCode.</returns>
						static bool IsResultOfOp(Locations ^loc0, Locations ^loc1, SpatialFunctions opCode);

					private:
						initonly PointLocator ^ptLocator = gcnew PointLocator();
						IGeometryFactory ^geomFact;
						IGeometry ^resultGeom;

						PlanarGraph ^graph;
						EdgeList ^edgeList = gcnew EdgeList();

						IList ^resultPolyList = gcnew ArrayList();
						IList ^resultLineList = gcnew ArrayList();
						IList ^resultPointList = gcnew ArrayList();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="g0"></param>
						/// <param name="g1"></param>
					public:
						OverlayOp(IGeometry ^g0, IGeometry ^g1);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="funcCode"></param>
						/// <returns></returns>
						IGeometry ^GetResultGeometry(SpatialFunctions funcCode);

						/// <summary>
						/// 
						/// </summary>
						property PlanarGraph ^Graph
						{
							virtual PlanarGraph ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="opCode"></param>
					private:
						void ComputeOverlay(SpatialFunctions opCode);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="edges"></param>
						void InsertUniqueEdges(IList ^edges);

						/// <summary>
						/// Insert an edge from one of the noded input graphs.
						/// Checks edges that are inserted to see if an
						/// identical edge already exists.
						/// If so, the edge is not inserted, but its label is merged
						/// with the existing edge.
						/// </summary>
						/// <param name="e"></param>
					protected:
						virtual void InsertUniqueEdge(Edge ^e);

						/// <summary>
						/// Update the labels for edges according to their depths.
						/// For each edge, the depths are first normalized.
						/// Then, if the depths for the edge are equal,
						/// this edge must have collapsed into a line edge.
						/// If the depths are not equal, update the label
						/// with the locations corresponding to the depths
						/// (i.e. a depth of 0 corresponds to a Location of Exterior,
						/// a depth of 1 corresponds to Interior)
						/// </summary>
					private:
						void ComputeLabelsFromDepths();

						/// <summary>
						/// If edges which have undergone dimensional collapse are found,
						/// replace them with a new edge which is a L edge
						/// </summary>
						void ReplaceCollapsedEdges();

						/// <summary>
						/// Copy all nodes from an arg point into this graph.
						/// The node label in the arg point overrides any previously computed
						/// label for that argIndex.
						/// (E.g. a node may be an intersection node with
						/// a previously computed label of Boundary,
						/// but in the original arg Geometry it is actually
						/// in the interior due to the Boundary Determination Rule)
						/// </summary>
						/// <param name="argIndex"></param>
						void CopyPoints(int argIndex);

						/// <summary> 
						/// Compute initial labelling for all DirectedEdges at each node.
						/// In this step, DirectedEdges will acquire a complete labelling
						/// (i.e. one with labels for both Geometries)
						/// only if they
						/// are incident on a node which has edges for both Geometries
						/// </summary>
						void ComputeLabelling();

						/// <summary> 
						/// For nodes which have edges from only one Geometry incident on them,
						/// the previous step will have left their dirEdges with no labelling for the other
						/// Geometry.  However, the sym dirEdge may have a labelling for the other
						/// Geometry, so merge the two labels.
						/// </summary>
						void MergeSymLabels();

						/// <summary>
						/// 
						/// </summary>
						void UpdateNodeLabelling();

						/// <summary>
						/// Incomplete nodes are nodes whose labels are incomplete.
						/// (e.g. the location for one Geometry is null).
						/// These are either isolated nodes,
						/// or nodes which have edges from only a single Geometry incident on them.
						/// Isolated nodes are found because nodes in one graph which don't intersect
						/// nodes in the other are not completely labelled by the initial process
						/// of adding nodes to the nodeList.
						/// To complete the labelling we need to check for nodes that lie in the
						/// interior of edges, and in the interior of areas.
						/// When each node labelling is completed, the labelling of the incident
						/// edges is updated, to complete their labelling as well.
						/// </summary>
						void LabelIncompleteNodes();

						/// <summary>
						/// Label an isolated node with its relationship to the target point.
						/// </summary>
						void LabelIncompleteNode(Node ^n, int targetIndex);

						/// <summary>
						/// Find all edges whose label indicates that they are in the result area(s),
						/// according to the operation being performed.  Since we want polygon shells to be
						/// oriented CW, choose dirEdges with the interior of the result on the RHS.
						/// Mark them as being in the result.
						/// Interior Area edges are the result of dimensional collapses.
						/// They do not form part of the result area boundary.
						/// </summary>
						void FindResultAreaEdges(SpatialFunctions opCode);

						/// <summary>
						/// If both a dirEdge and its sym are marked as being in the result, cancel
						/// them out.
						/// </summary>
						void CancelDuplicateResultEdges();

						/// <summary>
						/// This method is used to decide if a point node should be included in the result or not.
						/// </summary>
						/// <returns><c>true</c> if the coord point is covered by a result Line or Area point.</returns>
					public:
						virtual bool IsCoveredByLA(Coordinate ^coord);
						/// <summary>
						/// This method is used to decide if an L edge should be included in the result or not.
						/// </summary>
						/// <returns><c>true</c> if the coord point is covered by a result Area point.</returns>
						virtual bool IsCoveredByA(Coordinate ^coord);

						/// <returns>
						/// <c>true</c> if the coord is located in the interior or boundary of
						/// a point in the list.
						/// </returns>
					private:
						bool IsCovered(Coordinate ^coord, IList ^geomList);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="resultPointList"></param>
						/// <param name="resultLineList"></param>
						/// <param name="resultPolyList"></param>
						/// <returns></returns>
						IGeometry ^ComputeGeometry(IList ^resultPointList, IList ^resultLineList, IList ^resultPolyList);
					};
				}
			}
		}
	}
}
