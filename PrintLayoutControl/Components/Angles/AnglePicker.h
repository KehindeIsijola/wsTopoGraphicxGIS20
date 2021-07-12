#pragma once

//********************************************************************************************************
// Product Name: Originally written for Sketchpad, but copied to TopoGraphicxGIS.  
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/15/2009 10:21:05 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// A component that allows the easy selection of a rotation situation.
		/// </summary>
		[DefaultEvent("AngleChanged")]
		private ref class AnglePicker : Control
		{
			/// <summary>
			/// Occurs when the angle is changed either by dragging or by typing a hard value.
			/// </summary>
		public:
			event EventHandler ^AngleChanged;

			/// <summary>
			/// Occurs after the mouse up event when dragging the angle
			/// </summary>
			event EventHandler ^AngleChosen;

			#pragma region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer ^components = nullptr;
			int _angle = 0;
			Color ^_circleFillColor;
			Color ^_pieFillColor;
			Color ^_circleBorderColor;
			Color ^_knobColor;
			bool _knobVisible = false;
			int _knobRadius = 0;
			ContentAlignment ^_textAlignment;
			BorderStyle ^_circleBorderStyle;
			BorderStyle ^_borderStyle;
			bool _clockwise = false;
			int _startAngle = 0;
			int _snap = 0;

			bool _cancelRotation = false;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// A class designed to allow easy rotation to change the angle
			/// </summary>
		public:
			virtual ~AnglePicker()
			{
				this->DisposeObject(true);
			}

		private protected:
			!AnglePicker()
			{
				this->DisposeObject(false);
			}

		public:
			AnglePicker();



			#pragma endregion

			#pragma region Component Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the angle measured in degrees, counter-clockwise from the x axis.
			/// </summary>
		public:
			[Category("Appearance"), Description("Gets or sets the angle measured in degrees, counter clockwise from the x axis.")]
			property int Angle
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the current border style for the entire picker control
			/// </summary>
			property BorderStyle ^BorderStyle
			{
				BorderStyle ^get();
				void set(BorderStyle ^value);
			}

			/// <summary>
			/// Gets or sets a boolean indicating if the values should increase in the 
			/// clockwise direction instead of the counter clockwise direction
			/// </summary>
			property bool Clockwise
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the fill color of the circle
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the fill color of the circle")]
			property Color ^CircleFillColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the border color of the circle
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the fill color of the circle")]
			property Color ^CircleBorderColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the border style for the circle.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the border style for the circle.")]
			property BorderStyle ^CircleBorderStyle
			{
				BorderStyle ^get();
				void set(BorderStyle ^value);
			}

			/// <summary>
			/// Gets or sets the color of the angular pie section illustrating the angle
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the color of the angular pie section illustrating the angle")]
			property Color ^PieFillColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the alignment of the text in the control.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the alignment of the text in the control.")]
			property ContentAlignment ^TextAlignment
			{
				ContentAlignment ^get();
				void set(ContentAlignment ^value);
			}

			/// <summary>
			/// Gets or sets the color of the circle that illustrates the position of the current angle
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the color of the circle that illustrates the position of the current angle")]
			property Color ^KnobColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets a boolean.  If this is false, then the knob will not be drawn.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets a boolean.  If this is false, then the knob will not be drawn.")]
			property bool KnobVisible
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets an integer in degrees specifying the snapping tollerance for multiples of 45 degrees.
			/// </summary>
			[Category("Behavior"), Description(" Gets or sets an integer in degrees specifying the snapping tollerance for multiples of 45 degrees.")]
			property int Snap
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the start angle in degrees measured counter clockwise from the X axis.
			/// For instance, for an azimuth angle that starts at the top, this should be set
			/// to 90.
			/// </summary>
			property int StartAngle
			{
				int get();
				void set(int value);
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Fires the angle changed event
			/// </summary>
		protected:
			virtual void OnAngleChanged();

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			/// <summary>
			/// Prevent flicker
			/// </summary>
			/// <param name="pevent"></param>
		protected:
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

		private:
			void DrawBorder(Graphics ^g, Rectangle ^r);

			/// <summary>
			/// Paints the current state of the control
			/// </summary>
			/// <param name="pe"></param>
		protected:
			virtual void OnPaint(PaintEventArgs ^pe) override;

		private:
			void GetRectangles(Rectangle ^%circle, Rectangle ^%textBox);

			void DrawCircleBorder(Graphics ^g, Rectangle ^circle);

			void DrawKnob(Graphics ^g, Point ^location);

			Color ^Lighten(Color ^color, int shift);

			Color ^Darken(Color ^color, int shift);


			/// <summary>
			/// Handles the case where we are rotating the handle
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseMove(MouseEventArgs ^e) override;

			/// <summary>
			/// Handles the Mouse Up event
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(MouseEventArgs ^e) override;

			/// <summary>
			/// Fires the AngleChosen event
			/// </summary>
			virtual void OnAngleChosen();

			/// <summary>
			/// Forces this control to redraw while changing size.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnResize(EventArgs ^e) override;



			#pragma endregion

		};
	}
}
