#pragma once

#include "LabelMethodEnumerations.h"
#include "../ScaleModes.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/17/2008 8:57:29 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ITextSymbolizer
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid)]
		public interface class ILabelSymbolizer : ICloneable
		{



			#pragma region Methods


			/// <summary>
			/// Uses the properties defined on this symbolizer to return a font.
			/// </summary>
			/// <returns>A new font</returns>
			Font ^GetFont();


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the labeling method
			/// </summary>
			[Category("General"), Description("Gets or sets the labeling method.")]
			property TopoGraphicxGIS::Drawing::LabelMethod LabelMethod{TopoGraphicxGIS::Drawing::LabelMethod get(); void set(TopoGraphicxGIS::Drawing::LabelMethod value);}

			/// <summary>
			/// Gets or sets the way features with multiple parts are labeled
			/// </summary>
			[Category("General"), Description("Gets or sets the way features with multiple parts are labeled.")]
			property TopoGraphicxGIS::Drawing::LabelParts LabelParts{TopoGraphicxGIS::Drawing::LabelParts get(); void set(TopoGraphicxGIS::Drawing::LabelParts value);}

			/// <summary>
			/// Gets or sets the the multi-line text alignment in the box.
			/// </summary>
			[Category("General"), Description("Gets or sets the horizontal relationship of the text to the anchorpoint.")]
			property StringAlignment ^Alignment{StringAlignment ^get(); void set(StringAlignment ^value);}


			/// <summary>
			/// Gets or set the angle that the font should be drawn in
			/// </summary>
			[Category("General"), Description("Gets or sets the angle that the font should be drawn in")]
			property double Angle{double get(); void set(double value);}

			/// <summary>
			/// Gets or sets the background color
			/// </summary>
			[Category("General"), Description("Gets or sets the background color of a rectangle around the label")]
			property Color ^BackColor{Color ^get(); void set(Color ^value);}

			/// <summary>
			/// Gets or sets a boolean indicating whether or not a background color should be used
			/// </summary>
			[Category("General"), Description("Gets or sets a boolean indicating whether or not a background color should be used")]
			property bool BackColorEnabled{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets the border color
			/// </summary>
			[Category("Border"), Description("Gets or sets the border color")]
			property Color ^BorderColor{Color ^get(); void set(Color ^value);}

			/// <summary>
			/// Gets or sets a boolean indicating whether or not a border should be drawn around the label.
			/// </summary>
			[Category("Border"), Description("Gets or sets a boolean indicating whether or not a border should be drawn around the label.")]
			property bool BorderVisible{bool get(); void set(bool value);}


			/// <summary>
			/// Gets or sets a boolean that will force a shadow to be drawn if this is true.
			/// </summary>
			[Category("Shadow"), Description("Gets or sets a boolean that will force a shadow to be drawn if this is true.")]
			property bool DropShadowEnabled{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets the color of the actual shadow.  Use the alpha channel to specify opacity.
			/// </summary>
			[Category("Shadow"), Description("Gets or sets the color of the actual shadow.  Use the alpha channel to specify opacity.")]
			property Color ^DropShadowColor{Color ^get(); void set(Color ^value);}

			/// <summary>
			/// Gets or sets an X and Y geographic offset that is only used if ScaleMode is set to Geographic
			/// </summary>
			[Category("Shadow"), Description("ets or sets an X and Y geographic offset that is only used if ScaleMode is set to Geographic")]
			property Coordinate ^DropShadowGeographicOffset{Coordinate ^get(); void set(Coordinate ^value);}

			/// <summary>
			/// Gets or sets an X and Y pixel offset that is used if the ScaleMode is set to Symbolic or Simple.
			/// </summary>
			[Category("Shadow"), Description("Gets or sets an X and Y pixel offset that is used if the ScaleMode is set to Symbolic or Simple.")]
			property PointF ^DropShadowPixelOffset{PointF ^get(); void set(PointF ^value);}

			/// <summary>
			/// Gets or sets the string font family name
			/// </summary>
			property String ^FontFamily{String ^get(); void set(String ^value);}

			/// <summary>
			/// gets or sets the font size
			/// </summary>
			property float FontSize{float get(); void set(float value);}

			/// <summary>
			/// Gets or sets the font style.
			/// </summary>
			property FontStyle ^FontStyle{FontStyle ^get(); void set(FontStyle ^value);}

			/// <summary>
			/// Gets or set the color that the font should be drawn in.
			/// </summary>
			[Category("General"), Description("Gets or sets the color that the font should be drawn in.")]
			property Color ^FontColor{Color ^get(); void set(Color ^value);}


			/// <summary>
			/// Gets or sets a boolean that governs whether or not to draw a halo.
			/// </summary>
			[Category("Halo"), Description("Gets or sets a boolean that governs whether or not to draw a halo.")]
			property bool HaloEnabled{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets the color of the halo that surrounds the text.
			/// </summary>
			[Category("Halo"), Description("Gets or sets the color of the halo that surrounds the text.")]
			property Color ^HaloColor{Color ^get(); void set(Color ^value);}

			/// <summary>
			/// Gets or sets the X offset in pixels from the center of each feature.
			/// </summary>
			[Category("General"), Description("Gets or sets the X offset in pixels from the center of each feature.")]
			property float OffsetX{float get(); void set(float value);}

			/// <summary>
			/// Gets or sets the Y offset in pixels from the center of each feature.
			/// </summary>
			[Category("General"), Description("Gets or sets the Y offset in pixels from the center of each feature.")]
			property float OffsetY{float get(); void set(float value);}

			/// <summary>
			/// Gets or sets a boolean.  If true, as high priority labels are placed, they
			/// take up space and will not allow low priority labels that conflict for the
			/// space to be placed.
			/// </summary>
			property bool PreventCollisions{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets the string field name for the field that controls which labels
			/// get placed first.  If collision detection is on, a higher priority means
			/// will get placed first.  If it is off, higher priority will be labeled
			/// on top of lower priority.
			/// </summary>
			property String ^PriorityField{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets a boolean.  Normally high values from the field are given
			/// a higher priority.  If this is true, low values are given priority instead.
			/// </summary>
			property bool PrioritizeLowValues{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets the position of the label relative to the placement point
			/// </summary>
			[Category("General"), Description("Gets or sets the position of the label relative to the placement point")]
			property ContentAlignment ^Orientation{ContentAlignment ^get(); void set(ContentAlignment ^value);}

			/// <summary>
			/// Gets or sets the scaling behavior for the text
			/// </summary>
			[Category("General"), Description(" Gets or sets the scaling behavior for the text")]
			property ScaleModes ScaleMode{ScaleModes get(); void set(ScaleModes value);}



			#pragma endregion



		};
	}
}
