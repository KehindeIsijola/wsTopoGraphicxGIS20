#pragma once

#include "ButtonStates.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/2/2009 8:56:17 AM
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
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// SquareButton
		/// </summary>
		public ref class SquareButton
		{
			#pragma region Private Variables

		private:
			Color ^_colorUpLit;
			Color ^_colorUpDark;
			Color ^_colorDownLit;
			Color ^_colorDownDark;
			RectangleF ^_bounds;
			ButtonStates _state = safe_cast<ButtonStates>(0);


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SquareButton
			/// </summary>
		public:
			SquareButton();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Instructs this button to draw itself.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			void Draw(Graphics ^g, Rectangle ^clipRectangle);

			/// <summary>
			/// Gets the current color based on the current state.
			/// </summary>
			Color ^GetCurrentColor();


			/// <summary>
			/// Updates the mouse location and return true if the state had to change.
			/// </summary>
			/// <param name="mouseLocation">Updates this button appropriately based on the specified mouse location.</param>
			/// <returns>Boolean, true if a change was made.</returns>
			bool UpdateLight(System::Drawing::Point ^mouseLocation);

			/// <summary>
			/// Updates the depressed nature of the button based on a mouse click in the specified location
			/// </summary>
			/// <param name="mouseLocation"></param>
			/// <returns></returns>
			bool UpdatePressed(System::Drawing::Point ^mouseLocation);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the rectangular bounds for this button
			/// </summary>
			property RectangleF ^Bounds
			{
				virtual RectangleF ^get();
				virtual void set(RectangleF ^value);
			}

			/// <summary>
			/// Gets or sets the color for this button control when it is pressed but is not
			/// capturing the mouse.
			/// </summary>
			property Color ^ColorDownDark
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the primary color for this button control when it is pressed
			/// and is capturing the mouse.
			/// </summary>
			property Color ^ColorDownLit
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the color for this button control when it is not pressed and is not
			/// capturing the mouse.
			/// </summary>
			property Color ^ColorUpDark
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the color for this button control when it is not pressed, but is
			/// currently capturing the mouse
			/// </summary>
			property Color ^ColorUpLit
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the state of the button, including whether it is pressed and whether
			/// it is illuminated.
			/// </summary>
			property ButtonStates State
			{
				ButtonStates get();
				void set(ButtonStates value);
			}

			/// <summary>
			/// Gets or sets a boolean indicating if this button is currently pressed
			/// </summary>
			property bool IsDown
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean indicating if this button is currently lit
			/// </summary>
			property bool IsLit
			{
				bool get();
				void set(bool value);
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Draws this square button.  The graphics object should be in client coordinates.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
		protected:
			virtual void OnDraw(Graphics ^g, Rectangle ^clipRectangle);

		private:
			void DrawFill(Graphics ^g, Color ^baseColor);

			void DrawBorders(Graphics ^g, Color ^baseColor);


			/// <summary>
			/// Creates a Gradient Brush
			/// </summary>
			/// <param name="color"></param>
			/// <param name="topLeft"></param>
			/// <param name="bottomRight"></param>
			/// <returns></returns>
		protected:
			LinearGradientBrush ^CreateGradientBrush(Color ^color, PointF ^topLeft, PointF ^bottomRight);



			#pragma endregion

		};
	}
}
