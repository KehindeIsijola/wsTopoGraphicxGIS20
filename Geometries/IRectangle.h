#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/14/2009 1:51:22 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{


		/// <summary>
		/// An IRectangle is not as specific to being a geometry, and can apply to anything as long as it is willing
		/// to support a double valued height, width, X and Y value.
		/// </summary>
		public interface class IRectangle
		{

			#pragma region Properties

			/// <summary>
			/// Gets or sets the difference between the maximum and minimum y values.
			/// Setting this will change only the minimum Y value, leaving the Top alone
			/// </summary>
			/// <returns>max y - min y, or 0 if this is a null <c>Envelope</c>.</returns>
			property double Height{double get(); void set(double value);}

			/// <summary>
			/// Gets or Sets the difference between the maximum and minimum x values.
			/// Setting this will change only the Maximum X value, and leave the minimum X alone
			/// </summary>
			/// <returns>max x - min x, or 0 if this is a null <c>Envelope</c>.</returns>
			property double Width{double get(); void set(double value);}


			/// <summary>
			/// In the precedent set by controls, envelopes support an X value and a width.
			/// The X value represents the Minimum.X coordinate for this envelope.
			/// </summary>
			property double X{double get(); void set(double value);}

			/// <summary>
			/// In the precedent set by controls, envelopes support a Y value and a height.
			/// the Y value represents the Top of the envelope, (Maximum.Y) and the Height
			/// represents the span between Maximum and Minimum Y.
			/// </summary>
			property double Y{double get(); void set(double value);}


			#pragma endregion



		};
	}
}
