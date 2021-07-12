#pragma once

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
using namespace System::Collections;
using namespace System::Text;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Chain
				{
					/// <summary> 
					/// A MonotoneChainBuilder implements static functions
					/// to determine the monotone chains in a sequence of points.
					/// </summary>
					public ref class MonotoneChainBuilder
					{
						/// <summary>
						/// Only static methods!
						/// </summary>
					private:
						MonotoneChainBuilder();

						/// <summary>
						///
						/// </summary>
						/// <param name="list"></param>
						/// <returns></returns>
					public:
						static array<int> ^ToIntArray(IList ^list);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="pts"></param>
						/// <returns></returns>
						static IList ^GetChains(IList<Coordinate^> ^pts);

						/// <summary>
						/// Return a list of the <c>MonotoneChain</c>s
						/// for the given list of coordinates.
						/// </summary>
						/// <param name="pts"></param>
						/// <param name="context"></param>
						static IList ^GetChains(IList<Coordinate^> ^pts, Object ^context);

						/// <summary>
						/// Return an array containing lists of start/end indexes of the monotone chains
						/// for the given list of coordinates.
						/// The last entry in the array points to the end point of the point array,
						/// for use as a sentinel.
						/// </summary>
						/// <param name="pts"></param>
						static array<int> ^GetChainStartIndices(IList<Coordinate^> ^pts);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="pts"></param>
						/// <param name="start"></param>
						/// <returns> 
						/// The index of the last point in the monotone chain starting at <c>start</c>.
						/// </returns>
					private:
						static int FindChainEnd(IList<Coordinate^> ^pts, int start);
					};
				}
			}
		}
	}
}
