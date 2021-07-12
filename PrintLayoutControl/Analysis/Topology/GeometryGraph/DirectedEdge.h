#pragma once

#include "EdgeEnd.h"
#include "Position.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class EdgeRing; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class Edge; } }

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
using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace System::IO;


using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{
		/// <summary>
		/// 
		/// </summary>
		public ref class DirectedEdge : EdgeEnd
		{

			#pragma region Private Variables

		private:
			bool _isForward = false;
			bool _isInResult = false;
			bool _isVisited = false;

			DirectedEdge ^_sym; // the symmetric edge
			DirectedEdge ^_next; // the next edge in the edge ring for the polygon containing this edge
			DirectedEdge ^_nextMin; // the next edge in the MinimalEdgeRing that contains this edge
			TopoGraphicxGIS::GeometriesGraph::EdgeRing ^_edgeRing; // the EdgeRing that this edge is part of
			TopoGraphicxGIS::GeometriesGraph::EdgeRing ^_minEdgeRing; // the MinimalEdgeRing that this edge is part of

			/// <summary> 
			/// The depth of each side (position) of this edge.
			/// The 0 element of the array is never used.
			/// </summary>
			array<int> ^_depth = {0, -999, -999};

			#pragma endregion

			#pragma region Constructors
			/// <summary>
			/// Creates a new instance of a directed edge
			/// </summary>
			/// <param name="inEdge">The edge to use in order to create a directed edge</param>
			/// <param name="inIsForward">A boolean that forces whether or not this edge is counted as forward</param>
		public:
			DirectedEdge(TopoGraphicxGIS::GeometriesGraph::Edge ^inEdge, bool inIsForward);


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Compute the label in the appropriate orientation for this DirEdge.
			/// </summary>
		private:
			void ComputeDirectedLabel();

			/// <summary>
			/// Retrieves an integer that describes the depth
			/// </summary>
			/// <param name="position">A Positions enumeration</param>
			/// <returns>An integer showing the depth</returns>
		public:
			virtual int GetDepth(Positions position);

			/// <summary> 
			/// Set both edge depths.  One depth for a given side is provided.  The other is
			/// computed depending on the Location transition and the depthDelta of the edge.
			/// </summary>
			/// <param name="depth"></param>
			/// <param name="position"></param>
			[Obsolete("Use SetEdgeDepths instead")]
			virtual void OLDSetEdgeDepths(Positions position, int depth);

			/// <summary>
			/// Sets the depth value for this edge based on the specified position
			/// </summary>
			/// <param name="position">A Position</param>
			/// <param name="depthVal">The integer depth to specify</param>
			/// <exception cref="TopologyException">Assigned depths do not match</exception>
			virtual void SetDepth(Positions position, int depthVal);


			/// <summary> 
			/// Set both edge depths.  
			/// One depth for a given side is provided.  
			/// The other is computed depending on the Location 
			/// transition and the depthDelta of the edge.
			/// </summary>
			/// <param name="depth"></param>
			/// <param name="position"></param>
			virtual void SetEdgeDepths(Positions position, int depth);



			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
			virtual void Write(StreamWriter ^outstream) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
			virtual void WriteEdge(StreamWriter ^outstream);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Obtains the chaing in depth
			/// </summary>
			property int DepthDelta
			{
				virtual int get();
			}

			/// <summary>
			/// Gets or sets the EdgeRing
			/// </summary>
			property TopoGraphicxGIS::GeometriesGraph::EdgeRing ^EdgeRing
			{
				virtual TopoGraphicxGIS::GeometriesGraph::EdgeRing ^get();
				virtual void set(TopoGraphicxGIS::GeometriesGraph::EdgeRing ^value);
			}

			/// <summary>
			/// Gets a boolean indicating whether this edge is directed forward
			/// </summary>
			property bool IsForward
			{
				virtual bool get();
			protected:
				virtual void set(bool value);
			}

			/// <summary>
			/// Gets a boolean that is true if this edge is in the result
			/// </summary>
			property bool IsInResult
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary> 
			/// This is an interior Area edge if
			/// its label is an Area label for both Geometries
			/// and for each Geometry both sides are in the interior.
			/// </summary>
			/// <returns><c>true</c> if this is an interior Area edge.</returns>
			property bool IsInteriorAreaEdge
			{
				virtual bool get();
			}

			/// <summary>
			/// This edge is a line edge if
			/// at least one of the labels is a line label
			/// any labels which are not line labels have all Locations = Exterior.
			/// </summary>
			property bool IsLineEdge
			{
				virtual bool get();
			}

			/// <summary>
			/// Gets or sets a boolean that is true if this edge has been visited
			/// </summary>
			property bool IsVisited
			{
				virtual bool get();
				virtual void set(bool value);
			}


			/// <summary>
			/// Gets or sets the minimum Edge Ring
			/// </summary>
			property TopoGraphicxGIS::GeometriesGraph::EdgeRing ^MinEdgeRing
			{
				virtual TopoGraphicxGIS::GeometriesGraph::EdgeRing ^get();
				virtual void set(TopoGraphicxGIS::GeometriesGraph::EdgeRing ^value);

			}

			/// <summary>
			/// Gets or sets the next directed edge relative to this directed edge
			/// </summary>
			property DirectedEdge ^Next
			{
				virtual DirectedEdge ^get();
				virtual void set(DirectedEdge ^value);
			}

			/// <summary>
			/// Gets or sets a directed edge for Next Min
			/// </summary>
			property DirectedEdge ^NextMin
			{
				virtual DirectedEdge ^get();
				virtual void set(DirectedEdge ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			property DirectedEdge ^Sym
			{
				virtual DirectedEdge ^get();
				virtual void set(DirectedEdge ^value);

			}


			/// <summary>
			/// VisitedEdge get property returns <c>true</c> if bot Visited 
			/// and Sym.Visited are <c>true</c>.
			/// VisitedEdge set property marks both DirectedEdges attached to a given Edge.
			/// This is used for edges corresponding to lines, which will only
			/// appear oriented in a single direction in the result.
			/// </summary>
			property bool VisitedEdge
			{
				virtual bool get();
				virtual void set(bool value);
			}

			#pragma endregion












			#pragma region Static

			/// <summary>
			/// Computes the factor for the change in depth when moving from one location to another.
			/// E.g. if crossing from the Interior to the Exterior the depth decreases, so the factor is -1.
			/// </summary>
			static int DepthFactor(Locations ^currLocation, Locations ^nextLocation);

			#pragma endregion
		};
	}
}
