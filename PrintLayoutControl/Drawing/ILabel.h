#pragma once

using namespace System;

#include "IRenderable.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// Supports the properties specific for a single label
		/// </summary>
		public interface class ILabelOld : IRenderable
		{

			/// <summary>
			/// This may be slower, but in the case of rotated text, this polygon
			/// should return the boundaries of the label itself.
			/// </summary>
			property IPolygon ^Boundary{IPolygon ^get(); void set(IPolygon ^value);}

			/// <summary>
			/// Gets or sets whether the label text is bold.
			/// </summary>
			property bool Bold{bool get(); void set(bool value);}

			/// <summary>
			/// Specifies the brush to draw the text using
			/// </summary>
			property Brush ^Brush{
				System::Drawing::Brush ^get(); 
				void set(System::Drawing::Brush ^value);
			}

			/// <summary>
			/// Specifies the font to draw the label
			/// </summary>
			property Font ^Font{
				System::Drawing::Font ^get(); 
				void set(System::Drawing::Font ^value);
			}



			/// <summary>
			/// A degree measure for rotation, with 0 being horizontal, and
			/// each added degree rotating the label by that much.
			/// </summary>
			property double Orientation{double get(); void set(double value);}


			/// <summary>
			/// Scaling labels adjust with the zoom level so that they get smaller
			/// as you zoom out, and get larger as you zoom in.
			/// </summary>
			property bool Scaling{bool get(); void set(bool value);}

			/// <summary>
			/// The actual text to be drawn
			/// </summary>
			property String ^Text{String ^get(); void set(String ^value);}



		};
	}
}
