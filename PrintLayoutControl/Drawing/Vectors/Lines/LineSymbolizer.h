#pragma once

#include "../FeatureSymbolizer.h"
#include "ILineSymbolizer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IStroke; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/28/2009 2:18:29 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// LineSymbolizer
		/// </summary>
		[Serializable]
		public ref class LineSymbolizer : FeatureSymbolizer, ILineSymbolizer
		{
			#pragma region Private Variables

		private:
			IList<IStroke^> ^_strokes;

			#pragma endregion

			#pragma region Constructors



			/// <summary>
			/// Creates a new instance of LineSymbolizer
			/// </summary>
		public:
			LineSymbolizer();

			/// <summary>
			/// Creates a new set of cartographic lines that together form a line with a border.  Since a compound
			/// pen is used, it is possible to use this to create a transparent line with just two border parts.
			/// </summary>
			/// <param name="fillColor">The fill color for the line</param>
			/// <param name="borderColor">The border color of the line</param>
			/// <param name="width">The width of the entire line</param>
			/// <param name="dash">The dash pattern to use</param>
			/// <param name="caps">The style of the start and end caps</param>
			LineSymbolizer(Color ^fillColor, Color ^borderColor, double width, DashStyle ^dash, LineCap ^caps);

			/// <summary>
			/// Creates a new instance of a LineSymbolizer using the various strokes to form a 
			/// composit symbol.
			/// </summary>
			/// <param name="strokes"></param>
			LineSymbolizer(IEnumerable<IStroke^> ^strokes);

			/// <summary>
			/// Creates a new instance of LineSymbolizer for handling selections.
			/// </summary>
			/// <param name="selected">Boolean, true if this should be symbolized like a selected line.</param>
			LineSymbolizer(bool selected);

			/// <summary>
			/// Creates a new LineSymbolizer with a single layer with the specified color and width.
			/// </summary>
			/// <param name="color">The color</param>
			/// <param name="width">The line width</param>
			LineSymbolizer(Color ^color, double width);

			/// <summary>
			/// Creates a line symbolizer that has a width that is scaled in proportion to the specified envelope as 1/100th of the
			/// width of the envelope.
			/// </summary>
			/// <param name="env"></param>
			/// <param name="selected"></param>
			LineSymbolizer(IEnvelope ^env, bool selected);

			#pragma endregion

			#pragma region Methods



			/// <summary>
			/// Draws a line instead of a rectangle
			/// </summary>
			/// <param name="g"></param>
			/// <param name="target"></param>
			virtual void Draw(Graphics ^g, Rectangle ^target) override;

			/// <summary>
			/// Sequentially draws all of the strokes using the specified graphics path.
			/// </summary>
			/// <param name="g">The graphics device to draw to</param>
			/// <param name="gp">The graphics path that describes the pathway to draw</param>
			/// <param name="scaleWidth">The double scale width that when multiplied by the width gives a measure in pixels</param>
			virtual void DrawPath(Graphics ^g, GraphicsPath ^gp, double scaleWidth);

			/// <summary>
			/// Gets  the color of the top-most stroke.
			/// </summary>
			virtual Color ^GetFillColor() sealed;

			/// <summary>
			/// Sets the fill color fo the top-most stroke, and forces the top-most stroke
			/// to be a type of stroke that can accept a fill color if necessary.
			/// </summary>
			/// <param name="fillColor"></param>
			virtual void SetFillColor(Color ^fillColor) sealed;

			/// <summary>
			/// This gets the largest width of all the strokes.
			/// Setting this will change the width of all the strokes to the specified width, and is not recommended
			/// if you are using thin lines drawn over thicker lines.
			/// </summary>
			virtual double GetWidth() sealed;

			/// <summary>
			/// This keeps the ratio of the widths the same, but scales the width up for
			/// all the strokes.
			/// </summary>
			virtual void SetWidth(double width) sealed;

			/// <summary>
			/// Sets the outline, assuming that the symbolizer either supports outlines, or
			/// else by using a second symbol layer.
			/// </summary>
			/// <param name="outlineColor">The color of the outline</param>
			/// <param name="width">The width of the outline in pixels</param>
			virtual void SetOutline(Color ^outlineColor, double width) override;




			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the list of strokes, which define how the drawing pen should behave.
			/// </summary>
			[Description("Controls multiple layers of pens, drawn on top of each other.  From object."), Editor(StrokesEditor::typeid, UITypeEditor::typeid), TypeConverter(GeneralTypeConverter::typeid), Serialize("Strokes")]
			property IList<IStroke^> ^Strokes
			{
				virtual IList<IStroke^> ^get() sealed;
				virtual void set(IList<IStroke^> ^value) sealed;
			}


			#pragma endregion



		};
	}
}
