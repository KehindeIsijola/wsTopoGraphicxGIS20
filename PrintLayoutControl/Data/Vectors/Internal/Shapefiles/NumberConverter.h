#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/7/2008 10:27:12 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// Numbers are based on the old school dbf definitions of data formats, and so can only store
		/// a very limited range of values.
		/// </summary>
		public ref class NumberConverter
		{
			/// <summary>
			/// Numbers can contain ASCII text up till 18 characters long, but no longer
			/// </summary>
		public:
			static constexpr int MaximumLength = 18;

			#pragma region Private Variables

		private:
			int _length = 0; // when the number is treated like a string, this is the total length, including minus signs and decimals.
			int _decimalCount = 0; // when the number is treated like a string, this is the number of recorded values after the decimal, plus one digit in front of the decimal.
			initonly Random ^_rnd;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of NumberConverter where the length and decimal count are known.
			/// </summary>
		public:
			NumberConverter(int inLength, int inDecimalCount);

			/// <summary>
			/// Cycles through the numeric values in the specified column and determines a selection of 
			/// length and decimal count can accurately store the data.
			/// </summary>
			NumberConverter(IList<double> ^values);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a new, random double that is constrained by the specified length and decimal count.
			/// </summary>
			/// <returns></returns>
			double RandomDouble();

			/// <summary>
			/// Creates a new, random float that is constrained by the specified length and decimal count.
			/// </summary>
			/// <returns>A new float.  Floats can only store about 8 digits of precision, so specifying a high </returns>
			float RandomFloat();

			/// <summary>
			/// Creates a new, random decimal that is constrained by the specified length and decimal count.
			/// </summary>
			/// <returns></returns>
			Decimal RandomDecimal();


			/// <summary>
			/// Creates a new random array of characters that represents a number and is constrained by the specified length and decimal count
			/// </summary>
			/// <param name="numDigits">The integer number of significant (non-zero) digits that should be created as part of the number.</param>
			/// <returns>A character array of that matches the length and decimal count specified by this properties on this number converter</returns>
			array<Char> ^RandomChars(int numDigits);


			/// <summary>
			/// Converts from a string, or 0 if the parse failed
			/// </summary>
			/// <param name="value">The string value to parse</param>
			/// <returns></returns>
			double FromString(String ^value);

			/// <summary>
			/// Converts the specified double value to a string that can be used for the number field
			/// </summary>
			/// <param name="number">The double precision floating point value to convert to a string</param>
			/// <returns>A string version of the specified number</returns>
			String ^ToString(double number);

			/// <summary>
			/// Converts the specified decimal value to a string that can be used for the number field
			/// </summary>
			/// <param name="number">The decimal value to convert to a string</param>
			/// <returns>A string version of the specified number</returns>
			String ^ToString(Decimal number);

			/// <summary>
			/// Converts the specified decimal value to a string that can be used for the number field
			/// </summary>
			/// <param name="number">The decimal value to convert to a string</param>
			/// <returns>A string version of the specified number</returns>
			array<Char> ^ToChar(double number);

			/// <summary>
			/// Converts the specified decimal value to a string that can be used for the number field
			/// </summary>
			/// <param name="number">The decimal value to convert to a string</param>
			/// <returns>A string version of the specified number</returns>
			array<Char> ^ToChar(float number);

			/// <summary>
			/// Converts the specified decimal value to a string that can be used for the number field
			/// </summary>
			/// <param name="number">The decimal value to convert to a string</param>
			/// <returns>A string version of the specified number</returns>
			array<Char> ^ToChar(Decimal number);

			/// <summary>
			/// Converts the specified float value to a string that can be used for the number field
			/// </summary>
			/// <param name="number">The floating point value to convert to a string</param>
			/// <returns>A string version of the specified number</returns>
			String ^ToString(float number);



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or set the length
			/// </summary>
			property int Length
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the decimal count to use for this number converter
			/// </summary>
			property int DecimalCount
			{
				int get();
				void set(int value);
			}


			#pragma endregion



		};
	}
}
