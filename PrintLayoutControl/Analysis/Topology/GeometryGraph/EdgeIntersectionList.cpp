using namespace System;

#include "EdgeIntersectionList.h"
#include "Edge.h"
#include "EdgeIntersection.h"
#include "Label.h"

using namespace System::Collections;
using namespace System::IO;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{

		EdgeIntersectionList::EdgeIntersectionList(Edge ^edge)
		{
			_edge = edge;
		}

		int EdgeIntersectionList::Count::get()
		{
			return _nodeMap->Count;
		}

		void EdgeIntersectionList::Add(Coordinate ^intPt, int segmentIndex, double dist)
		{
			EdgeIntersection ^eiNew = gcnew EdgeIntersection(intPt, segmentIndex, dist);
			EdgeIntersection ^ei = safe_cast<EdgeIntersection^>(_nodeMap[eiNew]);
			if (ei != nullptr)
			{
				return;
			}
			_nodeMap->Add(eiNew, eiNew);
			return;
		}

		IEnumerator ^EdgeIntersectionList::GetEnumerator()
		{
			return _nodeMap->Values->GetEnumerator();
		}

		bool EdgeIntersectionList::IsIntersection(Coordinate ^pt)
		{
			for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				EdgeIntersection ^ei = safe_cast<EdgeIntersection^>(it->Current);
				if (ei->Coordinate->Equals(pt))
				{
					return true;
				}
			}
			return false;
		}

		void EdgeIntersectionList::AddEndpoints()
		{
			int maxSegIndex = _edge->Points->Count - 1;
			Add(_edge->Points[0], 0, 0.0);
			Add(_edge->Points[maxSegIndex], maxSegIndex, 0.0);
		}

		void EdgeIntersectionList::AddSplitEdges(IList ^edgeList)
		{
			// ensure that the list has entries for the first and last point of the edge
			AddEndpoints();

			IEnumerator ^it = GetEnumerator();
			it->MoveNext();
			// there should always be at least two entries in the list
			EdgeIntersection ^eiPrev = safe_cast<EdgeIntersection^>(it->Current);
			while (it->MoveNext())
			{
				EdgeIntersection ^ei = safe_cast<EdgeIntersection^>(it->Current);
				Edge ^newEdge = CreateSplitEdge(eiPrev, ei);
				edgeList->Add(newEdge);

				eiPrev = ei;
			}
		}

		Edge ^EdgeIntersectionList::CreateSplitEdge(EdgeIntersection ^ei0, EdgeIntersection ^ei1)
		{
			int npts = ei1->SegmentIndex - ei0->SegmentIndex + 2;
			Coordinate ^lastSegStartPt = _edge->Points[ei1->SegmentIndex];
			// if the last intersection point is not equal to the its segment start pt,
			// add it to the points list as well.
			// (This check is needed because the distance metric is not totally reliable!)
			// The check for point equality is 2D only - Z values are ignored
			bool useIntPt1 = ei1->Distance > 0.0 || !ei1->Coordinate->Equals2D(lastSegStartPt);
			if (!useIntPt1)
			{
				npts--;
			}

			array<Coordinate^> ^pts = gcnew array<Coordinate^>(npts);
			int ipt = 0;
			pts[ipt++] = gcnew Coordinate(ei0->Coordinate);
			for (int i = ei0->SegmentIndex + 1; i <= ei1->SegmentIndex; i++)
			{
				pts[ipt++] = _edge->Points[i];
			}

			if (useIntPt1)
			{
				pts[ipt] = ei1->Coordinate;
			}
			return gcnew Edge(pts, gcnew Label(_edge->Label));
		}

		void EdgeIntersectionList::Write(StreamWriter ^outstream)
		{
			outstream->WriteLine("Intersections:");
			for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
			{
				EdgeIntersection ^ei = safe_cast<EdgeIntersection^>(it->Current);
				ei->Write(outstream);
			}
		}
	}
}
