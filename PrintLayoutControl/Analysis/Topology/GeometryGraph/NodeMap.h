#pragma once
#include "NodeFactory.h"
#include "Node.h"
#include "EdgeEnd.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class NodeFactory; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class Node; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class EdgeEnd; } }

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
		/// A map of nodes, indexed by the coordinate of the node.
		/// </summary>
		public ref class NodeMap
		{
		private:
			Collections::IDictionary ^nodeMap = gcnew Collections::SortedList();
			NodeFactory ^nodeFact;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="nodeFact"></param>
		public:
			NodeMap(NodeFactory ^nodeFact);

			/// <summary> 
			/// This method expects that a node has a coordinate value.
			/// </summary>
			/// <param name="coord"></param>
			virtual Node ^AddNode(Coordinate ^coord);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="n"></param>
			/// <returns></returns>
			virtual Node ^AddNode(Node ^n);

			/// <summary> 
			/// Adds a node for the start point of this EdgeEnd
			/// (if one does not already exist in this map).
			/// Adds the EdgeEnd to the (possibly new) node.
			/// </summary>
			/// <param name="e"></param>
			virtual void Add(EdgeEnd ^e);

			/// <returns> 
			/// The node if found; null otherwise.
			/// </returns>
			/// <param name="coord"></param>
			virtual Node ^Find(Coordinate ^coord);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual Collections::IEnumerator ^GetEnumerator();

			/// <summary>
			/// 
			/// </summary>
			property Collections::IList ^Values
			{
				virtual Collections::IList ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <returns></returns>
			virtual Collections::IList ^GetBoundaryNodes(int geomIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
			virtual void Write(StreamWriter ^outstream);
		};
	}
}
