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
				/// Computes the centroid of an area point.
				/// Algorithm:
				/// Based on the usual algorithm for calculating
				/// the centroid as a weighted sum of the centroids
				/// of a decomposition of the area into (possibly overlapping) triangles.
				/// The algorithm has been extended to handle holes and multi-polygons.
				/// See <see href="http://www.faqs.org/faqs/graphics/algorithms-faq"/>
				/// for further details of the basic approach.
				/// </summary>
				public ref class CentroidArea
				{
				private:
					Coordinate ^_basePt; // the point all triangles are based at
					double _areasum2 = 0; // Partial area sum
					Coordinate ^_cg3 = gcnew Coordinate(0,0,0,0); // partial centroid sum

					/// <summary> 
					/// Adds the area defined by a Geometry to the centroid total.
					/// If the point has no area it does not contribute to the centroid.
					/// </summary>
					/// <param name="geom">The point to add.</param>
				public:
					virtual void Add(IGeometry ^geom);

					/// <summary> 
					/// Adds the area defined by an array of
					/// coordinates.  The array must be a ring;
					/// i.e. end with the same coordinate as it starts with.
					/// </summary>
					/// <param name="ring">An array of Coordinates.</param>
					virtual void Add(array<Coordinate^> ^ring);

					/// <summary>
					/// 
					/// </summary>
					property Coordinate ^Centroid
					{
						virtual Coordinate ^get();
					}

					/// <summary>
					/// 
					/// </summary>
				private:
					property Coordinate ^BasePoint
					{
						void set(Coordinate ^value);
					}

					/// <summary>
					/// 
					/// </summary>
					/// <param name="poly"></param>
					void Add(IPolygon ^poly);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pts"></param>
					void AddShell(IList<Coordinate^> ^pts);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pts"></param>
					void AddHole(IList<Coordinate^> ^pts);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p0"></param>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					/// <param name="isPositiveArea"></param>
					void AddTriangle(Coordinate ^p0, Coordinate ^p1, Coordinate ^p2, bool isPositiveArea);

					/// <summary> 
					/// Returns three times the centroid of the triangle p1-p2-p3.
					/// The factor of 3 is
					/// left in to permit division to be avoided until later.
					/// </summary>
					static void Centroid3(Coordinate ^p1, Coordinate ^p2, Coordinate ^p3, Coordinate ^%c);

					/// <summary>
					/// Returns twice the signed area of the triangle p1-p2-p3,
					/// positive if a,b,c are oriented Ccw, and negative if cw.
					/// </summary>
					static double Area2(Coordinate ^p1, Coordinate ^p2, Coordinate ^p3);
				};
			}
		}
	}
}
