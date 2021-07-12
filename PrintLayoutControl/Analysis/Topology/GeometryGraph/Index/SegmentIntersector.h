#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace GeometriesGraph { ref class Edge; } }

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


using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{
			/// <summary>
			/// 
			/// </summary>
			public ref class SegmentIntersector
			{
				/// <summary>
				/// 
				/// </summary>
				/// <param name="i1"></param>
				/// <param name="i2"></param>
				/// <returns></returns>
			public:
				static bool IsAdjacentSegments(int i1, int i2);

				/*
				 * These variables keep track of what types of intersections were
				 * found during ALL edges that have been intersected.
				 */
			private:
				bool hasIntersection = false;
				bool hasProper = false;
				bool hasProperInterior = false;

				// the proper intersection point found
				Coordinate ^properIntersectionPoint = nullptr;

				LineIntersector ^li;
				bool includeProper = false;
				bool recordIsolated = false;
				int numIntersections = 0;

				/// <summary>
				/// Testing only.
				/// </summary>
			public:
				int numTests = 0;

			private:
				array<ICollection^> ^bdyNodes;

				/// <summary>
				/// 
				/// </summary>
				/// <param name="li"></param>
				/// <param name="includeProper"></param>
				/// <param name="recordIsolated"></param>
			public:
				SegmentIntersector(LineIntersector ^li, bool includeProper, bool recordIsolated);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="bdyNodes0"></param>
				/// <param name="bdyNodes1"></param>
				virtual void SetBoundaryNodes(ICollection ^bdyNodes0, ICollection ^bdyNodes1);

				/// <returns> 
				/// The proper intersection point, or <c>null</c> if none was found.
				/// </returns>
				property Coordinate ^ProperIntersectionPoint
				{
					virtual Coordinate ^get();
				}

				/// <summary>
				/// 
				/// </summary>
				property bool HasIntersection
				{
					virtual bool get();
				}

				/// <summary>
				/// A proper intersection is an intersection which is interior to at least two
				/// line segments.  Note that a proper intersection is not necessarily
				/// in the interior of the entire Geometry, since another edge may have
				/// an endpoint equal to the intersection, which according to SFS semantics
				/// can result in the point being on the Boundary of the Geometry.
				/// </summary>
				property bool HasProperIntersection
				{
					virtual bool get();
				}

				/// <summary> 
				/// A proper interior intersection is a proper intersection which is not
				/// contained in the set of boundary nodes set for this SegmentIntersector.
				/// </summary>
				property bool HasProperInteriorIntersection
				{
					virtual bool get();
				}

				/// <summary>
				/// A trivial intersection is an apparent self-intersection which in fact
				/// is simply the point shared by adjacent line segments.
				/// Note that closed edges require a special check for the point shared by the beginning
				/// and end segments.
				/// </summary>
				/// <param name="e0"></param>
				/// <param name="segIndex0"></param>
				/// <param name="e1"></param>
				/// <param name="segIndex1"></param>
			private:
				bool IsTrivialIntersection(Edge ^e0, int segIndex0, Edge ^e1, int segIndex1);

				/// <summary> 
				/// This method is called by clients of the EdgeIntersector class to test for and add
				/// intersections for two segments of the edges being intersected.
				/// Note that clients (such as MonotoneChainEdges) may choose not to intersect
				/// certain pairs of segments for efficiency reasons.
				/// </summary>
				/// <param name="e0"></param>
				/// <param name="segIndex0"></param>
				/// <param name="e1"></param>
				/// <param name="segIndex1"></param>
			public:
				virtual void AddIntersections(Edge ^e0, int segIndex0, Edge ^e1, int segIndex1);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="li"></param>
				/// <param name="bdyNodes"></param>
				/// <returns></returns>
			private:
				bool IsBoundaryPoint(LineIntersector ^li, array<ICollection^> ^bdyNodes);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="li"></param>
				/// <param name="bdyNodes"></param>
				/// <returns></returns>
				bool IsBoundaryPoint(LineIntersector ^li, ICollection ^bdyNodes);
			};
		}
	}
}
