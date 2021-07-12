#pragma once

#include "ImageData.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IImageData; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 12/9/2008 2:43:38 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Imaging;
using namespace System::Runtime::InteropServices;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// MWImageData
		/// </summary>
		public ref class MWImageData : ImageData
		{

		private:
			Bitmap ^_myImage;

			/// <summary>
			/// Creates an empty imagedata to be created or loaded
			/// </summary>
		public:
			MWImageData();

			/// <summary>
			/// Creates a new MWImageData class from the specified filename.
			/// </summary>
			/// <param name="filename"></param>
			MWImageData(String ^filename);

			/// <summary>
			/// Uses a bitmap and a geographic envelope in order to define a new imageData object.
			/// </summary>
			/// <param name="rawImage">The raw image</param>
			/// <param name="bounds">The envelope bounds</param>
			MWImageData(Bitmap ^rawImage, IEnvelope ^bounds);

			/// <summary>
			/// Constructs a new imagedata of the specified width and height.
			/// </summary>
			/// <param name="width"></param>
			/// <param name="height"></param>
			MWImageData(int width, int height);

			// Makes sure that the content of the image is reflected in bytes.
		private:
			void MemorySetup();

			/// <summary>
			/// Closes the image content.
			/// </summary>
		public:
			virtual void Close() override;

			/// <summary>
			/// Copies the values from the specified source image.
			/// </summary>
			/// <param name="source">The source image to copy values from.</param>
			virtual void CopyValues(IImageData ^source) override;



			/// <summary>
			/// Creates a new image and world file, placing the default bounds at the origin, with one pixel per unit.
			/// </summary>
			/// <param name="filename">The string filename</param>
			/// <param name="width">The integer width</param>
			/// <param name="height">The integer height</param>
			virtual void CreateNew(String ^filename, int width, int height) override;



			/// <summary>
			/// Release any unmanaged memory objects
			/// </summary>
			virtual ~MWImageData();

			/// <summary>
			/// Returns the internal bitmap in this case.  In other cases, this may have to be constructed
			/// from the unmanaged memory content.
			/// </summary>
			/// <returns>A Bitmap that represents the entire image.</returns>
			virtual Bitmap ^GetBitmap() override;



			/// <summary>
			/// The geographic envelope gives the region that the image should be created for.
			/// The window gives the corresponding pixel dimensions for the image, so that
			/// images matching the resolution of the screen can be used.
			/// </summary>
			/// <param name="envelope">The geographic extents to retrieve data for</param>
			/// <param name="window">The rectangle that defines the size of the drawing area in pixels</param>
			/// <returns>A bitmap captured from the main image </returns>
			virtual Bitmap ^GetBitmap(IEnvelope ^envelope, Rectangle window) override;


			/// <summary>
			/// Opens the file, assuming that the filename has already been specified using a Dot Net Image object
			/// </summary>
			virtual void Open() override;

			/// <summary>
			/// Saves the current image and world file.
			/// </summary>
			virtual void Save() override;

			/// <summary>
			/// Saves the image to the specified filename
			/// </summary>
			/// <param name="filename">The string filename to save this as</param>
			virtual void SaveAs(String ^filename) override;

			/// <summary>
			/// Gets the height of this image
			/// </summary>
			property int Height
			{
				virtual int get() override;
			}

			/// <summary>
			/// Gets the width of this image
			/// </summary>
			property int Width
			{
				virtual int get() override;
			}


			/// <summary>
			/// Forces the image to read values from the graphic image format to the byte array format
			/// </summary>
			virtual void ReadBytes() override;

			/// <summary>
			/// Forces the image to copy values from the byte array format to the image format.
			/// </summary>
			virtual void WriteBytes() override;

		};


	}
}
