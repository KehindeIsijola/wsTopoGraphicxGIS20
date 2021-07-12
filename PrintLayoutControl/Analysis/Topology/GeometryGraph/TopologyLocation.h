#pragma once

#include "Position.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Geometry.h"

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
		/// A TopologyLocation is the labelling of a
		/// GraphComponent's topological relationship to a single Geometry.
		/// If the parent component is an area edge, each side and the edge itself
		/// have a topological location.  These locations are named:
		///  On: on the edge
		///  Left: left-hand side of the edge
		///  Right: right-hand side
		/// If the parent component is a line edge or node, there is a single
		/// topological relationship attribute, On.
		/// The possible values of a topological location are
		/// { Location.Null, Location.Exterior, Location.Boundary, Location.Interior } 
		/// The labelling is stored in an array location[j] where
		/// where j has the values On, Left, Right.
		/// </summary>
		public ref class TopologyLocation
		{
		private:
			array<Locations^> ^location;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="location"></param>
		public:
			TopologyLocation(array<Locations^> ^location);

			/// <summary> 
			/// Constructs a TopologyLocation specifying how points on, to the left of, and to the
			/// right of some GraphComponent relate to some Geometry. Possible values for the
			/// parameters are Location.Null, Location.Exterior, Location.Boundary, 
			/// and Location.Interior.
			/// </summary>        
			/// <param name="on"></param>
			/// <param name="left"></param>
			/// <param name="right"></param>
			TopologyLocation(Locations ^on, Locations ^left, Locations ^right);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="on"></param>
			TopologyLocation(Locations ^on);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="gl"></param>
			TopologyLocation(TopologyLocation ^gl);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="size"></param>
		private:
			void Init(int size);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="posIndex"></param>
			/// <returns></returns>
		public:
			virtual Locations ^Get(Positions posIndex);

			/// <summary>
			/// Get calls Get(Positions posIndex),
			/// Set calls SetLocation(Positions locIndex, Locations locValue)
			/// </summary>
			/// <param name="posIndex"></param>
			/// <returns></returns>
			property Locations ^default[Positions]
			{
				virtual Locations ^get(Positions posIndex);
				virtual void set(Positions posIndex, Locations ^value);
			}

			/// <returns>
			/// <c>true</c> if all locations are Null.
			/// </returns>
			property bool IsNull
			{
				virtual bool get();
			}

			/// <returns> 
			/// <c>true</c> if any locations are Null.
			/// </returns>
			property bool IsAnyNull
			{
				virtual bool get();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="le"></param>
			/// <param name="locIndex"></param>
			/// <returns></returns>
			virtual bool IsEqualOnSide(TopologyLocation ^le, int locIndex);

			/// <summary>
			/// 
			/// </summary>
			property bool IsArea
			{
				virtual bool get();
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsLine
			{
				virtual bool get();
			}

			/// <summary>
			/// 
			/// </summary>
			virtual void Flip();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="locValue"></param>
			virtual void SetAllLocations(Locations ^locValue);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="locValue"></param>
			virtual void SetAllLocationsIfNull(Locations ^locValue);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="locIndex"></param>
			/// <param name="locValue"></param>
			virtual void SetLocation(Positions locIndex, Locations ^locValue);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="locValue"></param>
			virtual void SetLocation(Locations ^locValue);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual array<Locations^> ^GetLocations();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="on"></param>
			/// <param name="left"></param>
			/// <param name="right"></param>
			virtual void SetLocations(Locations ^on, Locations ^left, Locations ^right);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="gl"></param>
			virtual void SetLocations(TopologyLocation ^gl);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="loc"></param>
			/// <returns></returns>
			virtual bool AllPositionsEqual(Locations ^loc);

			/// <summary>
			/// Merge updates only the Null attributes of this object
			/// with the attributes of another.
			/// </summary>
			virtual void Merge(TopologyLocation ^gl);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;
		};
	}
}
