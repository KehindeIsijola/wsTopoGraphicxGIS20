#pragma once
#include "DoubleBits.h"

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
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Quadtree
				{
					/// <summary>
					/// Provides a test for whether an interval is
					/// so small it should be considered as zero for the purposes of
					/// inserting it into a binary tree.
					/// The reason this check is necessary is that round-off error can
					/// cause the algorithm used to subdivide an interval to fail, by
					/// computing a midpoint value which does not lie strictly between the
					/// endpoints.
					/// </summary>
					public ref class IntervalSize
					{
						/// <summary>
						/// Only static methods!
						/// </summary>
					private:
						IntervalSize();

						/// <summary> 
						/// This value is chosen to be a few powers of 2 less than the
						/// number of bits available in the double representation (i.e. 53).
						/// This should allow enough extra precision for simple computations to be correct,
						/// at least for comparison purposes.
						/// </summary>
					public:
						static constexpr int MinBinaryExponent = -50;

						/// <summary> 
						/// Computes whether the interval [min, max] is effectively zero width.
						/// I.e. the width of the interval is so much less than the
						/// location of the interval that the midpoint of the interval cannot be
						/// represented precisely.
						/// </summary>
						static bool IsZeroWidth(double min, double max);
					};
				}
			}
		}
	}
}
