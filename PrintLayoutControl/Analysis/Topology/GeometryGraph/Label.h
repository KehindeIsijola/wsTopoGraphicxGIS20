#pragma once

#include "Position.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Geometry.h"
#include "TopologyLocation.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class TopologyLocation; } }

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

using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{
		/// <summary> 
		/// A <c>Label</c> indicates the topological relationship of a component
		/// of a topology graph to a given <c>Geometry</c>.
		/// This class supports labels for relationships to two <c>Geometry</c>s,
		/// which is sufficient for algorithms for binary operations.
		/// Topology graphs support the concept of labeling nodes and edges in the graph.
		/// The label of a node or edge specifies its topological relationship to one or
		/// more geometries.  (In fact, since NTS operations have only two arguments labels
		/// are required for only two geometries).  A label for a node or edge has one or
		/// two elements, depending on whether the node or edge occurs in one or both of the
		/// input <c>Geometry</c>s.  Elements contain attributes which categorize the
		/// topological location of the node or edge relative to the parent
		/// <c>Geometry</c>; that is, whether the node or edge is in the interior,
		/// boundary or exterior of the <c>Geometry</c>.  Attributes have a value
		/// from the set <c>{Interior, Boundary, Exterior}</c>.  In a node each
		/// element has a single attribute <c>On</c>. For an edge each element has a
		/// triplet of attributes <c>Left, On, Right</c>.
		/// It is up to the client code to associate the 0 and 1 <c>TopologyLocation</c>s
		/// with specific geometries.
		/// </summary>
		public ref class Label
		{
			/// <summary>
			/// Converts a Label to a Line label (that is, one with no side Locations).
			/// </summary>
			/// <param name="label">Label to convert.</param>
			/// <returns>Label as Line label.</returns>
		public:
			static Label ^ToLineLabel(Label ^label);

		private:
			array<TopologyLocation^> ^elt = gcnew array<TopologyLocation^>(2);

			/// <summary>
			/// Construct a Label with a single location for both Geometries.
			/// Initialize the locations to Null.
			/// </summary>
			/// <param name="onLoc"></param>
		public:
			Label(Locations ^onLoc);

			/// <summary> 
			/// Construct a Label with a single location for both Geometries.
			/// Initialize the location for the Geometry index.
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="onLoc"></param>
			Label(int geomIndex, Locations ^onLoc);

			/// <summary>
			/// Construct a Label with On, Left and Right locations for both Geometries.
			/// Initialize the locations for both Geometries to the given values.
			/// </summary>
			/// <param name="onLoc"></param>
			/// <param name="leftLoc"></param>
			/// <param name="rightLoc"></param>
			Label(Locations ^onLoc, Locations ^leftLoc, Locations ^rightLoc);

			/// <summary>
			/// Construct a Label with On, Left and Right locations for both Geometries.
			/// Initialize the locations for the given Geometry index.
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="onLoc"></param>
			/// <param name="leftLoc"></param>
			/// <param name="rightLoc"></param>
			Label(int geomIndex, Locations ^onLoc, Locations ^leftLoc, Locations ^rightLoc);

			/// <summary> 
			/// Construct a Label with the same values as the argument for the
			/// given Geometry index.
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="gl"></param>
			Label(int geomIndex, TopologyLocation ^gl);

			/// <summary> 
			/// Construct a Label with the same values as the argument Label.
			/// </summary>
			/// <param name="lbl"></param>
			Label(Label ^lbl);

			/// <summary>
			/// 
			/// </summary>
			virtual void Flip();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="posIndex"></param>
			/// <returns></returns>
			virtual Locations ^GetLocation(int geomIndex, Positions posIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <returns></returns>
			virtual Locations ^GetLocation(int geomIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="posIndex"></param>
			/// <param name="location"></param>
			virtual void SetLocation(int geomIndex, Positions posIndex, Locations ^location);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="location"></param>
			virtual void SetLocation(int geomIndex, Locations ^location);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="location"></param>
			virtual void SetAllLocations(int geomIndex, Locations ^location);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="location"></param>
			virtual void SetAllLocationsIfNull(int geomIndex, Locations ^location);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="location"></param>
			virtual void SetAllLocationsIfNull(Locations ^location);

			/// <summary> 
			/// Merge this label with another one.
			/// Merging updates any null attributes of this label with the attributes from lbl.
			/// </summary>
			/// <param name="lbl"></param>
			virtual void Merge(Label ^lbl);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="tl"></param>
		private:
			void SetGeometryLocation(int geomIndex, TopologyLocation ^tl);

			/// <summary>
			/// 
			/// </summary>
		public:
			property int GeometryCount
			{
				virtual int get();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <returns></returns>
			virtual bool IsNull(int geomIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <returns></returns>
			virtual bool IsAnyNull(int geomIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual bool IsArea();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <returns></returns>
			virtual bool IsArea(int geomIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <returns></returns>
			virtual bool IsLine(int geomIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="lbl"></param>
			/// <param name="side"></param>
			/// <returns></returns>
			virtual bool IsEqualOnSide(Label ^lbl, int side);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="loc"></param>
			/// <returns></returns>
			virtual bool AllPositionsEqual(int geomIndex, Locations ^loc);

			/// <summary> 
			/// Converts one GeometryLocation to a Line location.
			/// </summary>
			/// <param name="geomIndex"></param>
			virtual void ToLine(int geomIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;
		};
	}
}
