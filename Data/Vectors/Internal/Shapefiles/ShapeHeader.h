#pragma once

using namespace System;

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Data.Vectors.Shapefiles.dll Alpha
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
// The Original Code is from TopoGraphicxGIS.Data.Vectors.Shapefiles.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in February 2008
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// A simple structure that contains the elements of a shapefile that must exist
		/// </summary>
		public value class ShapeHeader
		{
			/// <summary>
			/// The content length
			/// </summary>
		public:
			int ContentLength = 0;

			/// <summary>
			/// The offset in 16-bit words
			/// </summary>
			int Offset = 0;
			/// <summary>
			/// The offset in bytes
			/// </summary>
			property int ByteOffset
			{
				int get();
			}
			/// <summary>
			/// The length in bytes
			/// </summary>
			property int ByteLength
			{
				int get();
			}

		};
	}
}
