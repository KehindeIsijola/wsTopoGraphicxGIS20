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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/16/2009 1:28:16 PM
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


	/// <summary>
	/// ShapeIndex
	/// </summary>
	public ref class ShapeRange sealed : VertexRange
	{
		#pragma region Private Variables

		/// <summary>
		/// If this is null, then there is only one part for this ShapeIndex.
		/// </summary>
	public:
		List<PartRange^> ^Parts;

		#pragma endregion

		#pragma region Constructors

		/// <param name="allVertices">An array of all the vertex locations</param>
		/// <param name="startIndex">The starting index of the vertices in this range</param>
		ShapeRange(array<array<double>^> ^allVertices, int startIndex);

		#pragma endregion





	};
}
