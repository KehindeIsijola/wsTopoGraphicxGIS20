#pragma once

#include "../../../Descriptor.h"
#include "IStroke.h"
#include "StrokeStyles.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/9/2009 1:51:12 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Because we plan on making these XML serializable, the stroke allows us to open from
		/// a serialized situation without having to know in advance what kind of stroke we
		/// actually have.  The main idea is to allow something like:
		/// 
		/// Stroke myStroke = new Stroke();
		/// myStroke.FromXml(myStream);
		/// Pen p = myStroke.ToPen();
		/// 
		/// This allows loading, saving and creating pens from the sub-types without ever
		/// knowing exactly what they are.  All the basic subtypes can be obtained simply
		/// by casting this stroke into the appropriate interface.
		/// </summary>
		[Serializable]
		public ref class Stroke : Descriptor, IStroke
		{
			#pragma region Private Variables

		private:
			IStroke ^_innerStroke;

			#pragma endregion

			#pragma region Constructors



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets a color to represent this line.  If the stroke doesn't work as a color,
			/// then this color will be gray.
			/// </summary>
			/// <returns></returns>
		public:
			virtual Color ^GetColor();

			/// <summary>
			/// Sets the color of this stroke to the specified color if possible.
			/// </summary>
			/// <param name="color">The color to assign to this color.</param>
			virtual void SetColor(Color ^color);


			/// <summary>
			/// Defines this stroke as a new kind of stroke.
			/// </summary>
			/// <param name="style"></param>
			void CreateNew(StrokeStyles style);

			/// <summary>
			/// This is an optional expression that allows drawing to the specified GraphicsPath.
			/// Overriding this allows for unconventional behavior to be included, such as
			/// specifying marker decorations, rather than simply returning a pen.  A pen
			/// is also returned publicly for convenience.
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics device to draw to</param>
			/// <param name="path">the System.Drawing.Drawing2D.GraphicsPath to draw</param>
			/// <param name="scaleWidth">This is 1 for symbolic drawing, but could be 
			/// any number for geographic drawing.</param>
			virtual void DrawPath(Graphics ^g, GraphicsPath ^path, double scaleWidth);



			/// <summary>
			/// Uses the properties specified in this class to generate a pen.
			/// </summary>
			/// <returns></returns>
			virtual Pen ^ToPen(double width);

			/// <summary>
			/// Exports the information contained in this stroke to xml
			/// </summary>
			virtual void WriteXml(System::IO::Stream ^stream);

			/// <summary>
			/// Writes the xml to the specifeid writer.
			/// </summary>
			/// <param name="writer"></param>
			virtual void WriteXml(System::Xml::XmlWriter ^writer);

			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets the stroke style of the inner stroke
			/// </summary>
			[Serialize("StrokeStyle")]
			property StrokeStyles StrokeStyle
			{
				virtual StrokeStyles get() sealed;

			}

			#pragma endregion


		};
	}
}
