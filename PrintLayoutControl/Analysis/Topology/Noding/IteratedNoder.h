#pragma once

#include "INoder.h"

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

using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Algorithm;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				/// <summary>
				/// Nodes a set of <see cref="SegmentString" />s completely.
				/// The set of <see cref="SegmentString" />s is fully noded;
				/// i.e. noding is repeated until no further intersections are detected.
				/// <para>
				/// Iterated noding using a <see cref="PrecisionModels.Floating" /> precision model is not guaranteed to converge,
				/// due to roundoff error. This problem is detected and an exception is thrown.
				/// Clients can choose to rerun the noding using a lower precision model.
				/// </para>
				/// </summary>
				public ref class IteratedNoder : INoder
				{

					/// <summary>
					/// 
					/// </summary>
				public:
					static constexpr int MaxIterations = 5;

				private:
					LineIntersector ^li = nullptr;
					IList ^nodedSegStrings = nullptr;
					int maxIter = MaxIterations;

					/// <summary>
					/// Initializes a new instance of the <see cref="IteratedNoder"/> class.
					/// </summary>
					/// <param name="pm"></param>
				public:
					IteratedNoder(PrecisionModel ^pm);

					/// <summary>
					/// Gets/Sets the maximum number of noding iterations performed before
					/// the noding is aborted. Experience suggests that this should rarely need to be changed
					/// from the default. The default is <see cref="MaxIterations" />.
					/// </summary>
					property int MaximumIterations
					{
						int get();
						void set(int value);
					}

					/// <summary>
					/// Returns a <see cref="IList"/> of fully noded <see cref="SegmentString"/>s.
					/// The <see cref="SegmentString"/>s have the same context as their parent.
					/// </summary>
					/// <returns></returns>
					virtual IList ^GetNodedSubstrings() sealed;

					/// <summary>
					/// Fully nodes a list of <see cref="SegmentString" />s, i.e. peforms noding iteratively
					/// until no intersections are found between segments.
					/// Maintains labelling of edges correctly through the noding.
					/// </summary>
					/// <param name="segStrings">A collection of SegmentStrings to be noded.</param>
					/// <exception cref="TopologyException">If the iterated noding fails to converge.</exception>
					virtual void ComputeNodes(IList ^segStrings) sealed;

					/// <summary>
					/// Node the input segment strings once
					/// and create the split edges between the nodes.
					/// </summary>
					/// <param name="segStrings"></param>
					/// <param name="numInteriorIntersections"></param>
				private:
					void Node(IList ^segStrings, array<int> ^numInteriorIntersections);

				};
			}
		}
	}
}
