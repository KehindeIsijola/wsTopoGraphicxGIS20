#pragma once
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Geometry.h"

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
using namespace System::Text;

using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{
		/// <summary> 
		/// Utility functions for working with quadrants, which are numbered as follows:
		/// <para>
		/// 1 | 0
		/// --+--
		/// 2 | 3
		/// </para>
		/// </summary>
		public ref class QuadrantOp
		{
			/// <summary>
			/// Only static methods!
			/// </summary>
		private:
			QuadrantOp();

			/// <summary> 
			/// Returns the quadrant of a directed line segment (specified as x and y
			/// displacements, which cannot both be 0).
			/// </summary>
			/// <param name="dx"></param>
			/// <param name="dy"></param>
		public:
			static int Quadrant(double dx, double dy);

			/// <summary> 
			/// Returns the quadrant of a directed line segment from p0 to p1.
			/// </summary>
			/// <param name="p0"></param>
			/// <param name="p1"></param>
			static int Quadrant(Coordinate ^p0, Coordinate ^p1);

			/// <summary>
			/// Returns true if the quadrants are 1 and 3, or 2 and 4.
			/// </summary>
			/// <param name="quad1"></param>
			/// <param name="quad2"></param>
			static bool IsOpposite(int quad1, int quad2);

			/// <summary>
			/// Returns the right-hand quadrant of the halfplane defined by the two quadrants,
			/// or -1 if the quadrants are opposite, or the quadrant if they are identical.
			/// </summary>
			/// <param name="quad1"></param>
			/// <param name="quad2"></param>
			static int CommonHalfPlane(int quad1, int quad2);

			/// <summary> 
			/// Returns whether the given quadrant lies within the given halfplane (specified
			/// by its right-hand quadrant).
			/// </summary>
			/// <param name="quad"></param>
			/// <param name="halfPlane"></param>
			static bool IsInHalfPlane(int quad, int halfPlane);

			/// <summary> 
			/// Returns true if the given quadrant is 0 or 1.
			/// </summary>
			/// <param name="quad"></param>
			static bool IsNorthern(int quad);
		};
	}
}
