#pragma once

using namespace System;

#include "EdgeEndStar.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class Label; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class EdgeEnd; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class EdgeRing; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class DirectedEdge; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class GeometryGraph; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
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
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System::Collections;
using namespace System::IO;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{
		/// <summary> 
		/// A DirectedEdgeStar is an ordered list of outgoing DirectedEdges around a node.
		/// It supports labelling the edges as well as linking the edges to form both
		/// MaximalEdgeRings and MinimalEdgeRings.
		/// </summary>
		public ref class DirectedEdgeStar : EdgeEndStar
		{
			/// <summary> 
			/// A list of all outgoing edges in the result, in CCW order.
			/// </summary>
		private:
			IList ^_resultAreaEdgeList;

			TopoGraphicxGIS::GeometriesGraph::Label ^_label;

			/// <summary> 
			/// Insert a directed edge in the list.
			/// </summary>
			/// <param name="ee"></param>
		public:
			virtual void Insert(EdgeEnd ^ee) override;

			/// <summary>
			/// 
			/// </summary>
			property TopoGraphicxGIS::GeometriesGraph::Label ^Label
			{
				virtual TopoGraphicxGIS::GeometriesGraph::Label ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual int GetOutgoingDegree();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="er"></param>
			/// <returns></returns>
			virtual int GetOutgoingDegree(EdgeRing ^er);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual DirectedEdge ^GetRightmostEdge();

			/// <summary> 
			/// Compute the labelling for all dirEdges in this star, as well
			/// as the overall labelling.
			/// </summary>
			/// <param name="geom"></param>
			virtual void ComputeLabelling(array<GeometryGraph^> ^geom) override;

			/// <summary> 
			/// For each dirEdge in the star, merge the label .
			/// </summary>
			virtual void MergeSymLabels();

			/// <summary> 
			/// Update incomplete dirEdge labels from the labelling for the node.
			/// </summary>
			/// <param name="nodeLabel"></param>
			virtual void UpdateLabelling(TopoGraphicxGIS::GeometriesGraph::Label ^nodeLabel);


		private:
			void GetResultAreaEdges();

			static constexpr int ScanningForIncoming = 1;
			static constexpr int LinkingToOutgoing = 2;

			/// <summary> 
			/// Traverse the star of DirectedEdges, linking the included edges together.
			/// To link two dirEdges, the next pointer for an incoming dirEdge
			/// is set to the next outgoing edge.
			/// DirEdges are only linked if:
			/// they belong to an area (i.e. they have sides)
			/// they are marked as being in the result
			/// Edges are linked in CCW order (the order they are stored).
			/// This means that rings have their face on the Right
			/// (in other words, the topological location of the face is given by the RHS label of the DirectedEdge).
			/// PRECONDITION: No pair of dirEdges are both marked as being in the result.
			/// </summary>
		public:
			virtual void LinkResultDirectedEdges();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="er"></param>
			virtual void LinkMinimalDirectedEdges(EdgeRing ^er);

			/// <summary>
			/// 
			/// </summary>
			virtual void LinkAllDirectedEdges();

			/// <summary> 
			/// Traverse the star of edges, maintaing the current location in the result
			/// area at this node (if any).
			/// If any L edges are found in the interior of the result, mark them as covered.
			/// </summary>
			virtual void FindCoveredLineEdges();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="de"></param>
			virtual void ComputeDepths(DirectedEdge ^de);

			/// <summary> 
			/// Compute the DirectedEdge depths for a subsequence of the edge array.
			/// </summary>
			/// <returns>The last depth assigned (from the R side of the last edge visited).</returns>
		private:
			int ComputeDepths(int startIndex, int endIndex, int startDepth);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
		public:
			virtual void Write(StreamWriter ^outstream) override;
		};
	}
}
