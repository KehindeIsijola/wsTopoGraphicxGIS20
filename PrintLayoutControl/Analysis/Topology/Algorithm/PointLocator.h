#pragma once
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries\Geometry.h"

using namespace System;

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
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::GeometriesGraph;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{
				/// <summary> 
				/// Computes the topological relationship (Location) of a single point to a Geometry.
				/// The algorithm obeys the SFS boundaryDetermination rule to correctly determine
				/// whether the point lies on the boundary or not.
				/// Notice that instances of this class are not reentrant.
				/// </summary>
				public ref class PointLocator
				{
				private:
					bool isIn = false; // true if the point lies in or on any Geometry element
					int numBoundaries = 0; // the number of sub-elements whose boundaries the point lies in

					/// <summary>
					/// Initializes a new instance of the <see cref="PointLocator"/> class.
					/// </summary>
				public:
					PointLocator();

					/// <summary> 
					/// Convenience method to test a point for intersection with a Geometry
					/// </summary>
					/// <param name="p">The coordinate to test.</param>
					/// <param name="geom">The Geometry to test.</param>
					/// <returns><c>true</c> if the point is in the interior or boundary of the Geometry.</returns>
					virtual bool Intersects(Coordinate ^p, Geometry ^geom);

					/// <summary> 
					/// Computes the topological relationship ({Location}) of a single point to a Geometry.
					/// It handles both single-element and multi-element Geometries.
					/// The algorithm for multi-part Geometries takes into account the boundaryDetermination rule.
					/// </summary>
					/// <returns>The Location of the point relative to the input Geometry.</returns>
					virtual Locations ^Locate(Coordinate ^p, Geometry ^geom);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p"></param>
					/// <param name="geom"></param>
				private:
					void ComputeLocation(Coordinate ^p, Geometry ^geom);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="loc"></param>
					void UpdateLocationInfo(Locations ^loc);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p"></param>
					/// <param name="l"></param>
					/// <returns></returns>
					Locations ^LocateInLineString(Coordinate ^p, LineString ^l);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p"></param>
					/// <param name="ring"></param>
					/// <returns></returns>
					Locations ^LocateInPolygonRing(Coordinate ^p, IBasicGeometry ^ring);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p"></param>
					/// <param name="poly"></param>
					/// <returns></returns>
					Locations ^LocateInPolygon(Coordinate ^p, Polygon ^poly);
				};
			}
		}
	}
}
