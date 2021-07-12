#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Buffer { ref class RightmostEdgeFinder; } } } } }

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

using namespace Iesi::Collections;

using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Utilities;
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
					/// A connected subset of the graph of
					/// <c>DirectedEdges</c> and <c>Node</c>s.
					/// Its edges will generate either
					/// a single polygon in the complete buffer, with zero or more holes, or
					/// one or more connected holes.
					/// </summary>
					public ref class BufferSubgraph : IComparable
					{
					private:
						RightmostEdgeFinder ^finder;
						IList ^dirEdgeList = gcnew ArrayList();
						IList ^nodes = gcnew ArrayList();
						Coordinate ^rightMostCoord = nullptr;

						/// <summary>
						/// 
						/// </summary>
					public:
						BufferSubgraph();

						/// <summary>
						/// 
						/// </summary>
						property IList ^DirectedEdges
						{
							virtual IList ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						property IList ^Nodes
						{
							virtual IList ^get();
						}

						/// <summary>
						/// Gets the rightmost coordinate in the edges of the subgraph.
						/// </summary>
						property Coordinate ^RightMostCoordinate
						{
							virtual Coordinate ^get();
						}

						/// <summary>
						/// Creates the subgraph consisting of all edges reachable from this node.
						/// Finds the edges in the graph and the rightmost coordinate.
						/// </summary>
						/// <param name="node">A node to start the graph traversal from.</param>
						virtual void Create(Node ^node);

						/// <summary>
						/// Adds all nodes and edges reachable from this node to the subgraph.
						/// Uses an explicit stack to avoid a large depth of recursion.
						/// </summary>
						/// <param name="startNode">A node known to be in the subgraph.</param>
					private:
						void AddReachable(Node ^startNode);

						/// <summary>
						/// Adds the argument node and all its out edges to the subgraph
						/// </summary>
						/// <param name="node">The node to add.</param>
						/// <param name="nodeStack">The current set of nodes being traversed.</param>
						void Add(Node ^node, Stack ^nodeStack);

						/// <summary>
						/// 
						/// </summary>
						void ClearVisitedEdges();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="outsideDepth"></param>
					public:
						virtual void ComputeDepth(int outsideDepth);

						/// <summary>
						/// Compute depths for all dirEdges via breadth-first traversal of nodes in graph.
						/// </summary>
						/// <param name="startEdge">Edge to start processing with.</param>
						// <FIX> MD - use iteration & queue rather than recursion, for speed and robustness
					private:
						void ComputeDepths(DirectedEdge ^startEdge);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="n"></param>
						void ComputeNodeDepth(Node ^n);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="de"></param>
						void CopySymDepths(DirectedEdge ^de);

						/// <summary>
						/// Find all edges whose depths indicates that they are in the result area(s).
						/// Since we want polygon shells to be
						/// oriented CW, choose dirEdges with the interior of the result on the RHS.
						/// Mark them as being in the result.
						/// Interior Area edges are the result of dimensional collapses.
						/// They do not form part of the result area boundary.
						/// </summary>
					public:
						virtual void FindResultEdges();

						/// <summary>
						/// BufferSubgraphs are compared on the x-value of their rightmost Coordinate.
						/// This defines a partial ordering on the graphs such that:
						/// g1 >= g2 - Ring(g2) does not contain Ring(g1)
						/// where Polygon(g) is the buffer polygon that is built from g.
						/// This relationship is used to sort the BufferSubgraphs so that shells are guaranteed to
						/// be built before holes.
						/// </summary>
						virtual int CompareTo(Object ^o);
					};
				}
			}
		}
	}
}
