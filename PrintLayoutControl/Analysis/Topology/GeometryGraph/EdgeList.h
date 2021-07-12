#pragma once
#include "Edge.h"

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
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
using namespace TopoGraphicxGIS::Analysis::Topology::Index;
using namespace TopoGraphicxGIS::Analysis::Topology::Index::Quadtree;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{
		/// <summary>
		/// A EdgeList is a list of Edges.  It supports locating edges
		/// that are pointwise equals to a target edge.
		/// </summary>
		public ref class EdgeList
		{
		private:
			initonly Collections::IList ^_edges = gcnew ArrayList();

			/// <summary>
			/// An index of the edges, for fast lookup.
			/// a Quadtree is used, because this index needs to be dynamic
			/// (e.g. allow insertions after queries).
			/// An alternative would be to use an ordered set based on the values
			/// of the edge coordinates.
			/// </summary>
			initonly ISpatialIndex ^_index = gcnew Quadtree();



			/// <summary>
			/// Remove the selected Edge element from the list if present.
			/// </summary>
			/// <param name="e">Edge element to remove from list</param>
		public:
			virtual void Remove(Edge ^e);

			/// <summary> 
			/// Insert an edge unless it is already in the list.
			/// </summary>
			/// <param name="e"></param>
			virtual void Add(Edge ^e);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="edgeColl"></param>
			virtual void AddAll(Collections::ICollection ^edgeColl);

			/// <summary>
			/// 
			/// </summary>
			property Collections::IList ^Edges
			{
				virtual Collections::IList ^get();
			}

			// <FIX> fast lookup for edges
			/// <summary>
			/// If there is an edge equal to e already in the list, return it.
			/// Otherwise return null.
			/// </summary>
			/// <param name="e"></param>
			/// <returns>  
			/// equal edge, if there is one already in the list,
			/// null otherwise.
			/// </returns>
			virtual Edge ^FindEqualEdge(Edge ^e);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual Collections::IEnumerator ^GetEnumerator();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="index"></param>
			/// <returns></returns>
			property Edge ^default[int]
			{
				virtual Edge ^get(int index);
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="i"></param>
			/// <returns></returns>
			virtual Edge ^Get(int i);

			/// <summary>
			/// If the edge e is already in the list, return its index.
			/// </summary>
			/// <param name="e"></param>
			/// <returns>  
			/// Index, if e is already in the list,
			/// -1 otherwise.
			/// </returns>
			virtual int FindEdgeIndex(Edge ^e);


			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
			virtual void Write(StreamWriter ^outstream);
		};
	}
}
