#pragma once

#include "RelateNodeFactory.h"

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
				namespace Relate
				{
					/// <summary>
					/// Computes the topological relationship between two Geometries.
					/// RelateComputer does not need to build a complete graph structure to compute
					/// the IntersectionMatrix.  The relationship between the geometries can
					/// be computed by simply examining the labelling of edges incident on each node.
					/// RelateComputer does not currently support arbitrary GeometryCollections.
					/// This is because GeometryCollections can contain overlapping Polygons.
					/// In order to correct compute relate on overlapping Polygons, they
					/// would first need to be noded and merged (if not explicitly, at least
					/// implicitly).
					/// </summary>
					public ref class RelateComputer
					{
					private:
						LineIntersector ^li = gcnew RobustLineIntersector();
						PointLocator ^ptLocator = gcnew PointLocator();
						array<GeometryGraph^> ^arg; // the arg(s) of the operation
						NodeMap ^nodes = gcnew NodeMap(gcnew RelateNodeFactory());
						ArrayList ^isolatedEdges = gcnew ArrayList();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="arg"></param>
					public:
						RelateComputer(array<GeometryGraph^> ^arg);

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual IntersectionMatrix ^ComputeIM();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="ee"></param>
					private:
						void InsertEdgeEnds(IList ^ee);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="intersector"></param>
						/// <param name="im"></param>
						void ComputeProperIntersectionIM(SegmentIntersector ^intersector, IntersectionMatrix ^im);

						/// <summary>
						/// Copy all nodes from an arg point into this graph.
						/// The node label in the arg point overrides any previously computed
						/// label for that argIndex.
						/// (E.g. a node may be an intersection node with
						/// a computed label of Boundary,
						/// but in the original arg Geometry it is actually
						/// in the interior due to the Boundary Determination Rule)
						/// </summary>
						/// <param name="argIndex"></param>
						void CopyNodesAndLabels(int argIndex);

						/// <summary>
						/// Insert nodes for all intersections on the edges of a Geometry.
						/// Label the created nodes the same as the edge label if they do not already have a label.
						/// This allows nodes created by either self-intersections or
						/// mutual intersections to be labelled.
						/// Endpoint nodes will already be labelled from when they were inserted.
						/// </summary>
						/// <param name="argIndex"></param>
						void ComputeIntersectionNodes(int argIndex);

						/// <summary>
						/// For all intersections on the edges of a Geometry,
						/// label the corresponding node IF it doesn't already have a label.
						/// This allows nodes created by either self-intersections or
						/// mutual intersections to be labelled.
						/// Endpoint nodes will already be labelled from when they were inserted.
						/// </summary>
						/// <param name="argIndex"></param>
						void LabelIntersectionNodes(int argIndex);

						/// <summary>
						/// If the Geometries are disjoint, we need to enter their dimension and
						/// boundary dimension in the Ext rows in the IM
						/// </summary>
						/// <param name="im"></param>
						void ComputeDisjointIM(IntersectionMatrix ^im);

						/// <summary>
						/// 
						/// </summary>
						void LabelNodeEdges();

						/// <summary>
						/// Update the IM with the sum of the IMs for each component.
						/// </summary>
						/// <param name="im"></param>
						void UpdateIM(IntersectionMatrix ^im);

						/// <summary> 
						/// Processes isolated edges by computing their labelling and adding them
						/// to the isolated edges list.
						/// Isolated edges are guaranteed not to touch the boundary of the target (since if they
						/// did, they would have caused an intersection to be computed and hence would
						/// not be isolated).
						/// </summary>
						/// <param name="thisIndex"></param>
						/// <param name="targetIndex"></param>
						void LabelIsolatedEdges(int thisIndex, int targetIndex);

						/// <summary>
						/// Label an isolated edge of a graph with its relationship to the target point.
						/// If the target has dim 2 or 1, the edge can either be in the interior or the exterior.
						/// If the target has dim 0, the edge must be in the exterior.
						/// </summary>
						/// <param name="e"></param>
						/// <param name="targetIndex"></param>
						/// <param name="target"></param>
						void LabelIsolatedEdge(Edge ^e, int targetIndex, IGeometry ^target);

						/// <summary>
						/// Isolated nodes are nodes whose labels are incomplete
						/// (e.g. the location for one Geometry is null).
						/// This is the case because nodes in one graph which don't intersect
						/// nodes in the other are not completely labelled by the initial process
						/// of adding nodes to the nodeList.
						/// To complete the labelling we need to check for nodes that lie in the
						/// interior of edges, and in the interior of areas.
						/// </summary>
						void LabelIsolatedNodes();

						/// <summary>
						/// Label an isolated node with its relationship to the target point.
						/// </summary>
						/// <param name="n"></param>
						/// <param name="targetIndex"></param>
						void LabelIsolatedNode(Node ^n, int targetIndex);
					};
				}
			}
		}
	}
}
