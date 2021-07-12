#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class RoundedHandle; } }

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
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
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
		public ref class GradientSlider : Control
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
			float _min = 0;
			float _max = 0;
			RoundedHandle ^_leftHandle;
			RoundedHandle ^_rightHandle;
			Color ^_minColor;
			Color ^_maxColor;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GradientControl
			/// </summary>
		public:
			GradientSlider();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the floating point position of the left slider.  This must range
			/// between 0 and 1, and to the left of the right slider, (therefore with a value lower than the right slider.)
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Content), TypeConverter(ExpandableObjectConverter::typeid)]
			property RoundedHandle ^LeftHandle
			{
				RoundedHandle ^get();
				void set(RoundedHandle ^value);
			}

			/// <summary>
			/// Gets or sets the floating point position of the right slider.  This must range
			/// between 0 and 1, and to the right of the left slider.
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Content), TypeConverter(ExpandableObjectConverter::typeid)]
			property RoundedHandle ^RightHandle
			{
				RoundedHandle ^get();
				void set(RoundedHandle ^value);
			}

			/// <summary>
			/// Gets or sets the minimum allowed value for the slider. 
			/// </summary>
			[Description("Gets or sets the minimum allowed value for the slider.")]
			property float Minimum
			{
				float get();
				void set(float value);
			}

			/// <summary>
			/// Gets or sets the color associated with the minimum color
			/// </summary>
			[Description("Gets or sets the color associated with the minimum value")]
			property Color ^MinimumColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the maximum allowed value for the slider. 
			/// </summary>
			[Description("Gets or sets the maximum allowed value for the slider.")]
			property float Maximum
			{
				float get();
				void set(float value);
			}

			/// <summary>
			/// Gets or sets the color associated with the maximum value.
			/// </summary>
			[Description("Gets or sets the color associated with the maximum value.")]
			property Color ^MaximumColor
			{
				Color ^get();
				void set(Color ^value);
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
