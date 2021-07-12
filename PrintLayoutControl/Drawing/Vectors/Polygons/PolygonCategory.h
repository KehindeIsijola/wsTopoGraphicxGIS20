#pragma once

#include "../FeatureCategory.h"
#include "IPolygonCategory.h"
#include "Patterns/GradientTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPolygonSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/26/2009 11:22:18 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// PointSchemeCategory
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid), Serializable]
		public ref class PolygonCategory : FeatureCategory, IPolygonCategory
		{
			#pragma region Private Variables



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointSchemeCategory
			/// </summary>
		public:
			PolygonCategory();

			/// <summary>
			/// Specifies a category that is made up from a simple color.
			/// </summary>
			/// <param name="fillColor">The color to fill the polygons with</param>
			/// <param name="outlineColor">The border color for the polygons</param>
			/// <param name="outlineWidth">The width of the line drawn on the border</param>
			PolygonCategory(Color ^fillColor, Color ^outlineColor, double outlineWidth);

			/// <summary>
			/// Creates a new PolygonCategory with the specified image being tiled within the category.  
			/// The s
			/// </summary>
			/// <param name="picture">The picture to draw</param>
			/// <param name="wrap">The way to wrap the picture</param>
			/// <param name="angle">The angle to rotate the image</param>
			PolygonCategory(Image ^picture, WrapMode ^wrap, double angle);

			/// <summary>
			/// Creates a new PolygonCategory with the specified image being tiled within the category.  
			/// The simple outline characteristics are also defined.
			/// </summary>
			/// <param name="picture">The picture to draw</param>
			/// <param name="wrap">The way to wrap the picture</param>
			/// <param name="angle">The angle to rotate the image</param>
			/// <param name="outlineColor">The color to use</param>
			/// <param name="outlineWidth">The outline width</param>
			PolygonCategory(Image ^picture, WrapMode ^wrap, double angle, Color ^outlineColor, double outlineWidth);

			/// <summary>
			/// Creates a new instance of a Gradient Pattern using the specified colors and angle
			/// </summary>
			/// <param name="startColor">The start color</param>
			/// <param name="endColor">The end color</param>
			/// <param name="angle">The direction of the gradient</param>
			/// <param name="style">The type of gradient to use</param>
			/// <param name="outlineColor">The color to use for the border symbolizer</param>
			/// <param name="outlineWidth">The width of the line to use for the border symbolizer</param>
			PolygonCategory(Color ^startColor, Color ^endColor, double angle, GradientTypes style, Color ^outlineColor, double outlineWidth);

			/// <summary>
			/// Creates a new instanec of a default point scheme category where the geographic symbol size has been
			/// scaled to the specified extent.
			/// </summary>
			/// <param name="extent">The geographic extent that is 100 times wider than the geographic size of the points.</param>
			PolygonCategory(IEnvelope ^extent);

			/// <summary>
			/// Creates a new category based on a symbolizer, and uses the same symbolizer, but with a fill and border color of light cyan
			/// for the selection symbolizer
			/// </summary>
			/// <param name="polygonSymbolizer">The symbolizer to use in order to create a category</param>
			PolygonCategory(IPolygonSymbolizer ^polygonSymbolizer);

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
			/// Sets teh fill color of the top-most pattern to the specified color, if the pattern can reciee a color.
			/// </summary>
			/// <param name="color">Sets the color of the top most pattern for the principal symbolizer.</param>
			virtual void SetColor(Color ^color) override;



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the symbolizer for this category
			/// </summary>
			[Description("Gets or sets the symbolizer for this category"), TypeConverter(GeneralTypeConverter::typeid), Editor(PolygonSymbolizerEditor::typeid, UITypeEditor::typeid)]
			property IPolygonSymbolizer ^Symbolizer
			{
				virtual IPolygonSymbolizer ^get() sealed new;
				virtual void set(IPolygonSymbolizer ^value) sealed new;
			}

			/// <summary>
			/// Gets or sets the symbolizer to use to draw selected features from this category.
			/// </summary>
			[Description("Gets or sets the symbolizer to use to draw selected features from this category."), TypeConverter(GeneralTypeConverter::typeid), Editor(PolygonSymbolizerEditor::typeid, UITypeEditor::typeid)]
			property IPolygonSymbolizer ^SelectionSymbolizer
			{
				virtual IPolygonSymbolizer ^get() sealed new;
				virtual void set(IPolygonSymbolizer ^value) sealed new;
			}

			#pragma endregion



		};
	}
}
