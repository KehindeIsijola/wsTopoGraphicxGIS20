#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { ref class VoronoiGraph; } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/26/2009 3:28:41 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System;
using namespace System::Collections::Generic;
using namespace MapWindow::Data;
using namespace MapWindow::Geometries;
using namespace MapWindow::Main;

namespace MapWindow
{
	namespace Analysis
	{


		/// <summary>
		/// Voronoi
		/// </summary>
		public ref class Voronoi sealed abstract
		{

			/// <summary>
			/// The Voronoi Graph calculation creates a delaunay tesselation where 
			/// each point is effectively converted into triangles.
			/// </summary>
			/// <param name="points">The points to use for creating the tesselation</param>
			/// <returns></returns>
		public:
			static IFeatureSet ^DelaunayLines(IFeatureSet ^points);
			/// <summary>
			/// The Voronoi Graph calculation creates the lines that form a voronoi diagram
			/// </summary>
			/// <param name="points">The points to use for creating the tesselation</param>
			/// <returns></returns>
			static IFeatureSet ^VoronoiLines(IFeatureSet ^points);

			/// <summary>
			/// The Voronoi Graph calculation creates the lines that form a voronoi diagram
			/// </summary>
			/// <param name="points">The points to use for creating the tesselation</param>
			/// <param name="cropToExtent">The normal polygons have sharp angles that extend like stars.
			/// Cropping will ensure that the original featureset extent plus a small extra buffer amount
			/// is the outer extent of the polygons.  Errors seem to occur if the exact extent is used.</param>
			/// <param name="progHandler">A progress handler for updating progress information</param>
			/// <returns></returns>
			static IFeatureSet ^VoronoiPolygons(IFeatureSet ^points, bool cropToExtent, IProgressHandler ^progHandler);

			/// <summary>
			/// The Voronoi Graph calculation creates the lines that form a voronoi diagram
			/// </summary>
			/// <param name="points">The points to use for creating the tesselation</param>
			/// <param name="cropToExtent">The normal polygons have sharp angles that extend like stars.
			/// Cropping will ensure that the original featureset extent plus a small extra buffer amount
			/// is the outer extent of the polygons.  Errors seem to occur if the exact extent is used.</param>
			/// <param name="result">The output featureset</param>
			/// <param name="progHandler">A progress handler for updating progress information</param>
			/// <returns></returns>
			static void VoronoiPolygons(IFeatureSet ^points, IFeatureSet ^result, bool cropToExtent, IProgressHandler ^progHandler);

			/// <summary>
			/// The original algorithm simply allows edges that have one defined point and 
			/// another "NAN" point.  Simply excluding the not a number coordinates fails
			/// to preserve the known direction of the ray.  We only need to extend this
			/// long enough to encounter the bounding box, not infinity.
			/// </summary>
			/// <param name="graph">The VoronoiGraph with the edge list</param>
			/// <param name="bounds">The polygon bounding the datapoints</param>
		private:
			static void HandleBoundaries(VoronoiGraph ^graph, IEnvelope ^bounds);





		};
	}
}
