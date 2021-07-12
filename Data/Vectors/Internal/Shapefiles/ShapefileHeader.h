#pragma once

using namespace System;

#include "../../ShapeType.h"

using namespace System::IO;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data::IO;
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
// The Original Code is TopoGraphicxGIS
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in February, 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// The header for the .shp file and the .shx file that support shapefiles
		/// </summary>
		public ref class ShapefileHeader
		{
			#pragma region Private Variables
		private:
			int _shxLength = 0;

			// Always 9994 if it is a shapefile
			int _fileCode = 0;

			// The length of the shp file in bytes
			int _fileLength = 0;

			// The version, which should be 1000
			int _version = 0;

			// Specifies line, polygon, point etc.
			ShapeTypes _shapeType = safe_cast<ShapeTypes>(0);

			// Extent Values for the entire shapefile
			double _xMin = 0;
			double _xMax = 0;
			double _yMin = 0;
			double _yMax = 0;
			double _zMin = 0;
			double _zMax = 0;
			double _mMin = 0;
			double _mMax = 0;

			String ^_filename;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new, blank ShapeHeader
			/// </summary>
		public:
			ShapefileHeader();

			/// <summary>
			/// Opens the specified filename directly
			/// </summary>
			/// <param name="inFilename">The string filename to open as a header.</param>
			ShapefileHeader(String ^inFilename);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Resets all the extent values to 0
			/// </summary>
			void Clear();

			/// <summary>
			/// Parses the first 100 bytes of a shapefile into the important values
			/// </summary>
			/// <param name="inFilename">The filename to read</param>
			void Open(String ^inFilename);

			/// <summary>
			/// Saves changes to the .shp file will also automatically update the .shx file.
			/// </summary>
			void Save();


			/// <summary>
			/// Saves changes to the .shp file and will also automatically create the header for the .shx file.
			/// </summary>
			/// <param name="outFilename">The string filename to create.</param>
			void SaveAs(String ^outFilename);

			/// <summary>
			/// Writes the current content to the specified file.
			/// </summary>
			/// <param name="destFilename">The string filename to write to</param>
			/// <param name="destFileLength">The only difference between the shp header and the shx header is the file length parameter.</param>
		private:
			void Write(String ^destFilename, int destFileLength);

			#pragma endregion



			/// <summary>
			/// Generates a new envelope based on the extents of this shapefile.
			/// </summary>
			/// <returns>An Envelope</returns>
		public:
			IEnvelope ^ToEnvelope();

			/// <summary>
			/// Gets or sets the integer file code that should always be 9994.
			/// </summary>
			property int FileCode
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the integer file length in bytes
			/// </summary>
			property int FileLength
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the string filename to use for this header
			/// </summary>
			property String ^Filename
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the TopoGraphicxGIS.Data.Shapefiles.ShapeType enumeration specifying 
			/// whether the shapes are points, lines, polygons etc.
			/// </summary>
			property ShapeTypes ShapeType
			{
				ShapeTypes get();
				void set(ShapeTypes value);
			}

			/// <summary>
			/// Changes the extension of the filename to .shx instead of .shp
			/// </summary>
			property String ^ShxFilename
			{
				String ^get();
			}


			/// <summary>
			/// Gets or sets the version, which should be 1000
			/// </summary>
			property int Version
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// The minimum X coordinate for the values in the shapefile
			/// </summary>
			property double Xmin
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// The maximum X coordinate for the shapes in the shapefile
			/// </summary>
			property double Xmax
			{
				double get();
				void set(double value);
			}


			/// <summary>
			/// The minimum Y coordinate for the values in the shapefile
			/// </summary>
			property double Ymin
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// The maximum Y coordinate for the shapes in the shapefile
			/// </summary>
			property double Ymax
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// The minimum Z coordinate for the values in the shapefile
			/// </summary>
			property double Zmin
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// The maximum Z coordinate for the shapes in the shapefile
			/// </summary>
			property double Zmax
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// The minimum M coordinate for the values in the shapefile
			/// </summary>
			property double Mmin
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// The maximum M coordinate for the shapes in the shapefile
			/// </summary>
			property double Mmax
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the length of the shx file in 16 bit words.
			/// </summary>
			property int ShxLength
			{
				int get();
				void set(int value);
			}



		};
	}
}
