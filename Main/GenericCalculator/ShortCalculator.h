#pragma once

#include "ICalculator.h"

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
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/17/2008 3:56:41 PM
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
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// ShortCalculator
		/// </summary>
		public value class ShortCalculator : ICalculator<short>
		{
			#pragma region Methods

			#pragma region Operator Methods

			 /// <summary>
			/// Adds a to b
			/// </summary>
			/// <param name="a">A generic of type short</param>
			/// <param name="b">A generic of type short to add to a</param>
			/// <returns>A generic of type short that is the sum of a and b</returns>
		public:
			virtual short Add(short a, short b) sealed;

			/// <summary>
			/// Divides a by b like a / b
			/// </summary>
			/// <param name="a">A generic of type short to divide by b</param>
			/// <param name="b">A generic of type short to divide into a</param>
			/// <returns>A generic of type short that is the quotient</returns>
			virtual short Divide(short a, short b) sealed;

			/// <summary>
			/// Multiplies a to b
			/// </summary>
			/// <param name="a">A generic of type short to multiply with b</param>
			/// <param name="b">A generic of type short to multiply with a</param>
			/// <returns>The generic of type short product of a and b</returns>
			virtual short Multiply(short a, short b) sealed;

			/// <summary>
			/// Subtracts b from a
			/// </summary>
			/// <param name="a">A generic of type short to subtract b from</param>
			/// <param name="b">A generic of type short to subtract from a</param>
			/// <returns>A generic of type short that is the difference of a and b</returns>
			virtual short Subtract(short a, short b) sealed;



			#pragma endregion

			#pragma region GetT

			/// <summary>
			/// If value is type short, this simply returns 
			/// the specified value as type short.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A byte to convert into a generic of type short</param>
			/// <returns>A generic of type short representing the specified byte value.</returns>
			virtual short GetT(Byte value) sealed;

			/// <summary>
			/// If value is type short, this simply returns 
			/// the specified value as type short.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A 16-bit short integer value to convert into a generic of type short</param>
			/// <returns>A generic of type short representing the specified 16-bit integer value</returns>
			virtual short GetT(short value) sealed;


			/// <summary>
			/// If value is type short, this simply returns 
			/// the specified value as type short.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A value to convert to a generic of type short</param>
			/// <returns>A generic of type short representing the specified 32-bit integer value</returns>
			virtual short GetT(int value) sealed;

			/// <summary>
			/// If value is type short, this simply returns 
			/// the specified value as type short.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A 64-bit long integer to convert into type short</param>
			/// <returns>A generic value of type T</returns>
			virtual short GetT(Int64 value) sealed;


			/// <summary>
			/// If value is type short, this simply returns 
			/// the specified value as type short.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A single-precision floating point value to convert into short</param>
			/// <returns>A generic of type short representing the specified single precision floating point value</returns>
			virtual short GetT(float value) sealed;

			/// <summary>
			/// If value is type short, this simply returns 
			/// the specified value as type short.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A double-precision floating point value to convert into short</param>
			/// <returns>A generic of type short representing the double-precision floating point value.</returns>
			virtual short GetT(double value) sealed;




			/// <summary>
			/// This will attempt to convert the specified object value
			/// into a generic value of type short.
			/// </summary>
			/// <param name="value">An object to attempt to cast into short</param>
			/// <returns>A short representing the object value specified</returns>
			virtual short GetT(Object ^value) sealed;

			#pragma endregion

			#pragma region To specific types

			/// <summary>
			/// Converts a specified value of type short into a byte value.
			/// </summary>
			/// <param name="value">A value of type short</param>
			/// <returns>A byte converted from the specified value of type short</returns>
			virtual Byte ToByte(short value) sealed;

			/// <summary>
			/// Converts a specified value of type short value into a 16-bit short integer
			/// </summary>
			/// <param name="value">A generic of type short to convert into a short integer</param>
			/// <returns>A short integer representation created from the specified value</returns>
			virtual short ToInt16(short value) sealed;


			/// <summary>
			/// Converts the specified valud of type short into a 32-bit integer
			/// </summary>
			/// <param name="value">a value of type short to convert into a 32-bit integer</param>
			/// <returns>an 32-bit integer created from the specified value</returns>
			virtual int ToInt32(short value) sealed;

			/// <summary>
			/// Converts a specified value of type short into a 64-bit long integer
			/// </summary>
			/// <param name="value">the value of type short to convert int a 64-bit long integer</param>
			/// <returns>A 64-bit long integer created from the specified value</returns>
			virtual Int64 ToInt64(short value) sealed;

			/// <summary>
			/// Converts the specified value of type short value into a single-precision floating point decimal.
			/// </summary>
			/// <param name="value">A value of type short to into a single precision floating point decimal</param>
			/// <returns>A single-precision floating point decimal created from the specified value.</returns>
			virtual float ToSingle(short value) sealed;

			/// <summary>
			/// Converts the specified value of type float into a double-precision floating point decimal.
			/// </summary>
			/// <param name="value">The value of type float to convert into a double-precision floating point decimal</param>
			/// <returns>A double-precision floating point decimal created from the specified value</returns>
			virtual double ToDouble(short value) sealed;

			/// <summary>
			/// Converts a specified value of type short into an object
			/// </summary>
			/// <param name="value">The value of type short to convert into an object</param>
			/// <returns>The specified value cast as an object.</returns>
			virtual Object ^ToObject(short value) sealed;

			#pragma endregion

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the numeric minimum 
			/// </summary>
			property short Minimum
			{
				virtual short get() sealed;
			}

			/// <summary>
			/// Gets the numeric maximum
			/// </summary>
			property short Maximum
			{
				virtual short get() sealed;
			}

			#pragma endregion
		};
	}
}
