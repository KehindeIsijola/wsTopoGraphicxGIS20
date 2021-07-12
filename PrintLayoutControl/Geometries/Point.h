#pragma once

#include "Geometry.h"
#include "IPoint.h"
#include "GeometryFactory.h"
#include "Enums.h"
#include "Dimension.h"
#include "Envelope.h"
#include "Coordinate.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFactory; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinate; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPoint; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryComponentFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class Geometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class Envelope; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }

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
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// Basic implementation of Point.
		/// </summary>
		[Serializable]
		public ref class Point : Geometry, IPoint
		{
			#pragma region Private Variables

		private:
			int _recordNumber = 0;

			static constexpr Coordinate ^EmptyCoordinate = nullptr;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a null point with X = 0, Y = 0, which can have its properties set later.
			/// </summary>
		public:
			Point();

			/// <summary>
			/// Creates a null point with X = 0, Y = 0 but using the specified factory for
			/// precision and SRID stuff.
			/// </summary>
			/// <param name="factory">The factory to use when creating this geometry.</param>
			Point(IGeometryFactory ^factory);


			/// <summary>
			/// Initializes a new instance of the Point class.
			/// </summary>
			/// <param name="coordinate">The coordinate used for create this <see cref="Point" />.</param>
			/// <remarks>
			/// For create this <see cref="Geometry"/> is used a standard <see cref="GeometryFactory"/> 
			/// with <see cref="PrecisionModel" /> <c> == </c> <see cref="PrecisionModels.Floating"/>.
			/// </remarks>
			Point(Coordinate ^coordinate);

			/// <summary>
			/// Initializes a new instance of the Point class.
			/// </summary>
			/// <param name="coordinate">The coordinate used for create this <see cref="Point" />.</param>
			/// <remarks>
			/// For create this <see cref="Geometry"/> is used a standard <see cref="GeometryFactory"/> 
			/// with <see cref="PrecisionModel" /> <c> == </c> <see cref="PrecisionModels.Floating"/>.
			/// </remarks>
			Point(ICoordinate ^coordinate);


			/// <summary>
			/// Constructs a <c>Point</c> with the given coordinate.
			/// </summary>
			/// <param name="coordinate">
			/// Contains the single coordinate on which to base this <c>Point</c>,
			/// or <c>null</c> to create the empty point.
			/// </param>
			/// <param name="factory"></param>
			Point(Coordinate ^coordinate, IGeometryFactory ^factory);

			/// <summary>
			/// Initializes a new instance of the Point class.
			/// </summary>
			/// <param name="x">The x coordinate.</param>
			/// <param name="y">The y coordinate.</param>
			/// <param name="z">The z coordinate.</param>
			/// /// <remarks>
			/// For create this <see cref="Geometry"/> is used a standard <see cref="GeometryFactory"/> 
			/// with <see cref="PrecisionModel" /> <c> set to </c> <see cref="PrecisionModels.Floating"/>.
			/// </remarks>
			Point(double x, double y, double z);

			/// <summary>
			/// Initializes a new instance of the Point class.
			/// </summary>
			/// <param name="x">The x coordinate.</param>
			/// <param name="y">The y coordinate.</param>
			/// /// <remarks>
			/// For create this <see cref="Geometry"/> is used a standard <see cref="GeometryFactory"/> 
			/// with <see cref="PrecisionModel" /> <c> set to </c> <see cref="PrecisionModels.Floating"/>.
			/// </remarks>
			Point(double x, double y);



			#pragma endregion


			#pragma region Public Fields



			/// <summary>
			/// Represents an empty <c>Point</c>.
			/// </summary>
			static initonly IPoint ^Empty = (gcnew GeometryFactory())->CreatePoint(EmptyCoordinate);

			/// <summary>  
			/// The <c>Coordinate</c> wrapped by this <c>Point</c>.
			/// </summary>
		private:
			Coordinate ^_coordinate;


			#pragma endregion


			#pragma region Methods

			/// <summary>
			/// Performs an operation with or on this <c>Geometry</c>'s
			/// coordinates. If you are using this method to modify the point, be sure
			/// to call GeometryChanged() afterwards. Note that you cannot use this
			/// method to
			/// modify this Geometry if its underlying CoordinateSequence's Get method
			/// returns a copy of the Coordinate, rather than the actual Coordinate stored
			/// (if it even stores Coordinates at all).
			/// </summary>
			/// <param name="filter">The filter to apply to this <c>Geometry</c>'s coordinates</param>
		public:
			virtual void Apply(ICoordinateFilter ^filter) override;

			/// <summary>
			/// Performs an operation with or on this <c>Geometry</c> and its
			/// subelement <c>Geometry</c>s (if any).
			/// Only GeometryCollections and subclasses
			/// have subelement Geometry's.
			/// </summary>
			/// <param name="filter">
			/// The filter to apply to this <c>Geometry</c> (and
			/// its children, if it is a <c>GeometryCollection</c>).
			/// </param>
			virtual void Apply(IGeometryFilter ^filter) override;

			/// <summary>
			/// Performs an operation with or on this Geometry and its
			/// component Geometry's. Only GeometryCollections and
			/// Polygons have component Geometry's; for Polygons they are the LinearRings
			/// of the shell and holes.
			/// </summary>
			/// <param name="filter">The filter to apply to this <c>Geometry</c>.</param>
			virtual void Apply(IGeometryComponentFilter ^filter) override;


			/// <summary>
			/// Creates a copy of this Point with the same factory
			/// specifications and values.
			/// </summary>
			/// <returns></returns>
		protected:
			virtual void OnCopy(Geometry ^copy) override;


			/// <summary>
			/// Returns whether this <c>Geometry</c> is greater than, equal to,
			/// or less than another <c>Geometry</c> having the same class.
			/// </summary>
			/// <param name="other">A <c>Geometry</c> having the same class as this <c>Geometry</c>.</param>
			/// <returns>
			/// A positive number, 0, or a negative number, depending on whether
			/// this object is greater than, equal to, or less than <c>o</c>, as
			/// defined in "Normal Form For Geometry" in the NTS Technical
			/// Specifications.
			/// </returns>
		public:
			virtual int CompareToSameClass(Object ^other) override;


			/// <summary>
			/// Given the specified test point, this returns the closest point in this geometry.
			/// </summary>
			/// <param name="testPoint"></param>
			/// <returns></returns>
			virtual Coordinate ^ClosestPoint(Coordinate ^testPoint) override;



			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
		protected:
			virtual IEnvelope ^ComputeEnvelopeInternal() override;

			/// <summary>
			/// Calculates the vector distance.  (This is a 2D opperation)
			/// </summary>
			/// <param name="coord">Any valid implementation of the ICoordinate Interface</param>
			/// <returns>The Euclidean distance between two points {Sqrt((X2 - X1)^2 + (Y2 - Y1)^2)</returns>
		public:
			double Distance(Coordinate ^coord);

			/// <summary>
			/// Returns the distance that is appropriate for N dimensions.  In otherwords, if this point is
			/// three dimensional, then all three dimensions will be used for calculating the distance.
			/// </summary>
			/// <param name="coordinate">The coordinate to compare to this coordinate</param>
			/// <returns>A double valued distance measure that is invariant to the number of coordinates</returns>
			/// <exception cref="CoordinateMismatchException">The number of dimensions does not match between the points.</exception>
			double HyperDistance(Coordinate ^coordinate);

			/// <summary>
			/// Tests to see if the X coordinate and Y coordinate are the same between this point and the
			/// specified Coordinate
			/// </summary>
			/// <param name="coord">Any valid implementation of the ICoordinate Interface</param>
			/// <returns>True if the coordinates are equal, false otherwise</returns>
			bool Equals2D(Coordinate ^coord);

			/// <summary>
			/// Tests to see if the X, Y, and Z coordinate are the same between this point and the
			/// specified Coordinate
			/// </summary>
			/// <param name="coord">Any valid implementation of the ICoordinate Interface</param>
			/// <returns>True if the coordinates are equal, false otherwise</returns>
			bool Equals3D(Coordinate ^coord);


			/// EqualsExact
			/// <summary>
			/// Returns true if the two <c>Geometry</c>s are exactly equal,
			/// up to a specified tolerance.
			/// Two Geometries are exactly within a tolerance equal iff:
			/// they have the same class,
			/// they have the same values of Coordinates,
			/// within the given tolerance distance, in their internal
			/// Coordinate lists, in exactly the same order.
			/// If this and the other <c>Geometry</c>s are
			/// composites and any children are not <c>Geometry</c>s, returns
			/// false.
			/// </summary>
			/// <param name="other">The <c>Geometry</c> with which to compare this <c>Geometry</c></param>
			/// <param name="tolerance">Distance at or below which two Coordinates will be considered equal.</param>
			/// <returns>
			/// <c>true</c> if this and the other <c>Geometry</c>
			/// are of the same class and have equal internal data.
			/// </returns>
			virtual bool EqualsExact(IGeometry ^other, double tolerance) override;



			/// Normalize
			/// <summary>
			/// Converts this <c>Geometry</c> to normal form (or 
			/// canonical form ). Normal form is a unique representation for <c>Geometry</c>
			/// s. It can be used to test whether two <c>Geometry</c>s are equal
			/// in a way that is independent of the ordering of the coordinates within
			/// them. Normal form equality is a stronger condition than topological
			/// equality, but weaker than pointwise equality. The definitions for normal
			/// form use the standard lexicographical ordering for coordinates. "Sorted in
			/// order of coordinates" means the obvious extension of this ordering to
			/// sequences of coordinates.  This does nothing for points.
			/// </summary>
			virtual void Normalize() override;

			/// <summary>
			/// Gets or sets the double value of the specific ordinate 
			/// </summary>
			/// <param name="index"></param>
			/// <returns></returns>
			property double default[int]
			{
				double get(int index);
				void set(int index, double value);
			}



			#pragma endregion


			#pragma region Properties




			/// Boundary
			/// <summary>  
			/// Returns the boundary, or the empty point if this <c>Geometry</c>
			/// is empty. For a discussion of this function, see the OpenGIS Simple
			/// Features Specification. As stated in SFS Section 2.1.13.1, "the boundary
			/// of a Geometry is a set of Geometries of the next lower dimension."
			/// </summary>
			/// <returns>The closure of the combinatorial boundary of this <c>Geometry</c>.</returns>
			property IGeometry ^Boundary
			{
				virtual IGeometry ^get() override;
			}


			/// <summary> 
			/// Returns the dimension of this <c>Geometry</c>s inherent boundary.
			/// </summary>
			/// <returns>    
			/// The dimension of the boundary of the class implementing this
			/// interface, whether or not this object is the empty point. Returns
			/// <c>Dimension.False</c> if the boundary is the empty point.
			/// </returns>
			property Dimensions BoundaryDimension
			{
				virtual Dimensions get() override;
			}



			/// Coordinate
			/// <summary>
			/// Returns a vertex of this Geometry
			/// </summary>
			property Coordinate ^Coordinate
			{
				virtual Coordinate ^get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property IList<Coordinate^> ^Coordinates
			{
				virtual IList<Coordinate^> ^get() override;
				virtual void set(IList<Coordinate^> ^value) override;

			}



			/// Dimension
			/// <summary>
			/// Gets or sets the TopoGraphicxGIS.Geometries.Dimensions of this Geometry.
			/// </summary>
			property Dimensions Dimension
			{
				virtual Dimensions get() override;
			}

			/// <summary>
			/// Gets the number of ordinates that are being used by the underlying coordinate for 
			/// this point.
			/// </summary>
			property int NumOrdinates
			{
				virtual int get() sealed;
			}

			/// <summary>
			/// Creates an array of ordinate values that is the size of NumDimensions.  This 
			/// will not include an M value.
			/// </summary>
			/// <returns>An Array of double values, with one value for each ordinate.</returns>
			array<double> ^ToArray();

			/// <summary>
			/// Envelope containing this
			/// </summary>
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get() sealed new;
			}


			/// <summary>
			/// This will always contain points, even if it is technically empty
			/// </summary>
			property FeatureTypes FeatureType
			{
				virtual FeatureTypes get() override;
			}

			/// <summary>
			/// returns Point
			/// </summary>
			property String ^GeometryType
			{
				virtual String ^get() override;
			}





			/// IsEmpty
			/// <summary>
			/// Returns whether or not the set of points in this geometry is empty
			/// </summary>
			property bool IsEmpty
			{
				virtual bool get() override;
			}

			/// IsSimple
			/// <summary>
			/// Returns false if the Geometry not simple.  Subclasses provide their own definition 
			/// of "simple". If this Geometry is empty, returns true. In general, the SFS specifications
			/// of simplicity seem to follow the following rule: A Geometry is simple if the only 
			/// self-intersections are at boundary points.  For all empty Geometrys, IsSimple==true.
			/// </summary>
			property bool IsSimple
			{
				virtual bool get() override;
			}

			/// IsValid
			/// <summary>
			/// Tests the validity of this Geometry.  Subclasses provide their own definition of "valid"
			/// </summary>
			property bool IsValid
			{
				virtual bool get() override;
			}

			/// <summary>
			/// The measure coordinate
			/// </summary>
			property double M
			{
				virtual double get();
				virtual void set(double value);
			}

			/// <summary>
			/// The integer number of points.  In this case it is either 1 or 0 if the point is empty.
			/// </summary>
			property int NumPoints
			{
				virtual int get() override;
			}

			/// <summary>
			/// Gets or sets the ordinates directly as an array of double values for this point.
			/// </summary>
			property array<double> ^Values
			{
				virtual array<double> ^get() sealed;
				virtual void set(array<double> ^value) sealed;
			}

			/// <summary>
			/// This is an optional recordnumber index, used specifically for Shapefile points.
			/// </summary>
			property int RecordNumber
			{
				int get();
				void set(int value);
			}


			/// <summary>
			/// The X coordinate
			/// </summary>        
			property double X
			{
				virtual double get();
				virtual void set(double value);
			}

			/// <summary>
			/// The Y coordinate
			/// </summary>        
			property double Y
			{
				virtual double get();
				virtual void set(double value);
			}

			/// <summary>
			/// The Z coordinate
			/// </summary>        
			property double Z
			{
				virtual double get();
				virtual void set(double value);
			}




			#pragma endregion










		};
	}
}
