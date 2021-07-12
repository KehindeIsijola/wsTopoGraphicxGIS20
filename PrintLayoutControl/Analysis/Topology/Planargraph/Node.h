#pragma once

#include "GraphComponent.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class DirectedEdgeStar; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class DirectedEdge; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class Edge; } } } }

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
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{
				/// <summary>
				/// A node in a <c>PlanarGraph</c> is a location where 0 or more <c>Edge</c>s
				/// meet. A node is connected to each of its incident Edges via an outgoing
				/// DirectedEdge. Some clients using a <c>PlanarGraph</c> may want to
				/// subclass <c>Node</c> to add their own application-specific
				/// data and methods.
				/// </summary>
				public ref class Node : GraphComponent
				{
					/// <summary>
					/// Returns all Edges that connect the two nodes (which are assumed to be different).
					/// </summary>
					/// <param name="node0"></param>
					/// <param name="node1"></param>
					/// <returns></returns>
				public:
					static IList ^getEdgesBetween(Node ^node0, Node ^node1);

					/// <summary>
					/// The location of this Node.
					/// </summary>
				protected:
					Coordinate ^pt;

					/// <summary>
					/// The collection of DirectedEdges that leave this Node.
					/// </summary>
					DirectedEdgeStar ^deStar;

					/// <summary>
					/// Constructs a Node with the given location.
					/// </summary>
					/// <param name="pt"></param>
				public:
					Node(Coordinate ^pt);

					/// <summary>
					/// Constructs a Node with the given location and collection of outgoing DirectedEdges.
					/// </summary>
					/// <param name="pt"></param>
					/// <param name="deStar"></param>
					Node(Coordinate ^pt, DirectedEdgeStar ^deStar);

					/// <summary>
					/// Returns the location of this Node.
					/// </summary>
					property Coordinate ^Coordinate
					{
						virtual Coordinate ^get();
					}

					/// <summary>
					/// Adds an outgoing DirectedEdge to this Node.
					/// </summary>
					/// <param name="de"></param>
					virtual void AddOutEdge(DirectedEdge ^de);

					/// <summary>
					/// Returns the collection of DirectedEdges that leave this Node.
					/// </summary>
					property DirectedEdgeStar ^OutEdges
					{
						virtual DirectedEdgeStar ^get();
					}

					/// <summary>
					/// Returns the number of edges around this Node.
					/// </summary>
					property int Degree
					{
						virtual int get();
					}

					/// <summary>
					/// Returns the zero-based index of the given Edge, after sorting in ascending order
					/// by angle with the positive x-axis.
					/// </summary>
					/// <param name="edge"></param>
					/// <returns></returns>
					virtual int GetIndex(Edge ^edge);

					/// <summary>
					/// Removes this node from its containing graph.
					/// </summary>
				internal:
					void Remove();

					/// <summary>
					/// Tests whether this component has been removed from its containing graph.
					/// </summary>
					/// <value></value>
				public:
					property bool IsRemoved
					{
						virtual bool get() override;
					}

					/// <summary>
					/// 
					/// </summary>
					/// <returns></returns>
					virtual String ^ToString() override;

				};
			}
		}
	}
}
