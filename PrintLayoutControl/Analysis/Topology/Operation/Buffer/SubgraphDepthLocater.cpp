#include "SubgraphDepthLocater.h"
#include "BufferSubgraph.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Buffer
				{

					SubgraphDepthLocater::SubgraphDepthLocater(IList ^subgraphs)
					{
						_subgraphs = subgraphs;
					}

					int SubgraphDepthLocater::GetDepth(Coordinate ^p)
					{
						ArrayList ^stabbedSegments = gcnew ArrayList(FindStabbedSegments(p));
						// if no segments on stabbing line subgraph must be outside all others.
						if (stabbedSegments->Count == 0)
						{
							return 0;
						}
						stabbedSegments->Sort();
						DepthSegment ^ds = safe_cast<DepthSegment^>(stabbedSegments[0]);
						return ds->LeftDepth;
					}

					IList ^SubgraphDepthLocater::FindStabbedSegments(Coordinate ^stabbingRayLeftPt)
					{
						IList ^stabbedSegments = gcnew ArrayList();
						IEnumerator ^i = _subgraphs->GetEnumerator();
						while (i->MoveNext())
						{
							BufferSubgraph ^bsg = safe_cast<BufferSubgraph^>(i->Current);
							FindStabbedSegments(stabbingRayLeftPt, bsg->DirectedEdges, stabbedSegments);
						}
						return stabbedSegments;
					}

					void SubgraphDepthLocater::FindStabbedSegments(Coordinate ^stabbingRayLeftPt, IEnumerable ^dirEdges, IList ^stabbedSegments)
					{
						/*
						* Check all forward DirectedEdges only.  This is still general,
						* because each Edge has a forward DirectedEdge.
						*/
						IEnumerator ^i = dirEdges->GetEnumerator();
						while (i->MoveNext())
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(i->Current);
							if (!de->IsForward)
							{
								continue;
							}
							FindStabbedSegments(stabbingRayLeftPt, de, stabbedSegments);
						}
					}

					void SubgraphDepthLocater::FindStabbedSegments(Coordinate ^stabbingRayLeftPt, DirectedEdge ^dirEdge, IList ^stabbedSegments)
					{
						IList<Coordinate^> ^pts = dirEdge->Edge->Coordinates;
						for (int i = 0; i < pts->Count - 1; i++)
						{
							_seg->P0 = pts[i];
							_seg->P1 = pts[i + 1];
							// ensure segment always points upwards
							if (_seg->P0.Y > _seg->P1.Y)
							{
								_seg->Reverse();
							}

							// skip segment if it is left of the stabbing line
							double maxx = Math::Max(_seg->P0.X, _seg->P1.X);
							if (maxx < stabbingRayLeftPt->X)
							{
								continue;
							}

							// skip horizontal segments (there will be a non-horizontal one carrying the same depth info
							if (_seg->IsHorizontal)
							{
								continue;
							}

							// skip if segment is above or below stabbing line
							if (stabbingRayLeftPt->Y < _seg->P0.Y || stabbingRayLeftPt->Y > _seg->P1.Y)
							{
								continue;
							}

							// skip if stabbing ray is right of the segment
							if (CGAlgorithms::ComputeOrientation(_seg->CP0, _seg->cP1, stabbingRayLeftPt) == CGAlgorithms::Right)
							{
								continue;
							}

							// stabbing line cuts this segment, so record it
							int depth = dirEdge->GetDepth(Positions::Left);
							// if segment direction was flipped, use RHS depth instead
							if (!_seg->P0->Equals(pts[i]))
							{
								depth = dirEdge->GetDepth(Positions::Right);
							}
							DepthSegment ^ds = gcnew DepthSegment(_seg, depth);
							stabbedSegments->Add(ds);
						}
					}

					int SubgraphDepthLocater::DepthSegment::LeftDepth::get()
					{
						return _leftDepth;
					}

					SubgraphDepthLocater::DepthSegment::DepthSegment(ILineSegmentBase ^seg, int depth)
					{
						// input seg is assumed to be normalized
						_upwardSeg = gcnew LineSegment(seg);
						_leftDepth = depth;
					}

					int SubgraphDepthLocater::DepthSegment::CompareTo(Object ^obj)
					{
						DepthSegment ^other = safe_cast<DepthSegment^>(obj);

						/*
						* try and compute a determinate orientation for the segments.
						* Test returns 1 if other is left of this (i.e. this > other)
						*/
						int orientIndex = _upwardSeg->OrientationIndex(other->_upwardSeg);

						/*
						* If comparison between this and other is indeterminate,
						* try the opposite call order.
						* orientationIndex value is 1 if this is left of other,
						* so have to flip sign to get proper comparison value of
						* -1 if this is leftmost
						*/
						if (orientIndex == 0)
						{
							orientIndex = -1 * other->_upwardSeg->OrientationIndex(_upwardSeg);
						}

						// if orientation is determinate, return it
						if (orientIndex != 0)
						{
							return orientIndex;
						}

						// otherwise, segs must be collinear - sort based on minimum X value
						return CompareX(_upwardSeg, other->_upwardSeg);
					}

					int SubgraphDepthLocater::DepthSegment::CompareX(LineSegment ^seg0, ILineSegmentBase ^seg1)
					{
						int compare0 = seg0->CP0->CompareTo(seg1->P0);
						if (compare0 != 0)
						{
							return compare0;
						}
						return seg0->cP1->CompareTo(seg1->P1);

					}
				}
			}
		}
	}
}
