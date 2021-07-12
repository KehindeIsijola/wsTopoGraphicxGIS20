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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/1/2009 2:18:39 PM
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
		/// DashSliderVertical
		/// </summary>
		public ref class DashSliderVertical : DashSlider
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DashSliderVertical
			/// </summary>
		public:
			DashSliderVertical();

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
			/// Teh Publick method allowing this dash slider to be moved
			/// </summary>
			/// <param name="g">The graphics object to draw to</param>
			/// <param name="clipRectangle">The clip rectangle defining where drawing should take place</param>
			virtual void Draw(Graphics ^g, Rectangle ^clipRectangle) override;

			#pragma endregion


			#pragma region Private Functions

		private:
			void DrawVertical(Graphics ^g, Rectangle ^clipRectangle);

			#pragma endregion

		};
	}
}
