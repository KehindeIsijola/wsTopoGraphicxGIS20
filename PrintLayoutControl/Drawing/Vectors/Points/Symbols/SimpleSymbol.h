#pragma once

#include "ISimpleSymbol.h"
#include "OutlinedSymbol.h"
#include "PointTypes.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/11/2009 3:01:03 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// SimpleSymbol
		/// </summary>
		public ref class SimpleSymbol : OutlinedSymbol, ISimpleSymbol
		{
			#pragma region Private Variables

		private:
			Color ^_color;
			PointShapes _pointShape = safe_cast<PointShapes>(0);

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SimpleSymbol
			/// </summary>
		public:
			SimpleSymbol();

			/// <summary>
			/// Creates a point symbol with the specified color
			/// </summary>
			/// <param name="color"></param>
			SimpleSymbol(Color ^color);

			/// <summary>
			/// Creates a point symbol with the specified color and shape
			/// </summary>
			/// <param name="color">Creates a point symbol with the specified color and shape</param>
			/// <param name="shape">Creates a point Symbol with the specified shape</param>
			SimpleSymbol(Color ^color, PointShapes shape);

			/// <summary>
			/// Creates a SimpleSymbol with the specified color, shape and size.  The size is used for 
			/// both the horizontal and vertical directions.
			/// </summary>
			/// <param name="color">The color of the symbol</param>
			/// <param name="shape">The shape of the symbol</param>
			/// <param name="size">The size of the symbol</param>
			SimpleSymbol(Color ^color, PointShapes shape, double size);

		private:
			void Configure();


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets the font color of this symbol to represent the color of this symbol
			/// </summary>
			/// <returns>The color of this symbol as a font</returns>
		public:
			virtual Color ^GetColor() override;
			/// <summary>
			/// Sets the fill color of this symbol to the specified color
			/// </summary>
			/// <param name="color">The System.Drawing.Color</param>
			virtual void SetColor(Color ^color) override;

			/// <summary>
			/// Handles the specific drawing for this symbol
			/// </summary>
			/// <param name="g"></param>
			/// <param name="scaleSize"></param>
		protected:
			virtual void OnDraw(Graphics ^g, double scaleSize) override;



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the Color
			/// </summary>
		public:
			[XmlIgnore]
			property Color ^Color
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}
			/// <summary>
			/// Only provided because XML Serialization doesn't work for colors
			/// </summary>
			[XmlElement("Color"), Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			[Serialize("XmlColor"), ShallowCopy]
			property String ^XmlColor
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the opacity as a floating point value ranging from 0 to 1, where
			/// 0 is fully transparent and 1 is fully opaque.  This actually adjusts the alpha of the color value.
			/// </summary>
			[Serialize("Opacity"), ShallowCopy]
			property float Opacity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}


			/// <summary>
			/// Gets or sets the PointTypes enumeration that describes how to draw the simple symbol.
			/// </summary>
			[Serialize("PointShapes")]
			property PointShapes PointShape
			{
				virtual PointShapes get() sealed;
				virtual void set(PointShapes value) sealed;
			}



			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Occurs during the randomizing process
			/// </summary>
			/// <param name="generator"></param>
		protected:
			virtual void OnRandomize(Random ^generator) override;

			#pragma endregion

			#pragma region Private Methods




			/// <summary>
			/// Draws a 5 pointed star with the points having twice the radius as the bends.
			/// </summary>
			/// <param name="gp">The System.Drawing.Drawing2D.GraphicsPath to add the start to</param>
			/// <param name="ScaledSize">The System.Drawing.SizeF size to fit the Start to</param>
		public:
			static void AddStar(GraphicsPath ^gp, SizeF ^ScaledSize);

			/// <summary>
			/// Draws a 5 pointed star with the points having twice the radius as the bends.
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics surface to draw on</param>
			/// <param name="ScaledBorderPen">The System.Drawing.Pen to draw the border with</param>
			/// <param name="fillBrush">The System.Drawing.Brush to use to fill the Star</param>
			/// <param name="ScaledSize">The System.Drawing.SizeF size to fit the Start to</param>
			static void DrawStar(Graphics ^g, Pen ^ScaledBorderPen, Brush ^fillBrush, SizeF ^ScaledSize);

			/// <summary>
			/// Draws an ellipse on the specified graphics surface.
			/// </summary>
			/// <param name="gp">The System.Drawing.Drawing2D.GraphicsPath to add this shape to</param>
			/// <param name="ScaledSize">The size to fit the ellipse into (the ellipse will be centered at 0,0)</param>
			static void AddEllipse(GraphicsPath ^gp, SizeF ^ScaledSize);

			/// <summary>
			/// Draws an ellipse on the specified graphics surface.
			/// </summary>
			/// <param name="g">The graphics surface to draw on</param>
			/// <param name="ScaledBorderPen">The Pen to use for the border, or null if no border should be drawn</param>
			/// <param name="fillBrush">The Brush to use for the fill, or null if no fill should be drawn</param>
			/// <param name="ScaledSize">The size to fit the ellipse into (the ellipse will be centered at 0,0)</param>
			static void DrawEllipse(Graphics ^g, Pen ^ScaledBorderPen, Brush ^fillBrush, SizeF ^ScaledSize);

			/// <summary>
			/// Draws a regular polygon with equal sides.  The first point will be located all the way to the right on the X axis.
			/// </summary>
			/// <param name="gp">Specifies the System.Drawing.Drawing2D.GraphicsPath surface to draw on</param>
			/// <param name="ScaledSize">Specifies the System.Drawing.SizeF to fit the polygon into</param>
			/// <param name="NumSides">Specifies the integer number of sides that the polygon should have</param>
			static void AddRegularPoly(GraphicsPath ^gp, SizeF ^ScaledSize, int NumSides);

			/// <summary>
			/// Draws a regular polygon with equal sides.  The first point will be located all the way to the right on the X axis.
			/// </summary>
			/// <param name="g">Specifies the System.Drawing.Graphics surface to draw on</param>
			/// <param name="ScaledBorderPen">Specifies the System.Drawing.Pen to use for the border</param>
			/// <param name="fillBrush">Specifies the System.Drawing.Brush to use for to fill the shape</param>
			/// <param name="ScaledSize">Specifies the System.Drawing.SizeF to fit the polygon into</param>
			/// <param name="NumSides">Specifies the integer number of sides that the polygon should have</param>
			static void DrawRegularPoly(Graphics ^g, Pen ^ScaledBorderPen, Brush ^fillBrush, SizeF ^ScaledSize, int NumSides);


			#pragma endregion



		};
	}
}
