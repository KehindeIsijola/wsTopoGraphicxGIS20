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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/22/2009 11:25:31 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace System::Drawing::Design;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// A Color lever is a control that shows a color on a plate, and has a knob on a lever on the side of the plate for
		/// controling the opacity, where the up position is opaque and the bottom position is transparent.
		/// </summary>
		[DefaultEvent("ColorChanging"), ToolboxBitmap(ColorLever::typeid, "GradientControls.ColorLever.ico")]
		public ref class ColorLever : Control
		{
			#pragma region events

			/// <summary>
			/// Occurs whenever either the color or the opacity for this control is adjusted
			/// </summary>
		public:
			event EventHandler ^ColorChanged;

			/// <summary>
			/// Occurs as the opacity is being adjusted by the slider, but while the slider is
			/// still being dragged.
			/// </summary>
			event EventHandler ^OpacityChanging;

			/// <summary>
			/// Because the color is changed any time the opacity is changed, while the lever is being
			/// adjusted, the color is being updated as well as the opacity.  Therefore, this is fired
			/// both when the color is changed directly or when the slider is being adjusted.
			/// </summary>
			event EventHandler ^ColorChanging;

			#pragma endregion

			#pragma region Private Variables

		private:
			Color ^_color;
			bool _flip = false;
			double _angle = 0;
			int _borderWidth = 0;
			int _knobRadius = 0;
			int _barLength = 0;
			int _barWidth = 0;
			Color ^_knobColor;
			bool _isDragging = false;
			initonly ToolTip ^_ttHelp;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ColorLever
			/// </summary>
		public:
			ColorLever();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the double valued angle for this control.
			/// </summary>
			[Editor(AngleEditor::typeid, UITypeEditor::typeid)]
			property double Angle
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the bar length
			/// </summary>
			property int BarLength
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the width of the bar connecting the knob
			/// </summary>
			property int BarWidth
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the border width
			/// </summary>
			property int BorderWidth
			{
				int get();
				void set(int value);
			}
			/// <summary>
			/// Gets or sets the color being displayed on the color plate.
			/// </summary>
			property Color ^Color
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the radius to use for the knob on the opacity lever.
			/// </summary>
			property int KnobRadius
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the knob color.
			/// </summary>
			property Color ^KnobColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets a boolean that can be used to reverse the lever, rather than simply rotating it.
			/// </summary>
			property bool Flip
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the opacity for the color lever.  This will also
			/// adjust the knob position.
			/// </summary>
			[Editor(OpacityEditor::typeid, UITypeEditor::typeid)]
			property float Opacity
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

		private:
			void Transform(Matrix ^flipRot);

			void DrawHand(Graphics ^g);


			void DrawColorSemicircle(Graphics ^g);

			// calculate so that the bar can rotate freely all the way around the rotation axis.
			Rectangle ^GetSemicircleBounds();

			Rectangle ^GetInnerSemicircleBounds();

			Rectangle ^GetKnobBounds();


			double GetKnobAngle();


			void DrawKnob(Graphics ^g);

			void DrawLever(Graphics ^g, Rectangle ^clipRectangle);



			/// <summary>
			/// Uses the current transform matrix to calculate the coordinates in terms of the unrotated, unflipped image
			/// </summary>
			/// <param name="location"></param>
		protected:
			Point ^ClientToStandard(Point ^location);

			/// <summary>
			/// Transforms a point from the standard orientation of the control into client coordinates.
			/// </summary>
			/// <param name="location"></param>
			/// <returns></returns>
			Point ^StandardToClient(Point ^location);

			/// <summary>
			/// Handles the mouse down position for dragging the lever.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseDown(MouseEventArgs ^e) override;

			/// <summary>
			/// Handles the mouse move event to handle when the lever is dragged.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseMove(MouseEventArgs ^e) override;

			/// <summary>
			/// Controls the mouse up for ending the drag movement, or possibly launching the color dialog to change the base color.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(MouseEventArgs ^e) override;

			/// <summary>
			/// Fires a ColorChanged event whenver the opacity or color have been altered.
			/// </summary>
			virtual void OnColorChanged();

			/// <summary>
			/// Fires the ColorChanging evetn whenever the color is changing either directly, or by the use of the opacity lever.
			/// </summary>
			virtual void OnColorChanging();

			/// <summary>
			/// Fires the OpacityChanging event when the opacity is being changed
			/// </summary>
			virtual void OnOpacityChanging();

			#pragma endregion




		};
	}
}
