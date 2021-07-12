#pragma once
#include "NodeMap.h"
#include "NodeFactory.h"
#include "EdgeEnd.h"
#include "Edge.h"
#include "DirectedEdge.h"
#include "Node.h"
#include "DirectedEdgeStar.h"
#include "QuadrantOp.h"
#include "Label.h"

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class NodeMap; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class NodeFactory; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class EdgeEnd; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class Node; } }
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

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::IO;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{
		/// <summary> 
		/// The computation of the <c>IntersectionMatrix</c> relies on the use of a structure
		/// called a "topology graph". The topology graph contains nodes and edges
		/// corresponding to the nodes and line segments of a <c>Geometry</c>. Each
		/// node and edge in the graph is labeled with its topological location relative to
		/// the source point.
		/// Notice that there is no requirement that points of self-intersection be a vertex.
		/// Thus to obtain a correct topology graph, <c>Geometry</c>s must be
		/// self-noded before constructing their graphs.
		/// Two fundamental operations are supported by topology graphs:
		/// Computing the intersections between all the edges and nodes of a single graph
		/// Computing the intersections between the edges and nodes of two different graphs
		/// </summary>
		public ref class PlanarGraph
		{

			#pragma region Private Variables


		private:
			IList ^_edges = gcnew ArrayList();
			NodeMap ^_nodes;
			initonly IList ^_edgeEndList = gcnew ArrayList();


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of a Planar Graph
			/// </summary>
			/// <param name="nodeFact">A node Factory</param>
		public:
			PlanarGraph(NodeFactory ^nodeFact);

			/// <summary>
			/// Creates a new instance of a Planar Graph using a default NodeFactory
			/// </summary>
			PlanarGraph();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Adds a new EdgeEnd to the planar graph
			/// </summary>
			/// <param name="e">The EdgeEnd to add</param>
			virtual void Add(EdgeEnd ^e);

			/// <summary> 
			/// Add a set of edges to the graph.  For each edge two DirectedEdges
			/// will be created.  DirectedEdges are NOT linked by this method.
			/// </summary>
			/// <param name="edgesToAdd"></param>
			virtual void AddEdges(IList ^edgesToAdd);

			/// <summary>
			/// Adds the specified node to the geometry graph's NodeMap
			/// </summary>
			/// <param name="node">The node to add</param>
			/// <returns>The node after the addition</returns>
			virtual Node ^AddNode(Node ^node);

			/// <summary>
			/// Adds a new ICoordinate as though it were a Node to the node map
			/// </summary>
			/// <param name="coord">An ICoordinate to add</param>
			/// <returns>The newly added node</returns>
			virtual Node ^AddNode(Coordinate ^coord);

			/// <returns> 
			/// The node if found; null otherwise
			/// </returns>
			/// <param name="coord"></param>
			virtual Node ^Find(Coordinate ^coord);

			/// <summary> 
			/// Returns the EdgeEnd which has edge e as its base edge
			/// (MD 18 Feb 2002 - this should return a pair of edges).
			/// </summary>
			/// <param name="e"></param>
			/// <returns> The edge, if found <c>null</c> if the edge was not found.</returns>
			virtual EdgeEnd ^FindEdgeEnd(Edge ^e);

			/// <summary>
			/// Returns the edge whose first two coordinates are p0 and p1.
			/// </summary>
			/// <param name="p0"></param>
			/// <param name="p1"></param>
			/// <returns> The edge, if found <c>null</c> if the edge was not found.</returns>
			virtual Edge ^FindEdge(Coordinate ^p0, Coordinate ^p1);

			/// <summary>
			/// Returns the edge which starts at p0 and whose first segment is
			/// parallel to p1.
			/// </summary>
			/// <param name="p0"></param>
			///<param name="p1"></param>
			/// <returns> The edge, if found <c>null</c> if the edge was not found.</returns>
			virtual Edge ^FindEdgeInSameDirection(Coordinate ^p0, Coordinate ^p1);




			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual IEnumerator ^GetNodeEnumerator();

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual IEnumerator ^GetEdgeEnumerator();

			/// <summary>
			/// Adds a new EdgeEnd to the planar graph
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void InsertEdge(Edge ^e);

			/// <summary> 
			/// Link the DirectedEdges at the nodes of the graph.
			/// This allows clients to link only a subset of nodes in the graph, for
			/// efficiency (because they know that only a subset is of interest).
			/// </summary>
		public:
			virtual void LinkResultDirectedEdges();

			/// <summary> 
			/// Link the DirectedEdges at the nodes of the graph.
			/// This allows clients to link only a subset of nodes in the graph, for
			/// efficiency (because they know that only a subset is of interest).
			/// </summary>
			virtual void LinkAllDirectedEdges();

			/// <summary>
			/// The coordinate pairs match if they define line segments lying in the same direction.
			/// E.g. the segments are parallel and in the same quadrant
			/// (as opposed to parallel and opposite!).
			/// </summary>
			/// <param name="p0"></param>
			/// <param name="p1"></param>
			/// <param name="ep0"></param>
			/// <param name="ep1"></param>
		private:
			bool MatchInSameDirection(Coordinate ^p0, Coordinate ^p1, Coordinate ^ep0, Coordinate ^ep1);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
		public:
			virtual void WriteEdges(StreamWriter ^outstream);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets a list of edge ends
			/// </summary>
			property IList ^EdgeEnds
			{
				virtual IList ^get();
			}

			/// <summary>
			/// Gets or sets the list of edges.
			/// </summary>
			property IList ^Edges
			{
				IList ^get();
				void set(IList ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="coord"></param>
			/// <returns></returns>
			virtual bool IsBoundaryNode(int geomIndex, Coordinate ^coord);

			/// <summary>
			/// Gets or sets the NodeMap for this graph
			/// </summary>
			property NodeMap ^Nodes
			{
				virtual NodeMap ^get();
				virtual void set(NodeMap ^value);
			}

			/// <summary>
			/// Gets a list of the actual values contained in the nodes
			/// </summary>
			property IList ^NodeValues
			{
				virtual IList ^get();
			}

			#pragma endregion














			#pragma region Static


			/// <summary> 
			/// For nodes in the Collection, link the DirectedEdges at the node that are in the result.
			/// This allows clients to link only a subset of nodes in the graph, for
			/// efficiency (because they know that only a subset is of interest).
			/// </summary>
			/// <param name="nodes"></param>
			static void LinkResultDirectedEdges(IList ^nodes);

			#pragma endregion
		};
	}
}
