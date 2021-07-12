#include "IteratedNoder.h"
#include "IntersectionAdder.h"
#include "MCIndexNoder.h"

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

				IteratedNoder::IteratedNoder(PrecisionModel ^pm)
				{
					li = gcnew RobustLineIntersector();
					li->PrecisionModel = pm;
				}

				int IteratedNoder::MaximumIterations::get()
				{
					return maxIter;
				}

				void IteratedNoder::MaximumIterations::set(int value)
				{
					maxIter = value;
				}

				IList ^IteratedNoder::GetNodedSubstrings()
				{
					return nodedSegStrings;
				}

				void IteratedNoder::ComputeNodes(IList ^segStrings)
				{
					array<int> ^numInteriorIntersections = gcnew array<int>(1);
					nodedSegStrings = segStrings;
					int nodingIterationCount = 0;
					int lastNodesCreated = -1;
					do
					{
					  Node(nodedSegStrings, numInteriorIntersections);
					  nodingIterationCount++;
					  int nodesCreated = numInteriorIntersections[0];

					  /*
					   * Fail if the number of nodes created is not declining.
					   * However, allow a few iterations at least before doing this
					   */       
					  if (lastNodesCreated > 0 && nodesCreated >= lastNodesCreated && nodingIterationCount > maxIter)
					  {
						throw gcnew TopologyException("Iterated noding failed to converge after " + nodingIterationCount + " iterations");
					  }
					  lastNodesCreated = nodesCreated;

					} while (lastNodesCreated > 0);
				}

				void IteratedNoder::Node(IList ^segStrings, array<int> ^numInteriorIntersections)
				{
					IntersectionAdder ^si = gcnew IntersectionAdder(li);
					MCIndexNoder ^noder = gcnew MCIndexNoder(si);
					noder->ComputeNodes(segStrings);
					nodedSegStrings = noder->GetNodedSubstrings();
					numInteriorIntersections[0] = si->NumInteriorIntersections;
				}
			}
		}
	}
}
