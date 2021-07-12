#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  Low level interfaces that allow separate components to use objects that are defined
//               in completely independant libraries so long as they satisfy the basic interface requirements.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either express or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/17/2008 4:04:22 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Data::Rasters;
using namespace TopoGraphicxGIS::Data::Vectors;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Drawing::Vectors;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// ObjectCalculator
		/// </summary>
		public ref class ObjectCalculator
		{
			  #pragma region Methods

			#pragma region Operator Methods

			 /// <summary>
			/// Adds a to b
			/// </summary>
			/// <param name="a">A generic of type object</param>
			/// <param name="b">A generic of type object to add to a</param>
			/// <returns>A generic of type object that is the sum of a and b</returns>
		public:
			Object ^Add(Object ^a, Object ^b);

			/// <summary>
			/// Divides a by b like a / b
			/// </summary>
			/// <param name="a">A generic of type object to divide by b</param>
			/// <param name="b">A generic of type object to divide into a</param>
			/// <returns>A generic of type object that is the quotient</returns>
			Object ^Divide(Object ^a, Object ^b);

			/// <summary>
			/// Multiplies a to b
			/// </summary>
			/// <param name="a">A generic of type object to multiply with b</param>
			/// <param name="b">A generic of type object to multiply with a</param>
			/// <returns>The generic of type object product of a and b</returns>
			Object ^Multiply(Object ^a, Object ^b);

			/// <summary>
			/// Subtracts b from a
			/// </summary>
			/// <param name="a">A generic of type object to subtract b from</param>
			/// <param name="b">A generic of type object to subtract from a</param>
			/// <returns>A generic of type object that is the difference of a and b</returns>
			Object ^Subtract(Object ^a, Object ^b);



			#pragma endregion

			#pragma region GetT

			/// <summary>
			/// If value is type object, this simply returns 
			/// the specified value as type object.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A byte to convert into a generic of type object</param>
			/// <returns>A generic of type object representing the specified byte value.</returns>
			Object ^GetT(Byte value);

			/// <summary>
			/// If value is type object, this simply returns 
			/// the specified value as type object.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A 16-bit short integer value to convert into a generic of type object</param>
			/// <returns>A generic of type object representing the specified 16-bit integer value</returns>
			Object ^GetT(short value);


			/// <summary>
			/// If value is type object, this simply returns 
			/// the specified value as type object.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A value to convert to a generic of type object</param>
			/// <returns>A generic of type object representing the specified 32-bit integer value</returns>
			Object ^GetT(int value);

			/// <summary>
			/// If value is type object, this simply returns 
			/// the specified value as type object.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A 64-bit long integer to convert into type object</param>
			/// <returns>A generic value of type T</returns>
			Object ^GetT(Int64 value);


			/// <summary>
			/// If value is type object, this simply returns 
			/// the specified value as type object.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A single-precision floating point value to convert into object</param>
			/// <returns>A generic of type object representing the specified single precision floating point value</returns>
			Object ^GetT(float value);

			/// <summary>
			/// If value is type object, this simply returns 
			/// the specified value as type object.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A double-precision floating point value to convert into object</param>
			/// <returns>A generic of type object representing the double-precision floating point value.</returns>
			Object ^GetT(double value);




			/// <summary>
			/// This will attempt to convert the specified object value
			/// into a generic value of type object.
			/// </summary>
			/// <param name="value">An object to attempt to cast into object</param>
			/// <returns>A object representing the object value specified</returns>
			Object ^GetT(Object ^value);

			#pragma endregion

			#pragma region To specific types

			/// <summary>
			/// Converts a specified value of type object into a byte value.
			/// </summary>
			/// <param name="value">A value of type object</param>
			/// <returns>A byte converted from the specified value of type object</returns>
			Byte ToByte(Object ^value);

			/// <summary>
			/// Converts a specified value of type object value into a 16-bit short integer
			/// </summary>
			/// <param name="value">A generic of type object to convert into a short integer</param>
			/// <returns>A short integer representation created from the specified value</returns>
			short ToInt16(Object ^value);


			/// <summary>
			/// Converts the specified valud of type object into a 32-bit integer
			/// </summary>
			/// <param name="value">a value of type object to convert into a 32-bit integer</param>
			/// <returns>an 32-bit integer created from the specified value</returns>
			int ToInt32(Object ^value);

			/// <summary>
			/// Converts a specified value of type object into a 64-bit long integer
			/// </summary>
			/// <param name="value">the value of type object to convert int a 64-bit long integer</param>
			/// <returns>A 64-bit long integer created from the specified value</returns>
			Int64 ToInt64(Object ^value);

			/// <summary>
			/// Converts the specified value of type object value into a single-precision floating point decimal.
			/// </summary>
			/// <param name="value">A value of type object to into a single precision floating point decimal</param>
			/// <returns>A single-precision floating point decimal created from the specified value.</returns>
			float ToSingle(Object ^value);

			/// <summary>
			/// Converts the specified value of type float into a double-precision floating point decimal.
			/// </summary>
			/// <param name="value">The value of type float to convert into a double-precision floating point decimal</param>
			/// <returns>A double-precision floating point decimal created from the specified value</returns>
			double ToDouble(Object ^value);

			/// <summary>
			/// Converts a specified value of type object into an object
			/// </summary>
			/// <param name="value">The value of type object to convert into an object</param>
			/// <returns>The specified value cast as an object.</returns>
			Object ^ToObject(Object ^value);

			#pragma endregion

			#pragma endregion

		};
	}
}
