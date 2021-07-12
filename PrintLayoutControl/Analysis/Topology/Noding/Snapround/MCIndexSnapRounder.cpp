#include "MCIndexSnapRounder.h"
#include "../MCIndexNoder.h"
#include "MCIndexPointSnapper.h"
#include "../SegmentString.h"
#include "../IntersectionFinderAdder.h"
#include "HotPixel.h"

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

					MCIndexSnapRounder::MCIndexSnapRounder(PrecisionModel ^pm)
					{
						_li = gcnew RobustLineIntersector();
						_li->PrecisionModel = pm;
						_scaleFactor = pm->Scale;
					}

					IList ^MCIndexSnapRounder::GetNodedSubstrings()
					{
						return SegmentString::GetNodedSubstrings(_nodedSegStrings);
					}

					void MCIndexSnapRounder::ComputeNodes(IList ^inputSegmentStrings)
					{
						_nodedSegStrings = inputSegmentStrings;
						_noder = gcnew MCIndexNoder();
						_pointSnapper = gcnew MCIndexPointSnapper(_noder->MonotoneChains, _noder->Index);
						SnapRound(inputSegmentStrings, _li);
					}

					void MCIndexSnapRounder::SnapRound(IList ^segStrings, LineIntersector ^li)
					{
						IList ^intersections = FindInteriorIntersections(segStrings, li);
						ComputeIntersectionSnaps(intersections);
						ComputeVertexSnaps(segStrings);
					}

					IList ^MCIndexSnapRounder::FindInteriorIntersections(IList ^segStrings, LineIntersector ^li)
					{
						IntersectionFinderAdder ^intFinderAdder = gcnew IntersectionFinderAdder(li);
						_noder->SegmentIntersector = intFinderAdder;
						_noder->ComputeNodes(segStrings);
						return intFinderAdder->InteriorIntersections;
					}

					void MCIndexSnapRounder::ComputeIntersectionSnaps(IList ^snapPts)
					{
						for each (Object ^obj in snapPts)
						{
							Coordinate ^snapPt = safe_cast<Coordinate^>(obj);
							HotPixel ^hotPixel = gcnew HotPixel(snapPt, _scaleFactor, _li);
							_pointSnapper->Snap(hotPixel);
						}
					}

					void MCIndexSnapRounder::ComputeVertexSnaps(IList ^edges)
					{
						for each (Object ^obj in edges)
						{
							SegmentString ^edge0 = safe_cast<SegmentString^>(obj);
							ComputeVertexSnaps(edge0);
						}
					}

					void MCIndexSnapRounder::ComputeVertexSnaps(SegmentString ^e)
					{
						IList<Coordinate^> ^pts0 = e->Coordinates;
						for (int i = 0; i < pts0->Count - 1; i++)
						{
							HotPixel ^hotPixel = gcnew HotPixel(pts0[i], _scaleFactor, _li);
							bool isNodeAdded = _pointSnapper->Snap(hotPixel, e, i);
							// if a node is created for a vertex, that vertex must be noded too
							if (isNodeAdded)
							{
								e->AddIntersection(pts0[i], i);
							}
						}
					}
				}
			}
		}
	}
}
