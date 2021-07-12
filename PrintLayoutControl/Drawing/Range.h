#pragma once

#include "Vectors/IntervalSnapMethods.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/3/2009 10:10:33 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Numeric range using doubles
		/// </summary>
		public ref class Range
		{
			#pragma region Private Variables

			/// <summary>
			/// The minimum value.  If this is null, the lower range is unbounded.
			/// </summary>
		private:
			Nullable<double> _minimum;
			/// <summary>
			/// The maximum value.  If this is null, the upper range is unbounded.
			/// </summary>
			Nullable<double> _maximum;

			/// <summary>
			/// Boolean, true if the the lower bounds includes the minimum value.
			/// </summary>
			bool _minIsInclusive = false;

			/// <summary>
			/// Boolean, true if the upper bounds includes the maximum value.
			/// </summary>
			bool _maxIsInclusive = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Range
			/// </summary>
			/// <param name="value1">Either bound of the range</param>
			/// <param name="value2">The other bound of the range</param>
		public:
			Range(Nullable<double> value1, Nullable<double> value2);

			/// <summary>
			/// Creates an equality type range where both the minimum and maximum are the
			/// same value and both are inclusive.
			/// </summary>
			/// <param name="value"></param>
			Range(double value);

			/// <summary>
			/// A string expression that can be two separate numbers separated by a dash,
			/// </summary>
			/// <param name="expression"></param>
			Range(String ^expression);


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Expresses this range in string form.  By default, ranges include the maximum,
			/// and exclude the minimum.  A null value for one expression will result in a
			/// a semi-unbounded range using the greater than or less than symbols.  A null
			/// expression for both values is completely unbounded and will result in a string
			/// that reads like [All Values].
			/// </summary>
			/// <returns>A string representing the range.</returns>
			virtual String ^ToString() override;

			/// <summary>
			/// This is a slightly more complex specification where the numeric formatting
			/// controls how the generated string will appear.
			/// </summary>
			/// <param name="method">The interval snap method</param>
			/// <param name="digits">This is only used for rounding or significant figures, but controls those options</param>
			/// <returns>A string equivalent of this range, but using a number format.</returns>
			String ^ToString(IntervalSnapMethods method, int digits);

			/// <summary>
			/// Generates a valid SQL query expression for this range, using the field string
			/// as the member being compared.  The field string should already be bound in
			/// brackets, or put together as a normal composit like "[males]/[pop1990]"
			/// </summary>
			/// <param name="field">The field name to build into an expression.  This should already be wrapped in square brackets.</param>
			/// <returns>The string SQL query expression.</returns>
			String ^ToExpression(String ^field);

			/// <summary>
			/// Tests to determine if this range contains the specified double value.
			/// </summary>
			/// <param name="value">the double value to test</param>
			/// <returns>Boolean, true if the value is within the current bounds.</returns>
			bool Contains(double value);



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets teh Minimum value.  If this is null, the lower range is unbounded.
			/// </summary>
			property Nullable<double> Minimum
			{
				Nullable<double> get();
				void set(Nullable<double> value);
			}

			/// <summary>
			/// The maximum value.  If this is null, the upper range is unbounded.
			/// </summary>
			property Nullable<double> Maximum
			{
				Nullable<double> get();
				void set(Nullable<double> value);
			}

			/// <summary>
			/// Boolean, true if the the lower bounds includes the minimum value.
			/// </summary>
			property bool MinIsInclusive
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Boolean, true if the upper bounds includes the maximum value.
			/// </summary>
			property bool MaxIsInclusive
			{
				bool get();
				void set(bool value);
			}


			#pragma endregion

		private:
			String ^Format(double value, IntervalSnapMethods method, int digits);

			/// <summary>
			/// If the minimum and maximum are out of order, this reverses them.
			/// </summary>
			void FixOrder();

			static int CountOf(String ^source, String ^instance);

		};
	}
}
