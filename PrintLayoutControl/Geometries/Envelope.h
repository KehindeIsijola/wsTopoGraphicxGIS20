#pragma once

#include "Enums.h"
#include "Coordinate.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Serialization/SerializationFormatter.h"
#include "ILinearRing.h"
#include "ILineSegment.h"
#include "LineSegment.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/ExtensionMethods/InsufficientDimensionsException.h"
#include "IVectorD.h"
#include "Vector.h"
#include "IBasicGeometry.h"
#include "Geometry.h"
#include "IGeometry.h"
#include "CoordinateListSequence.h"
#include "LinearRing.h"
#include "IPolygon.h"
#include "Polygon.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Geometries { ref class IEnvelope; } }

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
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// Defines a rectangular region of the 2D coordinate plane.
		/// It is often used to represent the bounding box of a <c>Geometry</c>,
		/// e.g. the minimum and maximum x and y values of the <c>Coordinate</c>s.
		/// Notice that Envelopes support infinite or half-infinite regions, by using the values of
		/// <c>Double.PositiveInfinity</c> and <c>Double.NegativeInfinity</c>.
		/// When Envelope objects are created or initialized,
		/// the supplies extent values are automatically sorted into the correct order.    
		/// </summary>
		[Serializable, TypeConverter(ExpandableObjectConverter::typeid)]
		public ref class Envelope /*: IEnvelope*/
		{
			#pragma region Variables

		private:
			[Serialize("Min")]
			Coordinate ^_min; // contains X, Y, Z for minimum value in each dimension
			[Serialize("Max")]
			Coordinate ^_max; // contains maximum value in each dimenions

			#pragma endregion


			#pragma region Constructors

			/// <summary>
			/// This initializes the values without passing any coordinates and creates the default, 2D null envelope.
			/// </summary>
			void DoInit();

			/// <summary>
			/// This is an internal method forcing assignments to the internal coordinates
			/// </summary>
			/// <param name="min">The coordinate to use for the minimum in X, Y, Z etc.</param>
			/// <param name="max">The coordinate to use for the maximum in X, Y, Z etc.</param>
			void DoInit(Coordinate ^min, Coordinate ^max);

			/// <summary>
			/// Creates a null <c>Envelope</c>.
			/// </summary>
		public:
			Envelope();

			/// <summary>
			/// Creates an <c>Envelope</c> for a region defined by maximum and minimum values.
			/// </summary>
			/// <param name="x1">The first x-value.</param>
			/// <param name="x2">The second x-value.</param>
			/// <param name="y1">The first y-value.</param>
			/// <param name="y2">The second y-value.</param>
			Envelope(double x1, double x2, double y1, double y2);

			/// <summary>
			/// Creates an <c>Envelope</c> for a region defined by maximum and minimum values.
			/// </summary>
			/// <param name="x1">The first x-value.</param>
			/// <param name="x2">The second x-value.</param>
			/// <param name="y1">The first y-value.</param>
			/// <param name="y2">The second y-value.</param>
			/// <param name="z1">The first z-value.</param>
			/// <param name="z2">The second z-value.</param>
			Envelope(double x1, double x2, double y1, double y2, double z1, double z2);

			/// <summary>
			/// Creates an <c>Envelope</c> for a region defined by an Vector.IEnvelope
			/// </summary>
			/// <param name="inEnvelope">The IEnvelope to create an envelope from</param>
			Envelope(Envelope ^inEnvelope);

			/// <summary>
			/// Creates an <c>Envelope</c> for a region defined by two Coordinates.
			/// </summary>
			/// <param name="p1">The first Coordinate.</param>
			/// <param name="p2">The second Coordinate.</param>
			Envelope(Coordinate ^p1, Coordinate ^p2);

			/// <summary>
			/// Creates an <c>Envelope</c> for a region defined by a single Coordinate.
			/// </summary>
			/// <param name="p">The Coordinate.</param>
			Envelope(Coordinate ^p);

			/// <summary>
			/// This is a special constructor.  This will not fire the OnEnvelopeChanged
			/// event, and expects values to be ordered as:
			/// XMin, XMax, YMin, YMax, ZMin, ZMax, higher dimenions...
			/// This constructor
			/// </summary>
			/// <param name="mMax">The max M value</param>
			/// <param name="mMin">The minimum m value</param>
			/// <param name="extents">The ordinal extents.</param>
			Envelope(array<double> ^extents, double mMin, double mMax);

			/// <summary>
			/// This is a special constructor.  This will not fire the OnEnvelopeChanged
			/// event, and expects values to be ordered as:
			/// XMin, XMax, YMin, YMax, ZMin, ZMax, higher dimenions...
			/// This constructor sets M bounds to be 0.
			/// </summary>
			/// <param name="extents">The ordinal extents.</param>
			Envelope(array<double> ^extents);

			/// <summary>
			/// Initialize to a null <c>Envelope</c>.
			/// </summary>
			virtual void Init();

			/// <summary>
			/// Initialize an <c>Envelope</c> for a region defined by maximum and minimum values.
			/// </summary>
			/// <param name="x1">The first x-value.</param>
			/// <param name="x2">The second x-value.</param>
			/// <param name="y1">The first y-value.</param>
			/// <param name="y2">The second y-value.</param>
			virtual void Init(double x1, double x2, double y1, double y2);

			/// <summary>
			/// This will set all 3 dimensions.  Be warned, the Z dimensions are just place holders
			/// for any topology opperations and do not have any true functionality.  Whichever
			/// is smaller becomes the minimum and whichever is larger becomes the maximum.
			/// </summary>
			/// <param name="x1">An X coordinate </param>
			/// <param name="x2">Another X coordinate</param>
			/// <param name="y1">A Y coordinate</param>
			/// <param name="y2">Another Y coordinate</param>
			/// <param name="z1">A Z coordinate</param>
			/// <param name="z2">Another Z coordinate</param>
			virtual void Init(double x1, double x2, double y1, double y2, double z1, double z2);

			/// <summary>
			/// Initialize an Envelope of any dimension for a region defined by two Coordinates.
			/// The number of ordinates (dimension) of the coordinates must match.  M values
			/// will also be considered.
			/// </summary>
			/// <param name="p1">The first Coordinate.</param>
			/// <param name="p2">The second Coordinate.</param>
			virtual void Init(Coordinate ^p1, Coordinate ^p2);

			/// <summary>
			/// Initialize an <c>Envelope</c> for a region defined by a single Coordinate.
			/// </summary>
			/// <param name="p">The Coordinate.</param>
			virtual void Init(Coordinate ^p);

			/// <summary>
			/// Initialize an <c>Envelope</c> from an existing Envelope.
			/// </summary>
			/// <param name="env">The Envelope to initialize from.</param>
			virtual void Init(Envelope ^env);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a copy of the current envelope.
			/// </summary>
			/// <returns>An object satisfying ICloneable</returns>
			virtual Object ^Clone();

			/// <summary>
			/// Creates a copy of the current envelope.
			/// </summary>
			/// <returns>An IEnvelope Interface that is a duplicate of this envelope</returns>
			virtual Envelope ^Copy();
			virtual Envelope ^Envelope_Copy() sealed;// = Envelope::Copy;



			/// <summary>
			/// Makes this <c>Envelope</c> a "null" envelope.
			/// </summary>
			/// <remarks>Internaly, envelopes that vioate that sacred criteria of min being less than max
			/// will be counted as a null case</remarks>
			virtual void SetToNull();

				/// <summary>
				/// Calculates the area of this envelope.  Because the word Area,
				/// like Volume, is dimension specific, this method only looks
				/// at the X and Y ordinates, and requires at least 2 ordinates.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <returns>The 2D area as a double value.</returns>
			public:
				double Area(Envelope ^self);


				/// <summary>
				/// Gets a linear ring built clockwise around the border, starting from the TopLeft.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				ILinearRing ^Border(Envelope ^self);

				/// <summary>
				/// Gets an array of 4 line segments working clockwise from the top segment.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				array<LineSegment^> ^BorderSegments(Envelope ^self);

				/// <summary>
				/// Gets the minY, which is Y - Height.
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
				/// <returns></returns>
				double Bottom(Envelope ^self);

				/// <summary>
				/// Gets an ILineSegment from the top right corner to the bottom right corner
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				LineSegment ^BottomBorder(Envelope ^self);

				/// <summary>
				/// Gets the bottom left corner of this rectangle as a 2D coordinate.
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
				/// <returns>An <c>ICoordinate</c> at the lower left corner of this rectangle</returns>
				Coordinate ^BottomLeft(Envelope ^self);

				/// <summary>
				/// Gets the bottom right corner of this rectangle as a 2D coordinate
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
				/// <returns>An <c>ICoordinate</c> at the lower right corner of this rectangle</returns>
				Coordinate ^BottomRight(Envelope ^self);



				/// <summary>
				/// Gets the coordinate defining the center of this envelope
				/// in all of the dimensions of this envelope.
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> to find the center for</param>
				/// <returns>An ICoordinate</returns>
				Coordinate ^Center(Envelope ^self);


#pragma region Contains


				/// <summary>  
				/// Evaluates if the specified coordinate is found inside or on the border.
				/// This will test all the dimensions shared by both the envelope and point.
				/// </summary>                
				bool Contains(Envelope ^self, Coordinate ^p);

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
				bool Contains(Envelope ^self, double x, double y);

				/// <summary>  
				/// Returns true if the other <c>IEnvelope</c> is within this envelope in all dimensions.
				/// If the boundaries touch, this will true.  This will test the number of
				/// dimensions that is the smallest dimensionality.  This will ignore M values.
				/// </summary>
				/// <param name="envelope">The first envelope (this object when extending)</param>
				/// <param name="other"> the <c>Envelope</c> which this <c>Envelope</c> is being checked for containing.</param>
				/// <returns><c>true</c> if <c>other</c> is contained in this <c>Envelope</c>.</returns>
				bool Contains(Envelope ^envelope, Envelope ^other);
				bool Contains(Envelope ^other);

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
				double Distance(Envelope ^self, Envelope ^other);

				/// <summary>
				/// Sometimes only two dimensions are important, and the full dimensionality is not needed.
				/// The Distance 2D performs the same distance check but only in X and Y, regardless
				/// of how many dimensions exist in the envelopes.  Both envelopes should have at least
				/// two ordinates however.  (Not a criteria of the Distance() method)
				/// </summary>
				/// <param name="self">The first envelope (this object when extending)</param>
				/// <param name="other">The other envelope to calculate the distance to</param>
				/// <returns></returns>
				double Distance2D(Envelope ^self, Envelope ^other);

				/// <summary>
				/// Calculates the distance specifically in 3D, even if the envelope
				/// exists in higher dimensions.  The NumOrdinates of both envelopes
				/// must be at least 3.
				/// </summary>
				/// <param name="self">The first envelope (this object when extending)</param>
				/// <param name="other">The other envelope to calculate the distance to</param>
				/// <returns></returns>
				double Distance3D(Envelope ^self, Envelope ^other);

				// Actually calculates the distance, given the specified number of dimensions.
			private:
				double doDistance(Envelope ^self, Envelope ^other, int numDimensions);

#pragma endregion


#pragma region Expand

				/// <summary>
				/// Uses the specified distance to expand the envelope by that amount in all dimensions.
				/// </summary>
				/// <param name="self"></param>
				/// <param name="distance"></param>
			public:
				void ExpandBy(Envelope ^self, double distance);

				/// <summary>
				/// Uses the dimensions of the specified distances coordinate to
				/// specify the amount to expand the envelopes in each ordinate.
				/// This will apply the method to the minimum dimensions between
				/// the distances coordinate and this envelope.  (eg. A 2D 
				/// distances coordinate will not affect Z values in the envelope).
				/// </summary>
				/// <param name="self">The first envelope (this object when extending)</param>
				/// <param name="distances">The distance to expand the envelope.</param>
				void ExpandBy(Envelope ^self, Coordinate ^distances);

				/// <summary>
				/// Expands this envelope by a given distance in all directions.
				/// Both positive and negative distances are supported.
				/// </summary>
				/// <param name="self">The first envelope (this object when extending)</param>
				/// <param name="deltaX">The distance to expand the envelope along the the X axis.</param>
				/// <param name="deltaY">The distance to expand the envelope along the the Y axis.</param>
				void ExpandBy(Envelope ^self, double deltaX, double deltaY);

				/// <summary>
				/// Enlarges the boundary of the <c>Envelope</c> so that it contains (p).
				/// Does nothing if (p) is already on or within the boundaries.
				/// This executes to the minimum of dimensions between p and this envelope.
				/// </summary>
				/// <param name="self">The first envelope (this object when extending)</param>
				/// <param name="p">The Coordinate.</param>
				void ExpandToInclude(Envelope ^self, Coordinate ^p);

				/// <summary>
				/// Enlarges the boundary of the <c>Envelope</c> so that it contains
				/// (x,y). Does nothing if (x,y) is already on or within the boundaries.
				/// </summary>
				/// <param name="self">The first envelope (this object when extending)</param>
				/// <param name="x">The value to lower the minimum x to or to raise the maximum x to.</param>
				/// <param name="y">The value to lower the minimum y to or to raise the maximum y to.</param>
				void ExpandToInclude(Envelope ^self, double x, double y);

				/// <summary>
				/// Enlarges the boundary of the <c>Envelope</c> so that it contains
				/// <c>other</c>. Does nothing if <c>other</c> is wholly on or
				/// within the boundaries.
				/// </summary>
				/// <param name="self">The first envelope (this object when extending)</param>
				/// <param name="other">the <c>Envelope</c> to merge with.</param>        
				void ExpandToInclude(Envelope ^self, Envelope ^other);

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
				LineSegment ^Intersection(Envelope ^self, LineSegment ^segment);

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
				Envelope ^Intersection(Envelope ^self, Envelope ^env);

				/// <summary>
				/// Using an envelope intersection has some optimizations by checking against the envelope
				/// of the geometry.  In the worst case scenario, the envelope crops the geometry, and a new geometry is created.
				/// This will be much faster if the envelope contains the geometries envelope, however, simply returning
				/// the original geometry.
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
				/// <param name="geom">A geometric intersection against the area of this envelope</param>
				/// <returns>A geometry, cropped to the space of this envelope if necessary.</returns>
				IBasicGeometry ^Intersection(Envelope ^self, IBasicGeometry ^geom);

				/// <summary>  
				/// Check if the point <c>p</c> overlaps (lies inside) the region of this <c>Envelope</c>.
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
				/// <param name="p"> the <c>Coordinate</c> to be tested.</param>
				/// <returns><c>true</c> if the point overlaps this <c>Envelope</c>.</returns>
				bool Intersects(Envelope ^self, Coordinate ^p);

				/// <summary>  
				/// Check if the point <c>(x, y)</c> overlaps (lies inside) the region of this <c>Envelope</c>.
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
				/// <param name="x"> the x-ordinate of the point.</param>
				/// <param name="y"> the y-ordinate of the point.</param>
				/// <returns><c>true</c> if the point overlaps this <c>Envelope</c>.</returns>
				bool Intersects(Envelope ^self, double x, double y);


				/// <summary>
				/// This should only be used if the Intersection is not actually required because it uses the Intersection method
				/// and returns false if the return value is null.
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
				/// <param name="segment">The segment to be tested against this envelope.</param>
				/// <returns>The line segment to compare against.</returns>
				bool Intersects(Envelope ^self, ILineSegment ^segment);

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
				bool Intersects(Envelope ^self, Envelope ^other);
				bool Intersects(Envelope ^other);
				/// <summary>
				/// Test the point q to see whether it intersects the Envelope
				/// defined by p1-p2.
				/// </summary>
				/// <param name="p1">One extremal point of the envelope.</param>
				/// <param name="p2">Another extremal point of the envelope.</param>
				/// <param name="q">Point to test for intersection.</param>
				/// <returns><c>true</c> if q intersects the envelope p1-p2.</returns>
				static bool Intersects(Coordinate ^p1, Coordinate ^p2, Coordinate ^q);

				/// <summary>
				/// Test the envelope defined by p1-p2 for intersection
				/// with the envelope defined by q1-q2
				/// </summary>
				/// <param name="p1">One extremal point of the envelope Point.</param>
				/// <param name="p2">Another extremal point of the envelope Point.</param>
				/// <param name="q1">One extremal point of the envelope Q.</param>
				/// <param name="q2">Another extremal point of the envelope Q.</param>
				/// <returns><c>true</c> if Q intersects Point</returns>
				static bool Intersects(Coordinate ^p1, Coordinate ^p2, Coordinate ^q1, Coordinate ^q2);


#pragma endregion


				/// <summary>
				/// Gets the left value for this rectangle.  This should be the
				/// X coordinate, but is added for clarity.
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
				/// <returns></returns>
				double Left(Envelope ^self);



				/// <summary>
				/// Gets an ILineSegment from the bottom left to the top left corners
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> that is being extended by this method</param>
				LineSegment ^LeftBorder(Envelope ^self);

#pragma region Overlaps

				/// <summary>
				/// Overlaps is defined as intersecting, but having some part of each envelope that is also outside
				/// of the other envelope.  Therefore it would amount to saying "Intersects And Not Contains And Not Within"
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <param name="other"></param>
				/// <returns></returns>
				bool Overlaps(Envelope ^self, Envelope ^other);
				bool Overlaps(Envelope ^other);



				/// <summary>
				/// For a point, or coordinate, this is a degenerate case and
				/// will simply perform an intersection test instead.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <param name="p"></param>
				/// <returns></returns>
				bool Overlaps(Envelope ^self, Coordinate ^p);

				/// <summary>
				/// For a point, or coordinate, this is a degenerate case and
				/// will simply perform an intersection test instead.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <param name="x">The x coordinate</param>
				/// <param name="y">The y coordinate</param>
				/// <returns>Boolean, true if the specified point intersects with this envelope</returns>
				bool Overlaps(Envelope ^self, double x, double y);


#pragma endregion

				/// <summary>
				/// Gets the right value, which is X + Width.
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
				/// <returns></returns>
				double Right(Envelope ^self);



				/// <summary>
				/// Gets an ILineSegment from the bottom right corner to the bottom left corner
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				LineSegment ^RightBorder(Envelope ^self);



#pragma region SetCenter


				/// <summary>
				/// Moves the envelope to the indicated coordinate.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <param name="center">The new center coordinate.</param>
				void SetCenter(Envelope ^self, Coordinate ^center);


				/// <summary>
				/// Resizes the envelope to the indicated point.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <param name="width">The new width.</param>
				/// <param name="height">The new height.</param>
				void SetCenter(Envelope ^self, double width, double height);



				/// <summary>
				/// Moves and resizes the current envelope.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <param name="center">The new centre coordinate.</param>
				/// <param name="width">The new width.</param>
				/// <param name="height">The new height.</param>
				void SetCenter(Envelope ^self, Coordinate ^center, double width, double height);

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
				void SetCenter(Envelope ^self, Coordinate ^center, Coordinate ^size);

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
				void SetExtents(Envelope ^self, double minX, double minY, double minZ, double maxX, double maxY, double maxZ);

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
				void SetExtents(Envelope ^self, double minX, double minY, double maxX, double maxY);

				/// <summary>
				/// Gets the maxY value, which should be Y.
				/// </summary>
				/// <param name="self">The <c>IEnvelope</c> that this calculation is for.</param>
				/// <returns>The double value representing the Max Y value of this rectangle</returns>
				double Top(Envelope ^self);

#pragma endregion

				/// <summary>
				/// Gets a floating point version of the 2D Rectangular extensts.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				System::Drawing::RectangleF ^ToRectangleF(Envelope ^self);



#pragma region

				/// <summary>
				/// Translates this envelope by given amounts in the X and Y direction.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <param name="shiftX">The amount to translate along the X axis.</param>
				/// <param name="shiftY">The amount to translate along the Y axis.</param>
				void Translate(Envelope ^self, double shiftX, double shiftY);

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
				void Translate(Envelope ^self, Coordinate ^shift);

#pragma endregion


				/// <summary>
				/// Converts this envelope into a linear ring.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <returns>A Linear ring describing the border of this envelope.</returns>
				ILinearRing ^ToLinearRing(Envelope ^self);

				/// <summary>
				/// Gets an ILineSegment from the top left to the top right corners
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				ILineSegment ^TopBorder(Envelope ^self);


				/// <summary>
				/// Calculates the TopLeft 2D coordinate from this envelope.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <returns></returns>
				Coordinate ^TopLeft(Envelope ^self);





				/// <summary>
				/// Technically an Evelope object is not actually a geometry.
				/// This creates a polygon from the extents.
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <returns>A Polygon, which technically qualifies as an IGeometry</returns>
				IPolygon ^ToPolygon(Envelope ^self);



				/// <summary>
				/// Calcualte the TopRight 2D Coordinate from this envelope
				/// </summary>
				/// <param name="self">The IEnvelope to use with this method</param>
				/// <returns>An ICoordinate in the position of maximum X, Maximum Y</returns>
				Coordinate ^TopRight(Envelope ^self);

#pragma region Union


				/// <summary>
				/// Returns a new envelope that is a copy of this envelope, but modified
				/// to include the specified coordinate.
				/// </summary>
				Envelope ^Union(Envelope ^self, Coordinate ^coord);



				/// <summary>
				/// Calculates the union of the current box and the given box.
				/// </summary>
				Envelope ^Union(Envelope ^self, Envelope ^box);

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
				void Zoom(Envelope ^self, double percent);


			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets the minimum coordinate
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Coordinate ^Minimum
			{
				virtual Coordinate ^get() sealed;
			}

			/// <summary>
			/// Gets the maximum coordinate
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Coordinate ^Maximum
			{
				virtual Coordinate ^get() sealed;
			}


			/// <summary>
			/// Gets the number of ordinates for this envelope.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property int NumOrdinates
			{
				virtual int get() sealed;
			}


			/// <summary>
			/// Returns <c>true</c> if this <c>Envelope</c> is a "null" envelope.
			/// </summary>
			/// <returns>
			/// <c>true</c> if this <c>Envelope</c> is uninitialized
			/// or is the envelope of the empty point.
			/// </returns>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsNull
			{
				virtual bool get();
			}


			/// <summary>
			/// Specifies that this is in fact an envelope
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property GeometryTypes GeometryType
			{
				virtual GeometryTypes get();
			}



			/// <summary>
			/// Gets or sets the difference between the maximum and minimum y values.
			/// Setting this will only change the _yMin value (leaving the top alone)
			/// </summary>
			/// <returns>max y - min y, or 0 if this is a null <c>Envelope</c>.</returns>
			/// <remarks>To resemble the precedent set by the dot net framework controls, this is left as a property</remarks>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property double Height
			{
				/*virtual*/ double get();
				/*virtual*/ void set(double value);
			}


			/// <summary>
			/// Gets or Sets the difference between the maximum and minimum x values.
			/// Setting this will change only the Maximum X value, and leave the minimum X alone
			/// </summary>
			/// <returns>max x - min x, or 0 if this is a null <c>Envelope</c>.</returns>
			/*[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]*/
			property double Width
			{
				/*virtual*/ double get();
				/*virtual*/ void set(double value);
			}



			/// <summary>
			/// Gets or sets the Left extent of the envelope, keeping the width the same.
			/// In the precedent set by controls, envelopes support an X value and a width.
			/// The X value represents the Minimum.X coordinate for this envelope.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property double X
			{
				/*virtual*/ double get();
				/*virtual*/ void set(double value);
			}

			/// <summary>
			/// Gets or sets the Y coordinate for the top of the envelope.  (YMax)
			/// In the precedent set by controls, envelopes support a Y value and a height.
			/// the Y value represents the Top of the envelope, (Maximum.Y) and the Height
			/// represents the span between Maximum and Minimum Y.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property double Y
			{
				/*virtual*/ double get();
				/*virtual*/ void set(double value);
			}
			/// <summary>
			/// Gets the Horizontal boundaries in geographic coordinates
			/// </summary>
			[Category("Range"), Description("Gets the Horizontal boundaries in geographic coordinates")]
			property String ^BoundsX
			{
				String ^get();
			}

			/// <summary>
			/// Gets the vertical boundaries in geographic coordinates
			/// </summary>
			[Category("Range"), Description("Gets the Horizontal boundaries in geographic coordinates")]
			property String ^BoundsY
			{
				String ^get();
			}

			#pragma endregion



			/// <summary>
			/// Generates a string form of this envelope.
			/// </summary>
			/// <returns></returns>
			/// <remarks>This should not be an extension method because it overrides ToString.</remarks>
			virtual String ^ToString() override;



			#pragma region Events

			/// <summary>
			/// Occurs when there is a basic change in the envelope.
			/// </summary>
			virtual event EventHandler ^EnvelopeChanged;

			/// <summary>
			/// Fires the EnvelopeChanged event
			/// </summary>
		protected:
			void OnEnvelopeChanged();

			#pragma endregion
		};
	}
}
