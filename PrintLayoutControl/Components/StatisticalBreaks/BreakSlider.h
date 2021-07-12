#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ColorRange; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/27/2009 8:23:44 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// BreakSlider
		/// </summary>
		public ref class BreakSlider : IComparable<BreakSlider^>
		{
			#pragma region Private Variables

		private:
			double _value = 0;
			int _count = 0;
			ICategory ^_category;
			ICategory ^_nextCategory;
			Rectangle ^_graphBounds;
			bool _selected = false;
			Color ^_color;
			Color ^_selectColor;
			double _min = 0;
			double _max = 0;
			ColorRange ^_range;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of BreakSlider
			/// </summary>
			/// <param name="graphBounds">The bounds of the graph to draw in relative to the control.</param>
			/// <param name="minimum">The minimum value currently in view</param>
			/// <param name="maximum">The maximum value currently in view</param>
			/// <param name="range">The color range to connect to this slider.</param>
		public:
			BreakSlider(Rectangle ^graphBounds, double minimum, double maximum, ColorRange ^range);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Compares this value to the other value.
			/// </summary>
			/// <param name="other"></param>
			/// <returns></returns>
			virtual int CompareTo(BreakSlider ^other) sealed;

			/// <summary>
			/// This sets the values for the parental bounds, as well as the double
			/// values for the maximum and minimum values visible on the graph.
			/// </summary>
			/// <param name="graphBounds"></param>
			/// <param name="min"></param>
			/// <param name="max"></param>
			void Setup(Rectangle ^graphBounds, double min, double max);

			/// <summary>
			/// Causes this slider to draw itself to the specified graphics surface.
			/// </summary>
			/// <param name="g"></param>
			void Draw(Graphics ^g);

			/// <summary>
			/// Custom drawing
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics surface to draw to</param>
		protected:
			virtual void OnDraw(Graphics ^g);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the color range that this break is the maximum value for.
			/// </summary>
		public:
			property ColorRange ^Range
			{
				ColorRange ^get();
				void set(ColorRange ^value);
			}

			/// <summary>
			/// Gets the bounds of the handle that extends above the graph
			/// </summary>
			property Rectangle ^HandleBounds
			{
				Rectangle ^get();
			}

			/// <summary>
			/// Gets a bounding rectangle in coordinates relative to the parent
			/// </summary>
			property Rectangle ^Bounds
			{
				Rectangle ^get();
			}

			/// <summary>
			/// Gets or sets the category that has a maximum value equal to this break.
			/// </summary>
			property ICategory ^Category
			{
				ICategory ^get();
				void set(ICategory ^value);
			}



			/// <summary>
			/// Gets or sets the color of this slider
			/// </summary>
			property Color ^Color
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the integer count representing the number of members in the class.
			/// (Technically represented left of the line.
			/// </summary>
			property int Count
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the next category, which should have a minimum corresponding to this break.
			/// </summary>
			property ICategory ^NextCategory
			{
				ICategory ^get();
				void set(ICategory ^value);
			}



			/// <summary>
			/// Gets or sets the position of this slider 
			/// </summary>
			property float Position
			{
				float get();
				void set(float value);
			}



			/// <summary>
			/// Gets or sets whether or not this slider is selected.
			/// </summary>
			property bool Selected
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the selected color
			/// </summary>
			property Color ^SelectColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the double value where this break should occur.
			/// </summary>
			property double Value
			{
				double get();
				void set(double value);
			}






			#pragma endregion








		};
	}
}
