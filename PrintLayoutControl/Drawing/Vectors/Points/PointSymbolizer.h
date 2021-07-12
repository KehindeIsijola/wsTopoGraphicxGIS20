#pragma once

#include "../FeatureSymbolizer.h"
#include "IPointSymbolizer.h"
#include "Symbols/PointTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ISymbol; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class Size2D; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/11/2009 1:08:21 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// PointSymbolizer
		/// </summary>
		public ref class PointSymbolizer : FeatureSymbolizer, IPointSymbolizer
		{
			#pragma region Private Variables

		private:
			IList<ISymbol^> ^_symbols;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointSymbolizer
			/// </summary>
		public:
			PointSymbolizer();

			/// <summary>
			/// Generates a new symbolizer with only one symbol.
			/// </summary>
			/// <param name="symbol">The symbol to use for creating this symbolizer</param>
			PointSymbolizer(ISymbol ^symbol);

			/// <summary>
			/// Builds the new list of symbols from the symbols in the preset list or array of symbols.
			/// </summary>
			/// <param name="presetSymbols"></param>
			PointSymbolizer(IEnumerable<ISymbol^> ^presetSymbols);


			/// <summary>
			/// Creates a point symbolizer with one member, and that member is constructed
			/// based on the values specified.
			/// </summary>
			/// <param name="color"></param>
			/// <param name="shape"></param>
			/// <param name="size"></param>
			PointSymbolizer(Color ^color, PointShapes shape, double size);

			/// <summary>
			/// Creates a point symbolizer with one memberw, and that member is constructed
			/// from the specified image.
			/// </summary>
			/// <param name="image">The image to use as a point symbol</param>
			/// <param name="size">The desired output size of the larger dimension of the image.</param>
			PointSymbolizer(Image ^image, double size);

			/// <summary>
			/// Creates a new point symbolizer that has a character symbol based on the specified characteristics.
			/// </summary>
			/// <param name="character">The character to draw</param>
			/// <param name="fontFamily">The font family to use for rendering the font</param>
			/// <param name="color">The font color</param>
			/// <param name="size">The size of the symbol</param>
			PointSymbolizer(Char character, String ^fontFamily, Color ^color, double size);

			/// <summary>
			/// Creates a new PointSymbolizer
			/// </summary>
			/// <param name="selected"></param>
			PointSymbolizer(bool selected);

			/// <summary>
			/// Sets the symbol type to geographic and generates a size that is 1/100 the width of the specified extents.
			/// </summary>
			/// <param name="selected"></param>
			/// <param name="extents"></param>
			PointSymbolizer(bool selected, IEnvelope ^extents);

		private:
			void Configure();


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Sets the outline, assuming that the symbolizer either supports outlines, or
			/// else by using a second symbol layer.
			/// </summary>
			/// <param name="outlineColor">The color of the outline</param>
			/// <param name="width">The width of the outline in pixels</param>
		public:
			virtual void SetOutline(Color ^outlineColor, double width) override;

			/// <summary>
			/// Returns the encapsulating size when considering all of the symbol layers that make up this symbolizer.
			/// </summary>
			/// <returns>A Size2D</returns>
			virtual Size2D ^GetSize() sealed;

			/// <summary>
			/// This assumes that you wish to simply scale the various sizes.
			/// It will adjust all of the sizes so that the maximum size is 
			/// the same as the specified size.
			/// </summary>
			/// <param name="value">The Size2D of the new maximum size</param>
			virtual void SetSize(Size2D ^value) sealed;


			virtual Size ^GetLegendSymbolSize() override;



			/// <summary>
			/// Returns the color of the top-most layer symbol
			/// </summary>
			/// <returns></returns>
			virtual Color ^GetFillColor() sealed;

			/// <summary>
			/// Sets the color of the top-most layer symbol
			/// </summary>
			/// <param name="color">The color to assign to the top-most layer.</param>
			virtual void SetFillColor(Color ^color) sealed;

			/// <summary>
			/// Draws the specified value
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics object to draw to</param>
			/// <param name="target">The System.Drawing.Rectangle defining the bounds to draw in</param>
			virtual void Draw(Graphics ^g, Rectangle ^target) override;


			/// <summary>
			/// Draws the point symbol to the specified graphics object by cycling through each of the layers and 
			/// drawing the content.  This assumes that the graphics object has been translated to the specified point.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="scaleSize">Scale size represents the constant to multiply to the geographic measures in order to turn them into pixel coordinates </param>
			virtual void Draw(Graphics ^g, double scaleSize) sealed;

			/// <summary>
			/// Multiplies all the linear measurements, like width, height, and offset values by the specified value.
			/// </summary>
			/// <param name="value">The double precision value to multiply all of the values against.</param>
			virtual void Scale(double value) sealed;



			#pragma endregion

			#pragma region Properties






			/// <summary>
			/// Gets or sets the set of layered symbols.  The symbol with the highest index is drawn on top.
			/// </summary>
			[Serialize("Symbols")]
			property IList<ISymbol^> ^Symbols
			{
				virtual IList<ISymbol^> ^get() sealed;
				virtual void set(IList<ISymbol^> ^value) sealed;
			}






			#pragma endregion

			#pragma region Protected Methods



			/// <summary>
			/// This controls randomly creating a single random symbol from the symbol types, and randomizing it.
			/// </summary>
			/// <param name="generator"></param>
		protected:
			virtual void OnRandomize(Random ^generator) override;


			#pragma endregion


		};
	}
}
