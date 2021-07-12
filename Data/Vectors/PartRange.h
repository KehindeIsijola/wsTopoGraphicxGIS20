#pragma once

#include "VertexRange.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class HoleRange; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/16/2009 1:24:22 PM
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
		/// Vertices require methods to work quickly with data.  These are not designed to be inherited,
		/// overridden or equiped with interfaces and properties.  
		/// </summary>
		public ref class PartRange sealed : VertexRange
		{
			#pragma region Public Variables


			/// <summary>
			/// The list of integer offsets for holes in polygons.  If this is not a polygon, this will be 
			/// null;
			/// </summary>
		public:
			List<HoleRange^> ^Holes;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Part
			/// </summary>
			/// <param name="allVertices">An array of all the vertex locations</param>
			/// <param name="startIndex">The starting index of the vertices in this range</param>
			PartRange(array<array<double>^> ^allVertices, int startIndex);

			#pragma endregion




		};
	}
}
