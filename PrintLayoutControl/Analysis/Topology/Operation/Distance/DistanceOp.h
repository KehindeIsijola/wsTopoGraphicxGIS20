#pragma once
#include "GeometryLocation.h"
#include "ConnectedElementLocationFilter.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries\Geometry.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Analysis { namespace Topology { namespace Operation { namespace Distance { ref class GeometryLocation; } } } } }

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
using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Geometries::Utilities;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;

namespace TopoGraphicxGIS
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
					/// Computes the distance and
					/// closest points between two <c>Geometry</c>s.
					/// The distance computation finds a pair of points in the input geometries
					/// which have minimum distance between them.  These points may
					/// not be vertices of the geometries, but may lie in the interior of
					/// a line segment. In this case the coordinate computed is a close
					/// approximation to the exact point.
					/// The algorithms used are straightforward O(n^2)
					/// comparisons.  This worst-case performance could be improved on
					/// by using Voronoi techniques.
					/// </summary>
					public ref class DistanceOp
					{
						/// <summary>
						/// Compute the distance between the closest points of two geometries.
						/// </summary>
						/// <param name="g0">A <c>Geometry</c>.</param>
						/// <param name="g1">Another <c>Geometry</c>.</param>
						/// <returns>The distance between the geometries.</returns>
					public:
						static double Distance(Geometry ^g0, Geometry ^g1);

						/// <summary>
						/// Test whether two geometries lie within a given distance of each other.
						/// </summary>
						/// <param name="g0"></param>
						/// <param name="g1"></param>
						/// <param name="distance"></param>
						/// <returns></returns>
						static bool IsWithinDistance(Geometry ^g0, Geometry ^g1, double distance);

						/// <summary>
						/// Compute the the closest points of two geometries.
						/// The points are presented in the same order as the input Geometries.
						/// </summary>
						/// <param name="g0">A <c>Geometry</c>.</param>
						/// <param name="g1">Another <c>Geometry</c>.</param>
						/// <returns>The closest points in the geometries.</returns>
						static array<Coordinate^> ^ClosestPoints(Geometry ^g0, Geometry ^g1);

					private:
						initonly PointLocator ^_ptLocator = gcnew PointLocator();
						initonly array<Geometry^> ^_geom;
						array<GeometryLocation^> ^_minDistanceLocation;
						double _minDistance = Double::MaxValue;
						initonly double _terminateDistance;

						/// <summary>
						/// Constructs a <see cref="DistanceOp" />  that computes the distance and closest points between
						/// the two specified geometries.
						/// </summary>
						/// <param name="g0"></param>
						/// <param name="g1"></param>
						DistanceOp(Geometry ^g0, Geometry ^g1);

						/// <summary>
						/// Constructs a <see cref="DistanceOp" /> that computes the distance and closest points between
						/// the two specified geometries.
						/// </summary>
						/// <param name="g0"></param>
						/// <param name="g1"></param>
						/// <param name="terminateDistance">The distance on which to terminate the search.</param>
					public:
						DistanceOp(Geometry ^g0, Geometry ^g1, double terminateDistance);

						/// <summary>
						/// Report the distance between the closest points on the input geometries.
						/// </summary>
						/// <returns>The distance between the geometries.</returns>
						virtual double Distance();

						/// <summary>
						/// Report the coordinates of the closest points in the input geometries.
						/// The points are presented in the same order as the input Geometries.
						/// </summary>
						/// <returns>A pair of <c>Coordinate</c>s of the closest points.</returns>
						virtual array<Coordinate^> ^ClosestPoints();

						/// <summary>
						/// Report the locations of the closest points in the input geometries.
						/// The locations are presented in the same order as the input Geometries.
						/// </summary>
						/// <returns>A pair of {GeometryLocation}s for the closest points.</returns>
						virtual array<GeometryLocation^> ^ClosestLocations();



						/// <summary>
						/// 
						/// </summary>
						/// <param name="locGeom"></param>
						/// <param name="flip"></param>
					private:
						void UpdateMinDistance(array<GeometryLocation^> ^locGeom, bool flip);

						/// <summary>
						/// 
						/// </summary>
						void ComputeMinDistance();

						/// <summary>
						/// 
						/// </summary>
						void ComputeContainmentDistance();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="locs"></param>
						/// <param name="polys"></param>
						/// <param name="locPtPoly"></param>
						void ComputeInside(Collections::IList ^locs, Collections::IList ^polys, array<GeometryLocation^> ^locPtPoly);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="ptLoc"></param>
						/// <param name="poly"></param>
						/// <param name="locPtPoly"></param>
						void ComputeInside(GeometryLocation ^ptLoc, Geometry ^poly, array<GeometryLocation^> ^locPtPoly);

						/// <summary>
						/// 
						/// </summary>
						void ComputeLineDistance();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="lines0"></param>
						/// <param name="lines1"></param>
						/// <param name="locGeom"></param>
						void ComputeMinDistanceLines(Collections::IList ^lines0, Collections::IList ^lines1, array<GeometryLocation^> ^locGeom);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="points0"></param>
						/// <param name="points1"></param>
						/// <param name="locGeom"></param>
						void ComputeMinDistancePoints(Collections::IList ^points0, Collections::IList ^points1, array<GeometryLocation^> ^locGeom);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="lines"></param>
						/// <param name="points"></param>
						/// <param name="locGeom"></param>
						void ComputeMinDistanceLinesPoints(Collections::IList ^lines, Collections::IList ^points, array<GeometryLocation^> ^locGeom);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="line0"></param>
						/// <param name="line1"></param>
						/// <param name="locGeom"></param>
						void ComputeMinDistance(LineString ^line0, LineString ^line1, array<GeometryLocation^> ^locGeom);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="line"></param>
						/// <param name="pt"></param>
						/// <param name="locGeom"></param>
						void ComputeMinDistance(LineString ^line, Drawing::Point ^pt, array<GeometryLocation^> ^locGeom);
					};
				}
			}
		}
	}
}
