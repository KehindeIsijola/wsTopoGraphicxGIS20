#pragma once

#include "../FeatureCategory.h"
#include "ILineCategory.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILineSymbolizer; } }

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

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Design;
using namespace System::ComponentModel;
using namespace System;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// PointSchemeCategory
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid), Serializable]
		public ref class LineCategory : FeatureCategory, ILineCategory
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointSchemeCategory
			/// </summary>
		public:
			LineCategory();

			/// <summary>
			/// Creates a new set of cartographic lines that together form a line with a border.  Since a compound
			/// pen is used, it is possible to use this to create a transparent line with just two border parts.
			/// The selection symbolizer will be dark cyan bordering light cyan, but use the same dash and cap
			/// patterns.
			/// </summary>
			/// <param name="fillColor">The fill color for the line</param>
			/// <param name="borderColor">The border color of the line</param>
			/// <param name="width">The width of the entire line</param>
			/// <param name="dash">The dash pattern to use</param>
			/// <param name="caps">The style of the start and end caps</param>
			LineCategory(Color ^fillColor, Color ^borderColor, double width, DashStyle ^dash, LineCap ^caps);

			/// <summary>
			/// Creates a new line category with the specified color and width
			/// </summary>
			/// <param name="color">The color of the unselected line</param>
			/// <param name="width">The width of both the selected and unselected lines.</param>
			LineCategory(Color ^color, double width);

			/// <summary>
			/// Creates a new instanec of a default point scheme category where the geographic symbol size has been
			/// scaled to the specified extent.
			/// </summary>
			/// <param name="extent">The geographic extent that is 100 times wider than the geographic size of the points.</param>
			LineCategory(IEnvelope ^extent);

			/// <summary>
			/// Creates a new category based on a symbolizer, and uses the same symbolizer, but with a fill and border color of light cyan
			/// for the selection symbolizer
			/// </summary>
			/// <param name="lineSymbolizer">The symbolizer to use in order to create a category</param>
			LineCategory(ILineSymbolizer ^lineSymbolizer);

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
			/// Sets the specified color as the color for the top most stroke.
			/// </summary>
			/// <param name="color">The color to apply</param>
			virtual void SetColor(Color ^color) override;


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the symbolizer for this category
			/// </summary>
			[TypeConverter(GeneralTypeConverter::typeid), Editor(LineSymbolizerEditor::typeid, UITypeEditor::typeid)]
			property ILineSymbolizer ^Symbolizer
			{
				virtual ILineSymbolizer ^get() sealed new;
				virtual void set(ILineSymbolizer ^value) sealed new;
			}

			/// <summary>
			/// Gets or sets the symbolizer to use to draw selected features from this category.
			/// </summary>
			[TypeConverter(GeneralTypeConverter::typeid), Editor(LineSymbolizerEditor::typeid, UITypeEditor::typeid)]
			property ILineSymbolizer ^SelectionSymbolizer
			{
				virtual ILineSymbolizer ^get() sealed new;
				virtual void set(ILineSymbolizer ^value) sealed new;
			}



			#pragma endregion



		};
	}
}
