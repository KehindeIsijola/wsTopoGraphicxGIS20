#pragma once

#include "../LegendItem.h"
#include "IFeatureSymbolizerOld.h"
#include "../ScaleModes.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in October, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// This contains the shared symbolizer properties between Points, Lines and Polygons.  
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid), Serializable]
		public ref class FeatureSymbolizerOld : LegendItem, IFeatureSymbolizerOld
		{



			#pragma region Variables



		private:
			Color ^_fillColor;
			Brush ^_fillBrush;
			bool _isTextured = false;
			float _opacity = 0;
			ScaleModes _scaleMode = safe_cast<ScaleModes>(0);
			bool _isVisible = false;
			String ^_name;
			String ^_textureFile;
			Bitmap ^_textureImage;
			SmoothingMode ^_smoothing;


			#pragma endregion

			#pragma region constructors

			/// <summary>
			/// This constructor takes on some default values, and assumes that it
			/// has no other underlying symblizer to reference.
			/// </summary>
		public:
			FeatureSymbolizerOld();

			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// Draws a basic symbol to the specified rectangle
			/// </summary>
			/// <param name="g">The graphics surface to draw on</param>
			/// <param name="target">The target to draw the symbol to</param>
			virtual void Draw(Graphics ^g, Rectangle ^target);

			virtual Size ^GetLegendSymbolSize() override;


			#pragma endregion


			#pragma region Properties






			/// <summary>
			/// Gets or sets the solid color to be used for filling the symbol.
			/// This will also change the FillBrush to a solid brush of the specified color.
			/// </summary>
			[CategoryAttribute("Appearance"), DescriptionAttribute("Gets or sets the solid color to be used for filling the symbol.")]
			property Color ^FillColor
			{
				virtual Color ^get();
				virtual void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the System.Drawing.Brush to be used when filling this point.
			/// Setting this value will also change the FillColor property, but only if
			/// the brush is a System.Drawing.SolidBrush.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Brush ^FillBrush
			{
				virtual Brush ^get();
				virtual void set(Brush ^value);
			}




			/// <summary>
			/// Gets or sets whether to use the specified TextureImage during drawing
			/// </summary>
			[Category("Appearance"), Description("Gets or sets whether to use the specified TextureImage during drawing")]
			property bool IsTextured
			{
				virtual bool get();
				virtual void set(bool value);
			}




			/// <summary>
			/// Gets or sets a boolean indicating whether or not this specific feature should be drawn.
			/// </summary>
			[CategoryAttribute("Appearance"), DescriptionAttribute("Gets or sets a boolean indicating whether or not this should be drawn.")]
			property bool IsVisible
			{
				virtual bool get();
				virtual void set(bool value);
			}



			/// <summary>
			/// Gets or sets a string name to help identify this Symbolizer
			/// </summary>
			property String ^Name
			{
				virtual String ^get();
				virtual void set(String ^value);
			}

			/// <summary>
			/// Gets or sets a float value from 0 to 1 where 0 is completely transparent
			/// and 1 is completely solid.  Setting an alpha of a specific feature, like
			/// FillColor, to something less than 255 will control that feature's transparency
			/// without affecting the others.  The final transparency of the feature will
			/// be that alpha multiplied by this value and rounded to the nearest byte.
			/// </summary>
			property float Opacity
			{
				virtual float get();

				virtual void set(float value);
			}

			/// <summary>
			/// Gets or Sets a ScaleModes enumeration that determines whether non-coordinate drawing
			/// properties like width or size use pixels or world coordinates.  If pixels are
			/// specified, a back transform is used to approximate pixel sizes. 
			/// </summary>
			property ScaleModes ScaleMode
			{
				virtual ScaleModes get();
				virtual void set(ScaleModes value);
			}

			/// <summary>
			/// Gets or sets the smoothing mode to use that controls advanced features like
			/// anti-aliasing.  By default this is set to antialias.
			/// </summary>
			property SmoothingMode ^Smoothing
			{
				virtual SmoothingMode ^get() sealed;
				virtual void set(SmoothingMode ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the string TextureFile to define the fill texture
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the string TextureFile to define the fill texture"), Editor(Forms::OpenFileEditor::typeid, System::Drawing::Design::UITypeEditor::typeid)]
			property String ^TextureFile
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the actual bitmap to use for the texture.
			/// </summary>
			property Bitmap ^TextureImage
			{
				virtual Bitmap ^get() sealed;
				virtual void set(Bitmap ^value) sealed;
			}


			#pragma endregion







			#pragma region ILegendItem Members

			/// <summary>
			/// Occurs in response to the legend symbol being painted
			/// </summary>
			/// <param name="g">The Graphics surface to draw on</param>
			/// <param name="box">The box to draw to</param>
			virtual void LegendSymbol_Painted(Graphics ^g, Rectangle ^box) override;


			#pragma endregion


		};
	}
}
