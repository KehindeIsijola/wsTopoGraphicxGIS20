#pragma once

#include "Vector2.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { ref class Vector2; } }
namespace MapWindow { namespace Analysis { ref class VoronoiGraph; } }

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
// The Original Code is from a code project example:
// http://www.codeproject.com/KB/recipes/fortunevoronoi.aspx
// which is protected under the Code Project Open License
// http://www.codeproject.com/info/cpol10.aspx
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// Name              |   Date             |   Comments
// ------------------|--------------------|---------------------------------------------------------
// Benjamin Dittes   | August 10, 2005    |  Authored original code for working with laser data
// Ted Dunsford      | August 26, 2009    |  Ported and re-formated code.  Fixed a sorting and rounding problem
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Linq;

namespace MapWindow
{
	namespace Analysis
	{
		///<summary>
		/// Contains static methods and parameters that organize the major elements of
		/// applying the Fortune linesweep methods
		///</summary>
		public ref class Fortune abstract
		{
			///<summary>
			/// The default definition of a coordinate that uses double.NaN to clarify
			/// that no value has yet been assigned to this vector.
			///</summary>
		public:
			static initonly Vector2 VVUnkown = Vector2(double::NaN, double::NaN);
			/// <summary>
			/// Represents an infinite vector location
			/// </summary>
			static initonly Vector2 VVInfinite = Vector2(double::PositiveInfinity, double::PositiveInfinity);

			/// <summary>
			/// Boolean, true if the cleanup method should be called.  This is unnecessary, for
			/// the mapwindow implementation and will in fact cause the implementation to break
			/// because infinities and other bad values start showing up.
			/// </summary>
			static bool DoCleanup;

		internal:
			static double ParabolicCut(double x1, double y1, double x2, double y2, double ys);


			static Vector2 CircumCircleCenter(Vector2 a, Vector2 b, Vector2 c);

			/// <summary>
			/// Calculates the voronoi graph, but specifies a tolerance below which values should be considered equal.
			/// </summary>
			/// <param name="vertices">The original points to use during the calculation</param>
			/// <param name="tolerance">A double value that controls the test for equality</param>
			/// <param name="cleanup">This for Ben's code and should be passed as true if cleanup should be done.</param>
			/// <returns>A VoronoiGraph structure containing the output geometries</returns>
		public:
			static VoronoiGraph ^ComputeVoronoiGraph(array<array<double>^> ^vertices, double tolerance, bool cleanup);

			/// <summary>
			/// Calculates a list of edges and junction vertices by using the specified points.
			/// This defaults to not using any tolerance for determining if points are equal,
			/// and will not use the cleanup algorithm, which breaks the HandleBoundaries
			/// method in the Voronoi class.
			/// </summary>
			/// <param name="vertices">The original points to use during the calculation</param>
			/// <returns>A VoronoiGraph structure containing the output geometries</returns>
			static VoronoiGraph ^ComputeVoronoiGraph(array<array<double>^> ^vertices);

			/// <summary>
			/// Applies an optional cleanup method needed by Benjamine Ditter for
			/// laser data calculations.  This is not used by the MapWindow calculations
			/// </summary>
			/// <param name="vg">The output voronoi graph created in the Compute Voronoi Graph section</param>
			/// <param name="minLeftRightDist">A minimum left to right distance</param>
			/// <returns>The Voronoi Graph after it has been filtered.</returns>
			static VoronoiGraph ^FilterVg(VoronoiGraph ^vg, double minLeftRightDist);

		};






	}
}
