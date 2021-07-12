#pragma once

using namespace System;

#include "SinglePassNoder.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { ref class ISegmentIntersector; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { ref class SegmentString; } } } }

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
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				/// <summary>
				/// Nodes a set of <see cref="SegmentString" />s by
				/// performing a brute-force comparison of every segment to every other one.
				/// This has n^2 performance, so is too slow for use on large numbers of segments.
				/// </summary>
				public ref class SimpleNoder : SinglePassNoder
				{

				private:
					IList ^_nodedSegStrings;

					/// <summary>
					/// Initializes a new instance of the <see cref="SimpleNoder"/> class.
					/// </summary>
				public:
					SimpleNoder();

					/// <summary>
					/// Initializes a new instance of the <see cref="SimpleNoder"/> class.
					/// </summary>
					/// <param name="segInt"></param>
					SimpleNoder(ISegmentIntersector ^segInt);

					/// <summary>
					/// Returns a <see cref="IList"/> of fully noded <see cref="SegmentString"/>s.
					/// The <see cref="SegmentString"/>s have the same context as their parent.
					/// </summary>
					/// <returns></returns>
					virtual IList ^GetNodedSubstrings() override;

					/// <summary>
					/// Computes the noding for a collection of <see cref="SegmentString" />s.
					/// Some Noders may add all these nodes to the input <see cref="SegmentString" />s;
					/// others may only add some or none at all.
					/// </summary>
					/// <param name="inputSegStrings"></param>
					virtual void ComputeNodes(IList ^inputSegStrings) override;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="e0"></param>
					/// <param name="e1"></param>
				private:
					void ComputeIntersects(SegmentString ^e0, SegmentString ^e1);

				};
			}
		}
	}
}
