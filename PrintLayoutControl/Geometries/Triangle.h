#pragma once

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
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary> 
		/// Represents a planar triangle, and provides methods for calculating various
		/// properties of triangles.
		/// </summary>
		public ref class Triangle
		{
		private:
			Coordinate ^p0, ^p1, ^p2;

			/// <summary>
			/// 
			/// </summary>
		public:
			property Coordinate ^P2
			{
				virtual Coordinate ^get();
				virtual void set(Coordinate ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			property Coordinate ^P1
			{
				virtual Coordinate ^get();
				virtual void set(Coordinate ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			property Coordinate ^P0
			{
				virtual Coordinate ^get();
				virtual void set(Coordinate ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="p0"></param>
			/// <param name="p1"></param>
			/// <param name="p2"></param>
			Triangle(Coordinate ^p0, Coordinate ^p1, Coordinate ^p2);

			/// <summary>
			/// The inCentre of a triangle is the point which is equidistant
			/// from the sides of the triangle.  This is also the point at which the bisectors
			/// of the angles meet.
			/// </summary>
			/// <returns>
			/// The point which is the InCentre of the triangle.
			/// </returns>
			property Coordinate ^InCentre
			{
				virtual Coordinate ^get();
			}
		};
	}
}
