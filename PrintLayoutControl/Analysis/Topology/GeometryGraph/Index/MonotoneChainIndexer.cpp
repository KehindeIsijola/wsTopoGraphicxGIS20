#include "MonotoneChainIndexer.h"
#include "../QuadrantOp.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{

			array<int> ^MonotoneChainIndexer::ToIntArray(IList ^list)
			{
				array<int> ^array_Renamed = gcnew array<int>(list->Count);
				for (int i = 0; i < array_Renamed->Length; i++)
				{
					array_Renamed[i] = Convert::ToInt32(list[i]);
				}
				return array_Renamed;
			}

			array<int> ^MonotoneChainIndexer::GetChainStartIndices(IList<Coordinate^> ^pts)
			{
				// find the startpoint (and endpoints) of all monotone chains in this edge
				int start = 0;
				IList ^startIndexList = gcnew ArrayList();
				startIndexList->Add(start);
				do
				{
					int last = FindChainEnd(pts, start);
					startIndexList->Add(last);
					start = last;
				} while (start < pts.Count - 1);
				// copy list to an array of ints, for efficiency
				array<int> ^startIndex = ToIntArray(startIndexList);
				return startIndex;
			}

			int MonotoneChainIndexer::FindChainEnd(IList<Coordinate^> ^pts, int start)
			{
				// determine quadrant for chain
				int chainQuad = QuadrantOp::Quadrant(pts[start], pts[start + 1]);
				int last = start + 1;
				while (last < pts->Count)
				{
					// compute quadrant for next possible segment in chain
					int quad = QuadrantOp::Quadrant(pts[last - 1], pts[last]);
					if (quad != chainQuad)
					{
						break;
					}
					last++;
				}
				return last - 1;
			}
		}
	}
}
