#pragma once

#include "ICoordinate.h"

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
		/// system information), a <c>SlowCoordinate</c> only contains ordinate values
		/// and accessor methods.
		/// <c>SlowCoordinate</c>s are two-dimensional points, with an additional
		/// z-ordinate. NTS does not support any operations on the z-ordinate except
		/// the basic accessor functions. Constructed coordinates will have a
		/// z-ordinate of <c>NaN</c>.  The standard comparison functions will ignore
		/// the z-ordinate.
		/// </summary>
		[Serializable, TypeConverter(ExpandableObjectConverter::typeid)]
		public ref class SlowCoordinate : ICoordinate
		{
		private:
			initonly int _numOrdinates;
			array<double> ^_values;
			double _m = 0;

			/// <summary>
			/// Creates an empty coordinate with the specified number of ordinates
			/// </summary>
			/// <param name="numOrdinates"></param>
		public:
			SlowCoordinate(int numOrdinates);

			/// <summary>
			/// Creates a new coordinate with the same number of ordinates as the number of values in the specified double.
			/// </summary>
			/// <param name="values"></param>
			SlowCoordinate(array<double> ^values);

			/// <summary>
			/// Constructs a <c>SlowCoordinate</c> at (x,y,z).
			/// </summary>
			/// <param name="x">X value.</param>
			/// <param name="y">Y value.</param>
			/// <param name="z">Z value.</param>
			/// <param name="m">Measure value.</param>
			SlowCoordinate(double x, double y, double z, double m);

			/// <summary>
			/// Constructs a <c>SlowCoordinate</c> at (x,y,z).
			/// </summary>
			/// <param name="x">X value.</param>
			/// <param name="y">Y value.</param>
			/// <param name="z">Z value.</param>
			SlowCoordinate(double x, double y, double z);

			/// <summary>
			/// Creates a SlowCoordinate from any ICoordinate Interface
			/// </summary>
			/// <param name="coordinate">The Vector.IPoint interface to construct a coordinate from</param>
			SlowCoordinate(Coordinate ^coordinate);





			/// <summary>
			///  By default, this constructs a 3D coordinate with X, Y and Z values set to 0.
			/// </summary>
			SlowCoordinate();


			/// <summary>
			/// Constructs a 2D <c>SlowCoordinate</c> at (x,y).
			/// </summary>
			/// <param name="x">X value.</param>
			/// <param name="y">Y value.</param>
			SlowCoordinate(double x, double y);


			/// <summary>
			/// This tests each of the ordinates to see if they are the same.  This will work for any dimension,
			/// but the test for equality will return true even if the dimensions are not equal as long as the
			/// terms match for all the members of the coordinate with the smaller dimension.  In this way,
			/// a 3D coordinate will be equal to a 2D coordinate, even if the Z values are not equal.
			/// </summary>
			/// <param name="other"><c>SlowCoordinate</c> with which to do the comparison.</param>
			/// <returns><c>true</c> the terms are equal up to the extent of dimensions for the smaller dimension.</returns>
			virtual bool Equals(Object ^other) override;


			#pragma region Properties

			/// <summary>
			/// Gets the number of ordinates.  This should be a positive integer, but does not include the measure
			/// term (M), which is considered independant of the standard dimension.
			/// </summary>
			property int NumOrdinates
			{
				virtual int get() sealed;
			}

			/// <summary>
			/// Gets a double value for the specified zero based ordinate.
			/// </summary>
			/// <param name="index">The zero based integer ordinate.</param>
			/// <returns>A double value.</returns>
			property double default[int]
			{
				double get(int index);
				void set(int index, double value);
			}



			/// <summary>
			/// X coordinate.
			/// </summary>
			property double X
			{
				virtual double get();
				virtual void set(double value);
			}

			/// <summary>
			/// Y coordinate.
			/// </summary>
			property double Y
			{
				virtual double get();
				virtual void set(double value);
			}

			/// <summary>
			/// Z coordinate.
			/// </summary>
			property double Z
			{
				virtual double get();
				virtual void set(double value);
			}

			/// <summary>
			/// A Measure value
			/// </summary>
			property double M
			{
				virtual double get();
				virtual void set(double value);
			}

			#pragma endregion



			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
			static bool operator == (SlowCoordinate ^obj1, Coordinate ^obj2);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
			static bool operator != (SlowCoordinate ^obj1, Coordinate ^obj2);

			/// <summary>
			/// Compares this object with the specified object for order.
			/// Since Coordinates are 2.5D, this routine ignores the z value when making the comparison.
			/// Returns
			///    -1 : this.x lowerthan other.x || ((this.x == other.x) AND (this.y lowerthan other.y))
			///    0  : this.x == other.x AND this.y = other.y 
			///    1  : this.x greaterthan other.x || ((this.x == other.x) AND (this.y greaterthan other.y)) 
			/// </summary>
			/// <param name="other"><c>SlowCoordinate</c> with which this <c>SlowCoordinate</c> is being compared.</param>
			/// <returns>
			/// A negative integer, zero, or a positive integer as this <c>SlowCoordinate</c>
			///         is less than, equal to, or greater than the specified <c>SlowCoordinate</c>.
			/// </returns>
			virtual int CompareTo(Object ^other);

			/// <summary>
			/// Gets or sets the values as a one dimensional array of doubles.
			/// </summary>
			property array<double> ^Values
			{
				virtual array<double> ^get() sealed;
				virtual void set(array<double> ^value) sealed;
			}






			/// <summary>
			/// Create a new object as copy of this instance.
			/// </summary>
			/// <returns></returns>
			virtual Object ^Clone() sealed = ICloneable::Clone;

			/// <summary>
			/// Occurs during the copy process and allows for overriding the default behaviors.
			/// </summary>
			/// <param name="copy"></param>
			virtual void OnCopy(Coordinate ^copy);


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
			static SlowCoordinate ^operator + (SlowCoordinate ^coord1, Coordinate ^coord2);



			/// <summary>
			/// Overloaded + operator.
			/// </summary>
			static SlowCoordinate ^operator + (SlowCoordinate ^coord1, double d);

			/// <summary>
			/// Overloaded + operator.
			/// </summary>
			static SlowCoordinate ^operator + (double d, SlowCoordinate ^coord1);

			/// <summary>
			/// Overloaded * operator.
			/// </summary>
			static SlowCoordinate ^operator * (SlowCoordinate ^coord1, Coordinate ^coord2);


			/// <summary>
			/// Overloaded * operator.
			/// </summary>
			static SlowCoordinate ^operator * (SlowCoordinate ^coord1, double d);

			/// <summary>
			/// Overloaded * operator.
			/// </summary>
			static SlowCoordinate ^operator * (double d, SlowCoordinate ^coord1);

			/// <summary>
			/// Overloaded - operator.
			/// </summary>
			static SlowCoordinate ^operator - (SlowCoordinate ^coord1, Coordinate ^coord2);


			/// <summary>
			/// Overloaded - operator.
			/// </summary>
			static SlowCoordinate ^operator - (SlowCoordinate ^coord1, double d);

			/// <summary>
			/// Overloaded - operator.
			/// </summary>
			static SlowCoordinate ^operator - (double d, SlowCoordinate ^coord1);

			/// <summary>
			/// Overloaded / operator.
			/// </summary>
			static SlowCoordinate ^operator / (SlowCoordinate ^coord1, Coordinate ^coord2);


			/// <summary>
			/// Overloaded / operator.
			/// </summary>
			static SlowCoordinate ^operator / (SlowCoordinate ^coord1, double d);

			/// <summary>
			/// Overloaded / operator.
			/// </summary>
			static SlowCoordinate ^operator / (double d, SlowCoordinate ^coord1);

			/* END ADDED BY MPAUL42: monoGIS team */



		};
	}
}
