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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/9/2009 9:41:18 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
//using namespace TopoGraphicxGIS::Drawing;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// A button that is a certain color with beveled edges.  The default use of this control is to work as a simple 
		/// color dialog launcher that happens to show a preview of the currently selected color.
		/// </summary>
		[DefaultEvent("ColorChanged")]
		public ref class ColorButton : Control
		{
			#pragma region Events

			/// <summary>
			/// Occurs when the color has changed.
			/// </summary>
		public:
			event EventHandler ^ColorChanged;

			#pragma endregion

			#pragma region Private Variables

		private:
			Color ^_color;
			bool _launchDialogOnClick = false;
			bool _isDown = false;
			int _bevelRadius = 0;
			int _roundingRadius = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ColorButton
			/// </summary>
		public:
			ColorButton();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Sets the color but will not fire the ColorChanged event.
			/// </summary>
			/// <param name="color"></param>
			void SetColorQuietly(Color ^color);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the color of this button
			/// </summary>
			[Description("Gets or sets the color of this button")]
			property Color ^Color
			{
				System::Drawing::Color ^get();
				void set(System::Drawing::Color ^value);
			}


			/// <summary>
			/// Gets or sets the floating point radius between the outside of the button and the flat central portion.
			/// </summary>
			[Description("Gets or sets the floating point radius between the outside of the button and the flat central portion.")]
			property int BevelRadius
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the rounding radius that controls how rounded this button appears
			/// </summary>
			[Description("Gets or sets the rounding radius that controls how rounded this button appears")]
			property int RoundingRadius
			{
				int get();
				void set(int value);
			}


			/// <summary>
			/// Gets or sets a boolean that indicates whether this button should launch a
			/// color dialog to alter its color when it is clicked.
			/// </summary>
			[Description("Gets or sets a boolean that indicates whether this button should launch a color dialog to alter its color when it is clicked.")]
			property bool LaunchDialogOnClick
			{
				bool get();
				void set(bool value);
			}

			#pragma endregion


			#pragma region Protected Methods

			/// <summary>
			/// Fires the ColorChanged event
			/// </summary>
		protected:
			virtual void OnColorChanged();

			/// <summary>
			/// Custom drawing code
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			virtual void OnDraw(Graphics ^g, Rectangle ^clipRectangle);

			/// <summary>
			/// when the mouse down event is received this also "depresses" the button
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseDown(MouseEventArgs ^e) override;

			/// <summary>
			/// Handles the situation where the mouse is moving up.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(MouseEventArgs ^e) override;

			/// <summary>
			/// Clicking launches a color dialog by default.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnClick(EventArgs ^e) override;

		private:
			int ToDialogColor(System::Drawing::Color ^color);

			/// <summary>
			/// Cancels the on paint background event to prevent flicker
			/// </summary>
			/// <param name="pevent"></param>
		protected:
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

			/// <summary>
			/// Sets up a bitmap to use as a double buffer for doing all the drawing code.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaint(PaintEventArgs ^e) override;



			#pragma endregion
		};
	}
}
