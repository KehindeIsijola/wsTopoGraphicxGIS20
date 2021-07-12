#pragma once

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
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
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Text;

using namespace MapWindow::Geometries;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Distance
				{
					/// <summary>
					/// Extracts a single point
					/// from each connected element in a Geometry
					/// (e.g. a polygon, linestring or point)
					/// and returns them in a list
					/// </summary>
					public ref class ConnectedElementPointFilter : IGeometryFilter
					{
						/// <summary>
						/// Returns a list containing a Coordinate from each Polygon, LineString, and Point
						/// found inside the specified point. Thus, if the specified point is
						/// not a GeometryCollection, an empty list will be returned.
						/// </summary>
					public:
						static IList ^GetCoordinates(Geometry ^geom);

					private:
						IList ^pts = nullptr;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="pts"></param>
						ConnectedElementPointFilter(IList ^pts);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geom"></param>
					public:
						virtual void Filter(IGeometry ^geom);
					};
				}
			}
		}
	}
}
