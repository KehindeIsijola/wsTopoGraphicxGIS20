#pragma once

#include "../Images/WorldFile.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/1/2008 12:30:49 PM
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
	namespace Data
	{


		/// <summary>
		/// IRasterBounds
		/// </summary>
		public interface class IRasterBounds : IRectangle
		{

			#pragma region Events

			/// <summary>
			/// Occurs when any of the properties have been altered
			/// </summary>
			event EventHandler ^BoundsChanged;



			#pragma endregion



			#pragma region Methods

			/// <summary>
			/// Returns a deep copy of this raster bounds object.
			/// </summary>
			/// <returns>An IRasterBounds interface.</returns>
			IRasterBounds ^Copy();


			/// <summary>
			/// This is the overridable open method that should be used.
			/// The OpenWorldFile method is called by our RasterBounds class,
			/// but this allows custom files to be loaded and saved.
			/// </summary>
			void Open(String ^filename);

			/// <summary>
			/// This is the overridable save method that should be used.
			/// The OpenWorldFile method is called by our RasterBounds class,
			/// but this allows custom files to be loaded and saved.
			/// </summary>
			void Save();



			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the double affine coefficients that control the world-file
			/// positioning of this image.  X' and Y' are real world coords.
			/// X' = [0] + [1] * Column + [2] * Row
			/// Y' = [3] + [4] * Column + [5] * Row 
			/// </summary>
			property array<double> ^AffineCoefficients{array<double> ^get(); void set(array<double> ^value);}

			/// <summary>
			/// Gets or sets the desired width per cell.  This will keep the skew the same, but
			/// will adjust both the column based and row based width coefficients in order
			/// to match the specified cell width.  This can be thought of as the width
			/// of a bounding box that contains an entire grid cell, no matter if it is skewed.
			/// </summary>
			property double CellWidth{double get(); void set(double value);}

			/// <summary>
			/// Gets or sets the desired height per cell.  This will keep the skew the same, but
			/// will adjust both the column based and row based height coefficients in order
			/// to match the specified cell height.  This can be thought of as the height
			/// of a bounding box that contains an entire grid cell, no matter if it is skewed.
			/// </summary>
			property double CellHeight{double get(); void set(double value);}

			/// <summary>
			/// Gets or sets the rectangular confines for this envelope.  The skew will remain
			/// the same when setting this, but the image will be translated and stretched
			/// to fit in the specified envelope.
			/// </summary>
			property IEnvelope ^Envelope{IEnvelope ^get(); void set(IEnvelope ^value);}

			/// <summary>
			/// Gets the number of rows in the raster.
			/// </summary>
			property int NumRows{int get();}

			/// <summary>
			/// Gets the number of columns in the raster.
			/// </summary>
			property int NumColumns{int get();}

			/// <summary>
			/// Gets or sets the world file name.  This won't do anything until the "Load" or "Save" methods are called.
			/// </summary>
			property String ^WorldFile{String ^get(); void set(String ^value);}


			#pragma endregion



		};
	}
}
