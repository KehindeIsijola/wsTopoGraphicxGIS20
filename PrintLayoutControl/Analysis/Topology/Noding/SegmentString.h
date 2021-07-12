#pragma once

#include "Octant.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { ref class SegmentNodeList; } } } }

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
				/// Represents a list of contiguous line segments, and supports noding the segments.
				/// The line segments are represented by an array of <see cref="Coordinate" />s.
				/// Intended to optimize the noding of contiguous segments by
				/// reducing the number of allocated objects.
				/// <see cref="SegmentString" />s can carry a context object, which is useful
				/// for preserving topological or parentage information.
				/// All noded substrings are initialized with the same context object.
				/// </summary>
				public ref class SegmentString
				{

					#pragma region Private Variables

				private:
					initonly SegmentNodeList ^_nodeList;
					initonly IList<Coordinate^> ^_pts;
					Object ^_data;

					#pragma endregion



					#pragma region Static

					/// <summary>
					/// 
					/// </summary>
					/// <param name="segStrings"></param>
					/// <returns></returns>
				public:
					static IList ^GetNodedSubstrings(IList ^segStrings);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="segStrings"></param>
					/// <param name="resultEdgelist"></param>
					static void GetNodedSubstrings(IList ^segStrings, IList ^resultEdgelist);

					#pragma endregion



					/// <summary>
					/// Creates a new segment string from a list of vertices.
					/// </summary>
					/// <param name="pts">The vertices of the segment string.</param>
					/// <param name="data">The user-defined data of this segment string (may be null).</param>
					SegmentString(IList<Coordinate^> ^pts, Object ^data);

					/// <summary>
					/// Gets/Sets the user-defined data for this segment string.
					/// </summary>
					property Object ^Data
					{
						Object ^get();
						void set(Object ^value);
					}

					/// <summary>
					/// 
					/// </summary>
					property SegmentNodeList ^NodeList
					{
						SegmentNodeList ^get();
					}

					/// <summary>
					/// 
					/// </summary>
					/// <value></value>
					property int Count
					{
						int get();
					}

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					Coordinate ^GetCoordinate(int i);

					/// <summary>
					/// 
					/// </summary>
					property IList<Coordinate^> ^Coordinates
					{
						IList<Coordinate^> ^get();
					}

					/// <summary>
					/// 
					/// </summary>
					property bool IsClosed
					{
						bool get();
					}

					/// <summary>
					///  Gets the octant of the segment starting at vertex <c>index</c>.
					/// </summary>
					/// <param name="index">
					/// The index of the vertex starting the segment.  
					/// Must not be the last index in the vertex list
					/// </param>
					/// <returns>The octant of the segment at the vertex</returns>
					Octants GetSegmentOctant(int index);

					/// <summary>
					/// Adds EdgeIntersections for one or both
					/// intersections found for a segment of an edge to the edge intersection list.   
					/// </summary>
					/// <param name="li"></param>
					/// <param name="segmentIndex"></param>
					void AddIntersections(LineIntersector ^li, int segmentIndex);

					/// <summary>
					/// Add an <see cref="SegmentNode" /> for intersection intIndex.
					/// An intersection that falls exactly on a vertex
					/// of the <see cref="SegmentString" /> is normalized
					/// to use the higher of the two possible segmentIndexes.
					/// </summary>
					/// <param name="li"></param>
					/// <param name="segmentIndex"></param>
					/// <param name="intIndex"></param>
					void AddIntersection(LineIntersector ^li, int segmentIndex, int intIndex);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="intPt"></param>
					/// <param name="segmentIndex"></param>
					void AddIntersection(Coordinate ^intPt, int segmentIndex);

				};
			}
		}
	}
}
