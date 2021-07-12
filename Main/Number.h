#pragma once

#include "NumberFormats.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/3/2008 5:21:49 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Text;
using namespace System;
namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// NumberFormat
		/// </summary>
		public value class Number : IComparable, IComparable<Number>, IComparable<double>
		{

			#pragma region Private methods

		private:
			int _decimalCount = 0;
			int _significantFigures = 0;
			NumberFormats _format = safe_cast<NumberFormats>(0);
			double _value = 0;
			bool _hasValue = false;

			#pragma endregion



			/// <summary>
			/// Creates a value from an object
			/// </summary>
			/// <param name="value">A numeric value that is, or can be parsed to a numeric value.</param>
			/// <exception cref="TopoGraphicxGIS.Main.NonNumericLogException">Not Numeric</exception>
		public:
			Number(Object ^value);

			/// <summary>
			/// Creates a number to fit the specified double value.
			/// </summary>
			/// <param name="value">A double</param>
			Number(double value);

			/// <summary>
			/// Creates a number to fit the specified int value
			/// </summary>
			/// <param name="value">An integer</param>
			Number(int value);

			/// <summary>
			/// Creates a number to fit the specified float value
			/// </summary>
			/// <param name="value">The value to work with</param>
			Number(float value);

			/// <summary>
			/// Creates a number from a short
			/// </summary>
			/// <param name="value">A short</param>
			Number(short value);

			/// <summary>
			/// Gets the alphabetical letter code for ToString(-Code-)
			/// </summary>
			property String ^Code
			{
				String ^get();

			}

			/// <summary>
			/// A NumberFormats enumeration giving the various formatting options
			/// </summary>
			property NumberFormats Format
			{
				NumberFormats get();
				void set(NumberFormats value);
			}

			/// <summary>
			/// Tests to see if a value has been assigned to this Number
			/// </summary>
			property bool IsEmpty
			{
				bool get();
			}

			/// <summary>
			/// Gets or sets the number of digits that folow the decimal 
			/// when converting this value to string notation.
			/// </summary>
			property int DecimalsCount
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets the precision (determined by the data type) which
			/// effectively describes how many significant figures there are.
			/// </summary>
			property int SignificantFigures
			{
				int get();
			}

			/// <summary>
			/// Gets this number as a double
			/// </summary>
			/// <returns>a double</returns>
			property double Value
			{
				double get();
				void set(double value);
			}





			/// <summary>
			/// Returns this Number as a string.
			/// </summary>
			/// <returns>The string created using the specified number format and precision.</returns>
			virtual String ^ToString() override;

			/// <summary>
			/// Returns this Number as a string.
			/// </summary>
			/// <param name="provider">An IFormatProvider that provides culture specific formatting information.</param>
			/// <returns>A string with the formatted number.</returns>
			String ^ToString(IFormatProvider ^provider);

			/// <summary>
			/// Returns this Number as a string.
			/// </summary>
			/// <param name="format">A string that controls how this value should be formatted.</param>
			/// <returns>A string with the formatted number.</returns>
			String ^ToString(String ^format);

			/// <summary>
			///  Returns this Number as a string.
			/// </summary>
			/// <param name="format">A string that controls how this value should be formatted.</param>
			/// <param name="provider">An IFormatProvider that provides culture specific formatting information.</param>
			/// <returns>A string with the formatted number.</returns>
			String ^ToString(String ^format, IFormatProvider ^provider);


			/// <summary>
			/// Gets this number as an int 32
			/// </summary>
			/// <returns>An integer</returns>
			int ToInt32();

			/// <summary>
			/// Gets this number as a short, or a short.MaxValue/short.MinValue
			/// </summary>
			/// <returns>A short</returns>
			short ToInt16();

			/// <summary>
			/// Gets this number as a float
			/// </summary>
			/// <returns>A float </returns>
			float ToFloat();




			/// <summary>
			/// Compares this with the specified value.  Returns 1 if the other
			/// item is greater than this value, 0 if they are equal and -1 if
			/// the other value is less than this value.
			/// </summary>
			/// <param name="other">The value to be tested.</param>
			/// <returns>An integer: 1 if the other
			/// item is greater than this value, 0 if they are equal and -1 if
			/// the other value is less than this value. </returns>
			virtual int CompareTo(Object ^other) sealed;


			/// <summary>
			/// Compares this with the specified value.  Returns 1 if the other
			/// item is greater than this value, 0 if they are equal and -1 if
			/// the other value is less than this value.
			/// </summary>
			/// <param name="other">The value to be tested.</param>
			/// <returns>An integer: 1 if the other
			/// item is greater than this value, 0 if they are equal and -1 if
			/// the other value is less than this value. </returns>
			virtual int CompareTo(double other) sealed;


			/// <summary>
			/// Compares this with the specified value.  Returns 1 if the other
			/// item is greater than this value, 0 if they are equal and -1 if
			/// the other value is less than this value.
			/// </summary>
			/// <param name="other">The value to be tested.</param>
			/// <returns>An integer: 1 if the other
			/// item is greater than this value, 0 if they are equal and -1 if
			/// the other value is less than this value. </returns>
			virtual int CompareTo(Number other) sealed;

		};
	}
}
