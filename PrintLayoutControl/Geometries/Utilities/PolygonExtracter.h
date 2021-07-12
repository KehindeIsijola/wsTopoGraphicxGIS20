#pragma once

using namespace System;

#include "../IGeometryFilter.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System::Collections;




namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		namespace Utilities
		{
			/// <summary> 
			/// Extracts all the 2-dimensional (<c>Polygon</c>) components from a <c>Geometry</c>.
			/// </summary>
			public ref class PolygonExtracter : IGeometryFilter
			{
				/// <summary> 
				/// Returns the Polygon components from a single point.
				/// If more than one point is to be processed, it is more
				/// efficient to create a single <c>PolygonExtracterFilter</c> instance
				/// and pass it to multiple geometries.
				/// </summary>
				/// <param name="geom"></param>
			public:
				static IList ^GetPolygons(IGeometry ^geom);

			private:
				initonly IList ^_comps;

				/// <summary> 
				/// Constructs a PolygonExtracterFilter with a list in which to store Polygons found.
				/// </summary>
				/// <param name="comps"></param>
			public:
				PolygonExtracter(IList ^comps);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="geom"></param>
				virtual void Filter(IGeometry ^geom);
			};
		}
	}
}
