#pragma once

#include "Descriptor.h"
#include "Vectors/IntervalMethods.h"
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/14/2009 8:50:58 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// EditorSettings
		/// </summary>
		[Serializable]
		public ref class EditorSettings : Descriptor
		{
			#pragma region Private Variables

		private:
			int _numBreaks = 0;
			bool _useColor = false;
			bool _hsl = false;
			Color ^_startColor;
			Color ^_endColor;
			int _hueShift = 0;
			IntervalMethods _intervalMethod = safe_cast<IntervalMethods>(0);
			int _maxSampleCount = 0;
			bool _rampColors = false;
			IntervalSnapMethods _intervalSnapMethod = safe_cast<IntervalSnapMethods>(0);
			int _intervalRoundingDigits = 0;
			String ^_excludeExpression;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of EditorSettings
			/// </summary>
		public:
			EditorSettings();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties




			/// <summary>
			/// Gets or sets the characteristics of the "right" color.
			/// </summary>
			[Serialize("EndColor")]
			property Color ^EndColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets a string that allows the user to use any of the
			/// data fields to eliminate values from being considered as part
			/// of the histogram for statistical interval calculations.
			/// </summary>
			[Serialize("ExcludeExpression")]
			property String ^ExcludeExpression
			{
				String ^get();
				void set(String ^value);
			}


			/// <summary>
			/// Gets or sets a boolean indicating to display
			/// the hue, saturation, lightness as bounds
			/// instead of start-color, end-color.
			/// </summary>
			[Serialize("HueSatLight")]
			property bool HueSatLight
			{
				bool get();
				void set(bool value);
			}



			/// <summary>
			/// Gets or sets the hue shift.
			/// </summary>
			[Serialize("HueShift")]
			property int HueShift
			{
				int get();
				void set(int value);
			}


			/// <summary>
			/// Gets or sets the interval method
			/// </summary>
			[Serialize("IntervalMethod")]
			property IntervalMethods IntervalMethod
			{
				IntervalMethods get();
				void set(IntervalMethods value);
			}


			/// <summary>
			/// Gets or sets the maximum sample count.
			/// </summary>
			[Serialize("MaxSampleCount")]
			property int MaxSampleCount
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the integer count if equal breaks are used
			/// </summary>
			[Serialize("NumBreaks")]
			property int NumBreaks
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets whether this editor should ramp the colors, 
			/// or use randomly generated colors.  The default is random.
			/// </summary>
			[Serialize("RampColors")]
			property bool RampColors
			{
				bool get();
				void set(bool value);
			}


			/// <summary>
			/// Gets or sets the characteristics of the "left" color.
			/// </summary>
			[Serialize("StartColor")]
			property Color ^StartColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets whether to use the color specifications
			/// </summary>
			[Serialize("UseColorRange")]
			property bool UseColorRange
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets how intervals like equal breaks choose the
			/// actual values, and whether they are rounded or snapped.
			/// </summary>
			[Serialize("IntervalSnapMethod")]
			property IntervalSnapMethods IntervalSnapMethod
			{
				IntervalSnapMethods get();
				void set(IntervalSnapMethods value);
			}

			/// <summary>
			/// Gets or sets the number of digits to preserve when IntervalSnapMethod is set to Rounding
			/// </summary>
			[Serialize("IntervalRoundingDigits")]
			property int IntervalRoundingDigits
			{
				int get();
				void set(int value);
			}


			#pragma endregion



		};
	}
}
