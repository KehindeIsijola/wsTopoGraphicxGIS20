#include "IntersectionAdder.h"
#include "SegmentString.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Index::Chain;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				bool IntersectionAdder::IsAdjacentSegments(int i1, int i2)
				{
					return Math::Abs(i1 - i2) == 1;
				}

				IntersectionAdder::IntersectionAdder(LineIntersector ^li)
				{
					_li = li;
				}

				LineIntersector ^IntersectionAdder::LineIntersector::get()
				{
					return _li;
				}

				bool IntersectionAdder::HasIntersection::get()
				{
					return _hasIntersection;
				}

				bool IntersectionAdder::HasProperIntersection::get()
				{
					return _hasProper;
				}

				bool IntersectionAdder::HasProperInteriorIntersection::get()
				{
					return _hasProperInterior;
				}

				bool IntersectionAdder::HasInteriorIntersection::get()
				{
					return _hasInterior;
				}

				bool IntersectionAdder::IsTrivialIntersection(SegmentString ^e0, int segIndex0, SegmentString ^e1, int segIndex1)
				{
					if (e0 == e1)
					{
						if (_li->IntersectionNum == 1)
						{
							if (IsAdjacentSegments(segIndex0, segIndex1))
							{
								return true;
							}
							if (e0->IsClosed)
							{
								int maxSegIndex = e0->Count - 1;
								if ((segIndex0 == 0 && segIndex1 == maxSegIndex) || (segIndex1 == 0 && segIndex0 == maxSegIndex))
								{
										return true;
								}
							}
						}
					}
					return false;
				}

				void IntersectionAdder::ProcessIntersections(SegmentString ^e0, int segIndex0, SegmentString ^e1, int segIndex1)
				{
					if (e0 == e1 && segIndex0 == segIndex1)
					{
						return;
					}

					_numTests++;
					Coordinate ^p00 = e0->Coordinates[segIndex0];
					Coordinate ^p01 = e0->Coordinates[segIndex0 + 1];
					Coordinate ^p10 = e1->Coordinates[segIndex1];
					Coordinate ^p11 = e1->Coordinates[segIndex1 + 1];

					_li->ComputeIntersection(p00, p01, p10, p11);
					if (!_li->HasIntersection)
					{
						return;
					}
					_numIntersections++;
					if (_li->IsInteriorIntersection())
					{
						NumInteriorIntersections++;
						_hasInterior = true;
					}
					// if the segments are adjacent they have at least one trivial intersection,
					// the shared endpoint.  Don't bother adding it if it is the
					// only intersection.
					if (IsTrivialIntersection(e0, segIndex0, e1, segIndex1))
					{
						return;
					}
					_hasIntersection = true;
					e0->AddIntersections(_li, segIndex0);
					e1->AddIntersections(_li, segIndex1);
					if (!_li->IsProper)
					{
						return;
					}
					_numProperIntersections++;
					_hasProper = true;
					_hasProperInterior = true;
				}
			}
		}
	}
}
