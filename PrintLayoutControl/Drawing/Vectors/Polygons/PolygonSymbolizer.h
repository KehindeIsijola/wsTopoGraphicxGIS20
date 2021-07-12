#pragma once

#include "../FeatureSymbolizer.h"
#include "IPolygonSymbolizer.h"
#include "Patterns/GradientTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPattern; } }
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/11/2009 1:14:36 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// PolygonSymbolizer
		/// </summary>
		public ref class PolygonSymbolizer : FeatureSymbolizer, IPolygonSymbolizer
		{
			#pragma region Private Variables

		private:
			IList<IPattern^> ^_patterns;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PolygonSymbolizer
			/// </summary>
		public:
			PolygonSymbolizer();

			/// <summary>
			/// Creates a new instance of a polygon symbolizer
			/// </summary>
			/// <param name="fillColor">The fill color to use for the polygons</param>
			/// <param name="outlineColor">The border color to use for the polygons</param>
			PolygonSymbolizer(Color ^fillColor, Color ^outlineColor);
			/// <summary>
			/// Creates a new instance of a solid colored polygon symbolizer
			/// </summary>
			/// <param name="fillColor">The fill color to use for the polygons</param>
			/// <param name="outlineColor">The border color to use for the polygons</param>
			/// <param name="outlineWidth">The width of the outline to use fo</param>
			PolygonSymbolizer(Color ^fillColor, Color ^outlineColor, double outlineWidth);

			/// <summary>
			/// Creates a new instance of a Gradient Pattern using the specified colors and angle
			/// </summary>
			/// <param name="startColor">The start color</param>
			/// <param name="endColor">The end color</param>
			/// <param name="angle">The direction of the gradient, measured in degrees clockwise from the x-axis</param>
			/// <param name="style">Controls how the gradient is drawn</param>
			PolygonSymbolizer(Color ^startColor, Color ^endColor, double angle, GradientTypes style);

			/// <summary>
			/// Creates a new instance of a Gradient Pattern using the specified colors and angle
			/// </summary>
			/// <param name="startColor">The start color</param>
			/// <param name="endColor">The end color</param>
			/// <param name="angle">The direction of the gradient, measured in degrees clockwise from the x-axis</param>
			/// <param name="style">The type of gradient to use</param>
			/// <param name="outlineColor">The color to use for the border symbolizer</param>
			/// <param name="outlineWidth">The width of the line to use for the border symbolizer</param>
			PolygonSymbolizer(Color ^startColor, Color ^endColor, double angle, GradientTypes style, Color ^outlineColor, double outlineWidth);




			/// <summary>
			/// Creates a new PicturePattern with the specified image
			/// </summary>
			/// <param name="picture">The picture to draw</param>
			/// <param name="wrap">The way to wrap the picture</param>
			/// <param name="angle">The angle to rotate the image</param>
			PolygonSymbolizer(Image ^picture, WrapMode ^wrap, double angle);


			/// <summary>
			/// Creates a new PicturePattern with the specified image
			/// </summary>
			/// <param name="picture">The picture to draw</param>
			/// <param name="wrap">The way to wrap the picture</param>
			/// <param name="angle">The angle to rotate the image</param>
			/// <param name="outlineColor">The color to use for the border symbolizer</param>
			/// <param name="outlineWidth">The width of the line to use for the border symbolizer</param>
			PolygonSymbolizer(Image ^picture, WrapMode ^wrap, double angle, Color ^outlineColor, double outlineWidth);

			/// <summary>
			/// Creates a new symbolizer, using the patterns specified by the list or array of patterns.
			/// </summary>
			/// <param name="patterns">The patterns to add to this symbolizer.</param>
			PolygonSymbolizer(IEnumerable<IPattern^> ^patterns);

			/// <summary>
			/// Specifies a polygon symbolizer with a specific fill color.
			/// </summary>
			/// <param name="fillColor">The color to use as a fill color.</param>
			PolygonSymbolizer(Color ^fillColor);

			/// <summary>
			/// Creates a new instance of PolygonSymbolizer
			/// </summary>
			/// <param name="selected">Boolean, true if this should use selection symbology</param>
			PolygonSymbolizer(bool selected);

			/// <summary>
			/// Creates a new instance of PolygonSymbolizer
			/// </summary>
			/// <param name="selected">Boolean, true if this should use selection symbology</param>
			/// <param name="extents">When creating geographic points, this represents the extents to use.</param>
			PolygonSymbolizer(bool selected, IEnvelope ^extents);






			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Sets the outline, assuming that the symbolizer either supports outlines, or
			/// else by using a second symbol layer.
			/// </summary>
			/// <param name="outlineColor">The color of the outline</param>
			/// <param name="width">The width of the outline in pixels</param>
			virtual void SetOutline(Color ^outlineColor, double width) override;

			/// <summary>
			/// This gets the largest width of all the strokes of the outlines of all the patterns.  Setting this will 
			/// forceably adjust the width of all the strokes of the outlines of all the patterns.
			/// </summary>
			virtual double GetOutlineWidth() sealed;

			/// <summary>
			/// Forces the specified width to be the width of every stroke outlining every pattern.
			/// </summary>
			/// <param name="width">The width to force as the outline width</param>
			virtual void SetOutlineWidth(double width) sealed;



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the Symbolizer for the borders of this polygon as they appear on the top-most pattern.
			/// </summary>
			[ShallowCopy, Serialize("OutlineSymbolizer")]
			property ILineSymbolizer ^OutlineSymbolizer
			{
				virtual ILineSymbolizer ^get() sealed;
				virtual void set(ILineSymbolizer ^value) sealed;
			}



			/// <summary>
			/// gets or sets the list of patterns to use for filling polygons.
			/// </summary>
			[Serialize("Patterns")]
			property IList<IPattern^> ^Patterns
			{
				virtual IList<IPattern^> ^get() sealed;
				virtual void set(IList<IPattern^> ^value) sealed;
			}

			/// <summary>
			/// Gets the fill color of the top-most pattern.
			/// </summary>
			/// <returns></returns>
			virtual Color ^GetFillColor() sealed;

			/// <summary>
			/// Sets the fill color of the top-most pattern.
			/// If the pattern is not a simple pattern, a simple pattern will be forced.
			/// </summary>
			/// <param name="color">The System.Drawing.Color structure</param>
			virtual void SetFillColor(Color ^color) sealed;



			#pragma endregion

			#pragma region Event Handlers

		private:
			void Patterns_ItemChanged(Object ^sender, EventArgs ^e);


			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Occurs after the pattern list is set so that we can listen for when 
			/// the outline symbolizer gets updated.
			/// </summary>
		protected:
			virtual void OnHandlePatternEvents();

			/// <summary>
			/// Occurs before the pattern list is set so that we can stop listening
			/// for messages from the old outline.
			/// </summary>
			virtual void OnIgnorePatternEvents();

			/// <summary>
			/// Draws the polygon symbology
			/// </summary>
			/// <param name="g">The graphics device to draw to</param>
			/// <param name="target">The target rectangle to draw symbology content to</param>
		public:
			virtual void Draw(Graphics ^g, Rectangle ^target) override;

			#pragma endregion


		};
	}
}
