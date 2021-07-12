#pragma once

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
using namespace System::Collections::Generic;
using namespace Iesi::Collections::Generic;
using namespace MapWindow::Analysis::Topology::Utilities;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{
				/// <summary> 
				/// Computes the convex hull of a <see cref="Geometry" />.
				/// The convex hull is the smallest convex Geometry that contains all the
				/// points in the input Geometry.
				/// Uses the Graham Scan algorithm.
				/// </summary>
				public ref class ConvexHull
				{

				private:
					initonly IGeometryFactory ^_geomFactory;
					initonly array<Coordinate^> ^_inputPts;

					/// <summary> 
					/// Create a new convex hull construction for the input <c>Geometry</c>.
					/// </summary>
					/// <param name="geometry"></param>
				public:
					ConvexHull(IGeometry ^geometry);

					/// <summary>
					/// Create a new convex hull construction for the input <see cref="Coordinate" /> array.
					/// </summary>
					/// <param name="pts"></param>
					/// <param name="geomFactory"></param>   
					ConvexHull(array<Coordinate^> ^pts, IGeometryFactory ^geomFactory);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="geom"></param>
					/// <returns></returns>
				private:
					static array<Coordinate^> ^ExtractCoordinates(IGeometry ^geom);

					/// <summary> 
					/// Returns a <c>Geometry</c> that represents the convex hull of the input point.
					/// The point will contain the minimal number of points needed to
					/// represent the convex hull.  In particular, no more than two consecutive
					/// points will be collinear.
					/// </summary>
					/// <returns> 
					/// If the convex hull contains 3 or more points, a <c>Polygon</c>;
					/// 2 points, a <c>LineString</c>;
					/// 1 point, a <c>Point</c>;
					/// 0 points, an empty <c>GeometryCollection</c>.
					/// </returns>
				public:
					virtual IGeometry ^GetConvexHull();

					/// <summary>
					/// Uses a heuristic to reduce the number of points scanned to compute the hull.
					/// The heuristic is to find a polygon guaranteed to
					/// be in (or on) the hull, and eliminate all points inside it.
					/// A quadrilateral defined by the extremal points
					/// in the four orthogonal directions
					/// can be used, but even more inclusive is
					/// to use an octilateral defined by the points in the 8 cardinal directions.
					/// Note that even if the method used to determine the polygon vertices
					/// is not 100% robust, this does not affect the robustness of the convex hull.
					/// </summary>
					/// <param name="pts"></param>
					/// <returns></returns>
				private:
					array<Coordinate^> ^Reduce(array<Coordinate^> ^pts);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pts"></param>
					/// <returns></returns>
					static array<Coordinate^> ^PreSort(array<Coordinate^> ^pts);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="c"></param>
					/// <returns></returns>        
					static Stack<Coordinate^> ^GrahamScan(array<Coordinate^> ^c);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="ps"></param>
					/// <returns></returns>    
					Stack<Coordinate^> ^ReverseStack(Stack<Coordinate^> ^ps);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="c1"></param>
					/// <param name="c2"></param>
					/// <param name="c3"></param>
					/// <returns>
					/// Whether the three coordinates are collinear 
					/// and c2 lies between c1 and c3 inclusive.
					/// </returns>        
					static bool IsBetween(Coordinate ^c1, Coordinate ^c2, Coordinate ^c3);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="inputPts"></param>
					/// <returns></returns>
					static array<Coordinate^> ^ComputeOctRing(array<Coordinate^> ^inputPts);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="inputPts"></param>
					/// <returns></returns>
					static array<Coordinate^> ^ComputeOctPts(array<Coordinate^> ^inputPts);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="coordinates"> The vertices of a linear ring, which may or may not be flattened (i.e. vertices collinear).</param>
					/// <returns>A 2-vertex <c>LineString</c> if the vertices are collinear; 
					/// otherwise, a <c>Polygon</c> with unnecessary (collinear) vertices removed. </returns>       
					IGeometry ^LineOrPolygon(array<Coordinate^> ^coordinates);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="original">The vertices of a linear ring, which may or may not be flattened (i.e. vertices collinear).</param>
					/// <returns>The coordinates with unnecessary (collinear) vertices removed.</returns>
					static array<Coordinate^> ^CleanRing(array<Coordinate^> ^original);

					/// <summary>
					/// Compares <see cref="Coordinate" />s for their angle and distance
					/// relative to an origin.
					/// </summary>
				private:
					ref class RadialComparator : IComparer<Coordinate^>
					{
					private:
						initonly Coordinate ^_origin = Coordinate::Empty;

						/// <summary>
						/// Initializes a new instance of the <see cref="RadialComparator"/> class.
						/// </summary>
						/// <param name="origin"></param>
					public:
						RadialComparator(Coordinate ^origin);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="p1"></param>
						/// <param name="p2"></param>
						/// <returns></returns>
						virtual int Compare(Coordinate ^p1, Coordinate ^p2) sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="o"></param>
						/// <param name="p"></param>
						/// <param name="q"></param>
						/// <returns></returns>
					private:
						static int PolarCompare(Coordinate ^o, Coordinate ^p, Coordinate ^q);

					};

				};
			}
		}
	}
}
