#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/7/2009 5:58:29 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// GraphicsPathEM
		/// </summary>
		public ref class GraphicsPathEM sealed abstract
		{

			#pragma region Methods

			/// <summary>
			/// Adds a round rectangle to the graphics path where the integer radius specified determines how rounded the rectangle should become.
			/// This can be thought of rounded arcs connected by straight lines.
			/// </summary>
			/// <param name="self"></param>
			/// <param name="bounds"></param>
			/// <param name="radius"></param>
		public:
			static void AddRoundedRectangle(GraphicsPath ^self, Rectangle ^bounds, int radius);

			/// <summary>
			/// Adds the unclosed set of lines that are the top and left of the shape
			/// </summary>
			/// <param name="self"></param>
			/// <param name="bounds"></param>
			/// <param name="radius"></param>
			static void AddRoundedRectangleTopLeft(GraphicsPath ^self, Rectangle ^bounds, int radius);

			/// <summary>
			/// Adds the unclosed set of lines that are the bottom and right of the shape
			/// </summary>
			/// <param name="self"></param>
			/// <param name="bounds"></param>
			/// <param name="radius"></param>
			static void AddRoundedRectangleBottomRight(GraphicsPath ^self, Rectangle ^bounds, int radius);

			/// <summary>
			/// Tests each of the points in the graphics path, and calculates a RectangleF that completely contains
			/// all of the points in the graphics path.
			/// </summary>
			/// <param name="self">The grpahics path to test.</param>
			/// <returns>A System.Drawing.RectangleF</returns>
			static RectangleF ^GetBounds(GraphicsPath ^self);

			#pragma endregion



		};
	}
}
