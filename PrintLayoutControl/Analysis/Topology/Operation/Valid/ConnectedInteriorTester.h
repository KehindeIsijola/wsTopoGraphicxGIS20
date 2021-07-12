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
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Operation::Overlay;
using namespace MapWindow::Analysis::Topology::Utilities;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Valid
				{
					/// <summary> 
					/// This class tests that the interior of an area <see cref="Geometry" />
					/// (<see cref="Polygon" /> or <see cref="MultiPolygon" />)
					/// is connected.  An area Geometry is invalid if the interior is disconnected.
					/// This can happen if:
					/// - a shell self-intersects,
					/// - one or more holes form a connected chain touching a shell at two different points,
					/// - one or more holes form a ring around a subset of the interior.
					/// If a disconnected situation is found the location of the problem is recorded.
					/// </summary>
					public ref class ConnectedInteriorTester
					{
						/// <summary>
						/// 
						/// </summary>
						/// <param name="coord"></param>
						/// <param name="pt"></param>
						/// <returns></returns>
					private:
						static Coordinate ^FindDifferentPoint(IEnumerable<Coordinate^> ^coord, Coordinate ^pt);

						initonly GeometryFactory ^_geometryFactory = gcnew GeometryFactory();

						initonly GeometryGraph ^_geomGraph;

						// save a coordinate for any disconnected interior found
						// the coordinate will be somewhere on the ring surrounding the disconnected interior
						Coordinate ^_disconnectedRingcoord;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geomGraph"></param>
					public:
						ConnectedInteriorTester(GeometryGraph ^geomGraph);

						/// <summary>
						/// 
						/// </summary>
						property Coordinate ^Coordinate
						{
							Coordinate ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						bool IsInteriorsConnected();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="graph"></param>
					private:
						static void SetInteriorEdgesInResult(PlanarGraph ^graph);

						/// <summary>
						/// Form <see cref="DirectedEdge" />s in graph into Minimal EdgeRings.
						/// (Minimal Edgerings must be used, because only they are guaranteed to provide
						/// a correct isHole computation).
						/// </summary>
						/// <param name="dirEdges"></param>
						/// <returns></returns>
						IList ^BuildEdgeRings(IList ^dirEdges);

						/// <summary>
						/// Mark all the edges for the edgeRings corresponding to the shells of the input polygons.  
						/// Only ONE ring gets marked for each shell - if there are others which remain unmarked
						/// this indicates a disconnected interior.
						/// </summary>
						/// <param name="g"></param>
						/// <param name="graph"></param>
						static void VisitShellInteriors(IGeometry ^g, PlanarGraph ^graph);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="ring"></param>
						/// <param name="graph"></param>
						static void VisitInteriorRing(IBasicGeometry ^ring, PlanarGraph ^graph);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="start"></param>
						static void VisitLinkedDirectedEdges(DirectedEdge ^start);

						/// <summary>
						/// Check if any shell ring has an unvisited edge.
						/// A shell ring is a ring which is not a hole and which has the interior
						/// of the parent area on the RHS.
						/// (Notice that there may be non-hole rings with the interior on the LHS,
						/// since the interior of holes will also be polygonized into CW rings
						/// by the <c>LinkAllDirectedEdges()</c> step).
						/// </summary>
						/// <param name="edgeRings"></param>
						/// <returns><c>true</c> if there is an unvisited edge in a non-hole ring.</returns>
						bool HasUnvisitedShellEdge(IList ^edgeRings);
					};
				}
			}
		}
	}
}
