#pragma once

using namespace System;

#include "EdgeSetIntersector.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace GeometriesGraph { namespace Index { ref class SegmentIntersector; } } }
namespace MapWindow { namespace GeometriesGraph { ref class Edge; } }
namespace MapWindow { namespace GeometriesGraph { namespace Index { ref class SweepLineEvent; } } }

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
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;


namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{
			/// <summary>
			/// Finds all intersections in one or two sets of edges,
			/// using a simple x-axis sweepline algorithm.
			/// While still O(n^2) in the worst case, this algorithm
			/// drastically improves the average-case time.
			/// </summary>
			public ref class SimpleSweepLineIntersector : EdgeSetIntersector
			{
			private:
				initonly ArrayList ^_events = gcnew ArrayList();

				// statistics information
				int _nOverlaps = 0;


				/// <summary>
				/// 
				/// </summary>
				/// <param name="edges"></param>
				/// <param name="si"></param>
				/// <param name="testAllSegments"></param>
			public:
				virtual void ComputeIntersections(IList ^edges, SegmentIntersector ^si, bool testAllSegments) override;

				/// <summary>
				/// 
				/// </summary>
				/// <param name="edges0"></param>
				/// <param name="edges1"></param>
				/// <param name="si"></param>
				virtual void ComputeIntersections(IList ^edges0, IList ^edges1, SegmentIntersector ^si) override;

				/// <summary>
				/// 
				/// </summary>
				/// <param name="edges"></param>
			private:
				void Add(IEnumerable ^edges);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="edges"></param>
				/// <param name="edgeSet"></param>
				void Add(IEnumerable ^edges, Object ^edgeSet);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="edge"></param>
				/// <param name="edgeSet"></param>
				void Add(Edge ^edge, Object ^edgeSet);

				/// <summary> 
				/// Because Delete Events have a link to their corresponding Insert event,
				/// it is possible to compute exactly the range of events which must be
				/// compared to a given Insert event object.
				/// </summary>
				void PrepareEvents();

				/// <summary>
				/// 
				/// </summary>
				/// <param name="si"></param>
				void ComputeIntersections(SegmentIntersector ^si);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="start"></param>
				/// <param name="end"></param>
				/// <param name="ev0"></param>
				/// <param name="si"></param>
				void ProcessOverlaps(int start, int end, SweepLineEvent ^ev0, SegmentIntersector ^si);
			};
		}
	}
}
