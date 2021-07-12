#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { ref class SegmentString; } } } }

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
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Algorithm;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{
				/// <summary>
				/// Validates that a collection of <see cref="SegmentString" />s is correctly noded.
				/// Throws an appropriate exception if an noding error is found.
				/// </summary>
				public ref class NodingValidator
				{
				private:
					initonly LineIntersector ^_li = gcnew RobustLineIntersector();

					initonly IList ^_segStrings;

					/// <summary>
					/// Initializes a new instance of the <see cref="NodingValidator"/> class.
					/// </summary>
					/// <param name="segStrings">The seg strings.</param>
				public:
					NodingValidator(IList ^segStrings);

					/// <summary>
					/// 
					/// </summary>
					void CheckValid();

					/// <summary>
					/// Checks if a segment string contains a segment pattern a-b-a (which implies a self-intersection).
					/// </summary>   
				private:
					void CheckCollapses();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="ss"></param>
					static void CheckCollapses(SegmentString ^ss);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p0"></param>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					static void CheckCollapse(Coordinate ^p0, Coordinate ^p1, Coordinate ^p2);

					/// <summary>
					/// Checks all pairs of segments for intersections at an interior point of a segment.
					/// </summary>
					void CheckInteriorIntersections();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="ss0"></param>
					/// <param name="ss1"></param>
					void CheckInteriorIntersections(SegmentString ^ss0, SegmentString ^ss1);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="e0"></param>
					/// <param name="segIndex0"></param>
					/// <param name="e1"></param>
					/// <param name="segIndex1"></param>
					void CheckInteriorIntersections(SegmentString ^e0, int segIndex0, SegmentString ^e1, int segIndex1);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="li"></param>
					/// <param name="p0"></param>
					/// <param name="p1"></param>
					/// <returns><c>true</c> if there is an intersection point which is not an endpoint of the segment p0-p1.</returns>
					static bool HasInteriorIntersection(LineIntersector ^li, Coordinate ^p0, Coordinate ^p1);

					/// <summary>
					/// Checks for intersections between an endpoint of a segment string
					/// and an interior vertex of another segment string
					/// </summary>
					void CheckEndPtVertexIntersections();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="testPt"></param>
					/// <param name="segStrings"></param>
					static void CheckEndPtVertexIntersections(Coordinate ^testPt, IList ^segStrings);

				};
			}
		}
	}
}
