#pragma once

using namespace System;

#include "IImageData.h"
#include "../Vectors/DataSet.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class WorldFile; } }
namespace TopoGraphicxGIS { namespace Data { ref class RasterBounds; } }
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/14/2008 8:52:08 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// ImageData (not named Image because of conflicting with the Dot Net Image object)
		/// </summary>
		public ref class ImageData : DataSet, IImageData
		{
			#pragma region Private Variables

		private:
			TopoGraphicxGIS::Data::WorldFile ^_worldFile;

			[Serialize("FileName", ConstructorArgumentIndex = 0)]
			String ^_filename;
			RasterBounds ^_bounds;
			int _numBands = 0;
			int _stride = 0;
			array<Byte> ^_values;
			int _bytesPerPixel = 0;
			int _width = 0;
			int _height = 0;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ImageData
			/// </summary>
		public:
			ImageData();

			/// <summary>
			/// Opens the specified image file
			/// </summary>
			/// <param name="filename">The string filename to open</param>
			ImageData(String ^filename);

			#pragma endregion

			#pragma region Methods



			/// <summary>
			/// Copies the values from the specified source image.
			/// </summary>
			/// <param name="source">The source image to copy values from.</param>
			virtual void CopyValues(IImageData ^source);



			/// <summary>
			/// Creates a new image and world file, placing the default bounds at the origin, with one pixel per unit.
			/// </summary>
			/// <param name="filename">The string filename</param>
			/// <param name="width">The integer width</param>
			/// <param name="height">The integer height</param>
			virtual void CreateNew(String ^filename, int width, int height);

			/// <summary>
			/// Disposes any unmanaged memory constructs.
			/// </summary>
			virtual ~ImageData();

			/// <summary>
			/// Attempts to create a bitmap for the entire image.  This may cause memory exceptions.
			/// </summary>
			/// <returns>A Bitmap of the image.</returns>
			virtual Bitmap ^GetBitmap();

			/// <summary>
			/// The geographic envelope gives the region that the image should be created for.
			/// The window gives the corresponding pixel dimensions for the image, so that
			/// images matching the resolution of the screen can be used.
			/// </summary>
			/// <param name="envelope">The geographic extents to retrieve data for</param>
			/// <param name="window">The rectangle that defines the size of the drawing area in pixels</param>
			/// <returns>A bitmap captured from the main image </returns>
			virtual Bitmap ^GetBitmap(IEnvelope ^envelope, Rectangle window);

			/// <summary>
			/// Opens the file, assuming that the filename has already been specified
			/// </summary>
			virtual void Open();

			/// <summary>
			/// Opens the file with the specified filename
			/// </summary>
			/// <param name="filename">The string filename to open</param>
			virtual void Open(String ^filename) sealed;

			/// <summary>
			/// Forces the image to read values from the graphic image format to the byte array format
			/// </summary>
			virtual void ReadBytes();

			/// <summary>
			/// Saves the image and associated world file to the current filename.
			/// </summary>
			virtual void Save();

			/// <summary>
			/// Saves the image to a new filename.
			/// </summary>
			/// <param name="filename">The string filename to save the image to.</param>
			virtual void SaveAs(String ^filename);

			/// <summary>
			/// Forces the image to copy values from the byte array format to the image format.
			/// </summary>
			virtual void WriteBytes();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets an integer indicating how many bytes exist for each pixel.
			/// Eg. 32 ARGB = 4, 24 RGB = 3, 16 bit GrayScale = 2
			/// </summary>
			property int BytesPerPixel
			{
				virtual int get() sealed;
				virtual void set(int value) sealed;
			}



			/// <summary>
			/// Gets or sets the image bounds being used to define the georeferencing of the image
			/// </summary>
			property RasterBounds ^Bounds
			{
				virtual RasterBounds ^get() sealed;
				virtual void set(RasterBounds ^value) sealed;
			}



			/// <summary>
			/// Gets or sets the filename.  
			/// </summary>
			property String ^Filename
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Creates a color structure from the byte values in the values array that correspond to the
			/// specified position.
			/// </summary>
			/// <param name="row">The integer row index for the pixel.</param>
			/// <param name="column">The integer column index for the pixel.</param>
			/// <returns>A System.Drawing.Color.</returns>
			virtual Color GetColor(int row, int column);

			/// <summary>
			/// Sets the color value into the byte array based on the row and column position of the pixel.
			/// </summary>
			/// <param name="row">The integer row index of the pixel to set the color of.</param>
			/// <param name="column">The integer column index of the pixel to set the color of </param>
			/// <param name="col">The color to copy values from</param>
			virtual void SetColor(int row, int column, Color col);


			/// <summary>
			/// Gets the image height in pixels
			/// </summary>
			property int Height
			{
				virtual int get();
				virtual void set(int value);

			}

			/// <summary>
			/// Gets or sets the number of bands that are in the image.  One band is a gray valued image, 3 bands for color RGB and 4 bands
			/// for ARGB.
			/// </summary>
			property int NumBands
			{
				virtual int get() sealed;
				virtual void set(int value) sealed;
			}

			/// <summary>
			/// Gets or sets the stride in bytes.
			/// </summary>
			property int Stride
			{
				virtual int get() sealed;
				virtual void set(int value) sealed;
			}


			/// <summary>
			/// Gets a one dimensional array of byte values
			/// </summary>
			property array<Byte> ^Values
			{
				virtual array<Byte> ^get();
				virtual void set(array<Byte> ^value);
			}

			/// <summary>
			/// Gets the image width in pixels
			/// </summary>
			property int Width
			{
				virtual int get();
				virtual void set(int value);

			}

			/// <summary>
			/// Gets or sets the world file that stores the georeferencing information for this image.
			/// </summary>
			property TopoGraphicxGIS::Data::WorldFile ^WorldFile
			{
				virtual TopoGraphicxGIS::Data::WorldFile ^get() sealed;
				virtual void set(TopoGraphicxGIS::Data::WorldFile ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the internal dataset as an InternalDataset
			/// </summary>
		protected:
			property IImageData ^InternalDataSet
			{
				IImageData ^get() new;
				void set(IImageData ^value) new;
			}


			#pragma endregion





		};
	}
}
