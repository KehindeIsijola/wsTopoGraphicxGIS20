#pragma once

#include "Geometry.h"
#include "ILineString.h"
#include "GeometryFactory.h"
#include "Angle.h"
#include "Enums.h"
#include "Dimension.h"
#include "Coordinate.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Geometries { ref class ILineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFactory; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicLineString; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinate; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryComponentFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IEnvelope; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class Geometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPoint; } }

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
//using namespace System::Linq;
//using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>  
		/// Basic implementation of <c>LineString</c>.
		/// </summary>  
		[Serializable]
		public ref class LineString : Geometry, ILineString
		{
			#pragma region Variables

			/// <summary>
			/// Represents an empty <c>LineString</c>.
			/// </summary>
		public:
			static initonly ILineString ^Empty = (gcnew GeometryFactory())->CreateLineString(gcnew array<Coordinate^> { });

			/// <summary>  
			/// The points of this <c>LineString</c>.
			/// </summary>
		private:
			Generic::IList<Geometries::Coordinate^> ^_points;




			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// 
			/// </summary>
			/// <param name="points">
			/// The points of the linestring, or <c>null</c>
			/// to create the empty point. Consecutive points may not be equal.
			/// </param>
			/// <param name="factory"></param>
		public:
			LineString(Generic::IList<Geometries::Coordinate^> ^points, IGeometryFactory ^factory);

			/// <summary>
			/// Creates a new LineString using the default factory
			/// </summary>
			/// <param name="points">
			/// The points of the linestring, or <c>null</c>
			/// to create the empty point. Consecutive points may not be equal.
			/// </param>
			LineString(Generic::IList<Geometries::Coordinate^> ^points);


			/// <summary>
			/// Creates a new topologically complete LineString from a LineStringBase
			/// </summary>
			/// <param name="lineStringBase"></param>
			LineString(IBasicLineString ^lineStringBase);

			/// <summary>
			/// Constructor
			/// </summary>
			/// <param name="lineString">
			/// The points of the linestring, or <c>null</c>
			/// to create the empty point. Consecutive points may not be equal.
			/// </param>
			/// <param name="factory"></param>
			LineString(IBasicLineString ^lineString, IGeometryFactory ^factory);

			/* BEGIN ADDED BY MPAUL42: monoGIS team */




			/// <summary>
			/// Creates an empty linestring using the specified factory.
			/// </summary>
			/// <param name="factory">An IGeometryFactory to use when specifying this linestring.</param>
			LineString(IGeometryFactory ^factory);




			/* END ADDED BY MPAUL42: monoGIS team */

			/// <summary>
			/// Rather than using the factory trends, this will create a coordinate sequence by simply using the specified list of coordinates.
			/// </summary>
			/// <param name="coordinates">The list of coordinates to use as a new ICoordinateSequence</param>
			LineString(Generic::IEnumerable<Geometries::Coordinate^> ^coordinates);

			/// <summary>
			/// Rather than using the factory trends, this will create a coordinate sequence by simply using the specified list of coordinates.
			/// </summary>
			/// <param name="coordinates">The list of coordinates to use as a new ICoordinateSequence</param>
	//		LineString(IEnumerable<ICoordinate^> ^coordinates);


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Applys a given ICoordinateFilter to this LineString
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(ICoordinateFilter ^filter) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(IGeometryFilter ^filter) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(IGeometryComponentFilter ^filter) override;

			/// <summary>
			/// Performs a CompareTo opperation assuming that the specified object is a LineString
			/// </summary>
			/// <param name="o"></param>
			/// <returns></returns>
			virtual int CompareToSameClass(Object ^o) override;

			/// <summary>
			/// Returns the Envelope of this LineString
			/// </summary>
			/// <returns>An IEnvelope interface for the envelope containing this LineString</returns>
		protected:
			virtual IEnvelope ^ComputeEnvelopeInternal() override;



			/// <summary>
			/// Returns a copy of this ILineString
			/// </summary>
			/// <returns>A Copy of this ILineString</returns>
			virtual void OnCopy(Geometry ^copy) override;



			/// <summary>
			/// Tests the coordinates of this LineString against another geometry and returns true if they are identical.
			/// </summary>
			/// <param name="other"></param>
			/// <param name="tolerance"></param>
			/// <returns></returns>
		public:
			virtual bool EqualsExact(IGeometry ^other, double tolerance) override;

			/// <summary>
			/// Given the specified test point, this checks each segment, and will
			/// return the closest point on the specified segment.
			/// </summary>
			/// <param name="testPoint">The point to test.</param>
			/// <returns></returns>
			virtual Geometries::Coordinate ^ClosestPoint(Geometries::Coordinate ^testPoint) override;

			/// <summary>
			/// Returns the Nth coordinate of the coordinate sequence making up this LineString
			/// </summary>
			/// <param name="n"></param>
			/// <returns></returns>
			virtual Geometries::Coordinate ^GetCoordinateN(int n);

			/// <summary>
			/// Returns the N'th point as an Implementation of IPoint.  The specific
			/// implementation is just the TopoGraphicxGIS.Geometries.Point
			/// </summary>
			/// <param name="n"></param>
			/// <returns></returns>
			virtual IPoint ^GetPointN(int n);



			/// <summary>
			/// Returns true if the given point is a vertex of this <c>LineString</c>.
			/// </summary>
			/// <param name="pt">The <c>Coordinate</c> to check.</param>
			/// <returns><c>true</c> if <c>pt</c> is one of this <c>LineString</c>'s vertices.</returns>
			virtual bool IsCoordinate(Geometries::Coordinate ^pt);

			/// <summary>
			/// Tests other and returns true if other is a LineString
			/// </summary>
			/// <param name="other"></param>
			/// <returns></returns>
		protected:
			virtual bool IsEquivalentClass(IGeometry ^other) override;

			/// <summary> 
			/// Normalizes a <c>LineString</c>.  A normalized linestring
			/// has the first point which is not equal to it's reflected point
			/// less than the reflected point.
			/// </summary>
		public:
			virtual void Normalize() override;



			/// <summary>
			/// Calculates a new linestring representing a linestring that is offset by
			/// distance to the left.  Negative distances will be to the right.  The final
			/// LineString may be shorter or longer than the original.  Left is determined
			/// by the vector direction of the segment between the 0th and 1st points.
			/// Outside bends will be circular curves, rather than extended angles.
			/// </summary>
			/// <param name="distance">The double distance to create the offset LineString</param>
			/// <returns>A valid ILineString interface created from calculations performed on this LineString</returns>
			ILineString ^Offset(double distance);


			/// <summary>
			/// Creates a <see cref="LineString" /> whose coordinates are in the reverse order of this objects.
			/// </summary>
			/// <returns>A <see cref="LineString" /> with coordinates in the reverse order.</returns>
			virtual ILineString ^Reverse();



			#pragma endregion

			#pragma region Properties

			/* BEGIN ADDED BY MPAUL42: monoGIS team */
			/// <summary>
			/// Gets the value of the angle between the <see cref="StartPoint" />
			/// and the <see cref="EndPoint" />.
			/// </summary>
			property double Angle
			{
				virtual double get();
			}
			/* END ADDED BY MPAUL42: monoGIS team */

			/// <summary>
			/// Gets a MultiPoint geometry that contains the StartPoint and Endpoint
			/// </summary>
			property IGeometry ^Boundary
			{
				virtual IGeometry ^get() override;
			}

			/// <summary>
			/// Gets False if the LineString is closed, or Point (0) otherwise, representing the endpoints
			/// </summary>
			property Dimensions BoundaryDimension
			{
				virtual Dimensions get() override;
			}


			/// <summary>
			/// Gets the 0th coordinate
			/// </summary>
			property Geometries::Coordinate ^Coordinate
			{
				virtual Geometries::Coordinate ^get() override;
			}


			/// <summary>
			/// Gets a System.Array of the coordinates
			/// </summary>
			property Generic::IList<Geometries::Coordinate^> ^Coordinates
			{
				virtual Generic::IList<Geometries::Coordinate^> ^get() override;
				virtual void set(Generic::IList<Geometries::Coordinate^> ^value) override;

			}


			/// <summary>
			/// Gets the integer count of the number of points in this LineString
			/// </summary>
			/// <value></value>
			property int Count
			{
				virtual int get();
			}



			/// <summary>
			/// Gets the dimensionality of a Curve(1)
			/// </summary>
			property Dimensions Dimension
			{
				virtual Dimensions get() override;
			}

			/// <summary>
			/// Gets the point corresponding to NumPoints-1 and returns it as an IPoint interface
			/// </summary>
			property IPoint ^EndPoint
			{
				virtual IPoint ^get();
			}

			/// <summary>
			/// This will always contain Line, even if it is technically empty
			/// </summary>
			property FeatureTypes FeatureType
			{
				virtual FeatureTypes get() override;
			}

			/// <summary>
			/// Gets a string that says "LineString"
			/// </summary>
			property String ^GeometryType
			{
				virtual String ^get() override;
			}

			/// <summary>
			/// Gets a boolean that is true if the EndPoint is geometrically equal to the StartPoint in 2 Dimensions
			/// </summary>
			property bool IsClosed
			{
				virtual bool get();
			}


			/// <summary>
			/// Gets a boolean value that returns true if the count of points in this LineString is 0.
			/// </summary>
			property bool IsEmpty
			{
				virtual bool get() override;
			}

			/// <summary>
			/// Gets a boolean that is true if this LineString is both closed (has the same start and end point)
			/// and simple (does not self-intersect)
			/// </summary>
			property bool IsRing
			{
				virtual bool get();
			}

			/// <summary>
			/// Gets a boolean that is true if any part of this LineString intersects with itself
			/// </summary>
			property bool IsSimple
			{
				virtual bool get() override;
			}


			/// <summary>  
			/// Returns the length of this <c>LineString</c>
			/// </summary>
			/// <returns>The length of the polygon.</returns>
			property double Length
			{
				virtual double get() override;
			}

			/// <summary>
			/// Gets an integer count of the points.
			/// </summary>
			property int NumPoints
			{
				virtual int get() override;
			}




			/// <summary>
			/// Gets the 0 index point as a valid implementation of IPoint interface
			/// </summary>
			property IPoint ^StartPoint
			{
				virtual IPoint ^get();
			}

			/// <summary>
			/// Gets the ICoordinate that exists at the Nth index
			/// </summary>
			/// <param name="n"></param>
			/// <returns></returns>
			property Geometries::Coordinate ^default[int]
			{
				virtual Geometries::Coordinate ^get(int n);
				virtual void set(int n, Geometries::Coordinate ^value);
			}


			#pragma endregion











		};
	}
}
