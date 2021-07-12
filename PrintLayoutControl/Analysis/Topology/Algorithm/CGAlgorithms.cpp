#include "CGAlgorithms.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				int CGAlgorithms::OrientationIndex(Coordinate ^p1, Coordinate ^p2, Coordinate ^q)
				{
					// travelling along p1->p2, turn counter clockwise to get to q return 1,
					// travelling along p1->p2, turn clockwise to get to q return -1,
					// p1, p2 and q are colinear return 0.
					double dx1 = p2->X - p1->X;
					double dy1 = p2->Y - p1->Y;
					double dx2 = q->X - p2->X;
					double dy2 = q->Y - p2->Y;
					return RobustDeterminant::SignOfDet2x2(dx1, dy1, dx2, dy2);
				}

				bool CGAlgorithms::IsPointInRing(Coordinate ^p, Generic::IList<Coordinate^> ^ring)
				{
					int i;
					int crossings = 0; // number of segment/ray crossings
					int nPts = ring->Count;

					/*
					*  For each segment l = (i-1, i), see if it crosses ray from test point in positive x direction.
					*/
					for (i = 1; i < nPts; i++)
					{
						int i1 = i - 1; // point index; i1 = i-1
						Coordinate ^p1 = ring[i];
						Coordinate ^p2 = ring[i1];
						double x1 = p1->X - p->X; // translated coordinates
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
								crossings++;
							}
						}
					}

					/*
					*  p is inside if number of crossings is odd.
					*/
					if ((crossings % 2) == 1)
					{
						return true;
					}
					return false;
				}

				bool CGAlgorithms::IsOnLine(Coordinate ^p, Generic::IList<Coordinate^> ^pt)
				{
					LineIntersector ^lineIntersector = gcnew RobustLineIntersector();
					for (int i = 1; i < pt->Count; i++)
					{
						Coordinate ^p0 = pt[i - 1];
						Coordinate ^p1 = pt[i];
						lineIntersector->ComputeIntersection(p, p0, p1);
						if (lineIntersector->HasIntersection)
						{
							return true;
						}
					}
					return false;
				}

				bool CGAlgorithms::IsCounterClockwise(Generic::IList<Coordinate^> ^ring)
				{
					// # of points without closing endpoint
					int nPts = ring->Count - 1;

					// find highest point
					Coordinate ^hiPt = ring[0];
					int hiIndex = 0;
					for (int i = 1; i <= nPts; i++)
					{
						Coordinate ^p = ring[i];
						if (p->Y > hiPt->Y)
						{
							hiPt = p;
							hiIndex = i;
						}
					}

					// find distinct point before highest point
					int iPrev = hiIndex;
					do
					{
						iPrev = iPrev - 1;
						if (iPrev < 0)
						{
							iPrev = nPts;
						}
					} while (ring[iPrev]->Equals2D(hiPt) && iPrev != hiIndex);

					// find distinct point after highest point
					int iNext = hiIndex;
					do
					{
						iNext = (iNext + 1) % nPts;
					} while (ring[iNext]->Equals2D(hiPt) && iNext != hiIndex);

					Coordinate ^prev = gcnew Coordinate(ring[iPrev]);
					Coordinate ^next = gcnew Coordinate(ring[iNext]);

					/*
					 * This check catches cases where the ring contains an A-B-A configuration of points.
					 * This can happen if the ring does not contain 3 distinct points
					 * (including the case where the input array has fewer than 4 elements),
					 * or it contains coincident line segments.
					 */
					if (prev->Equals2D(hiPt) || next->Equals2D(hiPt) || prev->Equals2D(next))
					{
						return false;
					}

					int disc = ComputeOrientation(prev, gcnew Coordinate(hiPt), next);

					/*
					 *  If disc is exactly 0, lines are collinear.  There are two possible cases:
					 *  (1) the lines lie along the x axis in opposite directions
					 *  (2) the lines lie on top of one another
					 *
					 *  (1) is handled by checking if next is left of prev ==> CCW
					 *  (2) will never happen if the ring is valid, so don't check for it
					 *  (Might want to assert this)
					 */
					bool isCCW;
					if (disc == 0)
					{
						// poly is CCW if prev x is right of next x
						isCCW = (prev->X > next->X);
					}
					else
					{
						// if area is positive, points are ordered CCW
						isCCW = (disc > 0);
					}
					return isCCW;
				}

				int CGAlgorithms::ComputeOrientation(Coordinate ^p1, Coordinate ^p2, Coordinate ^q)
				{
					return OrientationIndex(p1, p2, q);
				}

				double CGAlgorithms::DistancePointLine(Coordinate ^p, Coordinate ^A, Coordinate ^B)
				{
					// if start == end, then use pt distance
					if (A->Equals(B))
					{
						return p->Distance(A);
					}

					// otherwise use comp.graphics.algorithms Frequently Asked Questions method
					/*(1)     	      AC dot AB
					            r =   ---------
					                  ||AB||^2
					 
								r has the following meaning:
								r=0 Point = A
								r=1 Point = B
								r<0 Point is on the backward extension of AB
								r>1 Point is on the forward extension of AB
								0<r<1 Point is interior to AB
					*/

					double r = ((p->X - A->X) * (B->X - A->X) + (p->Y - A->Y) * (B->Y - A->Y)) / ((B->X - A->X) * (B->X - A->X) + (B->Y - A->Y) * (B->Y - A->Y));

					if (r <= 0.0)
					{
						return p->Distance(A);
					}
					if (r >= 1.0)
					{
						return p->Distance(B);
					}


					/*(2)
									(Ay-Cy)(Bx-Ax)-(Ax-Cx)(By-Ay)
								s = -----------------------------
												 Curve^2
							
								Then the distance from C to Point = |s|*Curve.
					*/

					double s = ((A->Y - p->Y) * (B->X - A->X) - (A->X - p->X) * (B->Y - A->Y)) / ((B->X - A->X) * (B->X - A->X) + (B->Y - A->Y) * (B->Y - A->Y));

					return Math::Abs(s) * Math::Sqrt(((B->X - A->X) * (B->X - A->X) + (B->Y - A->Y) * (B->Y - A->Y)));
				}

				double CGAlgorithms::DistancePointLinePerpendicular(Coordinate ^p, Coordinate ^A, Coordinate ^B)
				{
					// use comp.graphics.algorithms Frequently Asked Questions method
					/*(2)
					                (Ay-Cy)(Bx-Ax)-(Ax-Cx)(By-Ay)
					            s = -----------------------------
					                             Curve^2
							
					            Then the distance from C to Point = |s|*Curve.
					*/

					double s = ((A->Y - p->Y) * (B->X - A->X) - (A->X - p->X) * (B->Y - A->Y)) / ((B->X - A->X) * (B->X - A->X) + (B->Y - A->Y) * (B->Y - A->Y));

					return Math::Abs(s) * Math::Sqrt(((B->X - A->X) * (B->X - A->X) + (B->Y - A->Y) * (B->Y - A->Y)));
				}

				double CGAlgorithms::DistanceLineLine(Coordinate ^A, Coordinate ^B, Coordinate ^C, Coordinate ^D)
				{
					// check for zero-length segments
					if (A->Equals(B))
					{
						return DistancePointLine(A,C,D);
					}
					if (C->Equals(D))
					{
						return DistancePointLine(D,A,B);
					}

					// AB and CD are line segments
					/* from comp.graphics.algo
							
						Solving the above for r and s yields
									(Ay-Cy)(Dx-Cx)-(Ax-Cx)(Dy-Cy)
								r = ----------------------------- (eqn 1)
									(Bx-Ax)(Dy-Cy)-(By-Ay)(Dx-Cx)
							
									 (Ay-Cy)(Bx-Ax)-(Ax-Cx)(By-Ay)
								s = ----------------------------- (eqn 2)
									(Bx-Ax)(Dy-Cy)-(By-Ay)(Dx-Cx)
						Let Point be the position vector of the intersection point, then
							Point=A+r(B-A) or
							Px=Ax+r(Bx-Ax)
							Py=Ay+r(By-Ay)
						By examining the values of r & s, you can also determine some other
					    limiting conditions:
							If 0<=r<=1 & 0<=s<=1, intersection exists
							r<0 or r>1 or s<0 or s>1 line segments do not intersect
							If the denominator in eqn 1 is zero, AB & CD are parallel
							If the numerator in eqn 1 is also zero, AB & CD are collinear.
							
					*/
					double r_top = (A->Y - C->Y) * (D->X - C->X) - (A->X - C->X) * (D->Y - C->Y);
					double r_bot = (B->X - A->X) * (D->Y - C->Y) - (B->Y - A->Y) * (D->X - C->X);

					double s_top = (A->Y - C->Y) * (B->X - A->X) - (A->X - C->X) * (B->Y - A->Y);
					double s_bot = (B->X - A->X) * (D->Y - C->Y) - (B->Y - A->Y) * (D->X - C->X);

					if ((r_bot == 0) || (s_bot == 0))
					{
						return Math::Min(DistancePointLine(A,C,D), Math::Min(DistancePointLine(B,C,D), Math::Min(DistancePointLine(C,A,B), DistancePointLine(D,A,B))));
					}


					double s = s_top / s_bot;
					double r = r_top / r_bot;

					if ((r < 0) || (r > 1) || (s < 0) || (s > 1))
					{
						//no intersection
						return Math::Min(DistancePointLine(A,C,D), Math::Min(DistancePointLine(B,C,D), Math::Min(DistancePointLine(C,A,B), DistancePointLine(D,A,B))));
					}

					return 0.0; //intersection exists
				}

				double CGAlgorithms::SignedArea(Generic::IList<Coordinate^> ^ring)
				{
					if (ring->Count < 3)
					{
						return 0.0;
					}

					double sum = 0.0;
					for (int i = 0; i < ring->Count - 1; i++)
					{
						double bx = ring[i]->X;
						double by = ring[i]->Y;
						double cx = ring[i + 1]->X;
						double cy = ring[i + 1]->Y;
						sum += (bx + cx) * (cy - by);
					}
					return -sum / 2.0;
				}

				double CGAlgorithms::Length(Generic::IList<Coordinate^> ^pts)
				{
					if (pts->Count < 1)
					{
						return 0.0;
					}

					double sum = 0.0;
					for (int i = 1; i < pts->Count; i++)
					{
						sum += pts[i]->Distance(pts[i - 1]);
					}

					return sum;
				}
			}
		}
	}
}
