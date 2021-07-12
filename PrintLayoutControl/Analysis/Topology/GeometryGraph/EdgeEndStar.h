#pragma once

using namespace System;

#include "EdgeList.h"
#include "EdgeEnd.h"
#include "GeometryGraph.h"
#include "Label.h"
#include "Position.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class EdgeEnd; } }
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
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{
		/// <summary>
		/// A EdgeEndStar is an ordered list of EdgeEnds around a node.
		/// They are maintained in CCW order (starting with the positive x-axis) around the node
		/// for efficient lookup and topology building.
		/// </summary>
		public ref class EdgeEndStar abstract
		{
			/// <summary>
			/// A map which maintains the edges in sorted order around the node.
			/// </summary>
		private:
			initonly Collections::IDictionary ^_edgeMap = gcnew Collections::SortedList();

			Collections::IList ^_edgeList;

			/// <summary>
			/// Gets the EdgeMap
			/// </summary>
		protected:
			property Collections::IDictionary ^EdgeMap
			{
				Collections::IDictionary ^get();
			}

			/// <summary> 
			/// A list of all outgoing edges in the result, in CCW order.
			/// </summary>
			property Collections::IList ^EdgeList
			{
				Collections::IList ^get();
			}

			/// <summary>
			/// The location of the point for this star in Geometry i Areas.
			/// </summary>
		private:
			initonly array<Locations> ^_ptInAreaLocation = {Locations::Null, Locations::Null};

			/// <summary> 
			/// Insert a EdgeEnd into this EdgeEndStar.
			/// </summary>
			/// <param name="e"></param>
		public:
			virtual void Insert(EdgeEnd ^e) abstract;

			/// <summary> 
			/// Insert an EdgeEnd into the map, and clear the edgeList cache,
			/// since the list of edges has now changed.
			/// </summary>
			/// <param name="e"></param>
			/// <param name="obj"></param>
		protected:
			void InsertEdgeEnd(EdgeEnd ^e, Object ^obj);

			/// <returns>
			/// The coordinate for the node this star is based at.
			/// </returns>
		public:
			property Coordinate ^Coordinate
			{
				virtual Geometries::Coordinate ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			property int Degree
			{
				virtual int get();
			}

			/// <summary>
			/// Iterator access to the ordered list of edges is optimized by
			/// copying the map collection to a list.  (This assumes that
			/// once an iterator is requested, it is likely that insertion into
			/// the map is complete).
			/// </summary>
			virtual Collections::IEnumerator ^GetEnumerator();

			/// <summary>
			/// 
			/// </summary>
			property Collections::IList ^Edges
			{
				virtual Collections::IList ^get();
			}

			/// <summary>
			/// Initializes the edges in the _edgeList
			/// </summary>
		protected:
			void InitializeEdges();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="ee"></param>
			/// <returns></returns>
		public:
			virtual EdgeEnd ^GetNextCw(EdgeEnd ^ee);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geom"></param>
			virtual void ComputeLabelling(array<GeometryGraph^> ^geom);

			/// <summary>
			/// 
			/// </summary>
		private:
			void ComputeEdgeEndLabels();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="p"></param>
			/// <param name="geom"></param>
			/// <returns></returns>
		public:
			virtual Locations ^GetLocation(int geomIndex, Geometries::Coordinate ^p, array<GeometryGraph^> ^geom);

			/// <summary>
			/// 
			/// </summary>
			property bool IsAreaLabelsConsistent
			{
				virtual bool get();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <returns></returns>
		private:
			bool CheckAreaLabelsConsistent(int geomIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
		public:
			virtual void PropagateSideLabels(int geomIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="eSearch"></param>
			/// <returns></returns>
			virtual int FindIndex(EdgeEnd ^eSearch);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
			virtual void Write(StreamWriter ^outstream);
		};
	}
}
