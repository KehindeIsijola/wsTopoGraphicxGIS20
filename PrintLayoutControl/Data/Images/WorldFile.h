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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/14/2008 10:48:06 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Imaging;
using namespace System::Text;
using namespace System::IO;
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
		/// WorldFiles complement images, giving georeference information for those images.  The basic idea is to calculate
		/// everything based on the top left corner of the image.  
		/// </summary>
		public ref class WorldFile
		{
			#pragma region Private Variables


		private:
			String ^_filename;
			array<double> ^_affine;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of WorldFile
			/// </summary>
		public:
			WorldFile();

			/// <summary>
			/// Automatically creates a new worldfile based on the specified image filename.
			/// </summary>
			/// <param name="imageFilename">Attempts to open the filename for the world file for the image if it exists.</param>
			WorldFile(String ^imageFilename);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Returns the string extensions that accompanies one of the dot net image formats.
			/// </summary>
			/// <param name="format">The System.Drawing.Imaging.ImageFormat for the image itself</param>
			/// <returns>The string extension</returns>
			String ^GetExtension(ImageFormat ^format);

			/// <summary>
			/// Given the filename of an image, this creates a new filename with the appropriate extension.
			/// This will also set the filename of this world file to that extension.
			/// </summary>
			/// <param name="imageFilename">The filename of the image</param>
			/// <returns>the filename of the world file</returns>
			String ^GenerateFilename(String ^imageFilename);

			/// <summary>
			/// Opens the worldfile specified by the Filename property and loads the values
			/// </summary>
			void Open();

			/// <summary>
			/// Opens an existing worldfile based on the specified filename
			/// </summary>
			/// <param name="filename"></param>
			void Open(String ^filename);

			/// <summary>
			/// Saves the current affine coordinates to the current filename
			/// </summary>
			void Save();

			/// <summary>
			/// Saves the current coordinates to a file
			/// </summary>
			/// <param name="filename">Gets or sets the filename to use for an image</param>
			void SaveAs(String ^filename);

			/// <summary>
			/// Creates a System.Drawing.Matrix that is in float coordinates that represents this world file
			/// </summary>
			/// <returns>A System.Drawing.Drawing2D.Matrix that transforms an image to the geographic coordinates</returns>
			Matrix ^ToMatrix();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// gets the coordinates in the Affine order:
			/// X' = [0] + [1] X + [2] Y
			/// Y' = [3] + [4] X + [5] Y
			/// </summary>
			property array<double> ^Affine
			{
				array<double> ^get();
				void set(array<double> ^value);
			}

			/// <summary>
			/// Gets or sets the filename to use for this world file.
			/// </summary>
			property String ^Filename
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the cellHeight
			/// </summary>
			property double CellHeight
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the cellWidth
			/// </summary>
			property double CellWidth
			{
				double get();
				void set(double value);
			}


			/// <summary>
			/// Gets or sets longitude or X position corresponding to the center of the cell in the top left corner of the image
			/// </summary>
			property double TopLeftX
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the latitude or Y position corresponding to the center of the cell in the top left corner of the image
			/// </summary>
			property double TopLeftY
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets how much the longitude or X position of a cell in the image depends on the row position of the cell.
			/// </summary>
			property double HorizontalSkew
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets how much the latitude or Y position of a cell in the image depends on the column position of the cell.
			/// </summary>
			property double VerticalSkew
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets a string list of file extensions that might apply to world files.  
			/// </summary>
			property String ^DialogFilter
			{
				String ^get();
			}


			#pragma endregion



		};
	}
}
