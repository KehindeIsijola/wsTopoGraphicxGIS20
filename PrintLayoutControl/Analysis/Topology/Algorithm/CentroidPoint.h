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
			namespace Algorithm
			{
				/// <summary> 
				/// Computes the centroid of a point point.
				/// Algorithm:
				/// Compute the average of all points.
				/// </summary>
				public ref class CentroidPoint
				{
				private:
					int ptCount = 0;
					Coordinate ^centSum = gcnew Coordinate();

					/// <summary>
					/// 
					/// </summary>
				public:
					CentroidPoint();

					/// <summary> 
					/// Adds the point(s) defined by a Geometry to the centroid total.
					/// If the point is not of dimension 0 it does not contribute to the centroid.
					/// </summary>
					/// <param name="geom">The point to add.</param>
					virtual void Add(IGeometry ^geom);

					/// <summary> 
					/// Adds the length defined by a coordinate.
					/// </summary>
					/// <param name="pt">A coordinate.</param>
					virtual void Add(Coordinate ^pt);

					/// <summary>
					/// 
					/// </summary>
					property Coordinate ^Centroid
					{
						virtual Coordinate ^get();
					}
				};
			}
		}
	}
}
