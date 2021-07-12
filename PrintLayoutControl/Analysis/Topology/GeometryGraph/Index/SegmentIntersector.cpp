#include "SegmentIntersector.h"
#include "../Edge.h"
#include "../Node.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{

			bool SegmentIntersector::IsAdjacentSegments(int i1, int i2)
			{
				return Math::Abs(i1 - i2) == 1;
			}

			SegmentIntersector::SegmentIntersector(LineIntersector ^li, bool includeProper, bool recordIsolated)
			{
				this->li = li;
				this->includeProper = includeProper;
				this->recordIsolated = recordIsolated;
			}

			void SegmentIntersector::SetBoundaryNodes(ICollection ^bdyNodes0, ICollection ^bdyNodes1)
			{
				bdyNodes = gcnew array<ICollection^>(2);
				bdyNodes[0] = bdyNodes0;
				bdyNodes[1] = bdyNodes1;
			}

			Coordinate ^SegmentIntersector::ProperIntersectionPoint::get()
			{
				return properIntersectionPoint;
			}

			bool SegmentIntersector::HasIntersection::get()
			{
				return hasIntersection;
			}

			bool SegmentIntersector::HasProperIntersection::get()
			{
				return hasProper;
			}

			bool SegmentIntersector::HasProperInteriorIntersection::get()
			{
				return hasProperInterior;
			}

			bool SegmentIntersector::IsTrivialIntersection(Edge ^e0, int segIndex0, Edge ^e1, int segIndex1)
			{
				if (Object::ReferenceEquals(e0, e1))
				{
					if (li->IntersectionNum == 1)
					{
						if (IsAdjacentSegments(segIndex0, segIndex1))
						{
							return true;
						}
						if (e0->IsClosed)
						{
							int maxSegIndex = e0->NumPoints - 1;
							if ((segIndex0 == 0 && segIndex1 == maxSegIndex) || (segIndex1 == 0 && segIndex0 == maxSegIndex))
							{
									return true;
							}
						}
					}
				}
				return false;
			}

			void SegmentIntersector::AddIntersections(Edge ^e0, int segIndex0, Edge ^e1, int segIndex1)
			{
				// if (e0 == e1 && segIndex0 == segIndex1) 
				if (Object::ReferenceEquals(e0, e1) && segIndex0 == segIndex1)
				{
					return; // Diego Guidi say's: Avoid overload equality, i use references equality, otherwise TOPOLOGY ERROR!
				}

				numTests++;
				Coordinate ^p00 = e0->Coordinates[segIndex0];
				Coordinate ^p01 = e0->Coordinates[segIndex0 + 1];
				Coordinate ^p10 = e1->Coordinates[segIndex1];
				Coordinate ^p11 = e1->Coordinates[segIndex1 + 1];
				li->ComputeIntersection(p00, p01, p10, p11);
				/*
				 *  Always record any non-proper intersections.
				 *  If includeProper is true, record any proper intersections as well.
				 */
				if (li->HasIntersection)
				{
					if (recordIsolated)
					{
						e0->Isolated = false;
						e1->Isolated = false;
					}
					numIntersections++;
					// if the segments are adjacent they have at least one trivial intersection,
					// the shared endpoint.  Don't bother adding it if it is the
					// only intersection.
					if (!IsTrivialIntersection(e0, segIndex0, e1, segIndex1))
					{
						hasIntersection = true;
						if (includeProper || !li->IsProper)
						{
							e0->AddIntersections(li, segIndex0, 0);
							e1->AddIntersections(li, segIndex1, 1);
						}
						if (li->IsProper)
						{
							properIntersectionPoint = safe_cast<Coordinate^>(li->GetIntersection(0)->Clone());
							hasProper = true;
							if (!IsBoundaryPoint(li, bdyNodes))
							{
								hasProperInterior = true;
							}
						}
					}
				}
			}

			bool SegmentIntersector::IsBoundaryPoint(LineIntersector ^li, array<ICollection^> ^bdyNodes)
			{
				if (bdyNodes == nullptr)
				{
					return false;
				}
				if (IsBoundaryPoint(li, bdyNodes[0]))
				{
					return true;
				}
				if (IsBoundaryPoint(li, bdyNodes[1]))
				{
					return true;
				}
				return false;
			}

			bool SegmentIntersector::IsBoundaryPoint(LineIntersector ^li, ICollection ^bdyNodes)
			{
				for (IEnumerator ^i = bdyNodes->GetEnumerator(); i->MoveNext();)
				{
					Node ^node = safe_cast<Node^>(i->Current);
					Coordinate ^pt = node->Coordinate;
					if (li->IsIntersection(pt))
					{
						return true;
					}
				}
				return false;
			}
		}
	}
}
