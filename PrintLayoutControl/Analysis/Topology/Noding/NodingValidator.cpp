#include "NodingValidator.h"
#include "SegmentString.h"

using namespace System;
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
			namespace Noding
			{

				NodingValidator::NodingValidator(IList ^segStrings)
				{
					_segStrings = segStrings;
				}

				void NodingValidator::CheckValid()
				{
					CheckEndPtVertexIntersections();
					CheckInteriorIntersections();
					CheckCollapses();
				}

				void NodingValidator::CheckCollapses()
				{
					for each (Object ^obj in _segStrings)
					{
						SegmentString ^ss = safe_cast<SegmentString^>(obj);
						CheckCollapses(ss);
					}
				}

				void NodingValidator::CheckCollapses(SegmentString ^ss)
				{
					IList<Coordinate^> ^pts = ss->Coordinates;
					for (int i = 0; i < pts->Count - 2; i++)
					{
						CheckCollapse(pts[i], pts[i + 1], pts[i + 2]);
					}
				}

				void NodingValidator::CheckCollapse(Coordinate ^p0, Coordinate ^p1, Coordinate ^p2)
				{
					if (p0->Equals(p2))
					{
						throw gcnew Exception("found non-noded collapse at: " + p0 + ", " + p1 + " " + p2);
					}
				}

				void NodingValidator::CheckInteriorIntersections()
				{
					for each (Object ^obj0 in _segStrings)
					{
						SegmentString ^ss0 = safe_cast<SegmentString^>(obj0);
						for each (Object ^obj1 in _segStrings)
						{
							SegmentString ^ss1 = safe_cast<SegmentString^>(obj1);
							CheckInteriorIntersections(ss0, ss1);
						}
					}
				}

				void NodingValidator::CheckInteriorIntersections(SegmentString ^ss0, SegmentString ^ss1)
				{
					IList<Coordinate^> ^pts0 = ss0->Coordinates;
					IList<Coordinate^> ^pts1 = ss1->Coordinates;
					for (int i0 = 0; i0 < pts0->Count - 1; i0++)
					{
						for (int i1 = 0; i1 < pts1->Count - 1; i1++)
						{
							CheckInteriorIntersections(ss0, i0, ss1, i1);
						}
					}
				}

				void NodingValidator::CheckInteriorIntersections(SegmentString ^e0, int segIndex0, SegmentString ^e1, int segIndex1)
				{
					if (e0 == e1 && segIndex0 == segIndex1)
					{
						return;
					}

					Coordinate ^p00 = e0->Coordinates[segIndex0];
					Coordinate ^p01 = e0->Coordinates[segIndex0 + 1];
					Coordinate ^p10 = e1->Coordinates[segIndex1];
					Coordinate ^p11 = e1->Coordinates[segIndex1 + 1];

					_li->ComputeIntersection(p00, p01, p10, p11);
					if (_li->HasIntersection)
					{
						if (_li->IsProper || HasInteriorIntersection(_li, p00, p01) || HasInteriorIntersection(_li, p10, p11))
						{
							throw gcnew Exception("found non-noded intersection at " + p00 + "-" + p01 + " and " + p10 + "-" + p11);
						}
					}
				}

				bool NodingValidator::HasInteriorIntersection(LineIntersector ^li, Coordinate ^p0, Coordinate ^p1)
				{
					for (int i = 0; i < li->IntersectionNum; i++)
					{
						Coordinate ^intPt = li->GetIntersection(i);
						if (!(intPt->Equals(p0) || intPt->Equals(p1)))
						{
							return true;
						}
					}
					return false;
				}

				void NodingValidator::CheckEndPtVertexIntersections()
				{
					for each (Object ^obj in _segStrings)
					{
						SegmentString ^ss = safe_cast<SegmentString^>(obj);
						IList<Coordinate^> ^pts = ss->Coordinates;
						CheckEndPtVertexIntersections(pts[0], _segStrings);
						CheckEndPtVertexIntersections(pts[pts->Count - 1], _segStrings);
					}
				}

				void NodingValidator::CheckEndPtVertexIntersections(Coordinate ^testPt, IList ^segStrings)
				{
					for each (Object ^obj in segStrings)
					{
						SegmentString ^ss = safe_cast<SegmentString^>(obj);
						IList<Coordinate^> ^pts = ss->Coordinates;
						for (int j = 1; j < pts->Count - 1; j++)
						{
							if (pts[j]->Equals(testPt))
							{
								throw gcnew Exception("found endpt/interior pt intersection at index " + j + " :pt " + testPt);
							}
						}
					}
				}
			}
		}
	}
}
