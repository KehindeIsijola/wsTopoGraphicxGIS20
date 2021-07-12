#pragma once
#include "CoordinateMismatchException.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/MessageStrings.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/4/2009 12:27:41 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
#include "/TopoGraphicxGIS20/PrintLayoutControl/Serialization/SerializationMap.h"

using namespace System;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{


		/// <summary>
		/// The original idea of comming up with a coordinate that used public accessors and an 
		/// ICoordinate interface was actually quite slow, given that every access point was
		/// multiplied across many instances.
		/// </summary>
		[Serializable]
		public ref class Coordinate : /*ICloneable,*/ IComparable<Coordinate^>, IComparable
		{
			#pragma region Private Variables

			/// <summary>
			/// The X or horizontal, or longitudinal ordinate
			/// </summary>
		public:
			[Serialize("X")]
			double X = 0;
			/// <summary>
			/// The Y or vertical, or latitudinal ordinate
			/// </summary>
			[Serialize("Y")]
			double Y = 0;
			/// <summary>
			/// The Z or up or altitude ordinate
			/// </summary>
			[Serialize("Z")]
			double Z = 0;
			/// <summary>
			/// An optional place holder for a measure value if needed
			/// </summary>
			[Serialize("M")]
			double M = 0;



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates an empty coordinate
			/// </summary>
			Coordinate();

			/// <summary>
			/// Creates a 2D coordinate with NaN for the Z and M values
			/// </summary>
			/// <param name="x"></param>
			/// <param name="y"></param>
			Coordinate(double x, double y);

			/// <summary>
			/// Creates a new coordinate with the specified values
			/// </summary>
			/// <param name="x"></param>
			/// <param name="y"></param>
			/// <param name="z"></param>
			Coordinate(double x, double y, double z);

			/// <summary>
			/// Creates a new coordinate with the values in X, Y, Z order, or X, Y order.
			/// </summary>
			/// <param name="values"></param>
			Coordinate(array<double> ^values);

			/// <summary>
			/// Constructs a new instance of the coordinate
			/// </summary>
			/// <param name="c"></param>
			Coordinate(Coordinate ^c);

			/// <summary>
			/// Creates a new instance of Coordinate
			/// </summary>
			Coordinate(double x, double y, double z, double m);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Compares the X, Y and Z values with the specified item.  
			/// If the Z value is NaN then only the X and Y values are considered
			/// </summary>
			/// <param name="obj">This should be either a Coordiante or an ICoordinate</param>
			/// <returns>Boolean, true if the two are equal</returns>
			virtual bool Equals(Object ^obj) override;

			/// <summary>
			/// returns the simple base.GetHashCode
			/// </summary>
			/// <returns></returns>
			virtual int GetHashCode() override;

			/// <summary>
			/// Returns the underlying two dimensional array of coordinates
			/// </summary>
			/// <returns></returns>
			array<double> ^ToArray();

			/// <summary>
			/// Returns Euclidean 2D distance from ICoordinate p.
			/// </summary>
			/// <param name="end"><i>ICoordinate</i> with which to do the distance comparison.</param>
			/// <returns>Double, the distance between the two locations.</returns>
			double Distance(Coordinate ^end);

			/// <summary>
			/// Returns whether the planar projections of the two <i>Coordinate</i>s are equal.
			/// </summary>
			/// <param name="b">The ICoordinate with which to do the 2D comparison.</param>
			/// <returns>
			/// <c>true</c> if the x- and y-coordinates are equal;
			/// the Z coordinates do not have to be equal.
			/// </returns>
			bool Equals2D(Coordinate ^b);

			/// <summary>
			/// Returns true if other has the same values for x, y and z.
			/// </summary>
			/// <param name="b">The second ICoordiante for a 3D comparison</param>
			/// <returns><c>true</c> if <c>other</c> is a <c>ICoordinate</c> with the same values for x, y and z.</returns>
			bool Equals3D(Coordinate ^b);

			/// <summary>
			/// Returns the distance that is appropriate for N dimensions.  In otherwords, if this point is
			/// three dimensional, then all three dimensions will be used for calculating the distance.
			/// </summary>
			/// <param name="b">The coordinate to compare to this coordinate</param>
			/// <returns>A double valued distance measure that is invariant to the number of coordinates</returns>
			/// <exception cref="CoordinateMismatchException">The number of dimensions does not match between the points.</exception>
			double HyperDistance(Coordinate ^b);


			/// <summary>
			/// Returns a <c>string</c> of the form <I>(x,y,z)</I> .
			/// </summary>
			/// <returns><c>string</c> of the form <I>(x,y,z)</I></returns>
			String ^ToString() new;


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// If either X or Y is defined as NaN, then this coordinate is considered empty.
			/// </summary>
			/// <returns></returns>
			bool IsEmpty();

			/// <summary>
			/// Gets a pre-defined coordinate that has double.NaN for all the values.
			/// </summary>
			static property Coordinate ^Empty
			{
				Coordinate ^get();
			}




			/// <summary>
			/// Gets or sets the double value associated with the specified ordinate index
			/// </summary>
			/// <param name="index">The zero-based integer index of the ordinate</param>
			/// <returns>A double value representing a single ordinate</returns>
			property double default[int]
			{
				double get(int index);
				void set(int index, double value);
			}

			/// <summary>
			/// This is not a true length, but simply tests the Z value.  If the Z value 
			/// is NaN then the value is 2.  Otherwise this is 3.
			/// </summary>
			property int NumOrdinates
			{
				int get();
			}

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
		//	virtual int IComparable_CompareTo(Object ^other) sealed/* = IComparable::CompareTo*/;
			virtual int CompareTo(Object ^other) sealed/* = IComparable::CompareTo*/;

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
			virtual int CompareTo(Coordinate ^other);

			#pragma endregion

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
			static bool operator == (Coordinate ^obj1, Coordinate ^obj2);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
			static bool operator != (Coordinate ^obj1, Coordinate ^obj2);

			/// <summary>
			/// Overloaded + operator.
			/// </summary>
			static Coordinate ^operator + (Coordinate ^coord1, Coordinate ^coord2);



			/// <summary>
			/// Overloaded + operator.
			/// </summary>
			static Coordinate ^operator + (Coordinate ^coord1, double d);

			/// <summary>
			/// Overloaded + operator.
			/// </summary>
			static Coordinate ^operator + (double d, Coordinate ^coord1);

			/// <summary>
			/// Overloaded * operator.
			/// </summary>
			static Coordinate ^operator * (Coordinate ^coord1, Coordinate ^coord2);


			/// <summary>
			/// Overloaded * operator.
			/// </summary>
			static Coordinate ^operator * (Coordinate ^coord1, double d);

			/// <summary>
			/// Overloaded * operator.
			/// </summary>
			static Coordinate ^operator * (double d, Coordinate ^coord1);

			/// <summary>
			/// Overloaded - operator.
			/// </summary>
			static Coordinate ^operator - (Coordinate ^coord1, Coordinate ^coord2);


			/// <summary>
			/// Overloaded - operator.
			/// </summary>
			static Coordinate ^operator - (Coordinate ^coord1, double d);

			/// <summary>
			/// Overloaded - operator.
			/// </summary>
			static Coordinate ^operator - (double d, Coordinate ^coord1);

			/// <summary>
			/// Overloaded / operator.
			/// </summary>
			static Coordinate ^operator / (Coordinate ^coord1, Coordinate ^coord2);


			/// <summary>
			/// Overloaded / operator.
			/// </summary>
			static Coordinate ^operator / (Coordinate ^coord1, double d);

			/// <summary>
			/// Overloaded / operator.
			/// </summary>
			static Coordinate ^operator / (double d, Coordinate ^coord1);


			#pragma region ICloneable Members

			/// <summary>
			///  Duplicates this coordinate
			/// </summary>
			/// <returns></returns>
			virtual Object ^Clone() sealed;

			#pragma endregion
		};
	}
}
