#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class HueSlider; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/26/2009 2:13:31 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::ComponentModel;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// RoundedSlider
		/// </summary>
		public ref class HueHandle
		{
			#pragma region Private Variables

		private:
			float _position = 0;
			Color ^_color;
			int _width = 0;
			int _roundingRadius = 0;
			HueSlider ^_parent;
			bool _isDragging = false;
			bool _visible = false;
			bool _left = false;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of RoundedSlider
			/// </summary>
		public:
			HueHandle();

			/// <summary>
			/// Creates a new instance of a rounded handle, specifying the parent gradient slider 
			/// </summary>
			/// <param name="parent"></param>
			HueHandle(HueSlider ^parent);


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Draws this slider on the specified graphics object
			/// </summary>
			/// <param name="g"></param>
			void Draw(Graphics ^g);

			/// <summary>
			/// Gets the bounds of this handle in the coordinates of the parent slider.
			/// </summary>
			Rectangle ^GetBounds();



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets a boolean indicating whether this is visible or not
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsDragging
			{
				bool get();
				void set(bool value);
			}


			/// <summary>
			/// Gets or sets the parent
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property HueSlider ^Parent
			{
				HueSlider ^get();
				void set(HueSlider ^value);
			}

			/// <summary>
			/// Gets or sets the Position
			/// </summary>
			[Description("Gets or sets the Position")]
			property float Position
			{
				float get();
				void set(float value);
			}

			/// <summary>
			/// Gets or sets whether this handle should behave like a left handle, 
			/// meaning that it reads values from its right side rather than the left.
			/// </summary>
			property bool Left
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the integer width of this slider in pixels.
			/// </summary>
			[Description("Gets or sets the integer width of this slider in pixels.")]
			property int Width
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the basic color of the slider
			/// </summary>
			[Description("Gets or sets the basic color of the slider")]
			property Color ^Color
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the integer describing the radius of the curves in the corners of the slider
			/// </summary>
			[Description("Gets or sets the integer describing the radius of the curves in the corners of the slider")]
			property int RoundingRadius
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets a boolean that controls whether or not this handle is drawn and visible.
			/// </summary>
			property bool Visible
			{
				bool get();
				void set(bool value);
			}


			#pragma endregion



		};
	}
}
