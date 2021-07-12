#pragma once

#include "Vector2.h"
#include "FortuneVoronoi.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { ref class Vector2; } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from a code project example:
// http://www.codeproject.com/KB/recipes/fortunevoronoi.aspx
// which is protected under the Code Project Open License
// http://www.codeproject.com/info/cpol10.aspx
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/27/2009 4:45:30 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// Name              |   Date             |   Comments
// ------------------|--------------------|---------------------------------------------------------
// Benjamin Dittes   | August 10, 2005    |  Authored original code for working with laser data
// Ted Dunsford      | August 26, 2009    |  Ported and cleaned up the raw source from code project
//********************************************************************************************************

using namespace System;


namespace MapWindow
{
	namespace Analysis
	{


		/// <summary>
		/// The Voronoi Edge represents a bisector between two of the original datapoints.  The 
		/// LeftData and RightData represent those original points.  VVertexA and VVertexB represent
		/// the endpoints of the segment created using those original points.
		/// </summary>
		public ref class VoronoiEdge
		{
			///<summary>
			/// One of the original points in the dataset
			///</summary>
		public:
			Vector2 RightData;

			/// <summary>
			/// The other original point in the dataset
			/// </summary>
			Vector2 LeftData;

			///<summary>
			/// One of the endpoints for the segment that defines this edge
			///</summary>
			Vector2 VVertexA = Fortune::VVUnkown;

			/// <summary>
			/// THe other endpoint for the segment that defines this edge
			/// </summary>
			Vector2 VVertexB = Fortune::VVUnkown;

			/// <summary>
			/// An internal boolean for tracking some cleanup operations
			/// </summary>
		internal:
			bool Done = false;

			///<summary>
			/// Adds VertexA and VertexB sequentially, so that if VertexA is defined,
			/// then VertexB will become the specified vertex.
			///</summary>
			///<param name="v"></param>
			///<exception cref="Exception"></exception>
		public:
			void AddVertex(Vector2 v);

			/// <summary>
			/// Boolean, true if both the VertexA and VertexB are infinite vectors
			/// </summary>
			property bool IsInfinite
			{
				bool get();
			}
			/// <summary>
			/// Indicates that one of the voronoi vertices for this edge is known, but no 
			/// intersection is found to bound the other edge, and it should extend to the
			/// bounding box.
			/// </summary>
			property bool IsPartlyInfinite
			{
				bool get();
			}

			/// <summary>
			/// In the case where the line is infinite, this will return the
			/// center between the left and right data points.
			/// </summary>
			property Vector2 FixedPoint
			{
				Vector2 get();
			}
			/// <summary>
			/// Calculates a vector direction that indicates the direction of this
			/// knwon
			/// </summary>
			property Vector2 DirectionVector
			{
				Vector2 get();
			}
			/// <summary>
			/// Calculates the length of this edge
			/// </summary>
			property double Length
			{
				double get();
			}

		};
	}
}
