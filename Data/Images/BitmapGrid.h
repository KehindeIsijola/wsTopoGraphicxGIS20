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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/8/2009 1:06:31 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::IO;
using namespace System::Data;
using namespace System::Drawing::Imaging;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Runtime::InteropServices;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// This is not a data class exactly, but instead is for making it easier to modify byte values of a 32 bit ARGB
		/// bitmap, but doesn't require a file.
		/// </summary>
		public ref class BitmapGrid : ICloneable, IEnumerable<Color>
		{

			#pragma region Enumerator

			/// <summary>
			/// Cycles through the values of a BitmapGrid starting at the top left corner and moving in row major
			/// fashion, (raster-scan fashion, moving across end then down.)
			/// </summary>
		public:
			ref class BitmapGridEnumerator : IEnumerator<Color>
			{
			private:
				int _column = 0;
				int _row = 0;
				array<Byte> ^_values;
				int _stride = 0;
				int _height = 0;
				int _width = 0;
				Color _current;

				/// <summary>
				/// Creates a new instance of a BitmapGridEnumerator based on the specified parentGrid.  This 
				/// automatically ignores any bytes in the range past the "width".
				/// </summary>
				/// <param name="parentGrid">The parent grid to cycle through the values of</param>
			public:
				BitmapGridEnumerator(BitmapGrid ^parentGrid);



				#pragma region IEnumerator<Color> Members

				/// <summary>
				/// Gets the current color value from this grid
				/// </summary>
				property Color Current
				{
					virtual Color get() sealed;
				}
				property Object ^System_Collections_IEnumerator_Current
				{
					virtual Object ^get() sealed = System::Collections::IEnumerator::Current::get;
				}

				#pragma endregion

				#pragma region IDisposable Members

				/// <summary>
				/// This does nothing
				/// </summary>
				~BitmapGridEnumerator();

				#pragma endregion

				#pragma region IEnumerator Members


				/// <summary>
				/// Advances the color to the next position
				/// </summary>
				/// <returns>Boolean, false if there were no more cells in the image</returns>
				virtual bool MoveNext() sealed;

				/// <summary>
				/// Resets the enumeration to the top left corner of the image.
				/// </summary>
				virtual void Reset() sealed;

				#pragma endregion
			};



			#pragma endregion

			#pragma region Private Variables

		private:
			array<Byte> ^_values;
			Bitmap ^_bmp;
			int _stride = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of MemoryBitmapGrid
			/// </summary>
		public:
			BitmapGrid(Image ^source);

			/// <summary>
			/// Creates a blank image grid.
			/// </summary>
			/// <param name="numRows"></param>
			/// <param name="numCols"></param>
			BitmapGrid(int numRows, int numCols);



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a disconnected duplicate of this BitmapGrid
			/// </summary>
			/// <returns></returns>
			BitmapGrid ^Copy();

			/// <summary>
			/// Creates a clone of this memory bitmap grid by basically cloning the bitmap itself
			/// and then building a new BitmapGrid around the clone.
			/// </summary>
			/// <returns></returns>
			virtual Object ^Clone() sealed;

			/// <summary>
			/// Clears the byte values in the grid, replacing them with 0.
			/// </summary>
			void Clear();

			/// <summary>
			/// Disposes the unmanaged aspect of the bmp
			/// </summary>
			~BitmapGrid();

			/// <summary>
			/// Erases over any current content in the values, and copies the
			/// byte values of the specified color in its place.
			/// </summary>
			/// <param name="fillColor">The color to fill the image with</param>
			void Fill(Color fillColor);


			/// <summary>
			/// Tests the specified bitmap to verify that it is both a Bitmap and in ARGB pixel format.
			/// If it is anything different, then this returns a newly created bitmap with a copy drawn
			/// onto it.
			/// </summary>
			/// <param name="source"></param>
			/// <returns></returns>
			Bitmap ^ConvertToBitmap(Image ^source);

			/// <summary>
			/// This will calculate the difference.  The width and height of the new grid will be the larger
			/// of the rows and columns between the compare grid and this grid.  Values outside the range
			/// of one of the grids will simply be filled in as the value stored in the other grid.  Because
			/// byte values can't be negative, the difference will be the absolute value.
			/// </summary>
			/// <param name="compare"></param>
			/// <returns>A BitmapGrid with byte values calculated by taking the difference between the two grids.</returns>
			BitmapGrid ^Difference(BitmapGrid ^compare);

			/// <summary>
			/// By default, all the bands have a difference comparison done.  This may not have the desired effect
			/// because the alpha channel for most colors is actually just 255.  The mathematical difference would
			/// be zero, resulting in an output image that, while being the actual difference, is essentially
			/// entirely invisibile (except where the images don't overlap.)
			/// </summary>
			/// <param name="compare"></param>
			/// <param name="ignoreAlpha"></param>
			/// <returns></returns>
			BitmapGrid ^Difference(BitmapGrid ^compare, bool ignoreAlpha);





			/// <summary>
			/// Gets a color structure for the specified row and column.
			/// </summary>
			/// <param name="row">The zero based integer row index to get the color from</param>
			/// <param name="col">The zero based integer column index to get the color from</param>
			/// <returns>A System.Color structure created from the byte values in the values array</returns>
			Color GetColor(int row, int col);

			/// <summary>
			/// Gets an enumerator for cycling through the color values.
			/// </summary>
			/// <returns></returns>
			virtual IEnumerator<Color> ^GetEnumerator() sealed;
			virtual System::Collections::IEnumerator ^System_Collections_IEnumerable_GetEnumerator() sealed = System::Collections::IEnumerable::GetEnumerator;

			/// <summary>
			/// Compares the bytes of this grid to the bytes of another grid.  If the measurements
			/// of the other grid don't match this, then this returns false.
			/// </summary>
			/// <param name="otherGrid">The other BitmapGrid to test against</param>
			/// <returns>Boolean, true if the bytes are the same in each case.</returns>
			bool Matches(BitmapGrid ^otherGrid);

			/// <summary>
			/// Replaces all the byte values of this grid with randomly generated values.
			/// </summary>
			void Randomize();

			/// <summary>
			/// Sets the color structure by copying the byte ARGB values into the values array.
			/// </summary>
			/// <param name="row">The integer row index to copy values to</param>
			/// <param name="col">The integer column index to copy values to</param>
			/// <param name="color">The color structure to turn into bytes</param>
			void SetColor(int row, int col, Color color);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Setting this will automatically replace the byte array.  Getting this will
			/// automatically convert the bytes back into bitmap form.
			/// </summary>
			property Bitmap ^BitmapImage
			{
				Bitmap ^get();
				void set(Bitmap ^value);
			}

			/// <summary>
			/// Gets the integer height of the bitmap in this grid in pixels.
			/// </summary>
			property int Height
			{
				int get();
			}


			/// <summary>
			/// gets the integer stride, or number of actual bytes in a single row.  This is not always the
			/// same as the number of columns.
			/// </summary>
			property int Stride
			{
				int get();
			}

			/// <summary>
			/// Gets or sets the array of bytes directly.  Setting this can be 
			/// dangerous and is not recommended.  Setting individual values in the
			/// array is perfectly acceptable, since it won't interfere with
			/// the stride or number of bytes expected.
			/// </summary>
			property array<Byte> ^Values
			{
				array<Byte> ^get();
				void set(array<Byte> ^value);
			}

			/// <summary>
			/// Gets the current width (number of columns) of the bitmap in pixels.
			/// </summary>
			property int Width
			{
				int get();

			}

			#pragma endregion


			#pragma region Private Methods

		private:
			void BitmapToBytes();

			void BytesToBitmap();

			BitmapGrid ^DoDifference(BitmapGrid ^compare, bool ignoreAlpha);

			#pragma endregion



		};
	}
}
