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
			namespace Operation
			{
				namespace Predicate
				{
					/// <summary>
					/// Optimized implementation of spatial predicate "contains"
					/// for cases where the first <c>Geometry</c> is a rectangle.    
					/// As a further optimization,
					/// this class can be used directly to test many geometries against a single rectangle.
					/// </summary>
					public ref class RectangleContains
					{

						/// <summary>
						/// 
						/// </summary>
						/// <param name="rectangle"></param>
						/// <param name="b"></param>
						/// <returns></returns>
					public:
						static bool Contains(Polygon ^rectangle, IGeometry ^b);

					private:
						Polygon ^_rectangle;
						initonly IEnvelope ^_rectEnv;

						/// <summary>
						/// Create a new contains computer for two geometries.
						/// </summary>
						/// <param name="rectangle">A rectangular geometry.</param>
					public:
						RectangleContains(Polygon ^rectangle);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geom"></param>
						/// <returns></returns>
						bool Contains(IGeometry ^geom);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geom"></param>
						/// <returns></returns>
					private:
						bool IsContainedInBoundary(IGeometry ^geom);


						/// <summary>
						/// Given any valid implementation of ICoordinate, which
						/// will basically provide an X, Y or Z values, this will determine
						/// if the rectangle contains the point.
						/// </summary>
						/// <param name="pt"></param>
						/// <returns></returns>
						bool IsPointContainedInBoundary(Coordinate ^pt);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="line"></param>
						/// <returns></returns>
						bool IsLineStringContainedInBoundary(IBasicGeometry ^line);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="p0"></param>
						/// <param name="p1"></param>
						/// <returns></returns>
						bool IsLineSegmentContainedInBoundary(Coordinate ^p0, Coordinate ^p1);
					};
				}
			}
		}
	}
}
