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
				/// Computes the minimum diameter of a <c>Geometry</c>.
				/// The minimum diameter is defined to be the
				/// width of the smallest band that contains the point,
				/// where a band is a strip of the plane defined
				/// by two parallel lines.
				/// This can be thought of as the smallest hole that the point can be
				/// moved through, with a single rotation.
				/// The first step in the algorithm is computing the convex hull of the Geometry.
				/// If the input Geometry is known to be convex, a hint can be supplied to
				/// avoid this computation.
				/// </summary>
				public ref class MinimumDiameter
				{
				private:
					initonly IGeometry ^_inputGeom;
					initonly bool _isConvex;

					LineSegment ^_minBaseSeg = gcnew LineSegment();
					Coordinate ^_minWidthPt = gcnew Coordinate(0,0,0,0);
					int _minPtIndex = 0;
					double _minWidth = 0;

					/// <summary> 
					/// Compute a minimum diameter for a giver <c>Geometry</c>.
					/// </summary>
					/// <param name="inputGeom">a Geometry.</param>
				public:
					MinimumDiameter(IGeometry ^inputGeom);

					/// <summary> 
					/// Compute a minimum diameter for a giver <c>Geometry</c>,
					/// with a hint if
					/// the Geometry is convex
					/// (e.g. a convex Polygon or LinearRing,
					/// or a two-point LineString, or a Point).
					/// </summary>
					/// <param name="inputGeom">a Geometry which is convex.</param>
					/// <param name="isConvex"><c>true</c> if the input point is convex.</param>
					MinimumDiameter(IGeometry ^inputGeom, bool isConvex);

					/// <summary> 
					/// Gets the length of the minimum diameter of the input Geometry.
					/// </summary>
					/// <returns>The length of the minimum diameter.</returns>
					property double Length
					{
						virtual double get();
					}

					/// <summary>
					/// Gets the <c>Coordinate</c> forming one end of the minimum diameter.
					/// </summary>
					/// <returns>A coordinate forming one end of the minimum diameter.</returns>
					property Coordinate ^WidthCoordinate
					{
						virtual Coordinate ^get();
					}

					/// <summary>
					/// Gets the segment forming the base of the minimum diameter.
					/// </summary>
					/// <returns>The segment forming the base of the minimum diameter.</returns>
					property ILineString ^SupportingSegment
					{
						virtual ILineString ^get();
					}

					/// <summary>
					/// Gets a <c>LineString</c> which is a minimum diameter.
					/// </summary>
					/// <returns>A <c>LineString</c> which is a minimum diameter.</returns>
					property ILineString ^Diameter
					{
						virtual ILineString ^get();
					}

					/// <summary>
					/// 
					/// </summary>
				private:
					void ComputeMinimumDiameter();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="geom"></param>
					void ComputeWidthConvex(IGeometry ^geom);

					/// <summary> 
					/// Compute the width information for a ring of <c>Coordinate</c>s.
					/// Leaves the width information in the instance variables.
					/// </summary>
					/// <param name="pts"></param>
					void ComputeConvexRingMinDiameter(IList<Coordinate^> ^pts);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pts"></param>
					/// <param name="seg"></param>
					/// <param name="startIndex"></param>
					/// <returns></returns>
					int FindMaxPerpDistance(IList<Coordinate^> ^pts, ILineSegment ^seg, int startIndex);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pts"></param>
					/// <param name="index"></param>
					/// <returns></returns>
					static int NextIndex(ICollection<Coordinate^> ^pts, int index);
				};
			}
		}
	}
}
