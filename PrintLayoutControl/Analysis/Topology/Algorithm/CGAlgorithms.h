#pragma once
#include "RobustDeterminant.h"
#include "LineIntersector.h"
#include "RobustLineIntersector.h"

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
using namespace System;
using namespace System::Collections::Generic;

using namespace TopoGraphicxGIS::Geometries;


namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{
				/// <summary>
				/// Specifies and implements various fundamental Computational Geometric algorithms.
				/// The algorithms supplied in this class are robust for double-precision floating point.
				/// </summary>
				public ref class CGAlgorithms sealed abstract
				{
					/// <summary> 
					/// A value that indicates an orientation of clockwise, or a right turn.
					/// </summary>
				public:
					static constexpr int Clockwise = -1;
					/// <summary> 
					/// A value that indicates an orientation of clockwise, or a right turn.
					/// </summary>
					static constexpr int Right = Clockwise;

					/// <summary>
					/// A value that indicates an orientation of counterclockwise, or a left turn.
					/// </summary>
					static constexpr int CounterClockwise = 1;
					/// <summary>
					/// A value that indicates an orientation of counterclockwise, or a left turn.
					/// </summary>
					static constexpr int Left = CounterClockwise;

					/// <summary>
					/// A value that indicates an orientation of collinear, or no turn (straight).
					/// </summary>
					static constexpr int Collinear = 0;
					/// <summary>
					/// A value that indicates an orientation of collinear, or no turn (straight).
					/// </summary>
					static constexpr int Straight = Collinear;

					/// <summary> 
					/// Returns the index of the direction of the point <c>q</c>
					/// relative to a vector specified by <c>p1-p2</c>.
					/// </summary>
					/// <param name="p1">The origin point of the vector.</param>
					/// <param name="p2">The final point of the vector.</param>
					/// <param name="q">The point to compute the direction to.</param>
					/// <returns> 
					/// 1 if q is counter-clockwise (left) from p1-p2,
					/// -1 if q is clockwise (right) from p1-p2,
					/// 0 if q is collinear with p1-p2.
					/// </returns>
					static int OrientationIndex(Coordinate ^p1, Coordinate ^p2, Coordinate ^q);

					/// <summary> 
					/// Test whether a point lies inside a ring.
					/// The ring may be oriented in either direction.
					/// If the point lies on the ring boundary the result of this method is unspecified.
					/// This algorithm does not attempt to first check the point against the envelope
					/// of the ring.
					/// </summary>
					/// <param name="p">Point to check for ring inclusion.</param>
					/// <param name="ring">Assumed to have first point identical to last point.</param>
					/// <returns><c>true</c> if p is inside ring.</returns>
					static bool IsPointInRing(Coordinate ^p, Generic::IList<Coordinate^> ^ring);

					/// <summary> 
					/// Test whether a point lies on the line segments defined by a
					/// list of coordinates.
					/// </summary>
					/// <param name="p"></param>
					/// <param name="pt"></param>
					/// <returns> 
					/// <c>true</c> true if
					/// the point is a vertex of the line or lies in the interior of a line
					/// segment in the linestring.
					/// </returns>
					static bool IsOnLine(Coordinate ^p, Generic::IList<Coordinate^> ^pt);

					/// <summary>
					/// Computes whether a ring defined by an array of <see cref="Coordinate" />s is oriented counter-clockwise.
					/// The list of points is assumed to have the first and last points equal.
					/// This will handle coordinate lists which contain repeated points.
					/// This algorithm is only guaranteed to work with valid rings.
					/// If the ring is invalid (e.g. self-crosses or touches),
					/// the computed result may not be correct.
					/// </summary>>
					/// <param name="ring"></param>
					/// <returns></returns>
					static bool IsCounterClockwise(Generic::IList<Coordinate^> ^ring);

					/// <summary>
					/// Computes the orientation of a point q to the directed line segment p1-p2.
					/// The orientation of a point relative to a directed line segment indicates
					/// which way you turn to get to q after travelling from p1 to p2.
					/// </summary>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					/// <param name="q"></param>
					/// <returns> 
					/// 1 if q is counter-clockwise from p1-p2,
					/// -1 if q is clockwise from p1-p2,
					/// 0 if q is collinear with p1-p2-
					/// </returns>
					static int ComputeOrientation(Coordinate ^p1, Coordinate ^p2, Coordinate ^q);

					/// <summary> 
					/// Computes the distance from a point p to a line segment AB.
					/// Note: NON-ROBUST!
					/// </summary>
					/// <param name="p">The point to compute the distance for.</param>
					/// <param name="A">One point of the line.</param>
					/// <param name="B">Another point of the line (must be different to A).</param>
					/// <returns> The distance from p to line segment AB.</returns>
					static double DistancePointLine(Coordinate ^p, Coordinate ^A, Coordinate ^B);

					/// <summary> 
					/// Computes the perpendicular distance from a point p
					/// to the (infinite) line containing the points AB
					/// </summary>
					/// <param name="p">The point to compute the distance for.</param>
					/// <param name="A">One point of the line.</param>
					/// <param name="B">Another point of the line (must be different to A).</param>
					/// <returns>The perpendicular distance from p to line AB.</returns>
					static double DistancePointLinePerpendicular(Coordinate ^p, Coordinate ^A, Coordinate ^B);

					/// <summary> 
					/// Computes the distance from a line segment AB to a line segment CD.
					/// Note: NON-ROBUST!
					/// </summary>
					/// <param name="A">A point of one line.</param>
					/// <param name="B">The second point of the line (must be different to A).</param>
					/// <param name="C">One point of the line.</param>
					/// <param name="D">Another point of the line (must be different to A).</param>
					/// <returns>The distance from line segment AB to line segment CD.</returns>
					static double DistanceLineLine(Coordinate ^A, Coordinate ^B, Coordinate ^C, Coordinate ^D);

					/// <summary>
					/// Returns the signed area for a ring.  The area is positive ifthe ring is oriented CW.
					/// </summary>
					/// <param name="ring"></param>
					/// <returns></returns>
					static double SignedArea(Generic::IList<Coordinate^> ^ring);

					/// <summary> 
					/// Computes the length of a linestring specified by a sequence of points.
					/// </summary>
					/// <param name="pts">The points specifying the linestring.</param>
					/// <returns>The length of the linestring.</returns>
					static double Length(Generic::IList<Coordinate^> ^pts);
				};
			}
		}
	}
}
