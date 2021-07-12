using namespace System;

#include "TaggedLineStringSimplifier.h"
#include "LineSegmentIndex.h"
#include "TaggedLineString.h"
#include "TaggedLineSegment.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Algorithm;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{

				TaggedLineStringSimplifier::TaggedLineStringSimplifier(LineSegmentIndex ^inputIndex, LineSegmentIndex ^outputIndex)
				{
					_inputIndex = inputIndex;
					_outputIndex = outputIndex;
				}

				double TaggedLineStringSimplifier::DistanceTolerance::get()
				{
					return _distanceTolerance;
				}

				void TaggedLineStringSimplifier::DistanceTolerance::set(double value)
				{
					_distanceTolerance = value;
				}

				void TaggedLineStringSimplifier::Simplify(TaggedLineString ^line)
				{
					_line = line;
					_linePts = line->ParentCoordinates;
					SimplifySection(0, _linePts->Count - 1, 0);
				}

				void TaggedLineStringSimplifier::SimplifySection(int i, int j, int depth)
				{
					depth += 1;
					array<int> ^sectionIndex = gcnew array<int>(2);
					if ((i + 1) == j)
					{
						LineSegment ^newSeg = _line->GetSegment(i);
						_line->AddToResult(newSeg);
						// leave this segment in the input index, for efficiency
						return;
					}

					array<double> ^distance = gcnew array<double>(1);
					int furthestPtIndex = FindFurthestPoint(_linePts, i, j, distance);
					bool isValidToFlatten = true;

					// must have enough points in the output line
					if (_line->ResultSize < _line->MinimumSize && depth < 2)
					{
						isValidToFlatten = false;
					}
					// flattening must be less than distanceTolerance
					if (distance[0] > DistanceTolerance)
					{
						isValidToFlatten = false;
					}
					// test if flattened section would cause intersection
					LineSegment ^candidateSeg = gcnew LineSegment();
					candidateSeg->P0 = _linePts[i];
					candidateSeg->P1 = _linePts[j];
					sectionIndex[0] = i;
					sectionIndex[1] = j;
					if (HasBadIntersection(_line, sectionIndex, candidateSeg))
					{
						isValidToFlatten = false;
					}

					if (isValidToFlatten)
					{
						LineSegment ^newSeg = Flatten(i, j);
						_line->AddToResult(newSeg);
						return;
					}
					SimplifySection(i, furthestPtIndex, depth);
					SimplifySection(furthestPtIndex, j, depth);
				}

				int TaggedLineStringSimplifier::FindFurthestPoint(IList<Coordinate^> ^pts, int i, int j, array<double> ^maxDistance)
				{
					LineSegment ^seg = gcnew LineSegment();
					seg->P0 = pts[i];
					seg->P1 = pts[j];
					double maxDist = -1.0;
					int maxIndex = i;
					for (int k = i + 1; k < j; k++)
					{
						Coordinate ^midPt = pts[k];
						double distance = seg->Distance(midPt);
						if (distance > maxDist)
						{
							maxDist = distance;
							maxIndex = k;
						}
					}
					maxDistance[0] = maxDist;
					return maxIndex;
				}

				LineSegment ^TaggedLineStringSimplifier::Flatten(int start, int end)
				{
					// make a new segment for the simplified point
					Coordinate ^p0 = _linePts[start];
					Coordinate ^p1 = _linePts[end];
					LineSegment ^newSeg = gcnew LineSegment(p0, p1);
					// update the indexes
					Remove(_line, start, end);
					_outputIndex->Add(newSeg);
					return newSeg;
				}

				bool TaggedLineStringSimplifier::HasBadIntersection(TaggedLineString ^parentLine, array<int> ^sectionIndex, LineSegment ^candidateSeg)
				{
					if (HasBadOutputIntersection(candidateSeg))
					{
						return true;
					}
					if (HasBadInputIntersection(parentLine, sectionIndex, candidateSeg))
					{
						return true;
					}
					return false;
				}

				bool TaggedLineStringSimplifier::HasBadOutputIntersection(LineSegment ^candidateSeg)
				{
					IList ^querySegs = _outputIndex->Query(candidateSeg);
					for (IEnumerator ^i = querySegs->GetEnumerator(); i->MoveNext();)
					{
						LineSegment ^querySeg = safe_cast<LineSegment^>(i->Current);
						if (HasInteriorIntersection(querySeg, candidateSeg))
						{
							return true;
						}
					}
					return false;
				}

				bool TaggedLineStringSimplifier::HasBadInputIntersection(TaggedLineString ^parentLine, array<int> ^sectionIndex, LineSegment ^candidateSeg)
				{
					IList ^querySegs = _inputIndex->Query(candidateSeg);
					for (IEnumerator ^i = querySegs->GetEnumerator(); i->MoveNext();)
					{
						TaggedLineSegment ^querySeg = safe_cast<TaggedLineSegment^>(i->Current);
						if (HasInteriorIntersection(querySeg, candidateSeg))
						{
							if (IsInLineSection(parentLine, sectionIndex, querySeg))
							{
								continue;
							}
							return true;
						}
					}
					return false;
				}

				bool TaggedLineStringSimplifier::IsInLineSection(TaggedLineString ^line, array<int> ^sectionIndex, TaggedLineSegment ^seg)
				{
					// not in this line
					if (seg->Parent != line->Parent)
					{
						return false;
					}
					int segIndex = seg->Index;
					if (segIndex >= sectionIndex[0] && segIndex < sectionIndex[1])
					{
						return true;
					}
					return false;
				}

				bool TaggedLineStringSimplifier::HasInteriorIntersection(LineSegment ^seg0, LineSegment ^seg1)
				{
					Li->ComputeIntersection(seg0->CP0, seg0->cP1, seg1->CP0, seg1->cP1);
					return Li->IsInteriorIntersection();
				}

				void TaggedLineStringSimplifier::Remove(TaggedLineString ^line, int start, int end)
				{
					for (int i = start; i < end; i++)
					{
						TaggedLineSegment ^seg = line->GetSegment(i);
						_inputIndex->Remove(seg);
					}
				}
			}
		}
	}
}
