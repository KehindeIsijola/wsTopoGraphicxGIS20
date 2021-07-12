#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/4/2009 10:46:33 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;


namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// ColorRange
		/// </summary>
		public ref class ColorRange
		{
		private:
			Color ^_color;
			Range ^_range;

			/// <summary>
			/// Generates a color range with no limits and the color gray.
			/// </summary>
		public:
			ColorRange();

			/// <summary>
			/// Generates a color range with no limits of the specified color
			/// </summary>
			/// <param name="color">The System.Drawing.Color to use</param>
			ColorRange(Color ^color);

			/// <summary>
			/// Generates a color range with the specified color and range.
			/// </summary>
			/// <param name="color">The System.Drawing.Color to use for this range</param>
			/// <param name="range">The numeric bounds to use for this color.</param>
			ColorRange(Color ^color, Range ^range);

			/// <summary>
			/// Creates a new ColorRange using the specified color and the specified
			/// nullable double values.  A null value represents an unbounded range.
			/// </summary>
			/// <param name="color">The System.Drawing.Color to use</param>
			/// <param name="max">A double value representing the maximum (exclusive)</param>
			/// <param name="min">A double value representing the minimum value (inclusive)</param>
			ColorRange(Color ^color, Nullable<double> min, Nullable<double> max);

			/// <summary>
			/// Gets a boolean that is true if the specified value falls within the specified range.
			/// </summary>
			/// <param name="value">The double value to test</param>
			/// <returns>Boolean, true if the value is within the Range.</returns>
			bool Contains(double value);

			/// <summary>
			/// Gets or sets the System.Drawing.Color for this range.
			/// </summary>
			property Color ^Color
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the numeric range for which the color is valid.
			/// </summary>
			property Range ^Range
			{
				Range ^get();
				void set(Range ^value);
			}

		};
	}
}
