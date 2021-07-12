#pragma once

#include "LineIntersector.h"
#include "IntersectionTypes.h"
#include "CGAlgorithms.h"
#include "HCoordinate.h"
#include "NotRepresentableException.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Analysis/Topology/Utilities/Assert.h"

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
using namespace System::Diagnostics;
using namespace System::Text;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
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
				/// A robust version of <c>LineIntersector</c>.
				/// </summary>
				public ref class RobustLineIntersector : LineIntersector
				{
					/// <summary>
					/// 
					/// </summary>
				public:
					RobustLineIntersector();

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
					/// <param name="q1"></param>
					/// <param name="q2"></param>
					/// <returns></returns>
					virtual IntersectionTypes ComputeIntersect(Coordinate ^p1, Coordinate ^p2, Coordinate ^q1, Coordinate ^q2) override;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					/// <param name="q1"></param>
					/// <param name="q2"></param>
					/// <returns></returns>
				private:
					IntersectionTypes ComputeCollinearIntersection(Coordinate ^p1, Coordinate ^p2, Coordinate ^q1, Coordinate ^q2);

					/// <summary> 
					/// This method computes the actual value of the intersection point.
					/// To obtain the maximum precision from the intersection calculation,
					/// the coordinates are normalized by subtracting the minimum
					/// ordinate values (in absolute value).  This has the effect of
					/// removing common significant digits from the calculation to
					/// maintain more bits of precision.
					/// </summary>
					/// <param name="p1"></param>
					/// <param name="p2"></param>
					/// <param name="q1"></param>
					/// <param name="q2"></param>
					/// <returns></returns>
					Coordinate ^Intersection(Coordinate ^p1, Coordinate ^p2, Coordinate ^q1, Coordinate ^q2);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="n1"></param>
					/// <param name="n2"></param>
					/// <param name="n3"></param>
					/// <param name="n4"></param>
					/// <param name="normPt"></param>
					void NormalizeToMinimum(Coordinate ^n1, Coordinate ^n2, Coordinate ^n3, Coordinate ^n4, Coordinate ^normPt);

					/// <summary>
					///  Normalize the supplied coordinates to
					/// so that the midpoint of their intersection envelope
					/// lies at the origin.
					/// </summary>
					/// <param name="n00"></param>
					/// <param name="n01"></param>
					/// <param name="n10"></param>
					/// <param name="n11"></param>
					/// <param name="normPt"></param>
					void NormalizeToEnvCentre(Coordinate ^n00, Coordinate ^n01, Coordinate ^n10, Coordinate ^n11, Coordinate ^normPt);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="x1"></param>
					/// <param name="x2"></param>
					/// <param name="x3"></param>
					/// <param name="x4"></param>
					/// <returns></returns>
					double SmallestInAbsValue(double x1, double x2, double x3, double x4);

					/// <summary> 
					/// Test whether a point lies in the envelopes of both input segments.
					/// A correctly computed intersection point should return <c>true</c>
					/// for this test.
					/// Since this test is for debugging purposes only, no attempt is
					/// made to optimize the envelope test.
					/// </summary>
					/// <param name="intPt"></param>
					/// <returns><c>true</c> if the input point lies within both input segment envelopes.</returns>
					bool IsInSegmentEnvelopes(Coordinate ^intPt);
				};
			}
		}
	}
}
