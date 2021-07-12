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
// The Initial Developer of this Original Code is Ted Dunsford. Created 12/2/2008 4:47:48 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// DrawLegendItemArgs
		/// </summary>
		public ref class DrawLegendItemArgs
		{
			#pragma region Private Variables

		private:
			Graphics ^_graphics;
			Rectangle ^_clipRectangle;
			ILegendItem ^_item;
			PointF ^_topLeft;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DrawLegendItemArgs
			/// </summary>
			/// <param name="g">A Graphics surface to draw on</param>
			/// <param name="item">The legend item to draw</param>
			/// <param name="clipRectangle">The bounds that drawing should occur within</param>
			/// <param name="topLeft">The position of the top left corner where drawing should start.</param>
		public:
			DrawLegendItemArgs(Graphics ^g, ILegendItem ^item, Rectangle ^clipRectangle, PointF ^topLeft);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the interface for the legend item being drawn
			/// </summary>
			property ILegendItem ^Item
			{
				ILegendItem ^get();
			protected:
				void set(ILegendItem ^value);
			}

			/// <summary>
			/// Gets the rectangle that limits where drawing should occur
			/// </summary>
			property Rectangle ^ClipRectangle
			{
				Rectangle ^get();
			protected:
				void set(Rectangle ^value);
			}

			/// <summary>
			/// Gets or sets the point that is the top left position where this item should start drawing, counting indentation.
			/// </summary>
			property PointF ^TopLeft
			{
				PointF ^get();
			protected:
				void set(PointF ^value);
			}

			/// <summary>
			/// Gets the graphics object for drawing to
			/// </summary>
			property Graphics ^Graphics
			{
				System::Drawing::Graphics ^get();
			protected:
				void set(System::Drawing::Graphics ^value);
			}

			#pragma endregion



		};
	}
}
