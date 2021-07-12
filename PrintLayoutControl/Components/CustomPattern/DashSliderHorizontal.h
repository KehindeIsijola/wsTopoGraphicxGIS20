#pragma once

#include "DashSlider.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/1/2009 1:01:02 PM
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
		/// DashSliderHorizontal
		/// </summary>
		public ref class DashSliderHorizontal : DashSlider
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DashSliderHorizontal
			/// </summary>
		public:
			DashSliderHorizontal();

			#pragma endregion

			#pragma region Methods

			#pragma endregion



			#pragma region Properties

			/// <summary>
			/// Gets the bounding rectangle for this slider.
			/// </summary>
			property RectangleF ^Bounds
			{
				virtual RectangleF ^get() override;
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Draws the dash slider
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			virtual void Draw(Graphics ^g, Rectangle ^clipRectangle) override;

			#pragma endregion


			#pragma region Private Functions

		private:
			void DrawHorizontal(Graphics ^g, Rectangle ^clipRectangle);

			#pragma endregion


		};
	}
}
