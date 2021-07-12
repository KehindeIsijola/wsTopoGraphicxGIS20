#pragma once

using namespace System;

#include "../Descriptor.h"
#include "ILabelSymbolizer.h"
#include "../ScaleModes.h"
#include "LabelMethodEnumerations.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/17/2008 8:41:13 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		/// <summary>
		/// TextSymbolizer
		/// </summary>
		public ref class LabelSymbolizer : Descriptor, ILabelSymbolizer
		{
			#pragma region Private Variables

		private:
			FontStyle ^_fontStyle;
			float _fontSize = 0;
			String ^_fontFamily;
			Color ^_fontColor;
			double _angle = 0;
			bool _haloEnabled = false;
			Color ^_haloColor;
			bool _dropShadowEnabled = false;
			Color ^_dropShadowColor;
			Coordinate ^_dropShadowGeographicOffset;
			PointF ^_dropShadowPixelOffset;
			ScaleModes _scaleMode = safe_cast<ScaleModes>(0);
			StringAlignment ^_alignment;
			bool _backColorEnabled = false;
			Color ^_backColor;
			bool _borderEnabled = false;
			Color ^_borderColor;
			float _offsetX = 0;
			float _offsetY = 0;
			TopoGraphicxGIS::Drawing::LabelMethod _labelMethod = safe_cast<TopoGraphicxGIS::Drawing::LabelMethod>(0);
			TopoGraphicxGIS::Drawing::LabelParts _labelParts = safe_cast<TopoGraphicxGIS::Drawing::LabelParts>(0);
			ContentAlignment ^_orientation;
			bool _preventCollisions = false;
			bool _prioritizeLowValues = false;
			String ^_priorityField;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of TextSymbolizer
			/// </summary>
		public:
			LabelSymbolizer();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Uses the properties defined on this symbolizer to return a font.
			/// </summary>
			/// <returns>A new font</returns>
			virtual Font ^GetFont() sealed;


			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the multi-line text alignment in the box.
			/// </summary>
			[Serialize("Alignment")]
			property StringAlignment ^Alignment
			{
				virtual StringAlignment ^get() sealed;
				virtual void set(StringAlignment ^value) sealed;
			}


			/// <summary>
			/// Gets or set the angle that the font should be drawn in
			/// </summary>
			[Serialize("Angle")]
			property double Angle
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}

			/// <summary>
			/// Gets or sets the background color
			/// </summary>
			[Category("General"), Description("Gets or sets the background color of a rectangle around the label")]
			[Serialize("BackColor")]
			property Color ^BackColor
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the background color
			/// </summary>
			[Category("General"), Description("Gets or sets the background color of a rectangle around the label")]
			[Serialize("BackColorOpacity")]
			property float BackColorOpacity
			{
				float get();
				void set(float value);
			}



			/// <summary>
			/// Gets or sets a boolean indicating whether or not a background color should be used
			/// </summary>
			[Category("General"), Description("Gets or sets a boolean indicating whether or not a background color should be used")]
			[Serialize("BackColorEnabled")]
			property bool BackColorEnabled
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the border color
			/// </summary>
			[Category("Border"), Description("Gets or sets the border color")]
			[Serialize("BorderColor")]
			property Color ^BorderColor
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the border color
			/// </summary>
			[Category("Border"), Description("Gets or sets the border color opacity")]
			[Serialize("BorderColorOpacity")]
			property float BorderColorOpacity
			{
				float get();
				void set(float value);
			}

			/// <summary>
			/// Gets or sets a boolean indicating whether or not a border should be drawn around the label.
			/// </summary>
			[Category("Border"), Description("Gets or sets a boolean indicating whether or not a border should be drawn around the label.")]
			[Serialize("BorderVisible")]
			property bool BorderVisible
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean that will force a shadow to be drawn if this is true.
			/// </summary>
			[Serialize("DropShadowEnabled")]
			property bool DropShadowEnabled
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the color of the actual shadow.  Use the alpha channel to specify opacity.
			/// </summary>
			[Serialize("DropShadowColor")]
			property Color ^DropShadowColor
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}

			/// <summary>
			/// Gets or sets an X and Y geographic offset that is only used if ScaleMode is set to Geographic
			/// </summary>
			[Serialize("DropShadowGeographicOffset")]
			property Coordinate ^DropShadowGeographicOffset
			{
				virtual Coordinate ^get() sealed;
				virtual void set(Coordinate ^value) sealed;
			}

			/// <summary>
			/// Gets or sets an X and Y pixel offset that is used if the ScaleMode is set to Symbolic or Simple.
			/// </summary>
			[Serialize("DropShadowPixelOffset")]
			property PointF ^DropShadowPixelOffset
			{
				virtual PointF ^get() sealed;
				virtual void set(PointF ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the string font family name
			/// </summary>
			[Serialize("FontFamily")]
			property String ^FontFamily
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// gets or sets the font size
			/// </summary>
			[Serialize("FontSize")]
			property float FontSize
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// Gets or sets the font style.
			/// </summary>
			[Serialize("FontStyle")]
			property FontStyle ^FontStyle
			{
				virtual FontStyle ^get() sealed;
				virtual void set(FontStyle ^value) sealed;
			}


			/// <summary>
			/// Gets or sets the orientation relative to the placement point
			/// </summary>
			[Serialize("Orientation")]
			property ContentAlignment ^Orientation
			{
				virtual ContentAlignment ^get() sealed;
				virtual void set(ContentAlignment ^value) sealed;
			}

			/// <summary>
			/// Gets or set the color that the font should be drawn in.
			/// </summary>
			[Serialize("FontColor")]
			property Color ^FontColor
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}
			/// <summary>
			/// Gets or set the color that the font should be drawn in.
			/// </summary>
			[Serialize("FontColorOpacity")]
			property float FontColorOpacity
			{
				float get();
				void set(float value);
			}


			/// <summary>
			/// Gets or sets a boolean that governs whether or not to draw a halo.
			/// </summary>
			[Serialize("HaloEnabled")]
			property bool HaloEnabled
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the color of the halo that surrounds the text.
			/// </summary>
			[Serialize("HaloColor")]
			property Color ^HaloColor
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the labeling method
			/// </summary>
			[Serialize("LabelMethod")]
			property TopoGraphicxGIS::Drawing::LabelMethod LabelMethod
			{
				virtual TopoGraphicxGIS::Drawing::LabelMethod get() sealed;
				virtual void set(TopoGraphicxGIS::Drawing::LabelMethod value) sealed;
			}

			/// <summary>
			/// Gets or sets the way features with multiple parts are labeled
			/// </summary>
			[Serialize("LabelParts")]
			property TopoGraphicxGIS::Drawing::LabelParts LabelParts
			{
				virtual TopoGraphicxGIS::Drawing::LabelParts get() sealed;
				virtual void set(TopoGraphicxGIS::Drawing::LabelParts value) sealed;
			}

			/// <summary>
			/// Gets or sets the X offset in pixels from the center of each feature.
			/// </summary>
			[Serialize("OffsetX")]
			property float OffsetX
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// Gets or sets the Y offset in pixels from the center of each feature.
			/// </summary>
			[Serialize("OffsetY")]
			property float OffsetY
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean.  If true, as high priority labels are placed, they
			/// take up space and will not allow low priority labels that conflict for the
			/// space to be placed.
			/// </summary>
			[Serialize("PreventCollisions")]
			property bool PreventCollisions
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the string field name for the field that controls which labels
			/// get placed first.  If collision detection is on, a higher priority means
			/// will get placed first.  If it is off, higher priority will be labeled
			/// on top of lower priority.
			/// </summary>
			[Serialize("PriorityField")]
			property String ^PriorityField
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean.  Normally high values from the field are given
			/// a higher priority.  If this is true, low values are given priority instead.
			/// </summary>
			[Serialize("PrioritizeLowValues")]
			property bool PrioritizeLowValues
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the scaling behavior for the text
			/// </summary>
			[Serialize("ScaleMode")]
			property ScaleModes ScaleMode
			{
				virtual ScaleModes get() sealed;
				virtual void set(ScaleModes value) sealed;
			}

			#pragma endregion



		};
	}
}
