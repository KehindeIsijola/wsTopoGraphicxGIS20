#pragma once

#include "Shapefile.h"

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
using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// A shapefile class that handles the special case where the data is made up of polygons
		/// </summary>
		public ref class PolygonShapefile : Shapefile
		{
		private:
			initonly GeometryFactory ^_geometryFactory;


			/// <summary>
			/// Creates a new instance of a PolygonShapefile for in-ram handling only.
			/// </summary>
		public:
			PolygonShapefile();

			/// <summary>
			/// Creates a new instance of a PolygonShapefile that is loaded from the supplied filename.
			/// </summary>
			/// <param name="filename">The string filename of the polygon shapefile to load</param>
			PolygonShapefile(String ^filename);

			/// <summary>
			/// Opens a shapefile
			/// </summary>
			/// <param name="filename">The string filename of the polygon shapefile to load</param>
			/// <param name="progressHandler">Any valid implementation of the TopoGraphicxGIS.Main.IProgressHandler</param>
			void Open(String ^filename, IProgressHandler ^progressHandler);

			// X Y Poly Lines: Total Length = 28 Bytes
			// ---------------------------------------------------------
			// Position     Value               Type        Number      Byte Order
			// ---------------------------------------------------------
			// Byte 0       Record Number       Integer     1           Big
			// Byte 4       Content Length      Integer     1           Big
			// Byte 8       Shape Type 3        Integer     1           Little
			// Byte 12      Xmin                Double      1           Little
			// Byte 20      Ymin                Double      1           Little
			// Byte 28      Xmax                Double      1           Little
			// Byte 36      Ymax                Double      1           Little
			// Byte 44      NumParts            Integer     1           Little
			// Byte 48      NumPoints           Integer     1           Little
			// Byte 52      Parts               Integer     NumParts    Little
			// Byte X       Points              Point       NumPoints   Little


			// X Y M Poly Lines: Total Length = 34 Bytes
			// ---------------------------------------------------------
			// Position     Value               Type        Number      Byte Order
			// ---------------------------------------------------------
			// Byte 0       Record Number       Integer     1           Big
			// Byte 4       Content Length      Integer     1           Big
			// Byte 8       Shape Type 23       Integer     1           Little
			// Byte 12      Box                 Double      4           Little
			// Byte 44      NumParts            Integer     1           Little
			// Byte 48      NumPoints           Integer     1           Little
			// Byte 52      Parts               Integer     NumParts    Little
			// Byte X       Points              Point       NumPoints   Little
			// Byte Y*      Mmin                Double      1           Little
			// Byte Y + 8*  Mmax                Double      1           Little
			// Byte Y + 16* Marray              Double      NumPoints   Little



			// X Y Z M Poly Lines: Total Length = 44 Bytes
			// ---------------------------------------------------------
			// Position     Value               Type        Number  Byte Order
			// ---------------------------------------------------------
			// Byte 0       Record Number       Integer     1           Big
			// Byte 4       Content Length      Integer     1           Big       
			// Byte 8       Shape Type 13       Integer     1           Little
			// Byte 12      Box                 Double      4           Little
			// Byte 44      NumParts            Integer     1           Little
			// Byte 48      NumPoints           Integer     1           Little
			// Byte 52      Parts               Integer     NumParts    Little
			// Byte X       Points              Point       NumPoints   Little
			// Byte Y       Zmin                Double      1           Little
			// Byte Y + 8   Zmax                Double      1           Little
			// Byte Y + 16  Zarray              Double      NumPoints   Little
			// Byte Z*      Mmin                Double      1           Little
			// Byte Z+8*    Mmax                Double      1           Little
			// Byte Z+16*   Marray              Double      NumPoints   Little


		private:
			void FillPolygons(String ^filename, IProgressHandler ^progressHandler);

			/// <summary>
			/// Test if a point is in a list of coordinates.
			/// </summary>
			/// <param name="testPoint">TestPoint the point to test for.</param>
			/// <param name="pointList">PointList the list of points to look through.</param>
			/// <returns>true if testPoint is a point in the pointList list.</returns>
			static bool PointInList(Coordinate ^testPoint, IEnumerable<Coordinate^> ^pointList);




			/// <summary>
			/// Saves the file to a new location
			/// </summary>
			/// <param name="filename">The filename to save</param>
			/// <param name="overwrite">Boolean that specifies whether or not to overwrite the existing file</param>
		public:
			virtual void SaveAs(String ^filename, bool overwrite) override;


		};
	}
}
