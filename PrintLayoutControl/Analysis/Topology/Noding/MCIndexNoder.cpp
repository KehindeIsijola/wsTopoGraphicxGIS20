#include "MCIndexNoder.h"
#include "ISegmentIntersector.h"
#include "SegmentString.h"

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

				MCIndexNoder::MCIndexNoder()
				{
				}

				MCIndexNoder::MCIndexNoder(ISegmentIntersector ^segInt) : SinglePassNoder(segInt)
				{
				}

				IList ^MCIndexNoder::MonotoneChains::get()
				{
					return monoChains;
				}

				ISpatialIndex ^MCIndexNoder::Index::get()
				{
					return index;
				}

				IList ^MCIndexNoder::GetNodedSubstrings()
				{
					return SegmentString::GetNodedSubstrings(nodedSegStrings);
				}

				void MCIndexNoder::ComputeNodes(IList ^inputSegStrings)
				{
					nodedSegStrings = inputSegStrings;
					for each (Object ^obj in inputSegStrings)
					{
						Add(safe_cast<SegmentString^>(obj));
					}
					IntersectChains();
				}

				void MCIndexNoder::IntersectChains()
				{
					MonotoneChainOverlapAction ^overlapAction = gcnew SegmentOverlapAction(SegmentIntersector);
					for each (Object ^obj in monoChains)
					{
						MonotoneChain ^queryChain = safe_cast<MonotoneChain^>(obj);
						IList ^overlapChains = index->Query(queryChain->Envelope);
						for each (Object ^j in overlapChains)
						{
							MonotoneChain ^testChain = safe_cast<MonotoneChain^>(j);
							/*
							 * following test makes sure we only compare each pair of chains once
							 * and that we don't compare a chain to itself
							 */
							if (testChain->Id > queryChain->Id)
							{
								queryChain->ComputeOverlaps(testChain, overlapAction);
								nOverlaps++;
							}
						}
					}
				}

				void MCIndexNoder::Add(SegmentString ^segStr)
				{
					IList ^segChains = MonotoneChainBuilder::GetChains(segStr->Coordinates, segStr);
					for each (Object ^obj in segChains)
					{
						MonotoneChain ^mc = safe_cast<MonotoneChain^>(obj);
						mc->Id = idCounter++;
						index->Insert(mc->Envelope, mc);
						monoChains->Add(mc);
					}
				}

				MCIndexNoder::SegmentOverlapAction::SegmentOverlapAction(ISegmentIntersector ^si)
				{
					this->si = si;
				}

				void MCIndexNoder::SegmentOverlapAction::Overlap(MonotoneChain ^mc1, int start1, MonotoneChain ^mc2, int start2)
				{
					SegmentString ^ss1 = safe_cast<SegmentString^>(mc1->Context);
					SegmentString ^ss2 = safe_cast<SegmentString^>(mc2->Context);
					si->ProcessIntersections(ss1, start1, ss2, start2);
				}
			}
		}
	}
}
