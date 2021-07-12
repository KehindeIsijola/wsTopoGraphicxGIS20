#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinate; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class LineSegment; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class Angle; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMatrixD; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPoint; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ILineSegment; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMatrix4; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWinGeoProc.Topology
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in September, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// Contains a magnitude and direction
		/// Supports more fundamental calculations than LineSegment, rather than topological functions
		/// </summary>
		public ref class Vector : Coordinate
		{
			#pragma region Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new empty vector
			/// </summary>
		public:
			Vector();

			/// <summary>
			/// Creates a new instance of a vector where the X, Y and Z terms are the same as the 
			/// specified coordinate.
			/// </summary>
			/// <param name="coord">The ICoordinate to use</param>
			Vector(Coordinate ^coord);

			/// <summary>
			/// Creates a new vector from the Point, assuming the tail of the vector is the origin
			/// </summary>
			/// <param name="inPoint">The Point to create a vector from</param>
			Vector(ICoordinate ^inPoint);

			/// <summary>
			/// Creates a new vector from a line segment, assuming that the direction is from the start point to the end point
			/// </summary>
			/// <param name="inLineSegment">A Topology.LineSegment object to turn into a vector</param>
			Vector(LineSegment ^inLineSegment);

			/// <summary>
			/// Creates a vector that points from the start coordinate to the end coordinate and
			/// uses the distance between the two coordinates to form its length.
			/// </summary>
			/// <param name="startCoord">The start coordinate</param>
			/// <param name="endCoord">The end coordinate for the vector</param>
			Vector(Coordinate ^startCoord, Coordinate ^endCoord);

			/// <summary>
			/// Creates a mathematical vector from X1, Y1 to X2, Y2
			/// </summary>
			/// <param name="x1">Double, The X coordinate of the start point for the vector</param>
			/// <param name="y1">Double, The Y coordinate of the start point for the vector </param>
			/// <param name="z1">Double, the Z coordinate of the start point for the vector</param>
			/// <param name="x2">Double, The X coordinate of the end point for the vector</param>
			/// <param name="y2">Double, The Y coordinate of the end point for the vector</param>
			/// <param name="z2">Double, the Z coordinate of the end point for the vector</param>
			Vector(double x1, double y1, double z1, double x2, double y2, double z2);

			/// <summary>
			/// Creates a mathemtacal vector from the origin to the x, y, z coordinates
			/// </summary>
			/// <param name="x">Double, the X coordinate from the origin</param>
			/// <param name="y">Double, the Y coordinate from the origin</param>
			/// <param name="z">Double, the Z coordinate from the origin</param>
			Vector(double x, double y, double z);

			/// <summary>
			/// Creates a mathematical vector from the origin with the new magnitude and directions specified
			/// </summary>
			/// <param name="newMagnitude">Double, the length of the vector</param>
			/// <param name="theta">The angle in the x-y plane</param>
			/// <param name="phi">The angle in the z direction</param>
			Vector(double newMagnitude, Angle theta, Angle phi);

			/// <summary>
			/// Creates a mathematical vector in the X-Y plane with angle Theta
			/// </summary>
			/// <param name="newMagnitude">Double, The magnitude of the vector</param>
			/// <param name="theta">Angle, The direction measured counterclockwise from Positive X Axis </param>
			Vector(double newMagnitude, Angle theta);

			/// <summary>
			/// Creates a new vector from a vector that can be longer or shorter than 3 ordinates.
			/// If an X, Y or Z value is not specified, it will become 0.  Values greater than 
			/// the Z ordinate are lost.
			/// </summary>
			/// <param name="vect"></param>
			Vector(Vector ^vect);

			/// <summary>
			/// Creates a new vector based on the first three values on the first row of the
			/// matrix.  This is useful for working with the result of a transformation matrix.
			/// </summary>
			/// <param name="mat">An IMatrixD that should represent the vector</param>
			Vector(IMatrixD ^mat);

		private:
			void RemoveNan();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// The Euclidean distance from the origin to the tip of the 3 dimensional vector
			/// Setting the magntiude won't change the direction.
			/// </summary>
		public:
			property double Length
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Returns the magnitude of the projection of the vector onto the base.X-Y plane
			/// Setting this magnitude will not affect Z, which should be adjusted separately
			/// </summary>
			property double Length2D
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Obtains the angle above the X-Y plane.  Positive towards positive Z.
			/// Values are in radians from -Pi/2 to Pi/2
			/// Setting this value when no magnitude exists results in a unit vector with angle phi in the X direction.
			/// </summary>
			property double Phi
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Represents the angle in the X-Y plane.  0 along the positive X axis, and increasing counterclockwise
			/// Values are in Radians.  Setting this value when no X-Y magnitude exists results in a unit vector
			/// between X and Y, but does not affect Z, so you may have something other than a unit vector in 3-D.
			/// Set theta before phi in order to obtain a unit vector in 3-D space.
			/// </summary>
			property double Theta
			{
				double get();
				void set(double value);
			}

			#pragma endregion

			#pragma region Methods

			#pragma region Non Static Methods

			#pragma region -------------------- Add ---------------------------------

			/// <summary>
			/// Adds each of the elements of V to the elements of this vector
			/// </summary>
			/// <param name="v">Vector, the vector to add to this vector</param>
			/// <returns>A vector result from the addition</returns>
			Vector ^Add(Vector ^v);

			#pragma endregion

			/// <summary>
			/// Returns the square of the distance of the vector without taking the square root
			/// This is the same as doting the vector with itself
			/// </summary>
			/// <returns>Double, the square of the distance between the vectors</returns>
			double Norm2();

			/// <summary>
			/// Rotates the vector about the X axis as though the tail of the vector were at the origin
			/// </summary>
			/// <param name="degrees">The angle in degrees to rotate counter-clockwise when looking at the origin from the positive axis.</param>
			/// <returns>A new Vector that has been rotated</returns>
			virtual Vector ^RotateX(double degrees);

			/// <summary>
			/// Rotates the vector about the Y axis as though the tail of the vector were at the origin
			/// </summary>
			/// <param name="degrees">The angle in degrees to rotate counter-clockwise when looking at the origin from the positive axis.</param>
			/// <returns>A new Vector that has been rotated</returns>
			virtual Vector ^RotateY(double degrees);


			/// <summary>
			/// Rotates the vector about the Z axis as though the tail of the vector were at the origin
			/// </summary>
			/// <param name="degrees">The angle in degrees to rotate counter-clockwise when looking at the origin from the positive axis.</param>
			/// <returns>A new Vector that has been rotated</returns>
			virtual Vector ^RotateZ(double degrees);

			/// <summary>
			/// Assuming the vector starts at the origin of 0,0,0, this function returns
			/// a Point representing the tip of the vector.
			/// </summary>
			IPoint ^ToPoint();

			/// <summary>
			/// Returns a new segment from this vector, where the StartPoint is 0, 0, 0
			/// and the End Point is the tip of this vector
			/// </summary>
			/// <returns></returns>
			ILineSegment ^ToLineSegment();

			/// <summary>
			/// Returns an ICoordinate from this vector, where the X, Y and Z value match the values in this vector
			/// </summary>
			/// <returns>an ICoordinate, where the X, Y and Z value match the values in this vector</returns>
			Coordinate ^ToCoordinate();


			/// <summary>
			/// Transforms a point that has 3 dimensions by multiplying it by the 
			/// specified 3 x 3 matrix in the upper left, but treats the 
			/// bottom row as supplying the translation coordinates.
			/// </summary>
			/// <param name="transformMatrix"></param>
			/// <returns></returns>
			Vector ^TransformCoordinate(IMatrix4 ^transformMatrix);


			/// <summary>
			/// Rotations and transformations work by applying matrix mathematics,
			/// so this creates a 1 x 4 version of this vector.  The 4th value 
			/// is always 1, and allows for the translation terms to work.
			/// </summary>
			/// <returns></returns>
			IMatrixD ^ToMatrix();

			#pragma region -------------------- Subtract --------------------------------

			/// <summary>
			/// Subtracts each element of V from each element of this vector
			/// </summary>
			/// <param name="v">Vector, the vector to subtract from this vector</param>
			/// <returns>A vector result from the subtraction</returns>
			Vector ^Subtract(Vector ^v);

			#pragma endregion

			#pragma region -------------------- NORMALIZE ----------------------------

			/// <summary>
			/// Normalizes the vector.
			/// </summary>
			void Normalize();

			#pragma endregion

			#pragma region -------------------- CROSS --------------------------------

			/// <summary>
			/// Returns the cross product of this vector with the specified vector V
			/// </summary>
			/// <param name="v">The vector to perform a cross product against</param>
			/// <returns>A vector result from the inner product</returns>
			Vector ^Cross(Vector ^v);

			#pragma endregion

			#pragma region -------------------- DOT ---------------------------------

			/// <summary>
			/// Returns the dot product of this vector with V2
			/// </summary>
			/// <param name="v">The vector to perform an inner product against</param>
			/// <returns>A Double result from the inner product</returns>
			double Dot(Vector ^v);

			#pragma endregion

			#pragma region -------------------- IS EQUAL TO---------------------------

			/// <summary>
			/// Compares the values of each element, and if all the elements are equal, returns true.
			/// </summary>
			/// <param name="v">The vector to compare against this vector.</param>
			/// <returns>Boolean, true if all the elements have the same value.</returns>
			bool Intersects(Vector ^v);

			/// <summary>
			/// Override  for definition of equality for vectors
			/// </summary>
			/// <param name="v">A vector to compare with</param>
			/// <returns>true if the X, Y, and Z coordinates are all equal</returns>
			bool Equals(Vector ^v);

			/// <summary>
			/// Checks first to make sure that both objects are vectors.  If they are, 
			/// then it checks to determine whether or not the X, Y and Z values are equal.
			/// </summary>
			/// <param name="Vect">The object to test against</param>
			/// <returns></returns>
			virtual bool Equals(Object ^Vect) override;

			/// <summary>
			/// Returns the hash code.. or something
			/// </summary>
			/// <returns>A hash code I guess</returns>
			virtual int GetHashCode() override;

			#pragma endregion

			#pragma region -------------------- MULTIPLY --------------------------------

			/// <summary>
			/// Returns the scalar product of this vector against a scalar
			/// </summary>
			/// <param name="scalar">Double, a value to multiply against all the members of this vector</param>
			/// <returns>A vector multiplied by the scalar</returns>
			Vector ^Multiply(double scalar);

			#pragma endregion

			#pragma endregion

			#pragma region Static Methods 

			#pragma region -------------------- ADD VECTORS -------------------------

			/// <summary>
			/// Adds the vectors U and V using vector addition, which adds the corresponding components
			/// </summary>
			/// <param name="u">One vector to be added</param>
			/// <param name="v">A second vector to be added</param>
			/// <returns></returns>
			static Vector ^Add(Vector ^u, Vector ^v);

			#pragma endregion

			#pragma region -------------------- CROSS PRODUCT ------------------------

			/// <summary>
			/// Returns the Cross Product of two vectors U and V
			/// </summary>
			/// <param name="u">Vector, the first input vector</param>
			/// <param name="v">Vector, the second input vector</param>
			/// <returns>A Vector containing the cross product of U and V</returns>
			static Vector ^CrossProduct(Vector ^u, Vector ^v);

			#pragma endregion

			#pragma region -------------------- DIVIDE VECTORS ----------------------

			/// <summary>
			/// Multiplies each component of vector U by the Scalar value
			/// </summary>
			/// <param name="u">A vector representing the vector to be multiplied</param>
			/// <param name="scalar">Double, the scalar value to mulitiply the vector components by</param>
			/// <returns>A Vector representing the vector product of vector U and the Scalar</returns>
			static Vector ^Divide(Vector ^u, double scalar);

			#pragma endregion

			#pragma region -------------------- DOT PRODUCT --------------------------

			/// <summary>
			/// Returns the Inner Product also known as the dot product of two vectors, U and V
			/// </summary>
			/// <param name="u">The input vector</param>
			/// <param name="v">The vector to take the inner product against U</param>
			/// <returns>a Double containing the dot product of U and V</returns>
			static double DotProduct(Vector ^u, Vector ^v);

			/// <summary>
			/// Non-static version of taking the square distance for a vector
			/// </summary>
			/// <param name="u">The vector to find the square of the distance of</param>
			/// <returns>Double, the square of the distance</returns>
			static double Norm2(Vector ^u);

			#pragma endregion

			#pragma region -------------------- MULTIPLY VECTORS --------------------

			/// <summary>
			/// Multiplies each component of vector U by the Scalar value
			/// </summary>
			/// <param name="u">A vector representing the vector to be multiplied</param>
			/// <param name="scalar">Double, the scalar value to mulitiply the vector components by</param>
			/// <returns>A Vector representing the vector product of vector U and the Scalar</returns>
			static Vector ^Multiply(Vector ^u, double scalar);

			#pragma endregion

			#pragma region -------------------- SUBTRACT VECTORS --------------------

			/// <summary>
			/// Subtracts Vector V from Vector U
			/// </summary>
			/// <param name="u">A Vector to subtract from</param>
			/// <param name="v">A Vector to subtract</param>
			/// <returns>The Vector difference U - V</returns>
			static Vector ^Subtract(Vector ^u, Vector ^v);

			#pragma endregion

			#pragma endregion

			#pragma region Static Operators

			#pragma region -------------------- ADD VECTORS -------------------------

			/// <summary>
			/// Adds the vectors U and V using vector addition, which adds the corresponding components
			/// </summary>
			/// <param name="u">One vector to be added</param>
			/// <param name="v">A second vector to be added</param>
			/// <returns>The sum of the vectors</returns>
			static Vector ^operator + (Vector ^u, Vector ^v);


			/// <summary>
			/// Tests equality
			/// </summary>
			/// <param name="u">A Vector to test</param>
			/// <param name="v">A Vector to test</param>
			/// <returns>Returns true if X, Y and Z are equal</returns>
			static bool operator == (Vector ^u, Vector ^v);

			/// <summary>
			/// Tests equality
			/// </summary>
			/// <param name="u">A Vector to test</param>
			/// <param name="v">A Vector to test</param>
			/// <returns>Returns true if X, Y and Z are equal</returns>
			static bool operator != (Vector ^u, Vector ^v);

			#pragma endregion

			#pragma region -------------------- CROSS PRODUCT ------------------------

			/// <summary>
			/// Returns the Cross Product of two vectors U and V
			/// </summary>
			/// <param name="u">Vector, the first input vector</param>
			/// <param name="v">Vector, the second input vector</param>
			/// <returns>A Vector containing the cross product of U and V</returns>
			static Vector ^operator ^(Vector ^u, Vector ^v);

			#pragma endregion

			#pragma region -------------------- DOT PRODUCT --------------------------

			/// <summary>
			/// Returns the Inner Product also known as the dot product of two vectors, U and V
			/// </summary>
			/// <param name="u">The input vector</param>
			/// <param name="v">The vector to take the inner product against U</param>
			/// <returns>a Double containing the dot product of U and V</returns>
			static double operator * (Vector ^u, Vector ^v);

			#pragma endregion

			#pragma region -------------------- MULTIPLY VECTORS --------------------

			/// <summary>
			/// Multiplies the vectors U and V using vector multiplication,
			/// which adds the corresponding components
			/// </summary>
			/// <param name="scalar">A scalar to multpy to the vector</param>
			/// <param name="v">A vector to be multiplied</param>
			/// <returns>The scalar product for the vectors</returns>
			static Vector ^operator * (double scalar, Vector ^v);

			/// <summary>
			/// Multiplies each component of vector U by the Scalar value
			/// </summary>
			/// <param name="u">A vector representing the vector to be multiplied</param>
			/// <param name="scalar">Double, the scalar value to mulitiply the vector components by</param>
			/// <returns>A Vector representing the vector product of vector U and the Scalar</returns>
			static Vector ^operator * (Vector ^u, double scalar);

			#pragma endregion

			#pragma region -------------------- SUBTRACT VECTORS --------------------

			/// <summary>
			/// Subtracts Vector V from Vector U
			/// </summary>
			/// <param name="u">A Vector to subtract from</param>
			/// <param name="v">A Vector to subtract</param>
			/// <returns>The Vector difference U - V</returns>
			static Vector ^operator - (Vector ^u, Vector ^v);

			#pragma endregion

			#pragma endregion

			#pragma endregion
		};
	}
}
