#pragma once

#include "GraphComponent.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class DirectedEdge; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class Node; } } } }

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

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{
				/// <summary>
				/// Represents an undirected edge of a {PlanarGraph}. An undirected edge
				/// in fact simply acts as a central point of reference for two opposite
				/// <c>DirectedEdge</c>s.
				/// Usually a client using a <c>PlanarGraph</c> will subclass <c>Edge</c>
				/// to add its own application-specific data and methods.
				/// </summary>
				public ref class Edge : GraphComponent
				{
					/// <summary>
					/// The two DirectedEdges associated with this Edge. 
					/// </summary>
				protected:
					array<DirectedEdge^> ^dirEdge;

					/// <summary>
					/// Constructs an Edge whose DirectedEdges are not yet set. Be sure to call
					/// <c>SetDirectedEdges(DirectedEdge, DirectedEdge)</c>.
					/// </summary>
				public:
					Edge();

					/// <summary>
					/// Constructs an Edge initialized with the given DirectedEdges, and for each
					/// DirectedEdge: sets the Edge, sets the symmetric DirectedEdge, and adds
					/// this Edge to its from-Node.
					/// </summary>
					/// <param name="de0"></param>
					/// <param name="de1"></param>
					Edge(DirectedEdge ^de0, DirectedEdge ^de1);

					/// <summary>
					/// Initializes this Edge's two DirectedEdges, and for each DirectedEdge: sets the
					/// Edge, sets the symmetric DirectedEdge, and adds this Edge to its from-Node.
					/// </summary>
					/// <param name="de0"></param>
					/// <param name="de1"></param>
					virtual void SetDirectedEdges(DirectedEdge ^de0, DirectedEdge ^de1);

					/// <summary> 
					/// Returns one of the DirectedEdges associated with this Edge.
					/// </summary>
					/// <param name="i">0 or 1.</param>
					/// <returns></returns>
					virtual DirectedEdge ^GetDirEdge(int i);

					/// <summary>
					/// Returns the DirectedEdge that starts from the given node, or null if the
					/// node is not one of the two nodes associated with this Edge.
					/// </summary>
					/// <param name="fromNode"></param>
					/// <returns></returns>
					virtual DirectedEdge ^GetDirEdge(Node ^fromNode);

					/// <summary> 
					/// If <c>node</c> is one of the two nodes associated with this Edge,
					/// returns the other node; otherwise returns null.
					/// </summary>
					/// <param name="node"></param>
					/// <returns></returns>
					virtual Node ^GetOppositeNode(Node ^node);

					/// <summary>
					/// Removes this edge from its containing graph.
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
					/// The line sequencer class seems to need to se this directly
					/// </summary>
					property bool IsVisited
					{
						bool get() new;
						void set(bool value) new;
					}

					/*
					
					/// <summary>
					/// 
					/// </summary>
					/// <param name="obj"></param>
					/// <returns></returns>
					public override bool Equals(object obj)
					{
					    if (obj == null)
					        return false;
					    if (!(obj is Edge))
					        return false;
					    if (!base.Equals(obj))
					        return false;
			
					    if (Object.ReferenceEquals(this, obj))
					        return true;            
			
					    Edge other = obj as Edge;
					    for(int i = 0; i < dirEdge.Length; i++)
					        if(dirEdge[i] != other.dirEdge[i])
					            return false;
					    return true;
					}
			
					/// <summary>
					/// 
					/// </summary>
					/// <returns></returns>
					public override int GetHashCode()
					{
					    int result = 29 * base.GetHashCode();
					    result += 14 + 29 * dirEdge.Length.GetHashCode();
					    for (int i = 0; i < dirEdge.Length; i++)
					        result += 14 + 29 * dirEdge.GetHashCode();
					    return result;
					}
			
					/// <summary>
					/// 
					/// </summary>
					/// <param name="o1"></param>
					/// <param name="o2"></param>
					/// <returns></returns>
					public static bool operator ==(Edge o1, Edge o2)
					{
					    return Object.Equals(o1, o2);
					}
			
					/// <summary>
					/// 
					/// </summary>
					/// <param name="o1"></param>
					/// <param name="o2"></param>
					/// <returns></returns>
					public static bool operator !=(Edge o1, Edge o2)
					{
					    return !(o1 == o2);
					}
			
					*/

				};
			}
		}
	}
}
