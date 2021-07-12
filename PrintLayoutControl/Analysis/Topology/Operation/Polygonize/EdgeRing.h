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
using namespace MapWindow::Analysis::Topology::Planargraph;
using namespace MapWindow::Analysis::Topology::Algorithm;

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
					/// Represents a ring of <c>PolygonizeDirectedEdge</c>s which form
					/// a ring of a polygon.  The ring may be either an outer shell or a hole.
					/// </summary>
					public ref class EdgeRing
					{
						/// <summary>
						/// Find the innermost enclosing shell EdgeRing containing the argument EdgeRing, if any.
						/// The innermost enclosing ring is the <i>smallest</i> enclosing ring.
						/// The algorithm used depends on the fact that:
						/// ring A contains ring B iff envelope(ring A) contains envelope(ring B).
						/// This routine is only safe to use if the chosen point of the hole
						/// is known to be properly contained in a shell
						/// (which is guaranteed to be the case if the hole does not touch its shell).
						/// </summary>
						/// <param name="shellList"></param>
						/// <param name="testEr"></param>
						/// <returns>Containing EdgeRing, if there is one, OR
						/// null if no containing EdgeRing is found.</returns>
					public:
						static EdgeRing ^FindEdgeRingContaining(EdgeRing ^testEr, IList ^shellList);

						/// <summary>
						/// Finds a point in a list of points which is not contained in another list of points.
						/// </summary>
						/// <param name="testPts">The <c>Coordinate</c>s to test.</param>
						/// <param name="pts">An array of <c>Coordinate</c>s to test the input points against.</param>
						/// <returns>A <c>Coordinate</c> from <c>testPts</c> which is not in <c>pts</c>, 
						/// or <c>null</c>.</returns>
						static Coordinate ^PtNotInList(IList<Coordinate^> ^testPts, IList<Coordinate^> ^pts);

						/// <summary>
						/// Tests whether a given point is in an array of points.
						/// Uses a value-based test.
						/// </summary>
						/// <param name="pt">A <c>Coordinate</c> for the test point.</param>
						/// <param name="pts">An array of <c>Coordinate</c>s to test,</param>
						/// <returns><c>true</c> if the point is in the array.</returns>
						static bool IsInList(Coordinate ^pt, IList<Coordinate^> ^pts);

					private:
						initonly IGeometryFactory ^_factory;
						initonly IList ^_deList = gcnew ArrayList();

						// cache the following data for efficiency
						ILinearRing ^_ring;

						IList<Coordinate^> ^_ringPts;
						IList ^_holes;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="factory"></param>
					public:
						EdgeRing(IGeometryFactory ^factory);

						/// <summary>
						/// Adds a DirectedEdge which is known to form part of this ring.
						/// </summary>
						/// <param name="de">The DirectedEdge to add.</param>
						virtual void Add(DirectedEdge ^de);

						/// <summary>
						/// Tests whether this ring is a hole.
						/// Due to the way the edges in the polyongization graph are linked,
						/// a ring is a hole if it is oriented counter-clockwise.
						/// </summary>
						/// <returns><c>true</c> if this ring is a hole.</returns>
						property bool IsHole
						{
							virtual bool get();
						}

						/// <summary>
						/// Adds a hole to the polygon formed by this ring.
						/// </summary>
						/// <param name="hole">The LinearRing forming the hole.</param>
						virtual void AddHole(ILinearRing ^hole);

						/// <summary>
						/// Computes and returns the Polygon formed by this ring and any contained holes.
						/// </summary>
						property IPolygon ^Polygon
						{
							virtual IPolygon ^get();
						}

						/// <summary>
						/// Tests if the LinearRing ring formed by this edge ring is topologically valid.
						/// </summary>
						property bool IsValid
						{
							virtual bool get();
						}

						/// <summary>
						/// Computes and returns the list of coordinates which are contained in this ring.
						/// The coordinatea are computed once only and cached.
						/// </summary>
					private:
						property IList<Coordinate^> ^Coordinates
						{
							IList<Coordinate^> ^get();
						}


						void EnsureCoordinates();


						/// <summary>
						/// Gets the coordinates for this ring as a <c>LineString</c>.
						/// Used to return the coordinates in this ring
						/// as a valid point, when it has been detected that the ring is topologically
						/// invalid.
						/// </summary>        
					public:
						property ILineString ^LineString
						{
							virtual ILineString ^get();
						}

						/// <summary>
						/// Returns this ring as a LinearRing, or null if an Exception occurs while
						/// creating it (such as a topology problem). Details of problems are written to
						/// standard output.
						/// </summary>
						property ILinearRing ^Ring
						{
							virtual ILinearRing ^get();
						}
					private:
						void EnsureRing();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="coords"></param>
						/// <param name="isForward"></param>
						/// <param name="coordList"></param>
						static void AddEdge(IList<Coordinate^> ^coords, bool isForward, CoordinateList ^coordList);
					};
				}
			}
		}
	}
}
