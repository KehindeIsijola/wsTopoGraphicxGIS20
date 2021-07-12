#pragma once

#include "IRasterBounds.h"
#include "../Images/WorldFile.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IRasterBounds; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/1/2008 11:23:05 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::IO;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// RasterBounds
		/// </summary>
		public ref class RasterBounds : IRasterBounds
		{
			#pragma region Events

			/// <summary>
			/// Occurs when any of the properties have been altered
			/// </summary>
		public:
			virtual event EventHandler ^BoundsChanged;

			#pragma endregion

			#pragma region Private Variables

		private:
			array<double> ^_affine;
			int _numRows = 0;
			int _numColumns = 0;
			String ^_worldFile;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new RasterBounds
			/// </summary>
		public:
			RasterBounds();

			/// <summary>
			/// Attempts to read the very simple 6 number world file associated with an image
			/// </summary>
			/// <param name="numRows">The number of rows in this raster</param>
			/// <param name="numColumns">The number of columns in this raster</param>
			/// <param name="worldFileName">A world file to attempt to read</param>
			RasterBounds(int numRows, int numColumns, String ^worldFileName);

			/// <summary>
			/// Creates a new instance of the RasterBounds class
			/// </summary>
			/// <param name="numRows">The number of rows for this raster</param>
			/// <param name="numColumns">The number of columns for this raster</param>
			/// <param name="affineCoefficients">The affine coefficients describing the location of this raster.</param>
			RasterBounds(int numRows, int numColumns, array<double> ^affineCoefficients);

			/// <summary>
			/// Creates a new raster bounds that is georeferenced to the specified envelope.
			/// </summary>
			/// <param name="numRows">The number of rows</param>
			/// <param name="numColumns">The number of columns</param>
			/// <param name="bounds">The bounding envelope</param>
			RasterBounds(int numRows, int numColumns, IEnvelope ^bounds);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Returns a duplicate of this object as an object.
			/// </summary>
			/// <returns>A duplicate of this object as an object.</returns>
			Object ^Clone();

			/// <summary>
			/// Creates a duplicate of this RasterBounds class.
			/// </summary>
			/// <returns>A RasterBounds that has the same properties but does not point to the same internal array.</returns>
			RasterBounds ^Copy();
			virtual IRasterBounds ^IRasterBounds_Copy() sealed = IRasterBounds::Copy;



			/// <summary>
			/// Attempts to load the data from the file listed in WorldFile
			/// </summary>
			virtual void Open(String ^filename);

			/// <summary>
			/// Attempts to save the data to the file listed in WorldFile
			/// </summary>
			virtual void Save();




			#pragma endregion

			/// <summary>
			/// Gets or sets the double affine coefficients that control the world-file
			/// positioning of this image.  X' and Y' are real world coords.
			/// X' = [0] + [1] * Column + [2] * Row
			/// Y' = [3] + [4] * Column + [5] * Row 
			/// </summary>
			[Category("GeoReference"), Description("X' = [0] + [1] * Column + [2] * Row, Y' = [3] + [4] * Column + [5] * Row")]
			property array<double> ^AffineCoefficients
			{
				virtual array<double> ^get();
				virtual void set(array<double> ^value);
			}

			/// <summary>
			/// Gets or sets the desired width per cell.  This will keep the skew the same, but
			/// will adjust both the column based and row based width coefficients in order
			/// to match the specified cell width.  This can be thought of as the width
			/// of a bounding box that contains an entire grid cell, no matter if it is skewed.
			/// </summary>
			property double CellWidth
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}

			/// <summary>
			/// Gets or sets the desired height per cell.  This will keep the skew the same, but
			/// will adjust both the column based and row based height coefficients in order
			/// to match the specified cell height.  This can be thought of as the height
			/// of a bounding box that contains an entire grid cell, no matter if it is skewed.
			/// </summary>
			property double CellHeight
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}

			/// <summary>
			/// Gets or sets the rectangular bounding box for this raster.
			/// </summary>
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get() sealed;
				virtual void set(IEnvelope ^value) sealed;

			}

			/// <summary>
			/// Gets or sets the height of the entire bounds.  This is derived by considering both the 
			/// column and row based contributions to the overall height.  Changing this will keep
			/// the skew ratio the same, but adjust both portions so that the overall height
			/// will match the specified height.
			/// </summary>
			property double Height
			{
				double get();
				void set(double value);
			}


			/// <summary>
			/// Gets the number of rows in the raster.
			/// </summary>
			[Category("General"), Description("Gets the number of rows in the underlying raster.")]
			property int NumRows
			{
				virtual int get();
			}

			/// <summary>
			/// Gets the number of columns in the raster.
			/// </summary>
			[Category("General"), Description("Gets the number of columns in the raster.")]
			property int NumColumns
			{
				virtual int get();
			}


			/// <summary>
			/// Gets or sets the geographic width of this raster.  This will include the skew term
			/// in the width estimate, so it will adjust both the width and the skew coefficient,
			/// but preserve the ratio of skew to cell width.
			/// </summary>
			property double Width
			{
				double get();
				void set(double value);

			}

			/// <summary>
			/// Gets or sets the filename of the wordfile that describes the geographic coordinates of this raster.
			/// </summary>
			[Category("GeoReference"), Description("Returns the Geographic width of the envelope that completely contains this raster.")]
			property String ^WorldFile
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}



			/// <summary>
			/// Gets or sets the horizontal placement of the upper left corner of this bounds.  Because
			/// of the skew, this upper left position may not actually be the same as the upper left
			/// corner of the image itself (_affine[0]).  Instead, this is the top left corner of
			/// the rectangular extent for this raster.
			/// </summary>
			property double X
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the vertical placement of the upper left corner of this bounds, which is the
			/// same as the top.  The top left corner of the actual image may not be in this position
			/// because of skew, but this represents the maximum Y value of the rectangular extents
			/// that contains the image.
			/// </summary>
			property double Y
			{
				double get();
				void set(double value);
			}

			#pragma region Protected Methods

			/// <summary>
			/// Fires the Bounds Changed event
			/// </summary>
		protected:
			void OnBoundsChanged();

			#pragma endregion


		};
	}
}
