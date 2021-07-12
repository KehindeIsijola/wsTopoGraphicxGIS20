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
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{
				/// <summary>
				/// Computes a point in the interior of an linear point.
				/// Algorithm:
				/// Find an interior vertex which is closest to
				/// the centroid of the linestring.
				/// If there is no interior vertex, find the endpoint which is
				/// closest to the centroid.
				/// </summary>
				public ref class InteriorPointLine
				{
				private:
					initonly Coordinate ^_centroid;
					double _minDistance = Double::MaxValue;
					Coordinate ^_interiorPoint;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="g"></param>
				public:
					InteriorPointLine(IGeometry ^g);

					/// <summary>
					/// 
					/// </summary>
					property Coordinate ^InteriorPoint
					{
						virtual Coordinate ^get();
					}

					/// <summary>
					/// Tests the interior vertices (if any)
					/// defined by a linear Geometry for the best inside point.
					/// If a Geometry is not of dimension 1 it is not tested.
					/// </summary>
					/// <param name="geom">The point to add.</param>
				private:
					void AddInterior(IGeometry ^geom);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pts"></param>
					void AddInterior(IEnumerable<Coordinate^> ^pts);

					/// <summary> 
					/// Tests the endpoint vertices
					/// defined by a linear Geometry for the best inside point.
					/// If a Geometry is not of dimension 1 it is not tested.
					/// </summary>
					/// <param name="geom">The point to add.</param>
					void AddEndpoints(IGeometry ^geom);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pts"></param>
					void AddEndpoints(IEnumerable<Coordinate^> ^pts);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="point"></param>
					void Add(Coordinate ^point);
				};
			}
		}
	}
}
