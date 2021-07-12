#pragma once

#include "IntersectionTypes.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries\Geometry.h"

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
using namespace System::Collections;
using namespace System::Text;

using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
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
				/// A LineIntersector is an algorithm that can both test whether
				/// two line segments intersect and compute the intersection point
				/// if they do.
				/// The intersection point may be computed in a precise or non-precise manner.
				/// Computing it precisely involves rounding it to an integer.  (This assumes
				/// that the input coordinates have been made precise by scaling them to
				/// an integer grid.)
				/// </summary>
				public ref class LineIntersector abstract
				{



				private:
					IntersectionTypes _result = safe_cast<IntersectionTypes>(0);
					array<Coordinate^, 2> ^_inputLines = gcnew array<Coordinate^, 2>(2, 2);
					array<Coordinate^> ^_intPt = gcnew array<Coordinate^>(2);

					/// <summary> 
					/// The indexes of the endpoints of the intersection lines, in order along
					/// the corresponding line
					/// </summary>
					array<int, 2> ^_intLineIndex;
					bool _isProper = false;


					/// <summary>
					/// Gets or sets the first intersection coordinate, if any.
					/// </summary>
				protected:
					property Coordinate ^PointA
					{
						Coordinate ^get();
						void set(Coordinate ^value);
					}

					/// <summary>
					/// Gets or sets the second intersection coordiante, if any.
					/// </summary>
					property Coordinate ^PointB
					{
						Coordinate ^get();
						void set(Coordinate ^value);
					}

					/// <summary> 
					/// If MakePrecise is true, computed intersection coordinates will be made precise
					/// using <c>Coordinate.MakePrecise</c>.
					/// </summary>
				private:
					PrecisionModel ^_precisionModel = nullptr;




					/// <summary> 
					/// Computes the "edge distance" of an intersection point p along a segment.
					/// The edge distance is a metric of the point along the edge.
					/// The metric used is a robust and easy to compute metric function.
					/// It is not equivalent to the usual Euclidean metric.
					/// It relies on the fact that either the x or the y ordinates of the
					/// points in the edge are unique, depending on whether the edge is longer in
					/// the horizontal or vertical direction.
					/// NOTE: This function may produce incorrect distances
					/// for inputs where p is not precisely on p1-p2
					/// (E.g. p = (139,9) p1 = (139,10), p2 = (280,1) produces distanct 0.0, which is incorrect.
					/// My hypothesis is that the function is safe to use for points which are the
					/// result of rounding points which lie on the line, but not safe to use for truncated points.
					/// </summary>
				public:
					static double ComputeEdgeDistance(Coordinate ^p, Coordinate ^p0, Coordinate ^p1);

					/// <summary>
					/// This function is non-robust, since it may compute the square of large numbers.
					/// Currently not sure how to improve this.
					/// </summary>
					/// <param name="p"></param>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					/// <returns></returns>
					static double NonRobustComputeEdgeDistance(Coordinate ^p, Coordinate ^p1, Coordinate ^p2);



					/// <summary>
					/// 
					/// </summary>
					LineIntersector();

					/// <summary>
					/// Force computed intersection to be rounded to a given precision model
					/// </summary>        
					[Obsolete("Use PrecisionModel instead")]
					property PrecisionModel ^MakePrecise
					{
						virtual void set(PrecisionModel ^value);
					}

					/// <summary> 
					/// Force computed intersection to be rounded to a given precision model.
					/// No getter is provided, because the precision model is not required to be specified.
					/// </summary>
					property PrecisionModel ^PrecisionModel
					{
						virtual Geometries::PrecisionModel ^get();
						virtual void set(Geometries::PrecisionModel ^value);
					}

					/// <summary> 
					/// Compute the intersection of a point p and the line p1-p2.
					/// This function computes the bool value of the hasIntersection test.
					/// The actual value of the intersection (if there is one)
					/// is equal to the value of <c>p</c>.
					/// </summary>
					virtual void ComputeIntersection(Coordinate ^p, Coordinate ^p1, Coordinate ^p2) abstract;


					/// <summary>
					/// Computes the intersection of the lines p1-p2 and p3-p4.
					/// This function computes both the bool value of the hasIntersection test
					/// and the (approximate) value of the intersection point itself (if there is one).
					/// </summary>
					virtual void ComputeIntersection(Coordinate ^p1, Coordinate ^p2, Coordinate ^p3, Coordinate ^p4);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					/// <param name="q1"></param>
					/// <param name="q2"></param>
					/// <returns></returns>
					virtual IntersectionTypes ComputeIntersect(Coordinate ^p1, Coordinate ^p2, Coordinate ^q1, Coordinate ^q2) abstract;

					/// <summary>
					/// 
					/// </summary>
					/// <returns></returns>
					virtual String ^ToString() override;



					/// <summary> 
					/// Returns the intIndex'th intersection point.
					/// </summary>
					/// <param name="intIndex">is 0 or 1.</param>
					/// <returns>The intIndex'th intersection point.</returns>
					virtual Coordinate ^GetIntersection(int intIndex);

					/// <summary>
					/// 
					/// </summary>
				protected:
					virtual void ComputeIntLineIndex();

					/// <summary> 
					/// Test whether a point is a intersection point of two line segments.
					/// Note that if the intersection is a line segment, this method only tests for
					/// equality with the endpoints of the intersection segment.
					/// It does not return true if the input point is internal to the intersection segment.
					/// </summary>
					/// <returns><c>true</c> if the input point is one of the intersection points.</returns>
				public:
					virtual bool IsIntersection(Coordinate ^pt);

					/// <summary> 
					/// Tests whether either intersection point is an interior point of one of the input segments.
					/// </summary>
					/// <returns>
					/// <c>true</c> if either intersection point is in the interior of one of the input segment.
					/// </returns>
					virtual bool IsInteriorIntersection();

					/// <summary>
					/// Tests whether either intersection point is an interior point of the specified input segment.
					/// </summary>
					/// <returns> 
					/// <c>true</c> if either intersection point is in the interior of the input segment.
					/// </returns>
					virtual bool IsInteriorIntersection(int inputLineIndex);



					/// <summary> 
					/// Computes the intIndex'th intersection point in the direction of
					/// a specified input line segment.
					/// </summary>
					/// <param name="segmentIndex">is 0 or 1.</param>
					/// <param name="intIndex">is 0 or 1.</param>
					/// <returns>
					/// The intIndex'th intersection point in the direction of the specified input line segment.
					/// </returns>
					virtual Coordinate ^GetIntersectionAlongSegment(int segmentIndex, int intIndex);

					/// <summary>
					/// Computes the index of the intIndex'th intersection point in the direction of
					/// a specified input line segment.
					/// </summary>
					/// <param name="segmentIndex">is 0 or 1.</param>
					/// <param name="intIndex">is 0 or 1.</param>
					/// <returns>
					/// The index of the intersection point along the segment (0 or 1).
					/// </returns>
					virtual int GetIndexAlongSegment(int segmentIndex, int intIndex);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="segmentIndex"></param>
				protected:
					virtual void ComputeIntLineIndex(int segmentIndex);

					/// <summary> 
					/// Computes the "edge distance" of an intersection point along the specified input line segment.
					/// </summary>
					/// <param name="segmentIndex">is 0 or 1.</param>
					/// <param name="intIndex">is 0 or 1.</param>
					/// <returns>The edge distance of the intersection point.</returns>
				public:
					virtual double GetEdgeDistance(int segmentIndex, int intIndex);

					#pragma region Properties



					/// <summary> 
					/// Tests whether the input geometries intersect.
					/// </summary>
					/// <returns><c>true</c> if the input geometries intersect.</returns>
					property bool HasIntersection
					{
						virtual bool get();
					}

					/// <summary>
					/// Returns the number of intersection points found.  This will be either 0, 1 or 2.
					/// </summary>
					property int IntersectionNum
					{
						virtual int get();
					}

					/// <summary>
					/// Gets the array of intersection points
					/// </summary>
					property array<Coordinate^> ^IntersectionPoints
					{
						array<Coordinate^> ^get();
					protected:
						void set(array<Coordinate^> ^value);
					}

					/// <summary>
					/// Gets or sets a two dimensional array of coordinates representing the input lines for the calculation
					/// </summary>
				protected:
					property array<Coordinate^, 2> ^InputLines
					{
						array<Coordinate^, 2> ^get();
						void set(array<Coordinate^, 2> ^value);
					}

					/// <summary>
					/// This is true if the intersection forms a line
					/// </summary>
					property bool IsCollinear
					{
						virtual bool get();
					}


					/// <summary>
					/// Gets Whether this is both propper and has an intersection
					/// </summary>
					property bool IsEndPoint
					{
						virtual bool get();
					}


					/// <summary>
					/// Tests whether an intersection is proper.
					/// The intersection between two line segments is considered proper if
					/// they intersect in a single point in the interior of both segments
					/// (e.g. the intersection is a single point and is not equal to any of the endpoints). 
					/// The intersection between a point and a line segment is considered proper
					/// if the point lies in the interior of the segment (e.g. is not equal to either of the endpoints).
					/// </summary>
					/// <returns><c>true</c>  if the intersection is proper.</returns>
				public:
					property bool IsProper
					{
						virtual bool get();
					protected:
						virtual void set(bool value);
					}

					/// <summary>
					/// Gets or sets the integer result
					/// </summary>
				protected:
					property IntersectionTypes Result
					{
						IntersectionTypes get();
						void set(IntersectionTypes value);
					}



					#pragma endregion
				};
			}
		}
	}
}
