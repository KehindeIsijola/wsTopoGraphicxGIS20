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
				/// Non-robust versions of various fundamental Computational Geometric algorithms,
				/// FOR TESTING PURPOSES ONLY!.
				/// The non-robustness is due to rounding error in floating point computation.
				/// </summary>
				public ref class NonRobustCGAlgorithms sealed abstract
				{
					/// <summary>
					/// 
					/// </summary>
					/// <param name="p"></param>
					/// <param name="ring"></param>
					/// <returns></returns>
				public:
					static bool IsPointInRing(Coordinate ^p, array<Coordinate^> ^ring);

					/// <summary>
					/// Computes whether a ring defined by an array of <c>Coordinate</c> is
					/// oriented counter-clockwise.
					/// This will handle coordinate lists which contain repeated points.
					/// </summary>
					/// <param name="ring">an array of coordinates forming a ring.</param>
					/// <returns>
					/// <c>true</c> if the ring is oriented counter-clockwise.
					/// throws <c>ArgumentException</c> if the ring is degenerate (does not contain 3 different points)
					/// </returns>
					static bool IsCCW(array<Coordinate^> ^ring);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					/// <param name="q"></param>
					/// <returns></returns>
					static int ComputeOrientation(Coordinate ^p1, Coordinate ^p2, Coordinate ^q);
				};
			}
		}
	}
}
