#pragma once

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
using namespace System;
using namespace System::Collections;
using namespace System::Text;

using namespace MapWindow::Analysis::Topology::Index;
using namespace MapWindow::Analysis::Topology::Index::Chain;
using namespace MapWindow::Analysis::Topology::Index::Strtree;
using namespace MapWindow::Analysis::Topology::Index::Quadtree;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				/// <summary>
				/// Nodes a set of <see cref="SegmentString" />s using a index based
				/// on <see cref="MonotoneChain" />s and a <see cref="ISpatialIndex" />.
				/// The <see cref="ISpatialIndex" /> used should be something that supports
				/// envelope (range) queries efficiently (such as a <see cref="Quadtree" />
				/// or <see cref="STRtree" />.
				/// </summary>
				public ref class MCIndexNoder : SinglePassNoder
				{
				private:
					IList ^monoChains = gcnew ArrayList();
					ISpatialIndex ^index = gcnew STRtree();
					int idCounter = 0;
					IList ^nodedSegStrings = nullptr;
					int nOverlaps = 0; // statistics

					/// <summary>
					/// Initializes a new instance of the <see cref="MCIndexNoder"/> class.
					/// </summary>
				public:
					MCIndexNoder();

					/// <summary>
					/// Initializes a new instance of the <see cref="MCIndexNoder"/> class.
					/// </summary>
					/// <param name="segInt">The <see cref="ISegmentIntersector"/> to use.</param>
					MCIndexNoder(ISegmentIntersector ^segInt);

					/// <summary>
					/// 
					/// </summary>
					property IList ^MonotoneChains
					{
						IList ^get();
					}

					/// <summary>
					/// 
					/// </summary>
					property ISpatialIndex ^Index
					{
						ISpatialIndex ^get();
					}

					/// <summary>
					/// Returns a <see cref="IList"/> of fully noded <see cref="SegmentString"/>s.
					/// The <see cref="SegmentString"/>s have the same context as their parent.
					/// </summary>
					/// <returns></returns>
					virtual IList ^GetNodedSubstrings() override;

					/// <summary>
					/// Computes the noding for a collection of <see cref="SegmentString"/>s.
					/// Some Noders may add all these nodes to the input <see cref="SegmentString"/>s;
					/// others may only add some or none at all.
					/// </summary>
					/// <param name="inputSegStrings"></param>
					virtual void ComputeNodes(IList ^inputSegStrings) override;

					/// <summary>
					/// 
					/// </summary>
				private:
					void IntersectChains();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="segStr"></param>
					void Add(SegmentString ^segStr);

					/// <summary>
					/// 
					/// </summary>
				public:
					ref class SegmentOverlapAction : MonotoneChainOverlapAction
					{
					private:
						ISegmentIntersector ^si = nullptr;

						/// <summary>
						/// Initializes a new instance of the <see cref="SegmentOverlapAction"/> class.
						/// </summary>
						/// <param name="si">The <see cref="ISegmentIntersector" /></param>
					public:
						SegmentOverlapAction(ISegmentIntersector ^si);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="mc1"></param>
						/// <param name="start1"></param>
						/// <param name="mc2"></param>
						/// <param name="start2"></param>
						virtual void Overlap(MonotoneChain ^mc1, int start1, MonotoneChain ^mc2, int start2) override;

					};
				};
			}
		}
	}
}
