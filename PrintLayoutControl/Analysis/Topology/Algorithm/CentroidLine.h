#pragma once

using namespace System;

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

using namespace System::Collections::Generic;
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
				/// Computes the centroid of a linear point.
				/// Algorithm:
				/// Compute the average of the midpoints
				/// of all line segments weighted by the segment length.
				/// </summary>
				public ref class CentroidLine
				{
				private:
					initonly Coordinate ^_centSum = gcnew Coordinate(0, 0, 0, 0);
					double _totalLength = 0;



					/// <summary> 
					/// Adds the linestring(s) defined by a Geometry to the centroid total.
					/// If the point is not linear it does not contribute to the centroid.
					/// </summary>
					/// <param name="geom">The point to add.</param>
				public:
					virtual void Add(IGeometry ^geom);

					/// <summary>
					/// 
					/// </summary>
					property Coordinate ^Centroid
					{
						virtual Coordinate ^get();
					}

					/// <summary> 
					/// Adds the length defined by an array of coordinates.
					/// </summary>
					/// <param name="pts">An array of <c>Coordinates</c>.</param>
					virtual void Add(IList<Coordinate^> ^pts);
				};
			}
		}
	}
}
