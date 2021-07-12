#pragma once

using namespace System;

#include "IBasicLineString.h"
#include "IGeometry.h"
#include "Angle.h"
#include "IPoint.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IPoint; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// This adds the basic functionality of a
		/// </summary>
		public interface class ILineString : IGeometry, IBasicLineString
		{

			/// <summary>
			/// Retrieves a topologically complete IPoint for the n'th coordinate in the
			/// 0 based index of point values.
			/// </summary>
			/// <param name="n">Integer index specifying the point to retrieve</param>
			/// <returns>IPoint to retrieve</returns>
			IPoint ^GetPointN(int n);

			/// <summary>
			/// Gets a topologically complete IPoint for the first coordinate
			/// </summary>
			property IPoint ^StartPoint{IPoint ^get();}


			/// <summary>
			/// Gets a topologically complete IPoint for the last coordinate
			/// </summary>
			property IPoint ^EndPoint{IPoint ^get();}

			/// <summary>
			/// If the first coordinate is the same as the final coordinate, then the 
			/// linestring is closed.
			/// </summary>
			property bool IsClosed{bool get();}

			/// <summary>
			/// If the coordinates listed for the linestring are both closed and simple then
			/// they qualify as a linear ring.
			/// </summary>
			property bool IsRing{bool get();}

			/// <summary>
			/// Returns an ILineString that has its coordinates completely reversed
			/// </summary>
			/// <returns></returns>
			ILineString ^Reverse();

			/// <summary>
			/// Returns true if the given point is a vertex of this <c>LineString</c>.
			/// </summary>
			/// <param name="pt">The <c>Coordinate</c> to check.</param>
			/// <returns><c>true</c> if <c>pt</c> is one of this <c>LineString</c>'s vertices.</returns>
			bool IsCoordinate(Coordinate ^pt);

			 /// <summary>
			/// Returns the value of the angle between the <see cref="StartPoint" />
			/// and the <see cref="EndPoint" />.
			/// </summary>
			property double Angle{double get();}


		};
	}
}
