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
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Buffer
				{
					/// <summary>
					/// Locates a subgraph inside a set of subgraphs,
					/// in order to determine the outside depth of the subgraph.
					/// The input subgraphs are assumed to have had depths
					/// already calculated for their edges.
					/// </summary>
					public ref class SubgraphDepthLocater
					{
					private:
						initonly IList ^_subgraphs;
						initonly LineSegment ^_seg = gcnew LineSegment();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="subgraphs"></param>
					public:
						SubgraphDepthLocater(IList ^subgraphs);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="p"></param>
						/// <returns></returns>
						virtual int GetDepth(Coordinate ^p);

						/// <summary>
						/// Finds all non-horizontal segments intersecting the stabbing line.
						/// The stabbing line is the ray to the right of stabbingRayLeftPt.
						/// </summary>
						/// <param name="stabbingRayLeftPt">The left-hand origin of the stabbing line.</param>
						/// <returns>A List of {DepthSegments} intersecting the stabbing line.</returns>
					private:
						IList ^FindStabbedSegments(Coordinate ^stabbingRayLeftPt);

						/// <summary>
						/// Finds all non-horizontal segments intersecting the stabbing line
						/// in the list of dirEdges.
						/// The stabbing line is the ray to the right of stabbingRayLeftPt.
						/// </summary>
						/// <param name="stabbingRayLeftPt">The left-hand origin of the stabbing line.</param>
						/// <param name="dirEdges"></param>
						/// <param name="stabbedSegments">The current list of DepthSegments intersecting the stabbing line.</param>
						void FindStabbedSegments(Coordinate ^stabbingRayLeftPt, IEnumerable ^dirEdges, IList ^stabbedSegments);

						/// <summary>
						/// Finds all non-horizontal segments intersecting the stabbing line
						/// in the input dirEdge.
						/// The stabbing line is the ray to the right of stabbingRayLeftPt.
						/// </summary>
						/// <param name="stabbingRayLeftPt">The left-hand origin of the stabbing line.</param>
						/// <param name="dirEdge"></param>
						/// <param name="stabbedSegments">The current list of DepthSegments intersecting the stabbing line.</param>
						void FindStabbedSegments(Coordinate ^stabbingRayLeftPt, DirectedEdge ^dirEdge, IList ^stabbedSegments);

						/// <summary>
						/// A segment from a directed edge which has been assigned a depth value
						/// for its sides.
						/// </summary>
					private:
						ref class DepthSegment : IComparable
						{
						private:
							initonly LineSegment ^_upwardSeg;
							initonly int _leftDepth;

							/// <summary>
							/// 
							/// </summary>
						public:
							property int LeftDepth
							{
								int get();
							}

							/// <summary>
							/// 
							/// </summary>
							/// <param name="seg"></param>
							/// <param name="depth"></param>
							DepthSegment(ILineSegmentBase ^seg, int depth);

							/// <summary>
							/// Defines a comparision operation on DepthSegments
							/// which orders them left to right:
							/// DS1 smaller DS2   if   DS1.seg is left of DS2.seg.
							/// DS1 bigger  DS2   if   DS1.seg is right of DS2.seg.
							/// </summary>
							/// <param name="obj"></param>
							/// <returns></returns>
							virtual int CompareTo(Object ^obj) sealed;

							/// <summary>
							/// Compare two collinear segments for left-most ordering.
							/// If segs are vertical, use vertical ordering for comparison.
							/// If segs are equal, return 0.
							/// Segments are assumed to be directed so that the second coordinate is >= to the first
							/// (e.g. up and to the right).
							/// </summary>
							/// <param name="seg0">A segment to compare.</param>
							/// <param name="seg1">A segment to compare.</param>
							/// <returns></returns>
						private:
							static int CompareX(LineSegment ^seg0, ILineSegmentBase ^seg1);
						};
					};
				}
			}
		}
	}
}
