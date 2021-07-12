#pragma once

#include "LineIntersector.h"
#include "IntersectionTypes.h"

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
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{
				/// <summary> 
				/// A non-robust version of <c>LineIntersector</c>.
				/// </summary>   
				public ref class NonRobustLineIntersector : LineIntersector
				{
					/// <summary>
					/// 
					/// </summary>
					/// <param name="a"></param>
					/// <param name="b"></param>
					/// <returns> 
					/// <c>true</c> if both numbers are positive or if both numbers are negative, 
					/// <c>false</c> if both numbers are zero.
					/// </returns>
				public:
					static bool IsSameSignAndNonZero(double a, double b);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p"></param>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					virtual void ComputeIntersection(Coordinate ^p, Coordinate ^p1, Coordinate ^p2) override;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					/// <param name="p3"></param>
					/// <param name="p4"></param>
					/// <returns></returns>
					virtual IntersectionTypes ComputeIntersect(Coordinate ^p1, Coordinate ^p2, Coordinate ^p3, Coordinate ^p4) override;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					/// <param name="p3"></param>
					/// <param name="p4"></param>
					/// <returns></returns>
				private:
					IntersectionTypes ComputeCollinearIntersection(Coordinate ^p1, Coordinate ^p2, Coordinate ^p3, Coordinate ^p4);

					/// <summary> 
					/// RParameter computes the parameter for the point p
					/// in the parameterized equation
					/// of the line from p1 to p2.
					/// This is equal to the 'distance' of p along p1-p2.
					/// </summary>
					static double RParameter(Coordinate ^p1, Coordinate ^p2, Coordinate ^p);
				};
			}
		}
	}
}
