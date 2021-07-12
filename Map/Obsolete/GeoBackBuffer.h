#pragma once

using namespace System;

#include "IBasicBackBuffer.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/7/2008 1:46:17 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Imaging;
namespace TopoGraphicxGIS
{
	namespace GeoMap
	{


		/// <summary>
		/// GeoBackBuffer
		/// </summary>
		public ref class GeoBackBuffer : IBasicBackBuffer
		{
			#pragma region Private Variables

		private:
			Bitmap ^_image; // Always draw from this image
			Bitmap ^_editImage; // Always draw to this image.
			Rectangle ^_clientRectangle;
			Rectangle ^_sourceRectangle;
			Rectangle ^_bufferRectangle;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeoBackBuffer
			/// </summary>
		public:
			GeoBackBuffer(Rectangle ^ClientRectangle);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// This clears the specified clip rectangle.  If no rectangle is specified, it clears the current
			/// ClientRectangle region.
			/// </summary>
			virtual void Clear(Rectangle ^clipRectangle, Color ^BackgroundColor) sealed;

			/// <summary>
			/// Draws the cliprectangel to the graphics device.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			virtual void Draw(Graphics ^g, Rectangle ^clipRectangle);

			/// <summary>
			/// Translates and scales a given rectangle from client coordinates to the equivalent
			/// coordinates as determined by the ClientRectangle for this object.
			/// </summary>
			/// <param name="rect"></param>
			/// <returns></returns>
			Rectangle ^ClientToBuffer(Rectangle ^rect);

			/// <summary>
			/// Translates and scales a given rectangle from client coordinates to the equivalent
			/// coordinates as determined by the ClientRectangle for this object.
			/// </summary>
			/// <param name="rect"></param>
			/// <returns></returns>
			Rectangle ^BufferToClient(Rectangle ^rect);

			/// <summary>
			/// Gets a the factor
			/// </summary>
			System::Drawing::Point ^ClientToBuffer(System::Drawing::Point ^position);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="position"></param>
			/// <returns></returns>
			System::Drawing::Point ^BufferToClient(System::Drawing::Point ^position);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// The current image stored as a back buffer
			/// </summary>
			property Bitmap ^Image
			{
				Bitmap ^get();
				void set(Bitmap ^value);
			}

			/// <summary>
			/// Gets or sets the rectangle representing the true size of the map control
			/// </summary>
			property Rectangle ^ClientRectangle
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// Gets or sets the source rectangle in back buffer coordinates where the image
			/// should be copied from.
			/// </summary>
			property Rectangle ^SourceRectangle
			{
				virtual Rectangle ^get() sealed;
				virtual void set(Rectangle ^value) sealed;
			}

			/// <summary>
			/// Gets a drawing device that is configured so that drawing using client coordinates
			/// will automatically draw in the correct spot on the back buffer
			/// </summary>
			Graphics ^CreateGraphics();

			/// <summary>
			/// When the image has been updated this rapidly replaced the image with the edit image
			/// </summary>
			void Update();






			#pragma endregion



		};
	}
}
