#pragma once

using namespace System;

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
using namespace MapWindow::GeometriesGraph;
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
				namespace Overlay
				{
					/// <summary>
					/// Forms <c>Polygon</c>s out of a graph of {DirectedEdge}s.
					/// The edges to use are marked as being in the result Area.
					/// </summary>
					public ref class PolygonBuilder
					{
					private:
						initonly IGeometryFactory ^_geometryFactory;
						initonly IList ^_shellList = gcnew ArrayList();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geometryFactory"></param>
					public:
						PolygonBuilder(IGeometryFactory ^geometryFactory);

						/// <summary>
						/// Add a complete graph.
						/// The graph is assumed to contain one or more polygons,
						/// possibly with holes.
						/// </summary>
						/// <param name="graph"></param>
						virtual void Add(PlanarGraph ^graph);

						/// <summary> 
						/// Add a set of edges and nodes, which form a graph.
						/// The graph is assumed to contain one or more polygons,
						/// possibly with holes.
						/// </summary>
						/// <param name="dirEdges"></param>
						/// <param name="nodes"></param>
						virtual void Add(IList ^dirEdges, IList ^nodes);

						/// <summary>
						/// 
						/// </summary>
						property IList ^Polygons
						{
							virtual IList ^get();
						}

						/// <summary> 
						/// For all DirectedEdges in result, form them into MaximalEdgeRings.
						/// </summary>
						/// <param name="dirEdges"></param>
						/// <returns></returns>
					private:
						IList ^BuildMaximalEdgeRings(IEnumerable ^dirEdges);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="maxEdgeRings"></param>
						/// <param name="shellList"></param>
						/// <param name="freeHoleList"></param>
						/// <returns></returns>
						static IList ^BuildMinimalEdgeRings(IEnumerable ^maxEdgeRings, IList ^shellList, IList ^freeHoleList);

						/// <summary>
						/// This method takes a list of MinimalEdgeRings derived from a MaximalEdgeRing,
						/// and tests whether they form a Polygon.  This is the case if there is a single shell
						/// in the list.  In this case the shell is returned.
						/// The other possibility is that they are a series of connected holes, in which case
						/// no shell is returned.
						/// </summary>
						/// <returns>The shell EdgeRing, if there is one.</returns>
						/// <returns><c>null</c>, if all the rings are holes.</returns>
						static EdgeRing ^FindShell(IEnumerable ^minEdgeRings);

						/// <summary>
						/// This method assigns the holes for a Polygon (formed from a list of
						/// MinimalEdgeRings) to its shell.
						/// Determining the holes for a MinimalEdgeRing polygon serves two purposes:
						/// it is faster than using a point-in-polygon check later on.
						/// it ensures correctness, since if the PIP test was used the point
						/// chosen might lie on the shell, which might return an incorrect result from the
						/// PIP test.
						/// </summary>
						/// <param name="shell"></param>
						/// <param name="minEdgeRings"></param>
						static void PlacePolygonHoles(EdgeRing ^shell, IEnumerable ^minEdgeRings);

						/// <summary> 
						/// For all rings in the input list,
						/// determine whether the ring is a shell or a hole
						/// and add it to the appropriate list.
						/// Due to the way the DirectedEdges were linked,
						/// a ring is a shell if it is oriented CW, a hole otherwise.
						/// </summary>
						/// <param name="edgeRings"></param>
						/// <param name="shellList"></param>
						/// <param name="freeHoleList"></param>
						static void SortShellsAndHoles(IEnumerable ^edgeRings, IList ^shellList, IList ^freeHoleList);

						/// <summary>
						/// This method determines finds a containing shell for all holes
						/// which have not yet been assigned to a shell.
						/// These "free" holes should
						/// all be properly contained in their parent shells, so it is safe to use the
						/// <c>findEdgeRingContaining</c> method.
						/// (This is the case because any holes which are NOT
						/// properly contained (i.e. are connected to their
						/// parent shell) would have formed part of a MaximalEdgeRing
						/// and been handled in a previous step).
						/// </summary>
						/// <param name="shellList"></param>
						/// <param name="freeHoleList"></param>
						static void PlaceFreeHoles(IEnumerable ^shellList, IEnumerable ^freeHoleList);

						/// <summary> 
						/// Find the innermost enclosing shell EdgeRing containing the argument EdgeRing, if any.
						/// The innermost enclosing ring is the <i>smallest</i> enclosing ring.
						/// The algorithm used depends on the fact that:
						/// ring A contains ring B iff envelope(ring A) contains envelope(ring B).
						/// This routine is only safe to use if the chosen point of the hole
						/// is known to be properly contained in a shell
						/// (which is guaranteed to be the case if the hole does not touch its shell).
						/// </summary>
						/// <param name="testEr"></param>
						/// <param name="shellList"></param>
						/// <returns>Containing EdgeRing, if there is one, OR
						/// null if no containing EdgeRing is found.</returns>
						static EdgeRing ^FindEdgeRingContaining(EdgeRing ^testEr, IEnumerable ^shellList);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="shellList"></param>
						/// <returns></returns>
						IList ^ComputePolygons(IEnumerable ^shellList);

						/// <summary> 
						/// Checks the current set of shells (with their associated holes) to
						/// see if any of them contain the point.
						/// </summary>
						/// <param name="p"></param>
						/// <returns></returns>
					public:
						virtual bool ContainsPoint(Coordinate ^p);
					};
				}
			}
		}
	}
}
