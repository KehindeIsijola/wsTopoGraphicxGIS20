using namespace System;

#include "SIRtreePointInRing.h"
#include "RobustDeterminant.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Index::Strtree;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				SIRtreePointInRing::SIRtreePointInRing(LinearRing ^ring)
				{
					_ring = ring;
					BuildIndex();
				}

				void SIRtreePointInRing::BuildIndex()
				{
					_sirTree = gcnew SIRtree();
					IList<Coordinate^> ^pts = _ring->Coordinates;
					for (int i = 1; i < pts->Count; i++)
					{
						if (pts[i - 1]->Equals(pts[i]))
						{
							continue;
						}
						LineSegment ^seg = gcnew LineSegment(pts[i - 1], pts[i]);
						_sirTree->Insert(seg->P0.Y, seg->P1.Y, seg);
					}
				}

				bool SIRtreePointInRing::IsInside(Coordinate ^pt)
				{
					_crossings = 0;

					// test all segments intersected by vertical ray at pt
					IList ^segs = _sirTree->Query(pt->Y);

					for (IEnumerator ^i = segs->GetEnumerator(); i->MoveNext();)
					{
						LineSegment ^seg = safe_cast<LineSegment^>(i->Current);
						TestLineSegment(pt, seg);
					}

					/*
					*  p is inside if number of crossings is odd.
					*/
					if ((_crossings % 2) == 1)
					{
						return true;
					}
					return false;
				}

				void SIRtreePointInRing::TestLineSegment(Coordinate ^p, LineSegment ^seg)
				{
					/*
					*  Test if segment crosses ray from test point in positive x direction.
					*/
					Coordinate ^p1 = seg->CP0;
					Coordinate ^p2 = seg->cP1;
					double x1 = p1->X - p->X;
					double y1 = p1->Y - p->Y;
					double x2 = p2->X - p->X;
					double y2 = p2->Y - p->Y;

					if (((y1 > 0) && (y2 <= 0)) || ((y2 > 0) && (y1 <= 0)))
					{
						/*
						*  segment straddles x axis, so compute intersection.
						*/
						double xInt = RobustDeterminant::SignOfDet2x2(x1, y1, x2, y2) / (y2 - y1); // x intersection of segment with ray

						/*
						*  crosses ray if strictly positive intersection.
						*/
						if (0.0 < xInt)
						{
							_crossings++;
						}
					}
				}
			}
		}
	}
}
