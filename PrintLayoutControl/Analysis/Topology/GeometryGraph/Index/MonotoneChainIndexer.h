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
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{
			/// <summary> 
			/// MonotoneChains are a way of partitioning the segments of an edge to
			/// allow for fast searching of intersections.
			/// They have the following properties:
			/// the segments within a monotone chain will never intersect each other, and
			/// the envelope of any contiguous subset of the segments in a monotone chain
			/// is simply the envelope of the endpoints of the subset.
			/// Property 1 means that there is no need to test pairs of segments from within
			/// the same monotone chain for intersection.
			/// Property 2 allows
			/// binary search to be used to find the intersection points of two monotone chains.
			/// For many types of real-world data, these properties eliminate a large number of
			/// segment comparisons, producing substantial speed gains.
			/// </summary>
			public ref class MonotoneChainIndexer
			{
				/// <summary>
				/// 
				/// </summary>
				/// <param name="list"></param>
				/// <returns></returns>
			public:
				static array<int> ^ToIntArray(IList ^list);


				/// <summary>
				/// 
				/// </summary>
				/// <param name="pts"></param>
				/// <returns></returns>
				virtual array<int> ^GetChainStartIndices(IList<Coordinate^> ^pts);

				/// <returns> 
				/// The index of the last point in the monotone chain.
				/// </returns>
			private:
				static int FindChainEnd(IList<Coordinate^> ^pts, int start);
			};
		}
	}
}
