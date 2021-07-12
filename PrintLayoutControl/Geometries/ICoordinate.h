#pragma once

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
		/// Adds any topology functions to the basic Vector ICoordinate
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid)]
		public interface class ICoordinate : /*ICloneable,*/ IComparable
		{
			#pragma region Methods


			/// <summary>
			/// Return HashCode.
			/// </summary>
			int GetHashCode();


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// A Measure coordinate
			/// </summary>
			property double M{double get(); void set(double value);}

			/// <summary>
			/// A 1D coordinate only has a valid X.  A 2D coordinate has X and Y, while a 3D coordinate
			/// has X, Y, and Z.  Presumably this is open ended and could support higher coordinates,
			/// but this coordinate is not responsible for storing values beyond its dimension and 
			/// may cause exceptions if a value higher than the dimension is used.
			/// </summary>
			property int NumOrdinates{int get();}

			/// <summary>
			/// Gets a double value for the specified zero based ordinate.
			/// </summary>
			/// <param name="index">The zero based integer ordinate.</param>
			/// <returns>A double value.</returns>
			property double default[int]{double get(int index); void set(int index, double value);}

			/// <summary>
			/// Gets or sets the values as a one dimensional array of doubles.
			/// </summary>
			property array<double> ^Values{array<double> ^get(); void set(array<double> ^value);}

			/// <summary>
			/// The X coordinate
			/// </summary>
			property double X{double get(); void set(double value);}

			/// <summary>
			/// The Y coordinate
			/// </summary>
			property double Y{double get(); void set(double value);}

			/// <summary>
			/// The Z coordinate
			/// </summary>
			property double Z{double get(); void set(double value);}



			#pragma endregion

		};
	}
}
