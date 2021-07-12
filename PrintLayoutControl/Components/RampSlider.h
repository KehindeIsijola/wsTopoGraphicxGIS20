#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ColorButton; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/7/2009 2:40:12 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
//using namespace TopoGraphicxGIS::Drawing;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace System::Drawing::Drawing2D;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// RampSlider
		/// </summary>
		[DefaultEvent("ValueChanged"), DefaultProperty("Value"), ToolboxBitmap(RampSlider::typeid, "RampSlider.ico")]
		public ref class RampSlider : Control
		{
			#pragma region Events

			/// <summary>
			/// Occurs when the slider has been controlled to alter the value.
			/// </summary>
		public:
			event EventHandler ^ValueChanged;

			#pragma endregion


			#pragma region Private Variables

		private:
			Color ^_maxColor;
			Color ^_minColor;
			Color ^_sliderColor;
			double _value = 0;
			bool _flipText = false;
			double _min = 0;
			double _max = 0;
			Orientation ^_orientation;
			bool _flipRamp = false;
			bool _showTicks = false;
			Color ^_tickColor;
			Rectangle ^_textRectangle;
			Rectangle ^_rampRectangle;
			Rectangle ^_sliderRectangle;
			bool _showMinimum = false;
			bool _showMaximum = false;
			bool _showValue = false;
			String ^_numberFormat;
			float _rampRadius = 0;
			float _sliderRadius = 0;
			String ^_rampText;
			System::Drawing::Font ^_rampTextFont;
			Color ^_rampTextColor;
			ContentAlignment ^_rampTextPosition;
			bool _rampTextBehindRamp = false;
			bool _invertRamp = false;
			float _tickSpacing = 0;
			bool _isDragging = false;
			Point ^_dragOffset;
			TopoGraphicxGIS::Components::ColorButton ^_colorButton;
			bool _ignore = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of RampSlider
			/// </summary>
		public:
			RampSlider();



			#pragma endregion

			#pragma region Methods





			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets a color button.  In this case, the ramp slider will display the opacity range for
			/// the color specified by the color button.  The color button may become transparent, but the
			/// opacity range will always show transparent to opaque, matching the RGB signature of the color
			/// from the color button.
			/// </summary>
			[Category("Connections"), Description("Gets or sets the color button that this should become the opacity slider for.")]
			property TopoGraphicxGIS::Components::ColorButton ^ColorButton
			{
				TopoGraphicxGIS::Components::ColorButton ^get();
				void set(TopoGraphicxGIS::Components::ColorButton ^value);
			}

		private:
			void ColorButtonColorChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Gets or sets a boolean indicating whether the minimum and maximum should exchange places
			/// </summary>
		public:
			[Category("Ramp"), Description("Gets or sets a boolean indicating whether the minimum and maximum should exchange places")]
			property bool FlipRamp
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean that represents whether to mirror the shape of the ramp.
			/// If the ramp is horizontal, this will change whether the top or the bottom of the
			/// ramp changes.
			/// </summary>
			[Category("Ramp"), Description("Gets or sets a boolean that represents whether to mirror the shape of the ramp.  If the ramp is horizontal, this will change whether the top or the bottom of the ramp changes.")]
			property bool InvertRamp
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a value indicating whether to draw any labeled values on the opposite side of the ramp.
			/// </summary>
			[Category("Text"), Description("Gets or sets a value indicating whether to draw any labeled values on the opposite side of the ramp.")]
			property bool FlipText
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the maximum value of this slider.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the maximum value of this slider")]
			property double Maximum
			{
				double get();
				void set(double value);
			}


			/// <summary>
			/// Gets or sets the color at the maximum of the ramp
			/// </summary>
			[Category("Ramp"), Description("Gets or sets the color at the top of the ramp.")]
			property Color ^MaximumColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the minimum allowed value, and therefore the minimum position of the slider.
			/// If this is set above value or maximum, those values will be set equal to this value.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the minimum allowed value")]
			property double Minimum
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the color of the minimum of the ramp.
			/// </summary>
			[Category("Ramp"), Description("Gets or sets the color of the bottom of the ramp.")]
			property Color ^MinimumColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the Number format to use for the min, max and value.
			/// </summary>
			[Category("Text"), Description("Gets or sets the Number format to use for the min, max and value.")]
			property String ^NumberFormat
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets whether the ramp and text should be organized horizontally or vertically.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets whether the ramp and text should be organized horizontally or vertically.")]
			property Orientation ^Orientation
			{
				System::Windows::Forms::Orientation ^get();
				void set(System::Windows::Forms::Orientation ^value);
			}



			/// <summary>
			/// Gets or sets the numeric radius that controls the rounding on the ramp.
			/// </summary>
			[Category("Ramp"), Description("Gets or sets the numeric radius that controls the rounding on the ramp.")]
			property float RampRadius
			{
				float get();
				void set(float value);
			}

			/// <summary>
			/// Gets or sets the text that appears behind the ramp, if any.
			/// </summary>
			[Category("Ramp Text"), Description("Gets or sets the text that appears behind the ramp, if any.")]
			property String ^RampText
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets a boolean that, if ture, will cause the text to be drawn behind the ramp instead of in front of the ramp.
			/// This can be useful if attempting to illustrate opacity by using some text.
			/// </summary>
			[Category("Ramp Text"), Description("Gets or sets a boolean that, if ture, will cause the text to be drawn behind the ramp instead of in front of the ramp.  This can be useful if attempting to illustrate opacity by using some text.")]
			property bool RampTextBehindRamp
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Controls the actual text of the ramp
			/// </summary>
			[Category("Ramp Text"), Description("Gets or sets the text that appears behind the ramp, if any.")]
			property System::Drawing::Font ^RampTextFont
			{
				System::Drawing::Font ^get();
				void set(System::Drawing::Font ^value);
			}

			/// <summary>
			/// Gets or sets the color of the text that appears in the ramp
			/// </summary>
			[Category("Ramp Text"), Description("Gets or sets the color of the text ")]
			property Color ^RampTextColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the positioning of ramp text in relative to the ramp itself.
			/// </summary>
			[Category("Ramp Text"), Description("Gets or sets the positioning of ramp text in relative to the ramp itself.")]
			property ContentAlignment ^RampTextAlignment
			{
				ContentAlignment ^get();
				void set(ContentAlignment ^value);
			}

			/// <summary>
			/// Gets or sets a boolean, that if true will label the maximum value.
			/// </summary>
			[Category("Text"), Description("Gets or sets a boolean, that if true will label the maximum value.")]
			property bool ShowMaximum
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean, that if true will label the minimum value.
			/// </summary>
			[Category("Text"), Description("Gets or sets a boolean, that if true will label the minimum value.")]
			property bool ShowMinimum
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean, that if true will label the chosen value.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets a boolean, that if true will label the chosen value.")]
			property bool ShowValue
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean indicating whether to draw tickmarks along the straight axis of the ramp.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets a boolean indicating whether to draw tickmarks along the straight axis of the ramp.")]
			property bool ShowTicks
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the basic color of the slider.
			/// </summary>
			[Category("Slider"), Description("Gets or sets the basic color of the slider.")]
			property Color ^SliderColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the numeric radius that controls the rounding on the ramp.
			/// </summary>
			[Category("Slider"), Description("Gets or sets the numeric radius that controls the rounding on the ramp.")]
			property float SliderRadius
			{
				float get();
				void set(float value);
			}



			/// <summary>
			/// Gets or sets the color that will be used to draw the ticks.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the color that will be used to draw the ticks.")]
			property Color ^TickColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the spacing to use for the ticks.  These will be drawn between
			/// the minimum and maximum values.
			/// </summary>
			property float TickSpacing
			{
				float get();
				void set(float value);
			}


			/// <summary>
			/// Gets or sets a value ranging from Min to Max.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the position of the slider relative to the left side of the slider control")]
			property double Value
			{
				double get();
				void set(double value);
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Does the actual drawing in client coordinates
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
		protected:
			virtual void OnDraw(Graphics ^g, Rectangle ^clipRectangle);

			/// <summary>
			/// Draws the tick marks on this slider
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			virtual void OnDrawTicks(Graphics ^g, Rectangle ^clipRectangle);

			/// <summary>
			/// Draws the text that appears inside the ramp.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			virtual void OnDrawRampText(Graphics ^g, Rectangle ^clipRectangle);




			/// <summary>
			/// Draws the ramp itself.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			virtual void OnDrawRamp(Graphics ^g, Rectangle ^clipRectangle);




			/// <summary>
			/// Draws the slider itself in client coordinates
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			virtual void OnDrawSlider(Graphics ^g, Rectangle ^clipRectangle);

			/// <summary>
			/// Draws the text for Minimum and Maximum
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			virtual void OnDrawText(Graphics ^g, Rectangle ^clipRectangle);


			/// <summary>
			/// Fires the MouseDown event
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseDown(MouseEventArgs ^e) override;

			/// <summary>
			/// Handles the Mouse up scenario to stop dragging 
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(MouseEventArgs ^e) override;

			/// <summary>
			/// Fires the Value Changed event
			/// </summary>
			virtual void OnValueChanged();

			/// <summary>
			/// Handles the dragging code
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseMove(MouseEventArgs ^e) override;



			/// <summary>
			/// Prevent flicker
			/// </summary>
			/// <param name="pevent"></param>
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

			/// <summary>
			/// Draw the clipped portion
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaint(PaintEventArgs ^e) override;

			/// <summary>
			/// Occurs on the resize event
			/// </summary>
			/// <param name="e"></param>
			virtual void OnResize(EventArgs ^e) override;

			#pragma region Private Functions


		private:
			void DrawRampHorizontal(Graphics ^g, Rectangle ^clipRectangle, RectangleF ^bounds);


			void DrawRampVertical(Graphics ^g, Rectangle ^clipRectangle);


			void DrawRampTextHorizontal(Graphics ^g, Rectangle ^clipRectangle, RectangleF ^bounds);

			void DrawRampTextVertical(Graphics ^g, Rectangle ^clipRectangle);

			Rectangle ^RampBounds(Graphics ^g);

			SizeF ^LabelSize();

			SizeF ^LabelSize(Graphics ^g);

			Rectangle ^TextBounds(Graphics ^g);


			#pragma endregion


			#pragma endregion


		};
	}
}
