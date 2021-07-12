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
					/// A ConnectedElementPointFilter extracts a single point
					/// from each connected element in a Geometry
					/// (e.g. a polygon, linestring or point)
					/// and returns them in a list. The elements of the list are 
					/// <c>com.vividsolutions.jts.operation.distance.GeometryLocation</c>s.
					/// </summary>
					public ref class ConnectedElementLocationFilter : IGeometryFilter
					{
						/// <summary>
						/// Returns a list containing a point from each Polygon, LineString, and Point
						/// found inside the specified point. Thus, if the specified point is
						/// not a GeometryCollection, an empty list will be returned. The elements of the list 
						/// are <c>com.vividsolutions.jts.operation.distance.GeometryLocation</c>s.
						/// </summary>
					public:
						static IList ^GetLocations(IGeometry ^geom);

					private:
						IList ^locations = nullptr;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="locations"></param>
						ConnectedElementLocationFilter(IList ^locations);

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
