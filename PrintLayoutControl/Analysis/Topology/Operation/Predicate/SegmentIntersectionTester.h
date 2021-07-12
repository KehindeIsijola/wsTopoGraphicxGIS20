#pragma once

using namespace System;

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

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Predicate
				{
					/// <summary>
					/// Tests if any line segments in two sets of CoordinateSequences intersect.
					/// Optimized for small geometry size.
					/// Short-circuited to return as soon an intersection is found.
					/// </summary>
					public ref class SegmentIntersectionTester
					{
						// for purposes of intersection testing, don't need to set precision model
					private:
						initonly LineIntersector ^_li = gcnew RobustLineIntersector();

						bool _hasIntersection = false;
						Coordinate ^_pt00;
						Coordinate ^_pt01;
						Coordinate ^_pt10;
						Coordinate ^_pt11;


						/// <summary>
						/// 
						/// </summary>
						/// <param name="seq"></param>
						/// <param name="lines"></param>
						/// <returns></returns>
					public:
						bool HasIntersectionWithLineStrings(IList<Coordinate^> ^seq, IList ^lines);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="seq0"></param>
						/// <param name="seq1"></param>
						/// <returns></returns>
					private:
						void HasIntersection(IList<Coordinate^> ^seq0, IList<Coordinate^> ^seq1);
					};
				}
			}
		}
	}
}
