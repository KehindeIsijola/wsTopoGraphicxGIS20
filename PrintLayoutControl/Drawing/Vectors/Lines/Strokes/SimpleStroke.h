#pragma once

#include "ISimpleStroke.h"
#include "Stroke.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/9/2009 3:29:12 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// SimpleStroke
		/// </summary>
		[Serializable, XmlRoot("SimpleStroke")]
		public ref class SimpleStroke : Stroke, ISimpleStroke
		{
			#pragma region Private Variables

		private:
			Color ^_color;
			double _width = 0;
			DashStyle ^_dashStyle;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SimpleStroke
			/// </summary>
		public:
			SimpleStroke();

			/// <summary>
			/// Sets the width of the line as part of the constructor
			/// </summary>
			/// <param name="width">The double width of the line to set</param>
			SimpleStroke(double width);

			/// <summary>
			/// Creates a new simple stroke with the specified color
			/// </summary>
			/// <param name="color">The color to use for the stroke</param>
			SimpleStroke(Color ^color);

			/// <summary>
			/// Creates a new simple stroke with the specified width and color
			/// </summary>
			/// <param name="width"></param>
			/// <param name="color"></param>
			SimpleStroke(double width, Color ^color);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets a color to represent this line.  If the stroke doesn't work as a color,
			/// then this color will be gray.
			/// </summary>
			/// <returns></returns>
			virtual Color ^GetColor() override;

			/// <summary>
			/// Sets the color of this stroke to the specified color if possible.
			/// </summary>
			/// <param name="color">The color to assign to this color.</param>
			virtual void SetColor(Color ^color) override;

			/// <summary>
			/// Creates a system drawing pen that has all of the symbolic information
			/// necessary for this stroke.
			/// </summary>
			/// <param name="width">The base width.  In symbolic drawing this is 1, but in 
			/// geographic drawing, this will be a number representing the result of a
			/// transform from projToPixel width.</param>
			/// <returns></returns>
			virtual Pen ^ToPen(double width) override;






			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the color for this drawing layer
			/// </summary>
			[Serialize("Color")]
			property Color ^Color
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the dash style
			/// </summary>
			[Serialize("DashStyle")]
			property DashStyle ^DashStyle
			{
				virtual DashStyle ^get() sealed;
				virtual void set(DashStyle ^value) sealed;
			}

			/// <summary>
			/// gets or sets the opacity of the color.  1 is fully opaque while 0 is fully transparent.
			/// </summary>
			[Serialize("Opacity")]
			property float Opacity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// Gets or sets the width of this line relative to the 
			/// width passed in.
			/// </summary>
			[Serialize("Width")]
			property double Width
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}




			#pragma endregion

			#pragma region Protected Methods

			///// <summary>
			///// Adds SimpleStroke copy content
			///// </summary>
			///// <param name="copy"></param>
			//protected override void OnCopy(Descriptor copy)
			//{
			//    base.OnCopy(copy);
			//    ISimpleStroke ss = copy as ISimpleStroke;
			//    ss.Color = Color;
			//    ss.Width = Width;
			//    ss.DashStyle = this.DashStyle;
			//}

			/// <summary>
			/// Handles randomization of simple stroke content
			/// </summary>
			/// <param name="generator">The random generator to use for randomizing characteristics.</param>
		protected:
			virtual void OnRandomize(Random ^generator) override;


			#pragma endregion

		};
	}
}
