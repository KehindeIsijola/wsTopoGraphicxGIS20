#pragma once

using namespace System;

#include "IGeometry.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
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
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System::Collections;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// Specific topology functions for Mutigeometry code
		/// </summary>
		public interface class IGeometryCollection : IGeometry, IEnumerable
		{
			/// <summary>
			/// Returns the number of geometries contained by this <see cref="IGeometryCollection" />.
			/// </summary>
			property int Count{int get();}

			/// <summary>
			/// Returns the iTh <see cref="IGeometry"/> element in the collection.
			/// </summary>
			/// <param name="i"></param>
			/// <returns></returns>
			property IGeometry ^default[int]{IGeometry ^get(int i);}

			/// <summary>
			/// Return <c>true</c> if all features in collection are of the same type.
			/// </summary>
			property bool IsHomogeneous{bool get();}

			/// <summary>
			/// Gets a System.Array of all the geometries in this collection
			/// </summary>
			property array<IGeometry^> ^Geometries{array<IGeometry^> ^get(); void set(array<IGeometry^> ^value);}
		};
	}
}
