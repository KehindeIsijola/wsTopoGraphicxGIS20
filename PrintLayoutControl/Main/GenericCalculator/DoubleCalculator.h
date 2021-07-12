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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/17/2008 3:52:37 PM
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
		/// DoubleCalculator
		/// </summary>
		public value class DoubleCalculator : ICalculator<double>
		{
			#pragma region Methods

			#pragma region Operator Methods

			 /// <summary>
			/// Adds a to b
			/// </summary>
			/// <param name="a">A generic of type double</param>
			/// <param name="b">A generic of type double to add to a</param>
			/// <returns>A generic of type double that is the sum of a and b</returns>
		public:
			virtual double Add(double a, double b) sealed;

			/// <summary>
			/// Divides a by b like a / b
			/// </summary>
			/// <param name="a">A generic of type double to divide by b</param>
			/// <param name="b">A generic of type double to divide into a</param>
			/// <returns>A generic of type double that is the quotient</returns>
			virtual double Divide(double a, double b) sealed;

			/// <summary>
			/// Multiplies a to b
			/// </summary>
			/// <param name="a">A generic of type double to multiply with b</param>
			/// <param name="b">A generic of type double to multiply with a</param>
			/// <returns>The generic of type double product of a and b</returns>
			virtual double Multiply(double a, double b) sealed;

			/// <summary>
			/// Subtracts b from a
			/// </summary>
			/// <param name="a">A generic of type double to subtract b from</param>
			/// <param name="b">A generic of type double to subtract from a</param>
			/// <returns>A generic of type double that is the difference of a and b</returns>
			virtual double Subtract(double a, double b) sealed;



			#pragma endregion

			#pragma region GetT

			/// <summary>
			/// If value is type double, this simply returns 
			/// the specified value as type double.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A byte to convert into a generic of type double</param>
			/// <returns>A generic of type double representing the specified byte value.</returns>
			virtual double GetT(Byte value) sealed;

			/// <summary>
			/// If value is type double, this simply returns 
			/// the specified value as type double.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A 16-bit short integer value to convert into a generic of type double</param>
			/// <returns>A generic of type double representing the specified 16-bit integer value</returns>
			virtual double GetT(short value) sealed;


			/// <summary>
			/// If value is type double, this simply returns 
			/// the specified value as type double.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A value to convert to a generic of type double</param>
			/// <returns>A generic of type double representing the specified 32-bit integer value</returns>
			virtual double GetT(int value) sealed;

			/// <summary>
			/// If value is type double, this simply returns 
			/// the specified value as type double.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A 64-bit long integer to convert into type double</param>
			/// <returns>A generic value of type T</returns>
			virtual double GetT(Int64 value) sealed;


			/// <summary>
			/// If value is type double, this simply returns 
			/// the specified value as type double.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A single-precision floating point value to convert into double</param>
			/// <returns>A generic of type double representing the specified single precision floating point value</returns>
			virtual double GetT(float value) sealed;

			/// <summary>
			/// If value is type double, this simply returns 
			/// the specified value as type double.  Otherwise System.Convert
			/// will be used, and exceptions may be thrown in some cases.
			/// </summary>
			/// <param name="value">A double-precision floating point value to convert into double</param>
			/// <returns>A generic of type double representing the double-precision floating point value.</returns>
			virtual double GetT(double value) sealed;




			/// <summary>
			/// This will attempt to convert the specified object value
			/// into a generic value of type double.
			/// </summary>
			/// <param name="value">An object to attempt to cast into double</param>
			/// <returns>A double representing the object value specified</returns>
			virtual double GetT(Object ^value) sealed;

			#pragma endregion

			#pragma region To specific types

			/// <summary>
			/// Converts a specified value of type double into a byte value.
			/// </summary>
			/// <param name="value">A value of type double</param>
			/// <returns>A byte converted from the specified value of type double</returns>
			virtual Byte ToByte(double value) sealed;

			/// <summary>
			/// Converts a specified value of type double value into a 16-bit short integer
			/// </summary>
			/// <param name="value">A generic of type double to convert into a short integer</param>
			/// <returns>A short integer representation created from the specified value</returns>
			virtual short ToInt16(double value) sealed;


			/// <summary>
			/// Converts the specified valud of type double into a 32-bit integer
			/// </summary>
			/// <param name="value">a value of type double to convert into a 32-bit integer</param>
			/// <returns>an 32-bit integer created from the specified value</returns>
			virtual int ToInt32(double value) sealed;

			/// <summary>
			/// Converts a specified value of type double into a 64-bit long integer
			/// </summary>
			/// <param name="value">the value of type double to convert int a 64-bit long integer</param>
			/// <returns>A 64-bit long integer created from the specified value</returns>
			virtual Int64 ToInt64(double value) sealed;

			/// <summary>
			/// Converts the specified value of type double value into a single-precision floating point decimal.
			/// </summary>
			/// <param name="value">A value of type double to into a single precision floating point decimal</param>
			/// <returns>A single-precision floating point decimal created from the specified value.</returns>
			virtual float ToSingle(double value) sealed;

			/// <summary>
			/// Converts the specified value of type float into a double-precision floating point decimal.
			/// </summary>
			/// <param name="value">The value of type float to convert into a double-precision floating point decimal</param>
			/// <returns>A double-precision floating point decimal created from the specified value</returns>
			virtual double ToDouble(double value) sealed;

			/// <summary>
			/// Converts a specified value of type double into an object
			/// </summary>
			/// <param name="value">The value of type double to convert into an object</param>
			/// <returns>The specified value cast as an object.</returns>
			virtual Object ^ToObject(double value) sealed;

			#pragma endregion

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the numeric minimum 
			/// </summary>
			property double Minimum
			{
				virtual double get() sealed;
			}

			/// <summary>
			/// Gets the numeric maximum
			/// </summary>
			property double Maximum
			{
				virtual double get() sealed;
			}

		#pragma endregion

		};
	}
}
