#pragma once

using namespace System;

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

using namespace System::Collections;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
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
				/// Finds proper and interior intersections in a set of <see cref="SegmentString" />s,
				/// and adds them as nodes.
				/// </summary>
				public ref class IntersectionFinderAdder : ISegmentIntersector
				{

				private:
					initonly LineIntersector ^_li;
					initonly IList ^_interiorIntersections;

					/// <summary>
					/// Creates an intersection finder which finds all proper intersections.
					/// </summary>
					/// <param name="li">The <see cref="LineIntersector" /> to use.</param>
				public:
					IntersectionFinderAdder(LineIntersector ^li);

					/// <summary>
					/// 
					/// </summary>
					property IList ^InteriorIntersections
					{
						IList ^get();
					}

					/// <summary>
					/// This method is called by clients
					/// of the <see cref="ISegmentIntersector" /> class to process
					/// intersections for two segments of the <see cref="SegmentString" />s being intersected.
					/// Notice that some clients (such as <see cref="MonotoneChain" />s) may optimize away
					/// this call for segment pairs which they have determined do not intersect
					/// (e.g. by an disjoint envelope test).
					/// </summary>
					/// <param name="e0"></param>
					/// <param name="segIndex0"></param>
					/// <param name="e1"></param>
					/// <param name="segIndex1"></param>
					virtual void ProcessIntersections(SegmentString ^e0, int segIndex0, SegmentString ^e1, int segIndex1) sealed;

				};
			}
		}
	}
}
