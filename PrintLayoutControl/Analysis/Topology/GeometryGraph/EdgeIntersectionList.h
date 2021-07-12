#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace GeometriesGraph { ref class Edge; } }
namespace MapWindow { namespace GeometriesGraph { ref class EdgeIntersection; } }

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
using namespace System::IO;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		/// <summary>
		/// A list of edge intersections along an Edge.
		/// </summary>
		public ref class EdgeIntersectionList
		{
			// a list of EdgeIntersections      
		private:
			initonly IDictionary ^_nodeMap = gcnew SortedList();
			initonly Edge ^_edge; // the parent edge

			/// <summary>
			/// 
			/// </summary>
			/// <param name="edge"></param>
		public:
			EdgeIntersectionList(Edge ^edge);

			/// <summary>
			/// 
			/// </summary>
			property int Count
			{
				int get();
			}

			/// <summary> 
			/// Adds an intersection into the list, if it isn't already there.
			/// The input segmentIndex and dist are expected to be normalized.
			/// </summary>
			/// <param name="intPt"></param>
			/// <param name="segmentIndex"></param>
			/// <param name="dist"></param>
			/// <returns>The EdgeIntersection found or added.</returns>
			virtual void Add(Coordinate ^intPt, int segmentIndex, double dist);

			/// <summary> 
			/// Returns an iterator of EdgeIntersections.
			/// </summary>
			virtual IEnumerator ^GetEnumerator();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="pt"></param>
			/// <returns></returns>
			virtual bool IsIntersection(Coordinate ^pt);

			/// <summary>
			/// Adds entries for the first and last points of the edge to the list.
			/// </summary>
			virtual void AddEndpoints();

			/// <summary> 
			/// Creates new edges for all the edges that the intersections in this
			/// list split the parent edge into.
			/// Adds the edges to the input list (this is so a single list
			/// can be used to accumulate all split edges for a Geometry).
			/// </summary>
			/// <param name="edgeList"></param>
			virtual void AddSplitEdges(IList ^edgeList);

			/// <summary>
			/// Create a new "split edge" with the section of points between
			/// (and including) the two intersections.
			/// The label for the new edge is the same as the label for the parent edge.
			/// </summary>
			/// <param name="ei0"></param>
			/// <param name="ei1"></param>
			virtual Edge ^CreateSplitEdge(EdgeIntersection ^ei0, EdgeIntersection ^ei1);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
			virtual void Write(StreamWriter ^outstream);
		};
	}
}
