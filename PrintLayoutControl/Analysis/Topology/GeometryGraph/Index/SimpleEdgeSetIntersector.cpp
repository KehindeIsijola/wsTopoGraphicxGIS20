using namespace System;

#include "SimpleEdgeSetIntersector.h"
#include "SegmentIntersector.h"
#include "../Edge.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{

			void SimpleEdgeSetIntersector::ComputeIntersections(IList ^edges, SegmentIntersector ^si, bool testAllSegments)
			{
				for (IEnumerator ^i0 = edges->GetEnumerator(); i0->MoveNext();)
				{
					Edge ^edge0 = safe_cast<Edge^>(i0->Current);
					for (IEnumerator ^i1 = edges->GetEnumerator(); i1->MoveNext();)
					{
						Edge ^edge1 = safe_cast<Edge^>(i1->Current);
						if (testAllSegments || edge0 != edge1)
						{
							ComputeIntersects(edge0, edge1, si);
						}
					}
				}
			}

			void SimpleEdgeSetIntersector::ComputeIntersections(IList ^edges0, IList ^edges1, SegmentIntersector ^si)
			{
				for (IEnumerator ^i0 = edges0->GetEnumerator(); i0->MoveNext();)
				{
					Edge ^edge0 = safe_cast<Edge^>(i0->Current);
					for (IEnumerator ^i1 = edges1->GetEnumerator(); i1->MoveNext();)
					{
						Edge ^edge1 = safe_cast<Edge^>(i1->Current);
							ComputeIntersects(edge0, edge1, si);
					}
				}
			}

			void SimpleEdgeSetIntersector::ComputeIntersects(Edge ^e0, Edge ^e1, SegmentIntersector ^si)
			{
				IList<Coordinate^> ^pts0 = e0->Coordinates;
				IList<Coordinate^> ^pts1 = e1->Coordinates;
				for (int i0 = 0; i0 < pts0->Count - 1; i0++)
				{
					for (int i1 = 0; i1 < pts1->Count - 1; i1++)
					{
						si->AddIntersections(e0, i0, e1, i1);
					}
				}
			}
		}
	}
}
