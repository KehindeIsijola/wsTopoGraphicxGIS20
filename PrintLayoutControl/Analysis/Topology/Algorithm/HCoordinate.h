#pragma once
#include "NotRepresentableException.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries\Geometry.h"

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
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{
				/// <summary> 
				/// Represents a homogeneous coordinate for 2-D coordinates.
				/// </summary>
				public ref class HCoordinate
				{
					/// <summary> 
					/// Computes the (approximate) intersection point between two line segments
					/// using homogeneous coordinates.
					/// Note that this algorithm is
					/// not numerically stable; i.e. it can produce intersection points which
					/// lie outside the envelope of the line segments themselves.  In order
					/// to increase the precision of the calculation input points should be normalized
					/// before passing them to this routine.
					/// </summary>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					/// <param name="q1"></param>
					/// <param name="q2"></param>
					/// <returns></returns>
				public:
					static Coordinate ^Intersection(Coordinate ^p1, Coordinate ^p2, Coordinate ^q1, Coordinate ^q2);

				private:
					double x = 0;
					double y = 0;
					double w = 0;

					/// <summary>
					/// Direct access to x private field
					/// </summary>
				protected:
					[Obsolete("This is a simple access to x private field: use GetX() instead.")]
					property double X
					{
						virtual double get();
						virtual void set(double value);
					}

					/// <summary>
					/// Direct access to y private field
					/// </summary>
					[Obsolete("This is a simple access to y private field: use GetY() instead.")]
					property double Y
					{
						virtual double get();
						virtual void set(double value);
					}

					/// <summary>
					/// Direct access to w private field
					/// </summary>
					[Obsolete("This is a simple access to w private field: how do you use this field for?...")]
					property double W
					{
						virtual double get();
						virtual void set(double value);
					}

					/// <summary>
					/// 
					/// </summary>
				public:
					HCoordinate();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="x"></param>
					/// <param name="y"></param>
					/// <param name="w"></param>
					HCoordinate(double x, double y, double w);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p"></param>
					HCoordinate(Coordinate ^p);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					HCoordinate(HCoordinate ^p1, HCoordinate ^p2);

					/// <summary>
					/// 
					/// </summary>
					/// <returns></returns>
					virtual double GetX();

					/// <summary>
					/// 
					/// </summary>
					/// <returns></returns>
					virtual double GetY();

					/// <summary>
					/// 
					/// </summary>
					property Coordinate ^Coordinate
					{
						virtual Geometries::Coordinate ^get();
					}
				};
			}
		}
	}
}
