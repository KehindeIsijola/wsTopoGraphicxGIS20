#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Sweepline { ref class SweepLineInterval; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Sweepline { ref class ISweepLineOverlapAction; } } } } }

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

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Sweepline
				{
					/// <summary>
					/// A sweepline implements a sorted index on a set of intervals.
					/// It is used to compute all overlaps between the interval in the index.
					/// </summary>
					public ref class SweepLineIndex
					{
					private:
						ArrayList ^events = gcnew ArrayList();
						bool indexBuilt = false;

						// statistics information
						int nOverlaps = 0;

						/// <summary>
						/// 
						/// </summary>
					public:
						SweepLineIndex();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="sweepInt"></param>
						virtual void Add(SweepLineInterval ^sweepInt);

						/// <summary>
						/// Because Delete Events have a link to their corresponding Insert event,
						/// it is possible to compute exactly the range of events which must be
						/// compared to a given Insert event object.
						/// </summary>
					private:
						void BuildIndex();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="action"></param>
					public:
						virtual void ComputeOverlaps(ISweepLineOverlapAction ^action);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="start"></param>
						/// <param name="end"></param>
						/// <param name="s0"></param>
						/// <param name="action"></param>
					private:
						void ProcessOverlaps(int start, int end, SweepLineInterval ^s0, ISweepLineOverlapAction ^action);
					};
				}
			}
		}
	}
}
