#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class NodeMap; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class Node; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class Edge; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class DirectedEdge; } } } }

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

using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{
				/// <summary>
				/// Represents a directed graph which is embeddable in a planar surface.
				/// This class and the other classes in this package serve as a framework for
				/// building planar graphs for specific algorithms. This class must be
				/// subclassed to expose appropriate methods to construct the graph. This allows
				/// controlling the types of graph components ({DirectedEdge}s,
				/// <c>Edge</c>s and <c>Node</c>s) which can be added to the graph. An
				/// application which uses the graph framework will almost always provide
				/// subclasses for one or more graph components, which hold application-specific
				/// data and graph algorithms.
				/// </summary>
				public ref class PlanarGraph abstract
				{

					#pragma region Private Variables

				private:
					IList ^_edges = gcnew ArrayList();
					IList ^_dirEdges = gcnew ArrayList();
					NodeMap ^_nodeMap = gcnew NodeMap();

					#pragma endregion

					/// <summary>
					/// Constructs a PlanarGraph without any Edges, DirectedEdges, or Nodes.
					/// </summary>
				public:
					PlanarGraph();

					/// <summary>
					/// Returns the Node at the given location, or null if no Node was there.
					/// </summary>
					/// <param name="pt"></param>
					/// <returns></returns>
					virtual Node ^FindNode(Coordinate ^pt);

					/// <summary>
					/// Adds a node to the map, replacing any that is already at that location.
					/// Only subclasses can add Nodes, to ensure Nodes are of the right type.
					/// </summary>
					/// <param name="node"></param>
					/// <returns>The added node.</returns>
				protected:
					virtual void Add(Node ^node);

					/// <summary>
					/// Adds the Edge and its DirectedEdges with this PlanarGraph.
					/// Assumes that the Edge has already been created with its associated DirectEdges.
					/// Only subclasses can add Edges, to ensure the edges added are of the right class.
					/// </summary>
					/// <param name="edge"></param>
					virtual void Add(Edge ^edge);

					/// <summary>
					/// Adds the Edge to this PlanarGraph; only subclasses can add DirectedEdges,
					/// to ensure the edges added are of the right class.
					/// </summary>
					/// <param name="dirEdge"></param>
					virtual void Add(DirectedEdge ^dirEdge);

					/// <summary>
					/// Returns an IEnumerator over the Nodes in this PlanarGraph.
					/// </summary>
					/// <returns></returns>
				public:
					virtual IEnumerator ^GetNodeEnumerator();

					/// <summary>
					/// Gets or sets the IList of directed edges
					/// </summary>
					property IList ^DirectedEdges
					{
						virtual IList ^get();
					protected:
						virtual void set(IList ^value);
					}

					/// <summary>
					/// Returns the Nodes in this PlanarGraph.
					/// </summary>
					property ICollection ^Nodes
					{
						virtual ICollection ^get();
					}

					/// <summary> 
					/// Returns an Iterator over the DirectedEdges in this PlanarGraph, in the order in which they
					/// were added.
					/// </summary>
					/// <returns></returns>
					virtual IEnumerator ^GetDirEdgeEnumerator();

					/// <summary>
					/// Returns an Iterator over the Edges in this PlanarGraph, in the order in which they
					/// were added.
					/// </summary>
					/// <returns></returns>
					virtual IEnumerator ^GetEdgeEnumerator();

					/// <summary>
					/// Returns the Edges that have been added to this PlanarGraph.
					/// </summary>
					property IList ^Edges
					{
						virtual IList ^get();
					}

					/// <summary>
					/// Removes an Edge and its associated DirectedEdges from their from-Nodes and
					/// from this PlanarGraph. Note: This method does not remove the Nodes associated
					/// with the Edge, even if the removal of the Edge reduces the degree of a
					/// Node to zero.
					/// </summary>
					/// <param name="edge"></param>
					virtual void Remove(Edge ^edge);

					/// <summary> 
					/// Removes DirectedEdge from its from-Node and from this PlanarGraph. Note:
					/// This method does not remove the Nodes associated with the DirectedEdge,
					/// even if the removal of the DirectedEdge reduces the degree of a Node to
					/// zero.
					/// </summary>
					/// <param name="de"></param>
					virtual void Remove(DirectedEdge ^de);

					/// <summary>
					/// Removes a node from the graph, along with any associated DirectedEdges and
					/// Edges.
					/// </summary>
					/// <param name="node"></param>
					virtual void Remove(Node ^node);

					/// <summary>
					/// Returns all Nodes with the given number of Edges around it.
					/// </summary>
					/// <param name="degree"></param>
					/// <returns></returns>
					virtual IList ^FindNodesOfDegree(int degree);
				};
			}
		}
	}
}
