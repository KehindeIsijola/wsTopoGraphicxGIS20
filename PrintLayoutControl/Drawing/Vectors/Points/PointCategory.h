#pragma once

#include "../FeatureCategory.h"
#include "IPointCategory.h"
#include "Symbols/PointTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ISymbol; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2009 2:45:18 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Geometries;
using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace System::Drawing::Design;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// PointSchemeCategory
		/// </summary>
		[Serializable]
		public ref class PointCategory : FeatureCategory, IPointCategory
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointSchemeCategory
			/// </summary>
		public:
			PointCategory();

			/// <summary>
			/// Creates a new instanec of a default point scheme category where the geographic symbol size has been
			/// scaled to the specified extent.
			/// </summary>
			/// <param name="extent">The geographic extent that is 100 times wider than the geographic size of the points.</param>
			PointCategory(IEnvelope ^extent);

			/// <summary>
			/// Creates a new category based on a symbolizer, and uses the same symbolizer, but with a fill and border color of light cyan
			/// for the selection symbolizer
			/// </summary>
			/// <param name="pointSymbolizer">The symbolizer to use in order to create a category</param>
			PointCategory(IPointSymbolizer ^pointSymbolizer);

			/// <summary>
			/// Creates a simple point category where the symbolizer is based on the simple characteristics.
			/// The selection symbolizer has the same shape and size, but will be colored cyan.
			/// </summary>
			/// <param name="color">The color of the regular symbolizer</param>
			/// <param name="shape">The shape of the regular symbolizer</param>
			/// <param name="size">the size of the regular symbolizer</param>
			PointCategory(Color ^color, PointShapes shape, double size);

			/// <summary>
			/// Creates a new Point Category based on the specified character
			/// </summary>
			/// <param name="character">The character to use for the symbol</param>
			/// <param name="fontFamilyName">The font family name to use as the font</param>
			/// <param name="color">The color of the character</param>
			/// <param name="size">The size of the symbol</param>
			PointCategory(Char character, String ^fontFamilyName, Color ^color, double size);

			/// <summary>
			/// Creates a category where the picture is used for the symbol, and a selected
			/// symbol is created as the same symbol but with a cyan border.
			/// </summary>
			/// <param name="picture">The image to use</param>
			/// <param name="size">The size of the symbol</param>
			PointCategory(Image ^picture, double size);

			/// <summary>
			/// Creates a category from the single symbol specified.  If the symbol is colorable,
			/// the color of the selection symbol will be duplicated, but set to cyan.
			/// </summary>
			/// <param name="symbol"></param>
			PointCategory(ISymbol ^symbol);

			/// <summary>
			/// Creates a new Point Category from the list of symbols
			/// </summary>
			/// <param name="symbols"></param>
			PointCategory(IEnumerable<ISymbol^> ^symbols);

			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// This gets a single color that attempts to represent the specified
			/// category.  For polygons, for example, this is the fill color (or central fill color)
			/// of the top pattern.  If an image is being used, the color will be gray.
			/// </summary>
			/// <returns>The System.Color that can be used as an approximation to represent this category.</returns>
			virtual Color ^GetColor() override;
			/// <summary>
			/// Sets the Color of the top symbol in the symbols.
			/// </summary>
			/// <param name="color">The color to set the point.</param>
			virtual void SetColor(Color ^color) override;


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the symbolizer for this category
			/// </summary>
			[Description("Gets or sets the symbolizer for this category"), TypeConverter(GeneralTypeConverter::typeid), Editor(PointSymbolizerEditor::typeid, UITypeEditor::typeid)]
			property IPointSymbolizer ^Symbolizer
			{
				virtual IPointSymbolizer ^get() sealed new;
				virtual void set(IPointSymbolizer ^value) sealed new;
			}

			/// <summary>
			/// Gets the legend symbol size of the symbolizer for this category
			/// </summary>
			/// <returns></returns>
			virtual Size ^GetLegendSymbolSize() override;



			/// <summary>
			/// Gets or sets the symbolizer to use to draw selected features from this category.
			/// </summary>
			[Description("Gets or sets the symbolizer to use to draw selected features from this category."), TypeConverter(GeneralTypeConverter::typeid), Editor(PointSymbolizerEditor::typeid, UITypeEditor::typeid)]
			property IPointSymbolizer ^SelectionSymbolizer
			{
				virtual IPointSymbolizer ^get() sealed new;
				virtual void set(IPointSymbolizer ^value) sealed new;
			}

			#pragma endregion



		};
	}
}
