#include "MCPointInRing.h"
#include "RobustDeterminant.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Index::Bintree;
using namespace MapWindow::Analysis::Topology::Index::Chain;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				McPointInRing::McSelecter::McSelecter(McPointInRing ^container, Coordinate ^p)
				{
					_container = container;
					_p = p;
				}

				void McPointInRing::McSelecter::Select(LineSegment ^ls)
				{
					_container->TestLineSegment(_p, ls);
				}

				McPointInRing::McPointInRing(ILinearRing ^ring)
				{
					_ring = ring;
					BuildIndex();
				}

				void McPointInRing::BuildIndex()
				{
					_tree = gcnew Bintree();

					IList<Coordinate^> ^pts = CoordinateArrays::RemoveRepeatedPoints(_ring->Coordinates);
					IList ^mcList = MonotoneChainBuilder::GetChains(pts);

					for (int i = 0; i < mcList->Count; i++)
					{
						MonotoneChain ^mc = safe_cast<MonotoneChain^>(mcList[i]);
						Envelope ^mcEnv = mc->Envelope;
						_interval->Min = mcEnv->Minimum.Y;
						_interval->Max = mcEnv->Maximum.Y;
						_tree->Insert(_interval, mc);
					}
				}

				bool McPointInRing::IsInside(Coordinate ^pt)
				{
					_crossings = 0;

					// test all segments intersected by ray from pt in positive x direction
					Envelope ^rayEnv = gcnew Envelope(Double::NegativeInfinity, Double::PositiveInfinity, pt->Y, pt->Y);
					_interval->Min = pt->Y;
					_interval->Max = pt->Y;
					IList ^segs = _tree->Query(_interval);

					McSelecter ^mcSelecter = gcnew McSelecter(this, pt);
					for (IEnumerator ^i = segs->GetEnumerator(); i->MoveNext();)
					{
						MonotoneChain ^mc = safe_cast<MonotoneChain^>(i->Current);
						TestMonotoneChain(rayEnv, mcSelecter, mc);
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

				void McPointInRing::TestMonotoneChain(IEnvelope ^rayEnv, MonotoneChainSelectAction ^mcSelecter, MonotoneChain ^mc)
				{
					mc->Select(rayEnv, mcSelecter);
				}

				void McPointInRing::TestLineSegment(Coordinate ^p, ILineSegmentBase ^seg)
				{
					/*
					*  Test if segment crosses ray from test point in positive x direction.
					*/
					Coordinate ^p1 = seg->P0;
					Coordinate ^p2 = seg->P1;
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
