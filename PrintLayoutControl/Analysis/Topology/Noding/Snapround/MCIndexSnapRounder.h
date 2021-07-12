#pragma once

#include "../INoder.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { ref class MCIndexNoder; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { namespace Snapround { ref class MCIndexPointSnapper; } } } } }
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
using namespace System::Diagnostics;
using namespace System::Collections::Generic;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{
				namespace Snapround
				{

					/// <summary>
					/// Uses Snap Rounding to compute a rounded,
					/// fully noded arrangement from a set of {@link SegmentString}s.
					/// Implements the Snap Rounding technique described in Hobby, Guibas and Marimont, and Goodrich et al.
					/// Snap Rounding assumes that all vertices lie on a uniform grid
					/// (hence the precision model of the input must be fixed precision,
					/// and all the input vertices must be rounded to that precision).
					/// <para>
					/// This implementation uses a monotone chains and a spatial index to
					/// speed up the intersection tests.
					/// This implementation appears to be fully robust using an integer precision model.
					/// It will function with non-integer precision models, but the
					/// results are not 100% guaranteed to be correctly noded.
					/// </para>
					/// </summary>
					public ref class MCIndexSnapRounder : INoder
					{

					private:
						initonly LineIntersector ^_li;
						initonly double _scaleFactor;
						MCIndexNoder ^_noder;
						MCIndexPointSnapper ^_pointSnapper;
						IList ^_nodedSegStrings;

						/// <summary>
						/// Initializes a new instance of the <see cref="MCIndexSnapRounder"/> class.
						/// </summary>
						/// <param name="pm">The <see cref="PrecisionModel" /> to use.</param>
					public:
						MCIndexSnapRounder(PrecisionModel ^pm);

						/// <summary>
						/// Returns a <see cref="IList"/> of fully noded <see cref="SegmentString"/>s.
						/// The <see cref="SegmentString"/>s have the same context as their parent.
						/// </summary>
						/// <returns></returns>
						virtual IList ^GetNodedSubstrings() sealed;

						/// <summary>
						/// Computes the noding for a collection of <see cref="SegmentString" />s.
						/// Some Noders may add all these nodes to the input <see cref="SegmentString" />s;
						/// others may only add some or none at all.
						/// </summary>
						/// <param name="inputSegmentStrings"></param>
						virtual void ComputeNodes(IList ^inputSegmentStrings) sealed;



						/// <summary>
						/// 
						/// </summary>
						/// <param name="segStrings"></param>
						/// <param name="li"></param>
					private:
						void SnapRound(IList ^segStrings, LineIntersector ^li);

						/// <summary>
						/// Computes all interior intersections in the collection of <see cref="SegmentString" />s,
						/// and returns their <see cref="Coordinate" />s.
						///
						/// Does NOT node the segStrings.
						/// </summary>
						/// <param name="segStrings"></param>
						/// <param name="li"></param>
						/// <returns>A list of Coordinates for the intersections.</returns>
						IList ^FindInteriorIntersections(IList ^segStrings, LineIntersector ^li);

						/// <summary>
						/// Computes nodes introduced as a result of snapping segments to snap points (hot pixels).
						/// </summary>
						/// <param name="snapPts"></param>
						void ComputeIntersectionSnaps(IList ^snapPts);

						/// <summary>
						/// Computes nodes introduced as a result of
						/// snapping segments to vertices of other segments.
						/// </summary>
						/// <param name="edges"></param>
					public:
						void ComputeVertexSnaps(IList ^edges);

						/// <summary>
						/// Performs a brute-force comparison of every segment in each <see cref="SegmentString" />.
						/// This has n^2 performance.
						/// </summary>
						/// <param name="e"></param>
					private:
						void ComputeVertexSnaps(SegmentString ^e);

					};
				}
			}
		}
	}
}
