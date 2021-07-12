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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/6/2009 9:02:07 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;


namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// ColorRangeEventArgs
		/// </summary>
		public ref class ColorRangeEventArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			Color ^_startColor;
			Color ^_endColor;
			int _hueShift = 0;
			bool _hsl = false;
			bool _useColorRange = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ColorRangeEventArgs
			/// </summary>
		public:
			ColorRangeEventArgs(Color ^startColor, Color ^endColor, int hueShift, bool hsl, bool useRange);

			#pragma endregion



			#pragma region Properties

			/// <summary>
			/// Gets the start color
			/// </summary>
			property Color ^StartColor
			{
				Color ^get();
			protected:
				void set(Color ^value);
			}

			/// <summary>
			/// Gets the end color
			/// </summary>
			property Color ^EndColor
			{
				Color ^get();
			protected:
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the hue shift
			/// </summary>
			property int HueShift
			{
				int get();
			protected:
				void set(int value);
			}

			/// <summary>
			/// Gets a boolean.  If true, the ramp of colors should
			/// be built using the HSL characteristics of the start and
			/// end colors rather than the RGB characteristics
			/// </summary>
			property bool HSL
			{
				bool get();
			protected:
				void set(bool value);
			}

			/// <summary>
			/// Gets a boolean, true if this color range should be used.
			/// </summary>
			property bool UseColorRange
			{
				bool get();
				void set(bool value);
			}

			#pragma endregion



		};
	}
}
