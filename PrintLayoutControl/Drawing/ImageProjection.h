#pragma once

using namespace System;

#include "IProj.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/5/2009 12:50:00 PM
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
		/// geoGraphics
		/// </summary>
		public ref class ImageProjection : IProj
		{
			#pragma region Private Variables

		private:
			initonly IEnvelope ^_extents;
			initonly Rectangle ^_destRectangle;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the ImageGraphics class for assisting with drawing.
			/// </summary>
			/// <param name="inExtent"></param>
			/// <param name="inDestRectangle"></param>
		public:
			ImageProjection(IEnvelope ^inExtent, Rectangle ^inDestRectangle);

			#pragma endregion

			#pragma region Methods






			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// The destination rectangle on the bitmap where drawing should occur.
			/// </summary>
			property Rectangle ^ImageRectangle
			{
				virtual Rectangle ^get() sealed;
			}

			/// <summary>
			/// The geographic extents where drawing will take place.
			/// </summary>
			property IEnvelope ^GeographicExtents
			{
				virtual IEnvelope ^get() sealed;
			}





			#pragma endregion



		};
	}
}
