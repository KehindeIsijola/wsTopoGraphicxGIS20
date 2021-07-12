#pragma once

#include "ISegmentIntersector.h"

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
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Index::Chain;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				/// <summary>
				/// Computes the intersections between two line segments in <see cref="SegmentString" />s
				/// and adds them to each string.
				/// The <see cref="ISegmentIntersector" /> is passed to a <see cref="INoder" />.
				/// The <see cref="SegmentString.AddIntersections" /> method is called whenever the <see cref="INoder" />
				/// detects that two <see cref="SegmentString" />s might intersect.
				/// This class is an example of the Strategy pattern.
				/// </summary>
				public ref class IntersectionAdder : ISegmentIntersector
				{

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i1"></param>
					/// <param name="i2"></param>
					/// <returns></returns>
				private:
					static bool IsAdjacentSegments(int i1, int i2);

					/**
					 * These variables keep track of what types of intersections were
					 * found during ALL edges that have been intersected.
					 */
					bool _hasIntersection = false;
					bool _hasProper = false;
					bool _hasProperInterior = false;
					bool _hasInterior = false;
					initonly LineIntersector ^_li;
					int _numIntersections = 0;
					int _numProperIntersections = 0;
					int _numTests = 0;


					/// <summary>
					/// 
					/// </summary>
				public:
					int NumInteriorIntersections = 0;




					/// <summary>
					/// Initializes a new instance of the <see cref="IntersectionAdder"/> class.
					/// </summary>
					/// <param name="li"></param>
					IntersectionAdder(LineIntersector ^li);

					/// <summary>
					/// 
					/// </summary>
					property LineIntersector ^LineIntersector
					{
						LineIntersector ^get();
					}


					/// <summary>
					/// 
					/// </summary>
					property bool HasIntersection
					{
						bool get();
					}

					/// <summary>
					/// A proper intersection is an intersection which is interior to at least two
					/// line segments.  Notice that a proper intersection is not necessarily
					/// in the interior of the entire <see cref="Geometry" />, since another edge may have
					/// an endpoint equal to the intersection, which according to SFS semantics
					/// can result in the point being on the Boundary of the <see cref="Geometry" />.
					/// </summary>
					property bool HasProperIntersection
					{
						bool get();
					}

					/// <summary>
					/// A proper interior intersection is a proper intersection which is not
					/// contained in the set of boundary nodes set for this <see cref="ISegmentIntersector" />.
					/// </summary>
					property bool HasProperInteriorIntersection
					{
						bool get();
					}

					/// <summary>
					/// An interior intersection is an intersection which is
					/// in the interior of some segment.
					/// </summary>
					property bool HasInteriorIntersection
					{
						bool get();
					}

					/// <summary>
					/// A trivial intersection is an apparent self-intersection which in fact
					/// is simply the point shared by adjacent line segments.
					/// Notice that closed edges require a special check for the point shared by the beginning and end segments.
					/// </summary>
					/// <param name="e0"></param>
					/// <param name="segIndex0"></param>
					/// <param name="e1"></param>
					/// <param name="segIndex1"></param>
					/// <returns></returns>
				private:
					bool IsTrivialIntersection(SegmentString ^e0, int segIndex0, SegmentString ^e1, int segIndex1);

					/// <summary>
					/// This method is called by clients
					/// of the <see cref="ISegmentIntersector" /> class to process
					/// intersections for two segments of the <see cref="SegmentString" /> being intersected.
					/// Notice that some clients (such as <see cref="MonotoneChain" />s) may optimize away
					/// this call for segment pairs which they have determined do not intersect
					/// (e.g. by an disjoint envelope test).
					/// </summary>
					/// <param name="e0"></param>
					/// <param name="segIndex0"></param>
					/// <param name="e1"></param>
					/// <param name="segIndex1"></param>
				public:
					virtual void ProcessIntersections(SegmentString ^e0, int segIndex0, SegmentString ^e1, int segIndex1) sealed;

				};
			}
		}
	}
}
