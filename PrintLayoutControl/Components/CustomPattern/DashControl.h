#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class SquareButton; } }
namespace TopoGraphicxGIS { namespace Components { ref class DashSliderHorizontal; } }
namespace TopoGraphicxGIS { namespace Components { ref class DashSliderVertical; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/1/2009 9:07:49 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// DashControl
		/// </summary>
		public ref class DashControl : Control
		{
			#pragma region Events

			/// <summary>
			/// Occurs any time any action has occured that changes the pattern.
			/// </summary>
		public:
			event EventHandler ^PatternChanged;

			#pragma endregion

			#pragma region Private Variables

		private:
			double _lineWidth = 0;
			SizeF ^_blockSize;
			Color ^_lineColor;
			List<SquareButton^> ^_horizontalButtons;
			List<SquareButton^> ^_verticalButtons;
			DashSliderHorizontal ^_horizontalSlider;
			DashSliderVertical ^_verticalSlider;
			Color ^_butttonUpLitColor;
			Color ^_buttonUpDarkColor;
			Color ^_buttonDownLitColor;
			Color ^_buttonDownDarkColor;
			initonly Timer ^_highlightTimer;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DashControl
			/// </summary>
		public:
			DashControl();





			#pragma endregion

			#pragma region Methods


			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets the boolean pattern for the horizontal patterns that control the custom
			/// dash style.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property array<bool> ^DashButtons
			{
				array<bool> ^get();
				void set(array<bool> ^value);
			}

			/// <summary>
			/// Gets or sets the boolean pattern for the vertical patterns that control the custom
			/// compound array.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property array<bool> ^CompoundButtons
			{
				array<bool> ^get();
				void set(array<bool> ^value);
			}

			/// <summary>
			/// Gets or sets the color for all the buttons when they are pressed and inactive
			/// </summary>
			[Description("Gets or sets the base color for all the buttons when they are pressed and inactive")]
			property Color ^ButtonDownDarkColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the base color for all the buttons when they are pressed and active
			/// </summary>
			[Description("Gets or sets the base color for all the buttons when they are pressed and active")]
			property Color ^ButtonDownLitColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the base color for all the buttons when they are not pressed and not active.
			/// </summary>
			[Description("Gets or sets the base color for all the buttons when they are not pressed and not active.")]
			property Color ^ButtonUpDarkColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the base color for all the buttons when they are not pressed but are active.
			/// </summary>
			[Description("Gets or sets the base color for all the buttons when they are not pressed but are active.")]
			property Color ^ButtonUpLitColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the line width for the actual line being described, regardless of scale mode.
			/// </summary>
			property double LineWidth
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets the width of a square in the same units used for the line width.
			/// </summary>
			property double SquareWidth
			{
				double get();
			}

			/// <summary>
			/// Gets the height of the square
			/// </summary>
			property double SquareHeight
			{
				double get();
			}

			/// <summary>
			/// Gets or sets the position of the sliders.  The X describes the horizontal placement
			/// of the horizontal slider, while the Y describes the vertical placement of the vertical slider.
			/// </summary>
			[Description("Gets or sets the position of the sliders.  The X describes the horizontal placement of the horizontal slider, while the Y describes the vertical placement of the vertical slider."), DesignerSerializationVisibility(DesignerSerializationVisibility::Content)]
			property DashSliderHorizontal ^HorizontalSlider
			{
				DashSliderHorizontal ^get();
				void set(DashSliderHorizontal ^value);
			}

			/// <summary>
			/// Gets or sets the floating point size of each block in pixels.
			/// </summary>
			[Description("Gets or sets the floating point size of each block in pixels.")]
			property SizeF ^BlockSize
			{
				SizeF ^get();
				void set(SizeF ^value);
			}


			/// <summary>
			/// Gets or sets the color of the line
			/// </summary>
			[Description("Gets or sets the color that should be used for the filled sections of the line.")]
			property Color ^LineColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			array<float> ^GetDashPattern();

			/// <summary>
			/// 
			/// </summary>
			array<float> ^GetCompoundArray();

			/// <summary>
			/// Sets the pattern of squares for this pen by working with the given dash and compound patterns.
			/// </summary>
			/// <param name="stroke">Completely defines the ICartographicStroke that is being used to set the pattern.</param>
			void SetPattern(ICartographicStroke ^stroke);

			/// <summary>
			/// Sets the horizontal pattern for this control
			/// </summary>
			/// <param name="buttonPattern"></param>
		protected:
			virtual void SetHorizontalPattern(array<bool> ^buttonPattern);

			/// <summary>
			/// Sets the vertical pattern for this control
			/// </summary>
			/// <param name="buttonPattern"></param>
			virtual void SetVerticalPattern(array<bool> ^buttonPattern);




			/// <summary>
			/// Gets or sets the vertical Slider
			/// </summary>
		public:
			[Description("Gets or sets the image to use as the vertical slider.  If this is null, a simple triangle will be used."), DesignerSerializationVisibility(DesignerSerializationVisibility::Content)]
			property DashSliderVertical ^VerticalSlider
			{
				DashSliderVertical ^get();
				void set(DashSliderVertical ^value);
			}



			#pragma endregion


			#pragma region Protected Methods

			/// <summary>
			/// Occurs when the dash control needs to calculate the pattern
			/// </summary>
		protected:
			virtual void OnCreateControl() override;


			/// <summary>
			/// Prevent flicker
			/// </summary>
			/// <param name="pevent"></param>
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

			/// <summary>
			/// Creates a bitmap to draw to instead of drawing directly to the image.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaint(PaintEventArgs ^e) override;

			/// <summary>
			/// Actually controls the basic drawing control.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			virtual void OnDraw(Graphics ^g, Rectangle ^clipRectangle);

			/// <summary>
			/// Handles the mouse down event
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseDown(MouseEventArgs ^e) override;

			/// <summary>
			/// Handles mouse movement
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseMove(MouseEventArgs ^e) override;

			/// <summary>
			/// Handles the mouse up event
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(MouseEventArgs ^e) override;

			/// <summary>
			/// Fires the pattern changed event.
			/// </summary>
			virtual void OnPatternChanged();

			/// <summary>
			/// Forces a calculation during the resizing that changes the pattern squares.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnResize(EventArgs ^e) override;



			#pragma endregion

			#pragma region Event Handlers

		private:
			void HighlightTimerTick(Object ^sender, EventArgs ^e);



			#pragma endregion

			#pragma region Private Functions

			/// <summary>
			/// Updates the highlight based on mouse position.
			/// </summary>
			/// <returns></returns>
			bool UpdateHighlight(Point ^location);

			void CalculatePattern();



			#pragma endregion


		};
	}
}
