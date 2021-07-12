#pragma once

#include "ILineSegment.h"
#include "Angle.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Geometries { ref class ILineSegmentBase; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class ILineSegment; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class Envelope; } }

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
using namespace System::Text;
//using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;


namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary> 
		/// Represents a line segment defined by two <c>Coordinate</c>s.
		/// Provides methods to compute various geometric properties
		/// and relationships of line segments.
		/// This class is designed to be easily mutable (to the extent of
		/// having its contained points public).
		/// This supports a common pattern of reusing a single LineSegment
		/// object as a way of computing segment properties on the
		/// segments defined by arrays or lists of <c>Coordinate</c>s.
		/// </summary>    
		[Serializable]
		public ref class LineSegment : ILineSegment
		{
		private:
			Coordinate ^_p0, ^_p1;

			/// <summary>
			/// returns the one of the ICoordinate that defines this linesegment
			/// </summary>
		public:
			property Coordinate ^P1
			{
				virtual Coordinate ^get();
				virtual void set(Coordinate ^value);
			}

			/// <summary>
			/// returns the Coordinate representing the first ICoordinate 
			/// </summary>
			property Coordinate ^cP1
			{
				virtual Coordinate ^get();
			}

			/// <summary>
			/// returns the ICoordianteBase defining the second endpoint of the segment
			/// </summary>
			property Coordinate ^P0
			{
				virtual Coordinate ^get();
				virtual void set(Coordinate ^value);
			}

			/// <summary>
			/// returns a Coordinate representing the second endpoint of the segment
			/// </summary>
			property Coordinate ^CP0
			{
				virtual Coordinate ^get();
			}

			/// <summary>
			/// Creates an instance of LineSegment from two coordiantes
			/// </summary>
			/// <param name="p0">The first point of the segment</param>
			/// <param name="p1">The second point of the segment</param>
			LineSegment(Coordinate ^p0, Coordinate ^p1);

			/// <summary>
			/// Creates a new instance of a LineSegment which implements
			/// ILineSegment and ILineSegmentBase from an ILineSegmentBase
			/// </summary>
			/// <param name="ls"></param>
			LineSegment(ILineSegmentBase ^ls);

			/// <summary>
			/// Creates a new instance of a LineSegment which implements
			/// ILineSegment and ILineSegmentBase
			/// </summary>
			LineSegment();

			/// <summary>
			/// Retrieves the i'th coordiante.  Since there are only two,
			/// i can be either 0 or 1.
			/// </summary>
			/// <param name="i">Integer, specifies the coordiante</param>
			/// <returns>A topologically complete ICoordinate</returns>
			virtual Coordinate ^GetCoordinate(int i);

			/// <summary>
			/// Defines a new LineSegment based on the previous line segment
			/// </summary>
			/// <param name="ls">The ILineSegmentBase</param>
			virtual void SetCoordinates(ILineSegmentBase ^ls);

			/// <summary>
			/// Sets the new coordinates using the ICoordinate interfaces specified
			/// </summary>
			/// <param name="p0">The first endpoint</param>
			/// <param name="p1">The second endpoint</param>
			virtual void SetCoordinates(Coordinate ^p0, Coordinate ^p1);

			/// <summary>
			/// Computes the length of the line segment.
			/// </summary>
			/// <returns>The length of the line segment.</returns>
			property double Length
			{
				virtual double get();
			}

			/// <summary> 
			/// Tests whether the segment is horizontal.
			/// </summary>
			/// <returns><c>true</c> if the segment is horizontal.</returns>
			property bool IsHorizontal
			{
				virtual bool get();
			}

			/// <summary>
			/// Tests whether the segment is vertical.
			/// </summary>
			/// <returns><c>true</c> if the segment is vertical.</returns>
			property bool IsVertical
			{
				virtual bool get();
			}

			/// <summary> 
			/// Determines the orientation of a LineSegment relative to this segment.
			/// The concept of orientation is specified as follows:
			/// Given two line segments A and L,
			/// A is to the left of a segment L if A lies wholly in the
			/// closed half-plane lying to the left of L
			/// A is to the right of a segment L if A lies wholly in the
			/// closed half-plane lying to the right of L
			/// otherwise, A has indeterminate orientation relative to L. This
			/// happens if A is collinear with L or if A crosses the line determined by L.
			/// </summary>
			/// <param name="seg">The <c>LineSegment</c> to compare.</param>
			/// <returns>
			/// 1 if <c>seg</c> is to the left of this segment,        
			/// -1 if <c>seg</c> is to the right of this segment,
			/// 0 if <c>seg</c> has indeterminate orientation relative to this segment.
			/// </returns>
			virtual int OrientationIndex(ILineSegmentBase ^seg);

			/// <summary> 
			/// Reverses the direction of the line segment.
			/// </summary>
			virtual void Reverse();

			/// <summary> 
			/// Puts the line segment into a normalized form.
			/// This is useful for using line segments in maps and indexes when
			/// topological equality rather than exact equality is desired.
			/// </summary>
			virtual void Normalize();

			/// <returns> 
			/// The angle this segment makes with the x-axis (in radians).
			/// </returns>
			property double Angle
			{
				virtual double get();
			}

			/// <summary> 
			/// Computes the distance between this line segment and another one.
			/// </summary>
			/// <param name="ls"></param>
			/// <returns></returns>
			virtual double Distance(ILineSegmentBase ^ls);

			/// <summary> 
			/// Computes the distance between this line segment and a point.
			/// </summary>
			virtual double Distance(Coordinate ^p);

			/// <summary> 
			/// Computes the perpendicular distance between the (infinite) line defined
			/// by this line segment and a point.
			/// </summary>
			/// <param name="p"></param>
			/// <returns></returns>
			virtual double DistancePerpendicular(Coordinate ^p);

			/// <summary>
			/// Compute the projection factor for the projection of the point p
			/// onto this <c>LineSegment</c>. The projection factor is the constant k
			/// by which the vector for this segment must be multiplied to
			/// equal the vector for the projection of p.
			/// </summary>
			/// <param name="p"></param>
			/// <returns></returns>
			virtual double ProjectionFactor(Coordinate ^p);

			/// <summary> 
			/// Compute the projection of a point onto the line determined
			/// by this line segment.
			/// Notice that the projected point
			/// may lie outside the line segment.  If this is the case,
			/// the projection factor will lie outside the range [0.0, 1.0].
			/// </summary>
			/// <param name="p"></param>
			/// <returns></returns>
			virtual Coordinate ^Project(Coordinate ^p);

			/// <summary> 
			/// Project a line segment onto this line segment and return the resulting
			/// line segment.  The returned line segment will be a subset of
			/// the target line line segment.  This subset may be null, if
			/// the segments are oriented in such a way that there is no projection.
			/// Notice that the returned line may have zero length (i.e. the same endpoints).
			/// This can happen for instance if the lines are perpendicular to one another.
			/// </summary>
			/// <param name="seg">The line segment to project.</param>
			/// <returns>The projected line segment, or <c>null</c> if there is no overlap.</returns>
			virtual ILineSegment ^Project(ILineSegmentBase ^seg);

			/// <summary> 
			/// Computes the closest point on this line segment to another point.
			/// </summary>
			/// <param name="p">The point to find the closest point to.</param>
			/// <returns>
			/// A Coordinate which is the closest point on the line segment to the point p.
			/// </returns>
			virtual Coordinate ^ClosestPoint(Coordinate ^p);

			/// <summary>
			/// Computes the closest points on a line segment.
			/// </summary>
			/// <param name="line"></param>
			/// <returns>
			/// A pair of Coordinates which are the closest points on the line segments.
			/// </returns>
			virtual array<Coordinate^> ^ClosestPoints(ILineSegmentBase ^line);

			/// <summary>
			/// Computes an intersection point between two segments, if there is one.
			/// There may be 0, 1 or many intersection points between two segments.
			/// If there are 0, null is returned. If there is 1 or more, a single one
			/// is returned (chosen at the discretion of the algorithm).  If
			/// more information is required about the details of the intersection,
			/// the {RobustLineIntersector} class should be used.
			/// </summary>
			/// <param name="line"></param>
			/// <returns> An intersection point, or <c>null</c> if there is none.</returns>
			virtual Coordinate ^Intersection(ILineSegmentBase ^line);


			/// <summary>
			/// Performs an intersection of this line segment with the specified envelope
			/// </summary>
			/// <param name="inEnvelope">The envelope to compare against</param>
			/// <returns>An ILineSegment, or null if there is no intersection.</returns>
			virtual ILineSegment ^Intersection(Envelope ^inEnvelope) sealed;

			/// <summary>
			/// Determines if any portion of this segment intersects the specified extent.
			/// </summary>
			/// <param name="inEnvelope">The</param>
			/// <returns>Boolean, true if this line segment intersects the specified envelope</returns>
			virtual bool Intersects(Envelope ^inEnvelope) sealed;


			/// <summary>  
			/// Returns <c>true</c> if <c>o</c> has the same values for its points.
			/// </summary>
			/// <param name="o">A <c>LineSegment</c> with which to do the comparison.</param>
			/// <returns>
			/// <c>true</c> if <c>o</c> is a <c>LineSegment</c>
			/// with the same values for the x and y ordinates.
			/// </returns>
			virtual bool Equals(Object ^o) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
			static bool operator == (LineSegment ^obj1, ILineSegmentBase ^obj2);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
			static bool operator != (LineSegment ^obj1, ILineSegmentBase ^obj2);

			/// <summary>
			/// Compares this object with the specified object for order.
			/// Uses the standard lexicographic ordering for the points in the LineSegment.
			/// </summary>
			/// <param name="o">
			/// The <c>LineSegment</c> with which this <c>LineSegment</c>
			/// is being compared.
			/// </param>
			/// <returns>
			/// A negative integer, zero, or a positive integer as this <c>LineSegment</c>
			/// is less than, equal to, or greater than the specified <c>LineSegment</c>.
			/// </returns>
			virtual int CompareTo(Object ^o);

			/// <summary>
			/// Returns <c>true</c> if <c>other</c> is
			/// topologically equal to this LineSegment (e.g. irrespective
			/// of orientation).
			/// </summary>
			/// <param name="other">
			/// A <c>LineSegment</c> with which to do the comparison.
			/// </param>
			/// <returns>
			/// <c>true</c> if <c>other</c> is a <c>LineSegment</c>
			/// with the same values for the x and y ordinates.
			/// </returns>
			virtual bool EqualsTopologically(ILineSegmentBase ^other);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;

			/// <summary>
			/// Return HashCode.
			/// </summary>
			virtual int GetHashCode() override;
		};

	}
}
