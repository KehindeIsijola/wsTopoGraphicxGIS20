#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class HueHandle; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/22/2009 11:21:12 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
//using namespace TopoGraphicxGIS::Main;
//using namespace TopoGraphicxGIS::Drawing;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// GradientControl
		/// </summary>
		[DefaultEvent("PositionChanging")]
		public ref class HueSlider : Control
		{
			/// <summary>
			/// Occurs as the user is adjusting the positions on either of the sliders
			/// </summary>
		public:
			event EventHandler ^PositionChanging;

			/// <summary>
			/// Occurs after the user has finished adjusting the positions of either of the sliders and has released control
			/// </summary>
			event EventHandler ^PositionChanged;

			#pragma region Private Variables


		private:
			int _min = 0;
			int _max = 0;
			HueHandle ^_leftHandle;
			HueHandle ^_rightHandle;
			int _hueShift = 0;
			bool _inverted = false;
			int _dx = 0;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GradientControl
			/// </summary>
		public:
			HueSlider();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Uses the hue values from the specified start and end color to set the handle positions.
			/// </summary>
			/// <param name="startColor">The start color that represents the left hue</param>
			/// <param name="endColor">The start color that represents the right hue</param>
			void SetRange(Color ^startColor, Color ^endColor);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets a boolean indicating whether the hue pattern should be flipped.
			/// </summary>
			property bool Inverted
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			///  Gets or sets an integer value indicating how much to adjust the hue to change where wrapping occurs.
			/// </summary>
			[Description("Gets or sets an integer value indicating how much to adjust the hue to change where wrapping occurs.")]
			property int HueShift
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the floating point position of the left slider.  This must range
			/// between 0 and 1, and to the left of the right slider, (therefore with a value lower than the right slider.)
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Content), TypeConverter(ExpandableObjectConverter::typeid)]
			property HueHandle ^LeftHandle
			{
				HueHandle ^get();
				void set(HueHandle ^value);
			}

			/// <summary>
			/// Gets or sets the floating point position of the right slider.  This must range
			/// between 0 and 1, and to the right of the left slider.
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Content), TypeConverter(ExpandableObjectConverter::typeid)]
			property HueHandle ^RightHandle
			{
				HueHandle ^get();
				void set(HueHandle ^value);
			}


			/// <summary>
			/// Gets or sets the maximum allowed value for the slider. 
			/// </summary>
			[Description("Gets or sets the maximum allowed value for the slider.")]
			property int Maximum
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the minimum allowed value for the slider. 
			/// </summary>
			[Description("Gets or sets the minimum allowed value for the slider.")]
			property int Minimum
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// The value represented by the left handle, taking into account
			/// whether or not the slider has been reversed.
			/// </summary>
			property float LeftValue
			{
				float get();
				void set(float value);
			}

			/// <summary>
			/// The value represented by the right handle, taking into account
			/// whether or not the slider has been reversed.
			/// </summary>
			property float RightValue
			{
				float get();
				void set(float value);

			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Prevent flicker
			/// </summary>
			/// <param name="pevent"></param>
		protected:
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

			/// <summary>
			/// Draw the clipped portion
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaint(PaintEventArgs ^e) override;

			/// <summary>
			/// Controls the actual drawing for this gradient slider control.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			virtual void OnDraw(Graphics ^g, Rectangle ^clipRectangle);

			/// <summary>
			/// Initiates slider dragging
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseDown(MouseEventArgs ^e) override;

			/// <summary>
			/// Handles slider dragging
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseMove(MouseEventArgs ^e) override;



			/// <summary>
			/// Handles the mouse up situation
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(MouseEventArgs ^e) override;

			/// <summary>
			/// Fires the Position Changing event while either slider is being dragged
			/// </summary>
			virtual void OnPositionChanging();

			/// <summary>
			/// Fires the Position Changed event after sliders are released
			/// </summary>
			virtual void OnPositionChanged();

			#pragma endregion

		};
	}
}
