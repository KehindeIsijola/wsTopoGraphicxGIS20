#pragma once
#include "../IEnvelope.h"
#include "../ILinearRing.h"
#include "../ILineSegment.h"
#include "../LineSegment.h"
#include "InsufficientDimensionsException.h"
#include "../IVectorD.h"
#include "../Vector.h"
#include "../Envelope.h"
#include "../IBasicGeometry.h"
#include "../Geometry.h"
#include "../IGeometry.h"
#include "../CoordinateListSequence.h"
#include "../LinearRing.h"
#include "../IPolygon.h"
#include "../Polygon.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Geometries { ref class IEnvelope; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class ILinearRing; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class ILineSegment; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicGeometry; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IPolygon; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/12/2009 7:11:21 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Runtime::CompilerServices;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// My concept for the Envelope is that there are several methods that are derived calculations.  These are
		/// so straight forward that it is unlikey that "new" implementations of those derived values will be needed
		/// or wanted.  However, we want lots of different kinds of things to be able to "become" an envelope
		/// with a minimum of fuss.
		/// </summary>
		[ExtensionAttribute]
		public ref class EnvelopeEM sealed abstract
		{

			/// <summary>
			/// Calculates the area of this envelope.  Because the word Area,
			/// like Volume, is dimension specific, this method only looks
			/// at the X and Y ordinates, and requires at least 2 ordinates.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <returns>The 2D area as a double value.</returns>
		public:
			[ExtensionAttribute]
			static double Area(IEnvelope ^self);







			/// <summary>
			/// Gets a linear ring built clockwise around the border, starting from the TopLeft.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			[ExtensionAttribute]
			static ILinearRing ^Border(IEnvelope ^self);

			/// <summary>
			/// Gets an array of 4 line segments working clockwise from the top segment.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			[ExtensionAttribute]
			static array<ILineSegment^> ^BorderSegments(IEnvelope ^self);

			/// <summary>
			/// Gets the minY, which is Y - Height.
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
			/// <returns></returns>
			[ExtensionAttribute]
			static double Bottom(IEnvelope ^self);

			/// <summary>
			/// Gets an ILineSegment from the top right corner to the bottom right corner
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			[ExtensionAttribute]
			static ILineSegment ^BottomBorder(IEnvelope ^self);

			/// <summary>
			/// Gets the bottom left corner of this rectangle as a 2D coordinate.
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
			/// <returns>An <c>ICoordinate</c> at the lower left corner of this rectangle</returns>
			[ExtensionAttribute]
			static Coordinate ^BottomLeft(IEnvelope ^self);

			/// <summary>
			/// Gets the bottom right corner of this rectangle as a 2D coordinate
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
			/// <returns>An <c>ICoordinate</c> at the lower right corner of this rectangle</returns>
			[ExtensionAttribute]
			static Coordinate ^BottomRight(IEnvelope ^self);



			/// <summary>
			/// Gets the coordinate defining the center of this envelope
			/// in all of the dimensions of this envelope.
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> to find the center for</param>
			/// <returns>An ICoordinate</returns>
			[ExtensionAttribute]
			static Coordinate ^Center(IEnvelope ^self);


			#pragma region Contains


			/// <summary>  
			/// Evaluates if the specified coordinate is found inside or on the border.
			/// This will test all the dimensions shared by both the envelope and point.
			/// </summary>                
			[ExtensionAttribute]
			static bool Contains(IEnvelope ^self, Coordinate ^p);

			/// <summary>  
			/// Returns <c>true</c> if the given point lies in or on the envelope.
			/// </summary>
			/// <param name="self">The IEnvelope that this is for</param>
			/// <param name="x"> the x-coordinate of the point which this <c>Envelope</c> is
			/// being checked for containing.</param>
			/// <param name="y"> the y-coordinate of the point which this <c>Envelope</c> is
			/// being checked for containing.</param>
			/// <returns><c>true</c> if <c>(x, y)</c> lies in the interior or
			/// on the boundary of this <c>Envelope</c>.</returns>
			[ExtensionAttribute]
			static bool Contains(IEnvelope ^self, double x, double y);

			/// <summary>  
			/// Returns true if the other <c>IEnvelope</c> is within this envelope in all dimensions.
			/// If the boundaries touch, this will true.  This will test the number of
			/// dimensions that is the smallest dimensionality.  This will ignore M values.
			/// </summary>
			/// <param name="envelope">The first envelope (this object when extending)</param>
			/// <param name="other"> the <c>Envelope</c> which this <c>Envelope</c> is being checked for containing.</param>
			/// <returns><c>true</c> if <c>other</c> is contained in this <c>Envelope</c>.</returns>
			[ExtensionAttribute]
			static bool Contains(IEnvelope ^envelope, IEnvelope ^other);

			#pragma endregion

			#pragma region Distance

			/// <summary> 
			/// Computes the distance between this and another Envelope.
			/// The distance between overlapping Envelopes is 0.  Otherwise, the
			/// distance is the hyper Euclidean distance between the closest points.
			/// M values are ignored, but every dimension is considered, up to
			/// the minimum of the number of ordinates between the two envelopes.
			/// Use Distance with a dimension specified to force 2D distance calculations.
			/// </summary>
			/// <param name="self">The first envelope (this object when extending)</param>
			/// <param name="other">The other envelope to calculate the distance to</param>
			/// <returns>The distance between this and another <c>Envelope</c>.</returns>
			/// <remarks>Null cases produce a distance of -1</remarks>
			[ExtensionAttribute]
			static double Distance(IEnvelope ^self, IEnvelope ^other);

			/// <summary>
			/// Sometimes only two dimensions are important, and the full dimensionality is not needed.
			/// The Distance 2D performs the same distance check but only in X and Y, regardless
			/// of how many dimensions exist in the envelopes.  Both envelopes should have at least
			/// two ordinates however.  (Not a criteria of the Distance() method)
			/// </summary>
			/// <param name="self">The first envelope (this object when extending)</param>
			/// <param name="other">The other envelope to calculate the distance to</param>
			/// <returns></returns>
			[ExtensionAttribute]
			static double Distance2D(IEnvelope ^self, IEnvelope ^other);

			/// <summary>
			/// Calculates the distance specifically in 3D, even if the envelope
			/// exists in higher dimensions.  The NumOrdinates of both envelopes
			/// must be at least 3.
			/// </summary>
			/// <param name="self">The first envelope (this object when extending)</param>
			/// <param name="other">The other envelope to calculate the distance to</param>
			/// <returns></returns>
			[ExtensionAttribute]
			static double Distance3D(IEnvelope ^self, IEnvelope ^other);

			// Actually calculates the distance, given the specified number of dimensions.
		private:
			[ExtensionAttribute]
			static double doDistance(IEnvelope ^self, IEnvelope ^other, int numDimensions);

			#pragma endregion


			#pragma region Expand

			/// <summary>
			/// Uses the specified distance to expand the envelope by that amount in all dimensions.
			/// </summary>
			/// <param name="self"></param>
			/// <param name="distance"></param>
		public:
			[ExtensionAttribute]
			static void ExpandBy(IEnvelope ^self, double distance);

			/// <summary>
			/// Uses the dimensions of the specified distances coordinate to
			/// specify the amount to expand the envelopes in each ordinate.
			/// This will apply the method to the minimum dimensions between
			/// the distances coordinate and this envelope.  (eg. A 2D 
			/// distances coordinate will not affect Z values in the envelope).
			/// </summary>
			/// <param name="self">The first envelope (this object when extending)</param>
			/// <param name="distances">The distance to expand the envelope.</param>
			[ExtensionAttribute]
			static void ExpandBy(IEnvelope ^self, Coordinate ^distances);

			/// <summary>
			/// Expands this envelope by a given distance in all directions.
			/// Both positive and negative distances are supported.
			/// </summary>
			/// <param name="self">The first envelope (this object when extending)</param>
			/// <param name="deltaX">The distance to expand the envelope along the the X axis.</param>
			/// <param name="deltaY">The distance to expand the envelope along the the Y axis.</param>
			[ExtensionAttribute]
			static void ExpandBy(IEnvelope ^self, double deltaX, double deltaY);

			/// <summary>
			/// Enlarges the boundary of the <c>Envelope</c> so that it contains (p).
			/// Does nothing if (p) is already on or within the boundaries.
			/// This executes to the minimum of dimensions between p and this envelope.
			/// </summary>
			/// <param name="self">The first envelope (this object when extending)</param>
			/// <param name="p">The Coordinate.</param>
			[ExtensionAttribute]
			static void ExpandToInclude(IEnvelope ^self, Coordinate ^p);

			/// <summary>
			/// Enlarges the boundary of the <c>Envelope</c> so that it contains
			/// (x,y). Does nothing if (x,y) is already on or within the boundaries.
			/// </summary>
			/// <param name="self">The first envelope (this object when extending)</param>
			/// <param name="x">The value to lower the minimum x to or to raise the maximum x to.</param>
			/// <param name="y">The value to lower the minimum y to or to raise the maximum y to.</param>
			[ExtensionAttribute]
			static void ExpandToInclude(IEnvelope ^self, double x, double y);

			/// <summary>
			/// Enlarges the boundary of the <c>Envelope</c> so that it contains
			/// <c>other</c>. Does nothing if <c>other</c> is wholly on or
			/// within the boundaries.
			/// </summary>
			/// <param name="self">The first envelope (this object when extending)</param>
			/// <param name="other">the <c>Envelope</c> to merge with.</param>        
			[ExtensionAttribute]
			static void ExpandToInclude(IEnvelope ^self, IEnvelope ^other);

			#pragma endregion




			#pragma region Intersect

			/// <summary>
			/// Returns the intersection of the specified segment with this bounding box.  If there is no intersection,
			/// then this returns null.  If the intersection is a corner, then the LineSegment will be degenerate,
			/// that is both the coordinates will be the same.  Otherwise, the segment will be returned so that the 
			/// direction is the same as the original segment.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <param name="segment">The LineSegment to intersect.</param>
			/// <returns>An ILineSegment that is cropped to fit within the bounding box.</returns>
			[ExtensionAttribute]
			static ILineSegment ^Intersection(IEnvelope ^self, ILineSegment ^segment);

			/// <summary>
			/// Finds an envelope that represents the intersection between this
			/// envelope and the specified <c>IEnvelope</c>.  The number of dimensions of the
			/// returned envelope is the maximum of the NumOrdinates between the two envelopes,
			/// since a 2D envelope will only constrain a cube in 2 dimensions, and allow the
			/// z bounds to remain unaltered.
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
			/// <param name="env">An <c>IEnvelope</c> to compare against</param>
			/// <returns>an <c>IEnvelope</c> that bounds the intersection area</returns>
			[ExtensionAttribute]
			static IEnvelope ^Intersection(IEnvelope ^self, IEnvelope ^env);

			/// <summary>
			/// Using an envelope intersection has some optimizations by checking against the envelope
			/// of the geometry.  In the worst case scenario, the envelope crops the geometry, and a new geometry is created.
			/// This will be much faster if the envelope contains the geometries envelope, however, simply returning
			/// the original geometry.
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
			/// <param name="geom">A geometric intersection against the area of this envelope</param>
			/// <returns>A geometry, cropped to the space of this envelope if necessary.</returns>
			[ExtensionAttribute]
			static IBasicGeometry ^Intersection(IEnvelope ^self, IBasicGeometry ^geom);

			/// <summary>  
			/// Check if the point <c>p</c> overlaps (lies inside) the region of this <c>Envelope</c>.
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
			/// <param name="p"> the <c>Coordinate</c> to be tested.</param>
			/// <returns><c>true</c> if the point overlaps this <c>Envelope</c>.</returns>
			[ExtensionAttribute]
			static bool Intersects(IEnvelope ^self, Coordinate ^p);

			/// <summary>  
			/// Check if the point <c>(x, y)</c> overlaps (lies inside) the region of this <c>Envelope</c>.
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
			/// <param name="x"> the x-ordinate of the point.</param>
			/// <param name="y"> the y-ordinate of the point.</param>
			/// <returns><c>true</c> if the point overlaps this <c>Envelope</c>.</returns>
			[ExtensionAttribute]
			static bool Intersects(IEnvelope ^self, double x, double y);


			/// <summary>
			/// This should only be used if the Intersection is not actually required because it uses the Intersection method
			/// and returns false if the return value is null.
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
			/// <param name="segment">The segment to be tested against this envelope.</param>
			/// <returns>The line segment to compare against.</returns>
			[ExtensionAttribute]
			static bool Intersects(IEnvelope ^self, ILineSegment ^segment);

			/// <summary> 
			/// Tests for intersection (any overlap) between the two envelopes.  In cases of unequal
			/// dimensions, the smaller dimension is used (e.g., if a 2D rectangle doesn't intersect
			/// a cube in its own plane, this would return false.)
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
			/// <param name="other"> the <c>Envelope</c> which this <c>Envelope</c> is
			/// being checked for overlapping.
			/// </param>
			/// <returns>        
			/// <c>true</c> if the <c>Envelope</c>s overlap.
			/// </returns>
			[ExtensionAttribute]
			static bool Intersects(IEnvelope ^self, IEnvelope ^other);


			#pragma endregion


			/// <summary>
			/// Gets the left value for this rectangle.  This should be the
			/// X coordinate, but is added for clarity.
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
			/// <returns></returns>
			[ExtensionAttribute]
			static double Left(IEnvelope ^self);



			/// <summary>
			/// Gets an ILineSegment from the bottom left to the top left corners
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
			[ExtensionAttribute]
			static ILineSegment ^LeftBorder(IEnvelope ^self);

			#pragma region Overlaps

			/// <summary>
			/// Overlaps is defined as intersecting, but having some part of each envelope that is also outside
			/// of the other envelope.  Therefore it would amount to saying "Intersects And Not Contains And Not Within"
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <param name="other"></param>
			/// <returns></returns>
			[ExtensionAttribute]
			static bool Overlaps(IEnvelope ^self, IEnvelope ^other);



			/// <summary>
			/// For a point, or coordinate, this is a degenerate case and
			/// will simply perform an intersection test instead.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <param name="p"></param>
			/// <returns></returns>
			[ExtensionAttribute]
			static bool Overlaps(IEnvelope ^self, Coordinate ^p);

			/// <summary>
			/// For a point, or coordinate, this is a degenerate case and
			/// will simply perform an intersection test instead.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <param name="x">The x coordinate</param>
			/// <param name="y">The y coordinate</param>
			/// <returns>Boolean, true if the specified point intersects with this envelope</returns>
			[ExtensionAttribute]
			static bool Overlaps(IEnvelope ^self, double x, double y);


			#pragma endregion

			/// <summary>
			/// Gets the right value, which is X + Width.
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
			/// <returns></returns>
			[ExtensionAttribute]
			static double Right(IEnvelope ^self);



			/// <summary>
			/// Gets an ILineSegment from the bottom right corner to the bottom left corner
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			[ExtensionAttribute]
			static ILineSegment ^RightBorder(IEnvelope ^self);



			#pragma region SetCenter


			/// <summary>
			/// Moves the envelope to the indicated coordinate.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <param name="center">The new center coordinate.</param>
			[ExtensionAttribute]
			static void SetCenter(IEnvelope ^self, Coordinate ^center);


			/// <summary>
			/// Resizes the envelope to the indicated point.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <param name="width">The new width.</param>
			/// <param name="height">The new height.</param>
			[ExtensionAttribute]
			static void SetCenter(IEnvelope ^self, double width, double height);



			/// <summary>
			/// Moves and resizes the current envelope.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <param name="center">The new centre coordinate.</param>
			/// <param name="width">The new width.</param>
			/// <param name="height">The new height.</param>
			[ExtensionAttribute]
			static void SetCenter(IEnvelope ^self, Coordinate ^center, double width, double height);

			/// <summary>
			/// This handles setting the center and scale in N dimensions.  The size is equivalent to the
			/// span in each dimension, while the center is the central position in each dimension.  The
			/// envelope will have values in each dimension where either the existing envelope or both the
			/// specified center and size values have been specified.  If only the existing envelope
			/// and a size is specified for dimension 3, for example, the existing center will be used.
			/// </summary>
			/// <param name="self">The envelope to modify</param>
			/// <param name="center">The center position.  This can also be null.</param>
			/// <param name="size">The size (or span) in each dimension.  This can also be null.</param>
			[ExtensionAttribute]
			static void SetCenter(IEnvelope ^self, Coordinate ^center, Coordinate ^size);

			#pragma endregion

			#pragma region SetExtents

			/// <summary>
			/// Despite the naming of the extents, this will force the larger of the two x values
			/// to become Xmax etc.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <param name="minX">An X coordinate</param>
			/// <param name="minY">A Y coordinate</param>
			/// <param name="minZ">A Z coordinate</param>
			/// <param name="maxX">Another X coordinate</param>
			/// <param name="maxY">Another Y coordinate</param>
			/// <param name="maxZ">Another Z coordinate</param>
			[ExtensionAttribute]
			static void SetExtents(IEnvelope ^self, double minX, double minY, double minZ, double maxX, double maxY, double maxZ);

			/// <summary>
			/// The two dimensional overload for consistency with other code.
			/// Despite the names, this will force the smallest X coordinate given
			/// to become maxX.  
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <param name="minX">An X coordinate</param>
			/// <param name="minY">A Y coordinate</param>
			/// <param name="maxX">Another X coordinate</param>
			/// <param name="maxY">Another Y coordinate</param>
			[ExtensionAttribute]
			static void SetExtents(IEnvelope ^self, double minX, double minY, double maxX, double maxY);

			/// <summary>
			/// Gets the maxY value, which should be Y.
			/// </summary>
			/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
			/// <returns>The double value representing the Max Y value of this rectangle</returns>
			[ExtensionAttribute]
			static double Top(IEnvelope ^self);

			#pragma endregion

			/// <summary>
			/// Gets a floating point version of the 2D Rectangular extensts.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			[ExtensionAttribute]
			static System::Drawing::RectangleF ^ToRectangleF(IEnvelope ^self);



			#pragma region

			/// <summary>
			/// Translates this envelope by given amounts in the X and Y direction.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <param name="shiftX">The amount to translate along the X axis.</param>
			/// <param name="shiftY">The amount to translate along the Y axis.</param>
			[ExtensionAttribute]
			static void Translate(IEnvelope ^self, double shiftX, double shiftY);

			/// <summary>
			/// Translates the envelope by given amounts up to the minimum dimension between
			/// the envelope and the shift coordinate.  (e.g., A 2D envelope will only
			/// be shifted in 2 dimensions because it has no Z, while a 2D coordinate
			/// can only shift a cube based on the X and Y positions, leaving the Z 
			/// info alone.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <param name="shift"></param>
			/// <remarks>This does nothing to a "NULL" envelope</remarks>
			[ExtensionAttribute]
			static void Translate(IEnvelope ^self, Coordinate ^shift);

			#pragma endregion


			/// <summary>
			/// Converts this envelope into a linear ring.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <returns>A Linear ring describing the border of this envelope.</returns>
			[ExtensionAttribute]
			static ILinearRing ^ToLinearRing(IEnvelope ^self);

			/// <summary>
			/// Gets an ILineSegment from the top left to the top right corners
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			[ExtensionAttribute]
			static ILineSegment ^TopBorder(IEnvelope ^self);


			/// <summary>
			/// Calculates the TopLeft 2D coordinate from this envelope.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <returns></returns>
			[ExtensionAttribute]
			static Coordinate ^TopLeft(IEnvelope ^self);





			/// <summary>
			/// Technically an Evelope object is not actually a geometry.
			/// This creates a polygon from the extents.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <returns>A Polygon, which technically qualifies as an IGeometry</returns>
			[ExtensionAttribute]
			static IPolygon ^ToPolygon(IEnvelope ^self);



			/// <summary>
			/// Calcualte the TopRight 2D Coordinate from this envelope
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <returns>An ICoordinate in the position of maximum X, Maximum Y</returns>
			[ExtensionAttribute]
			static Coordinate ^TopRight(IEnvelope ^self);

			#pragma region Union


			/// <summary>
			/// Returns a new envelope that is a copy of this envelope, but modified
			/// to include the specified coordinate.
			/// </summary>
			[ExtensionAttribute]
			static IEnvelope ^Union(IEnvelope ^self, Coordinate ^coord);



			/// <summary>
			/// Calculates the union of the current box and the given box.
			/// </summary>
			[ExtensionAttribute]
			static IEnvelope ^Union(IEnvelope ^self, IEnvelope ^box);

			#pragma endregion

			/// <summary>
			/// Changes the envelope extent by the specified amount relative
			/// to it's current extent in that dimension (preserving the aspect ratio).
			/// So Zoom(10) on a 100 unit wide envelope creates a 110 unit wide envlope,
			/// while Zoom(-10) on a 100 unit wide envelope creates a 90 unit wide envelope.
			/// Zoom(-100) on an envelope makes it 100% smaller, or effectively a point.
			/// Tragically, a point cannot be "zoomed" back in, so a check should be used
			/// to ensure that the envelope is not currently a point before attempting
			/// to zoom in.
			/// </summary>
			/// <param name="self">The IEnvelope that this zoom method modifies</param>
			/// <param name="percent"> 
			/// Positive 50 makes the envelope 50% larger
			/// Negative 50 makes the envelope 50% smaller
			/// </param>
			/// <example> 
			///  perCent = -50 compact the envelope a 50% (make it smaller).
			///  perCent = 200 enlarge envelope by 2.
			/// </example>
			[ExtensionAttribute]
			static void Zoom(IEnvelope ^self, double percent);

		};
	}
}
