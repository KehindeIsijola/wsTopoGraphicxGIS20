#pragma once

#include "INoder.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { ref class ISegmentIntersector; } } } }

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
			namespace Noding
			{
				/// <summary>
				/// Base class for <see cref="INoder" />s which make a single pass to find intersections.
				/// This allows using a custom <see cref="ISegmentIntersector" />
				/// (which for instance may simply identify intersections, rather than insert them).
				/// </summary>
				public ref class SinglePassNoder abstract : INoder
				{
				private:
					ISegmentIntersector ^segInt = nullptr;

					/// <summary>
					/// Initializes a new instance of the <see cref="SinglePassNoder"/> class.
					/// </summary>
				public:
					SinglePassNoder();

					/// <summary>
					/// Initializes a new instance of the <see cref="SinglePassNoder"/> class.
					/// </summary>
					/// <param name="segInt">The <see cref="ISegmentIntersector" /> to use.</param>
					SinglePassNoder(ISegmentIntersector ^segInt);

					/// <summary>
					/// Gets/sets the <see cref="ISegmentIntersector" /> to use with this noder.
					/// A <see cref="ISegmentIntersector" />  will normally add intersection nodes
					/// to the input segment strings, but it may not - it may
					/// simply record the presence of intersections.
					/// However, some <see cref="INoder" />s may require that intersections be added.
					/// </summary>
					property ISegmentIntersector ^SegmentIntersector
					{
						ISegmentIntersector ^get();
						void set(ISegmentIntersector ^value);
					}


					/// <summary>
					/// Computes the noding for a collection of <see cref="SegmentString"/>s.
					/// Some Noders may add all these nodes to the input <see cref="SegmentString"/>s;
					/// others may only add some or none at all.
					/// </summary>
					/// <param name="segStrings"></param>
					virtual void ComputeNodes(IList ^segStrings) abstract;

					/// <summary>
					/// Returns a <see cref="IList"/> of fully noded <see cref="SegmentString"/>s.
					/// The <see cref="SegmentString"/>s have the same context as their parent.
					/// </summary>
					/// <returns></returns>
					virtual IList ^GetNodedSubstrings() abstract;

				};
			}
		}
	}
}
