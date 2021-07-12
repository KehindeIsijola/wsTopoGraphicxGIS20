#pragma once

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
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in September, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// This class contains two separate layers.  The first is the BackImage where features that don't change
		/// over time are drawn.  This way if heavy calculations are required to draw the background, you don't
		/// have to re-draw the background over and over again every time a sprite moves.  The Front image is
		/// for small sprites that change rapidly, but 
		/// </summary>
		public ref class BackBuffer
		{
			#pragma region Events

			/// <summary>
			/// Occurs after something changes the geographic extents.  This refers to the outer
			/// geographic extents, not the view extents.
			/// </summary>
		public:
			event EventHandler ^ExtentsChanged;


			#pragma endregion

			#pragma region Private Variables

			/// <summary>
			/// The image being shown
			/// </summary>
		private:
			Bitmap ^_image;

			/// <summary>
			/// The real world extents for the entire buffer
			/// </summary>
			IEnvelope ^_extents;

			initonly int _originalThreadID;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new BackBuffer bitmap that is the specified size.
			/// </summary>
			/// <param name="width">The width of the bitmap</param>
			/// <param name="height">The height of the bitmap</param>
		public:
			BackBuffer(int width, int height);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Clears the back buffer.
			/// </summary>
			virtual void Clear();


			/// <summary>
			/// This draws the back buffer image onto a graphics object that has been scaled and
			/// translated via the graphics transforms into world coordinates.  The bounds
			/// are specified in geographic coordinates, as are the extents for this graphics object.
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics surface to draw on.</param>
			/// <param name="bounds">The geographic extents to draw</param>
			virtual void Draw2D(Graphics ^g, IEnvelope ^bounds);



			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the geographic extents for the entire back buffer.
			/// </summary>
			property IEnvelope ^Extents
			{
				IEnvelope ^get();
				void set(IEnvelope ^value);
			}

			/// <summary>
			/// Gets the graphics drawing surface for the BackBuffer
			/// </summary>
			property Graphics ^Graphics
			{
				Graphics ^get();
			}


			/// <summary>
			/// Gets or sets the height of this backbuffer in pixels
			/// </summary>
			property int Height
			{
				int get();
			}


			/// <summary>
			/// Gets or sets the actual Bitmap being used as the back buffer.
			/// </summary>
			property Bitmap ^Image
			{
				Bitmap ^get();
				void set(Bitmap ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="testPoint"></param>
			/// <returns></returns>
			Coordinate ^PixelToProj(PointF ^testPoint);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="testExtents"></param>
			/// <returns></returns>
			IEnvelope ^PixelToProj(RectangleF ^testExtents);

			/// <summary>
			/// Calculates a system.Drawing rectangle that corresponds to the specified real world
			/// envelope if it were drawn in pixels on the background image.  
			/// </summary>
			/// <param name="testExtents"></param>
			/// <returns></returns>
			RectangleF ^ProjToPixel(IEnvelope ^testExtents);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="coord"></param>
			/// <returns></returns>
			PointF ^ProjToPixel(Coordinate ^coord);



			/// <summary>
			/// Boolean, true if the current thread is different from the original thread, indicating
			/// that cross-threading is taking place.
			/// </summary>
			property bool InvokeRequired
			{
				bool get();
			}

			/// <summary>
			/// Gets or sets the width of the back buffer in pixels.  This will copy
			/// the old back buffer to a new bitmap with the new width/height
			/// </summary>
			property int Width
			{
				int get();
			}

			/// <summary>
			/// Obtains a graphics object already organized into world coordinates.
			/// The client rectangle and world coordinates are used in order to determine
			/// the scale and translation of the transform necessary in the graphics object.
			/// </summary>
			property Graphics ^WorldGraphics
			{
				virtual Graphics ^get();

			}




			#pragma endregion

			#pragma region Protected Methods




			/// <summary>
			/// Fires the ExtentsChanged event
			/// </summary>
		protected:
			virtual void OnExtentsChanged();




			#pragma endregion


			/// <summary>
			/// The envelope bounds in geographic coordinates.
			/// </summary>
		public:
			property IEnvelope ^Envelope
			{
				IEnvelope ^get();
			}


		};
	}
}
