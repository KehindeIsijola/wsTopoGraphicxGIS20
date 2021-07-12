#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class FloatVector3; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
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
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		/// <summary>
		/// A lightweight class used to store coordinates
		/// on the 2-dimensional Cartesian plane.
		/// It is distinct from <c>Point</c>, which is a subclass of <c>Geometry</c>.
		/// Unlike objects of type <c>Point</c> (which contain additional
		/// information such as an envelope, a precision model, and spatial reference
		/// system information), a <c>Coordinate</c> only contains ordinate values
		/// and accessor methods.
		/// <c>Coordinate</c>s are two-dimensional points, with an additional
		/// z-ordinate. NTS does not support any operations on the z-ordinate except
		/// the basic accessor functions. Constructed coordinates will have a
		/// z-ordinate of <c>NaN</c>.  The standard comparison functions will ignore
		/// the z-ordinate.
		/// </summary>
		[Serializable, TypeConverter(ExpandableObjectConverter::typeid)]
		public ref class CoordinateF sealed
		{
		private:
			float _x = float::NaN;
			float _y = float::NaN;
			float _z = float::NaN;
			float _m = float::NaN;

			/// <summary>
			/// Direct access to the coordinate works as a float.  If you only have the interface,
			/// it must involve conversions to and from a float.  This may cause errors if the 
			/// value being set is outside the range of the float values.
			/// </summary>
		public:
			property float X
			{
				float get();
				void set(float value);
			}



			/// <summary>
			/// Direct access to the Y coordinate as a float
			/// </summary>
			property float Y
			{
				float get();
				void set(float value);
			}


			/// <summary>
			/// Z coordinate.
			/// </summary>
			property float Z
			{
				float get();
				void set(float value);
			}



			/// <summary>
			/// A Measure coordinate
			/// </summary>
			property float M
			{
				float get();
				void set(float value);
			}



			/// <summary>
			/// Creates a CoordinateF by using the X, Y and Z terms of a FloatVector 
			/// </summary>
			/// <param name="floatVector"></param>
			CoordinateF(FloatVector3 floatVector);

			/// <summary>
			/// Constructs a <c>Coordinate</c> at (x,y,z).
			/// </summary>
			/// <param name="x">X value.</param>
			/// <param name="y">Y value.</param>
			/// <param name="z">Z value.</param>
			/// <param name="m">Measure value.</param>
			CoordinateF(float x, float y, float z, float m);

			/// <summary>
			/// Constructs a <c>Coordinate</c> at (x,y,z).
			/// </summary>
			/// <param name="x">X value.</param>
			/// <param name="y">Y value.</param>
			/// <param name="z">Z value.</param>
			CoordinateF(float x, float y, float z);

			/// <summary>
			/// Creates a Coordinate from any ICoordinate Interface
			/// </summary>
			/// <param name="coordinate">The Vector.IPoint interface to construct a coordinate from</param>
			CoordinateF(Coordinate ^coordinate);


			/// <summary>
			///  Constructs a <c>Coordinate</c> at (0,0,NaN).
			/// </summary>
			CoordinateF();


			/// <summary>
			/// Constructs a <c>Coordinate</c> at (x,y,NaN).
			/// </summary>
			/// <param name="x">X value.</param>
			/// <param name="y">Y value.</param>
			CoordinateF(float x, float y);

			/// <summary>
			/// Gets/Sets <c>Coordinate</c>s (x,y,z) values.
			/// </summary>
			[Browsable(false)]
			property CoordinateF ^CoordinateValue
			{
				CoordinateF ^get();
				void set(CoordinateF ^value);
			}

			/// <summary>
			/// Returns whether the planar projections of the two <i>Coordinate</i>s are equal.
			///</summary>
			/// <param name="coordinate"><i>ICoordinate</i> with which to do the 2D comparison.</param>
			/// <returns>
			/// <c>true</c> if the x- and y-coordinates are equal;
			/// the Z coordinates do not have to be equal.
			/// </returns>
			bool Equals2D(CoordinateF ^coordinate);



			/// <summary>
			/// Returns <c>true</c> if <c>other</c> has the same values for the x and y ordinates.
			/// Since Coordinates are 2.5D, this routine ignores the z value when making the comparison.
			/// </summary>
			/// <param name="other"><c>Coordinate</c> with which to do the comparison.</param>
			/// <returns><c>true</c> if <c>other</c> is a <c>Coordinate</c> with the same values for the x and y ordinates.</returns>
			virtual bool Equals(Object ^other) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
			static bool operator == (CoordinateF ^obj1, Coordinate ^obj2);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
			static bool operator != (CoordinateF ^obj1, Coordinate ^obj2);

			/// <summary>
			/// Compares this object with the specified object for order.
			/// Since Coordinates are 2.5D, this routine ignores the z value when making the comparison.
			/// Returns
			///    -1 : this.x lowerthan other.x || ((this.x == other.x) AND (this.y lowerthan other.y))
			///    0  : this.x == other.x AND this.y = other.y 
			///    1  : this.x greaterthan other.x || ((this.x == other.x) AND (this.y greaterthan other.y)) 
			/// </summary>
			/// <param name="other"><c>Coordinate</c> with which this <c>Coordinate</c> is being compared.</param>
			/// <returns>
			/// A negative integer, zero, or a positive integer as this <c>Coordinate</c>
			///         is less than, equal to, or greater than the specified <c>Coordinate</c>.
			/// </returns>
			int CompareTo(Object ^other);

			/// <summary>
			/// Returns true if other has the same values for x, y and z.
			/// </summary>
			/// <param name="other"><i>ICoordinate</i> with which to do the 3D comparison.</param>
			/// <returns><c>true</c> if <c>other</c> is a <c>ICoordinate</c> with the same values for x, y and z.</returns>
			bool Equals3D(CoordinateF ^other);


			/// <summary>
			/// Returns a <c>string</c> of the form <I>(x,y,z)</I> .
			/// </summary>
			/// <returns><c>string</c> of the form <I>(x,y,z)</I></returns>
			virtual String ^ToString() override;

			/// <summary>
			/// Create a new object as copy of this instance.
			/// </summary>
			/// <returns></returns>
			Object ^Clone();

			/// <summary>
			/// Creates a new ICoordinate copy of this instance
			/// </summary>
			/// <returns></returns>
			Coordinate ^Copy();

			/// <summary>
			/// Returns Euclidean 2D distance from ICoordinate p.
			/// </summary>
			/// <param name="coordinate"><i>ICoordinate</i> with which to do the distance comparison.</param>
			/// <returns>Double, the distance between the two locations.</returns>
			double Distance(Coordinate ^coordinate);

			/// <summary>
			/// Returns the distance that is appropriate for N dimensions.  In otherwords, if this point is
			/// three dimensional, then all three dimensions will be used for calculating the distance.
			/// </summary>
			/// <param name="coordinate">The coordinate to compare to this coordinate</param>
			/// <returns>A double valued distance measure that is invariant to the number of coordinates</returns>
			/// <exception cref="CoordinateMismatchException">The number of dimensions does not match between the points.</exception>
			double HyperDistance(Coordinate ^coordinate);

			/// <summary>
			/// Return HashCode.
			/// </summary>
			virtual int GetHashCode() override;

			/// <summary>
			/// Return HashCode.
			/// </summary>
			/// <param name="x">Value from HashCode computation.</param>
			static int GetHashCode(double x);

			/* BEGIN ADDED BY MPAUL42: monoGIS team */

			/// <summary>
			/// Overloaded + operator.
			/// </summary>
			static CoordinateF ^operator + (CoordinateF ^coord1, Coordinate ^coord2);



			/// <summary>
			/// Overloaded + operator.
			/// </summary>
			static CoordinateF ^operator + (CoordinateF ^coord1, float d);

			/// <summary>
			/// Overloaded + operator.
			/// </summary>
			static CoordinateF ^operator + (float d, CoordinateF ^coord1);

			/// <summary>
			/// Overloaded * operator.
			/// </summary>
			static CoordinateF ^operator * (CoordinateF ^coord1, Coordinate ^coord2);


			/// <summary>
			/// Overloaded * operator.
			/// </summary>
			static CoordinateF ^operator * (CoordinateF ^coord1, float d);

			/// <summary>
			/// Overloaded * operator.
			/// </summary>
			static CoordinateF ^operator * (float d, CoordinateF ^coord1);

			/// <summary>
			/// Overloaded - operator.
			/// </summary>
			static CoordinateF ^operator - (CoordinateF ^coord1, Coordinate ^coord2);


			/// <summary>
			/// Overloaded - operator.
			/// </summary>
			static CoordinateF ^operator - (CoordinateF ^coord1, float d);

			/// <summary>
			/// Overloaded - operator.
			/// </summary>
			static CoordinateF ^operator - (float d, CoordinateF ^coord1);

			/// <summary>
			/// Overloaded / operator.
			/// </summary>
			static CoordinateF ^operator / (CoordinateF ^coord1, Coordinate ^coord2);


			/// <summary>
			/// Overloaded / operator.
			/// </summary>
			static CoordinateF ^operator / (CoordinateF ^coord1, float d);

			/// <summary>
			/// Overloaded / operator.
			/// </summary>
			static CoordinateF ^operator / (float d, CoordinateF ^coord1);

			/* END ADDED BY MPAUL42: monoGIS team */




			#pragma region ICoordinate Members

			/// <summary>
			/// Gets or sets the double value corresponding to the specific ordinate
			/// </summary>
			/// <param name="index"></param>
			/// <returns></returns>
			property double default[int]
			{
				double get(int index);
				void set(int index, double value);
			}

			/// <summary>
			/// Gets an array of double values for each of the ordinates
			/// </summary>
			/// <returns></returns>
			array<double> ^ToArray();

			/// <summary>
			///  For now this is 3D
			/// </summary>
			property int NumOrdinates
			{
				int get();
			}

			/// <summary>
			/// Gets or sets the values of this CoordinateF using an array of double values
			/// </summary>
			property array<double> ^Values
			{
				array<double> ^get();
				void set(array<double> ^value);
			}

			#pragma endregion
		};
	}
}
