#pragma once

#include "LegendItem.h"
#include "Vectors/IntervalSnapMethods.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class Range; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class EditorSettings; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/11/2009 10:24:02 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Category
		/// </summary>
		public ref class Category : LegendItem
		{
			#pragma region Private Variables

		private:
			Object ^_tag;
			TopoGraphicxGIS::Drawing::Range ^_range;
			String ^_status;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Category
			/// </summary>
		public:
			Category();

			/// <summary>
			/// Creaates a new instance of this category, and tailors the range to the specifeid values.
			/// </summary>
			/// <param name="startValue">The start value</param>
			/// <param name="endValue">The end value</param>
			Category(Nullable<double> startValue, Nullable<double> endValue);
			/// <summary>
			/// Creates a category that has the same value for both minimum and maximum
			/// </summary>
			/// <param name="value">The value to use</param>
			Category(double value);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Applies the snapping rule directly to the categories, instead of the breaks.
			/// </summary>
			void ApplySnapping(IntervalSnapMethods method, int numDigits, List<double> ^values);

			/// <summary>
			/// Searches the list and returns the nearest value in the list to the specified value.
			/// </summary>
			/// <param name="value"></param>
			/// <param name="values"></param>
			/// <returns></returns>
		private:
			static double NearestValue(double value, List<double> ^values);

			/// <summary>
			/// Since rasters are numeric and not relying on an SQL expression, this allows
			/// this only sets the legend text using the method and digits to help with
			/// formatting.
			/// </summary>
			/// <param name="settings">An EditorSettings from either a feature scheme or color scheme.</param>
		public:
			virtual void ApplyMinMax(EditorSettings ^settings);

			/// <summary>
			/// Tests to see if the specified value falls in the range specified by this ColorCategory
			/// </summary>
			/// <param name="value">The value of type int to test</param>
			/// <returns>Boolean, true if the value was found in the range</returns>
			bool Contains(double value);

			/// <summary>
			/// Returns this Number as a string.  This uses the TopoGraphicxGIS.Globalization.CulturePreferences and
			/// Controls the number type using the NumberFormat enumeration plus the DecimalCount to create
			/// a number format.
			/// </summary>
			/// <returns>The string created using the specified number format and precision.</returns>
			virtual String ^ToString() override;

			/// <summary>
			///  Returns this Number as a string.
			/// </summary>
			/// <param name="method">Specifies how the numbers are modified so that the numeric text can be cleaned up.</param>
			/// <param name="digits">An integer clarifying digits for rounding or significant figure situations.</param>
			/// <returns>A string with the formatted number.</returns>
			virtual String ^ToString(IntervalSnapMethods method, int digits);

			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Maximum this is a convenient caching tool only, and doesn't control the filter expression at all.
			/// Use ApplyMinMax after setting this to update the filter expression.
			/// </summary>
			[Description("Gets or sets the maximum value for this category using the scheme field.")]
			[Serialize("Maximum")]
			property Nullable<double> Maximum
			{
				Nullable<double> get();
				void set(Nullable<double> value);
			}


			/// <summary>
			/// Gets or sets the color to be used for this break.  For
			/// BiValued breaks, this only sets one of the colors.  If
			/// this is higher than the high value, both are set to this.
			/// If this equals the high value, IsBiValue will be false.
			/// </summary>
			[Description("Gets or sets a minimum value for this category using the scheme field.")]
			[Serialize("Minimum")]
			property Nullable<double> Minimum
			{
				Nullable<double> get();
				void set(Nullable<double> value);
			}


			/// <summary>
			/// Gets the numeric Range for this color break.
			/// </summary>
			property TopoGraphicxGIS::Drawing::Range ^Range
			{
				TopoGraphicxGIS::Drawing::Range ^get();
				void set(TopoGraphicxGIS::Drawing::Range ^value);
			}

			/// <summary>
			/// Gets or sets a status message for this string.
			/// </summary>
			property String ^Status
			{
				String ^get();
				void set(String ^value);
			}


			/// <summary>
			/// This is not used by TopoGraphicxGIS, but is provided for convenient linking for this object
			/// in plugins or other applications.
			/// </summary>
			property Object ^Tag
			{
				Object ^get();
				void set(Object ^value);
			}


			#pragma endregion



		};
	}
}
