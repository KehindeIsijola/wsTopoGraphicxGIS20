#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Polygonize { ref class PolygonizeDirectedEdge; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Polygonize { ref class EdgeRing; } } } } }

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

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace Iesi::Collections;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Planargraph;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Polygonize
				{
					/// <summary>
					/// Represents a planar graph of edges that can be used to compute a
					/// polygonization, and implements the algorithms to compute the
					/// EdgeRings formed by the graph.
					/// The marked flag on DirectedEdges is used to indicate that a directed edge
					/// has be logically deleted from the graph.
					/// </summary>
					public ref class PolygonizeGraph : PlanarGraph
					{
						/// <summary>
						/// 
						/// </summary>
						/// <param name="node"></param>
						/// <returns></returns>
					private:
						static int GetDegreeNonDeleted(Node ^node);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="node"></param>
						/// <param name="label"></param>
						/// <returns></returns>
						static int GetDegree(Node ^node, Int64 label);

						/// <summary>
						/// Deletes all edges at a node.
						/// </summary>
						/// <param name="node"></param>
					public:
						static void DeleteAllEdges(Node ^node);

					private:
						initonly IGeometryFactory ^_factory;

						/// <summary>
						/// Create a new polygonization graph.
						/// </summary>
						/// <param name="factory"></param>
					public:
						PolygonizeGraph(IGeometryFactory ^factory);

						/// <summary>
						/// Add a <c>LineString</c> forming an edge of the polygon graph.
						/// </summary>
						/// <param name="line">The line to add.</param>
						virtual void AddEdge(LineString ^line);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="pt"></param>
						/// <returns></returns>
					private:
						Node ^GetNode(Coordinate ^pt);

						/// <summary>
						/// 
						/// </summary>
						void ComputeNextCWEdges();

						/// <summary>
						/// Convert the maximal edge rings found by the initial graph traversal
						/// into the minimal edge rings required by NTS polygon topology rules.
						/// </summary>
						/// <param name="ringEdges">The list of start edges for the edgeRings to convert.</param>
						static void ConvertMaximalToMinimalEdgeRings(IEnumerable ^ringEdges);

						/// <summary>
						/// Finds all nodes in a maximal edgering which are self-intersection nodes
						/// </summary>
						/// <param name="startDE"></param>
						/// <param name="label"></param>
						/// <returns> 
						/// The list of intersection nodes found,
						/// or null if no intersection nodes were found.       
						/// </returns>
						static IList ^FindIntersectionNodes(PolygonizeDirectedEdge ^startDE, Int64 label);

						/// <summary>
						/// Computes the EdgeRings formed by the edges in this graph.        
						/// </summary>
						/// <returns>A list of the{EdgeRings found by the polygonization process.</returns>
					public:
						virtual IList ^GetEdgeRings();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="dirEdges">A List of the DirectedEdges in the graph.</param>
						/// <returns>A List of DirectedEdges, one for each edge ring found.</returns>
					private:
						static IList ^FindLabeledEdgeRings(IEnumerable ^dirEdges);

						/// <summary>
						/// Finds and removes all cut edges from the graph.
						/// </summary>
						/// <returns>A list of the <c>LineString</c>s forming the removed cut edges.</returns>
					public:
						virtual IList ^DeleteCutEdges();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="dirEdges"></param>
						/// <param name="label"></param>
					private:
						static void Label(IEnumerable ^dirEdges, Int64 label);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="node"></param>
						static void ComputeNextCWEdges(Node ^node);

						/// <summary>
						/// Computes the next edge pointers going CCW around the given node, for the
						/// given edgering label.
						/// This algorithm has the effect of converting maximal edgerings into minimal edgerings
						/// </summary>
						/// <param name="node"></param>
						/// <param name="label"></param>
						static void ComputeNextCCWEdges(Node ^node, Int64 label);

						/// <summary>
						/// Traverse a ring of DirectedEdges, accumulating them into a list.
						/// This assumes that all dangling directed edges have been removed
						/// from the graph, so that there is always a next dirEdge.
						/// </summary>
						/// <param name="startDE">The DirectedEdge to start traversing at.</param>
						/// <returns>A List of DirectedEdges that form a ring.</returns>
						static IList ^FindDirEdgesInRing(PolygonizeDirectedEdge ^startDE);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="startDE"></param>
						/// <returns></returns>
						EdgeRing ^FindEdgeRing(PolygonizeDirectedEdge ^startDE);

						/// <summary>
						/// Marks all edges from the graph which are "dangles".
						/// Dangles are which are incident on a node with degree 1.
						/// This process is recursive, since removing a dangling edge
						/// may result in another edge becoming a dangle.
						/// In order to handle large recursion depths efficiently,
						/// an explicit recursion stack is used.
						/// </summary>
						/// <returns>A List containing the LineStrings that formed dangles.</returns>
					public:
						virtual IList ^DeleteDangles();
					};
				}
			}
		}
	}
}
