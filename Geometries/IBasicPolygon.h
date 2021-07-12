#pragma once

using namespace System;

#include "IBasicGeometry.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicLineString; } }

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


using namespace System::Collections::Generic;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// This supports some of the basic data-related capabilities of a polygon, but no topology functions.
		/// Each of these uses the specifically different nomenclature so that the parallel concepts in a 
		/// full Polygon can return the appropriate datatype.  Since Polygon will Implement IPolygonBase, it
		/// is the responsibility of the developer to perform the necessary casts when returning this
		/// set from the more complete topology classes.
		/// </summary>
		public interface class IBasicPolygon : IBasicGeometry
		{


			/// <summary>
			/// Gets the list of Interior Rings in the form of ILineStringBase objects
			/// </summary>
			property ICollection<IBasicLineString^> ^Holes{ICollection<IBasicLineString^> ^get(); void set(ICollection<IBasicLineString^> ^value);}


			/// <summary>
			/// Gets the exterior ring of the polygon as an ILineStringBase.
			/// </summary>
			property IBasicLineString ^Shell{IBasicLineString ^get(); void set(IBasicLineString ^value);}

			/// <summary>
			/// Gets the count of holes or interior rings
			/// </summary>
			property int NumHoles{int get();}
		};
	}
}
