#include "RobustLineIntersector.h"

//using namespace System;
//using namespace System::Collections;
//using namespace System::Diagnostics;
//using namespace System::Text;
//using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
//using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				RobustLineIntersector::RobustLineIntersector()
				{
				}

				void RobustLineIntersector::ComputeIntersection(Coordinate ^p, Coordinate ^p1, Coordinate ^p2)
				{
					IsProper = false;
					// do between check first, since it is faster than the orientation test
					if (Envelope::Intersects(p1, p2, p))
					{
						if ((CGAlgorithms::OrientationIndex(p1, p2, p) == 0) && (CGAlgorithms::OrientationIndex(p2, p1, p) == 0))
						{
							IsProper = true;
							if (p->Equals(p1) || p->Equals(p2))
							{
								IsProper = false;
							}
							Result = IntersectionTypes::PointIntersection;
							return;
						}
					}
					Result = IntersectionTypes::NoIntersection;
				}

				IntersectionTypes RobustLineIntersector::ComputeIntersect(Coordinate ^p1, Coordinate ^p2, Coordinate ^q1, Coordinate ^q2)
				{
					IsProper = false;

					// first try a fast test to see if the envelopes of the lines intersect
					if (!Envelope::Intersects(p1, p2, q1, q2))
					{
						return IntersectionTypes::NoIntersection;
					}

					// for each endpoint, compute which side of the other segment it lies
					// if both endpoints lie on the same side of the other segment,
					// the segments do not intersect
					int Pq1 = CGAlgorithms::OrientationIndex(p1, p2, q1);
					int Pq2 = CGAlgorithms::OrientationIndex(p1, p2, q2);

					if ((Pq1 > 0 && Pq2 > 0) || (Pq1 < 0 && Pq2 < 0))
					{
						return IntersectionTypes::NoIntersection;
					}

					int Qp1 = CGAlgorithms::OrientationIndex(q1, q2, p1);
					int Qp2 = CGAlgorithms::OrientationIndex(q1, q2, p2);

					if ((Qp1 > 0 && Qp2 > 0) || (Qp1 < 0 && Qp2 < 0))
					{
						return IntersectionTypes::NoIntersection;
					}

					bool collinear = (Pq1 == 0 && Pq2 == 0 && Qp1 == 0 && Qp2 == 0);
					if (collinear)
					{
						return ComputeCollinearIntersection(p1, p2, q1, q2);
					}

					/*
					*  Check if the intersection is an endpoint. If it is, copy the endpoint as
					*  the intersection point. Copying the point rather than computing it
					*  ensures the point has the exact value, which is important for
					*  robustness. It is sufficient to simply check for an endpoint which is on
					*  the other line, since at this point we know that the inputLines must
					*  intersect.
					*/
					if (Pq1 == 0 || Pq2 == 0 || Qp1 == 0 || Qp2 == 0)
					{
						IsProper = false;
						if (Pq1 == 0)
						{
							IntersectionPoints[0] = gcnew Coordinate(q1);
						}
						if (Pq2 == 0)
						{
							IntersectionPoints[0] = gcnew Coordinate(q2);
						}
						if (Qp1 == 0)
						{
							IntersectionPoints[0] = gcnew Coordinate(p1);
						}
						if (Qp2 == 0)
						{
							IntersectionPoints[0] = gcnew Coordinate(p2);
						}
					}
					else
					{
						IsProper = true;
						IntersectionPoints[0] = Intersection(p1, p2, q1, q2);
					}
					return IntersectionTypes::PointIntersection;
				}

				IntersectionTypes RobustLineIntersector::ComputeCollinearIntersection(Coordinate ^p1, Coordinate ^p2, Coordinate ^q1, Coordinate ^q2)
				{
					bool p1q1p2 = Envelope::Intersects(p1, p2, q1);
					bool p1q2p2 = Envelope::Intersects(p1, p2, q2);
					bool q1p1q2 = Envelope::Intersects(q1, q2, p1);
					bool q1p2q2 = Envelope::Intersects(q1, q2, p2);

					if (p1q1p2 && p1q2p2)
					{
						IntersectionPoints[0] = q1;
						IntersectionPoints[1] = q2;
						return IntersectionTypes::Collinear;
					}
					if (q1p1q2 && q1p2q2)
					{
						IntersectionPoints[0] = p1;
						IntersectionPoints[1] = p2;
						return IntersectionTypes::Collinear;
					}
					if (p1q1p2 && q1p1q2)
					{
						IntersectionPoints[0] = q1;
						IntersectionPoints[1] = p1;
						return q1->Equals(p1) && !p1q2p2 && !q1p2q2 ? IntersectionTypes::PointIntersection : IntersectionTypes::Collinear;
					}
					if (p1q1p2 && q1p2q2)
					{
						IntersectionPoints[0] = q1;
						IntersectionPoints[1] = p2;
						return q1->Equals(p2) && !p1q2p2 && !q1p1q2 ? IntersectionTypes::PointIntersection : IntersectionTypes::Collinear;
					}
					if (p1q2p2 && q1p1q2)
					{
						IntersectionPoints[0] = q2;
						IntersectionPoints[1] = p1;
						return q2->Equals(p1) && !p1q1p2 && !q1p2q2 ? IntersectionTypes::PointIntersection : IntersectionTypes::Collinear;
					}
					if (p1q2p2 && q1p2q2)
					{
						IntersectionPoints[0] = q2;
						IntersectionPoints[1] = p2;
						return q2->Equals(p2) && !p1q1p2 && !q1p1q2 ? IntersectionTypes::PointIntersection : IntersectionTypes::Collinear;
					}
					return IntersectionTypes::NoIntersection;
				}

				Coordinate ^RobustLineIntersector::Intersection(Coordinate ^p1, Coordinate ^p2, Coordinate ^q1, Coordinate ^q2)
				{
					Coordinate ^n1 = gcnew Coordinate(p1);
					Coordinate ^n2 = gcnew Coordinate(p2);
					Coordinate ^n3 = gcnew Coordinate(q1);
					Coordinate ^n4 = gcnew Coordinate(q2);
					Coordinate ^normPt = gcnew Coordinate();
					NormalizeToEnvCentre(n1, n2, n3, n4, normPt);

					Coordinate ^intPt = nullptr;
					try
					{
						intPt = HCoordinate::Intersection(n1, n2, n3, n4);
					}
					catch (NotRepresentableException ^e1)
					{
						Assert::ShouldNeverReachHere("Coordinate for intersection is not calculable");
					}

					intPt->X += normPt->X;
					intPt->Y += normPt->Y;

					/*
					 *
					 * MD - May 4 2005 - This is still a problem.  Here is a failure case:
					 *
					 * LINESTRING (2089426.5233462777 1180182.3877339689, 2085646.6891757075 1195618.7333999649)
					 * LINESTRING (1889281.8148903656 1997547.0560044837, 2259977.3672235999 483675.17050843034)
					 * int point = (2097408.2633752143,1144595.8008114607)
					 */
					if (!IsInSegmentEnvelopes(intPt))
					{
					  Trace::WriteLine("Intersection outside segment envelopes: " + intPt);
					}

					/*
					// disabled until a better solution is found
					if(!IsInSegmentEnvelopes(intPt)) 
					{
					    Trace.WriteLine("first value outside segment envelopes: " + intPt);
							
					    IteratedBisectionIntersector ibi = new IteratedBisectionIntersector(p1, p2, q1, q2);
					    intPt = ibi.Intersection;
					}
					if(!IsInSegmentEnvelopes(intPt)) 
					{
					    Trace.WriteLine("ERROR - outside segment envelopes: " + intPt);
							
					    IteratedBisectionIntersector ibi = new IteratedBisectionIntersector(p1, p2, q1, q2);
					    Coordinate testPt = ibi.Intersection;
					}
					*/

					if (PrecisionModel != nullptr)
					{
						PrecisionModel->MakePrecise(intPt);
					}

					return intPt;
				}

				void RobustLineIntersector::NormalizeToMinimum(Coordinate ^n1, Coordinate ^n2, Coordinate ^n3, Coordinate ^n4, Coordinate ^normPt)
				{
					normPt->X = SmallestInAbsValue(n1->X, n2->X, n3->X, n4->X);
					normPt->Y = SmallestInAbsValue(n1->Y, n2->Y, n3->Y, n4->Y);
					n1->X -= normPt->X;
					n1->Y -= normPt->Y;
					n2->X -= normPt->X;
					n2->Y -= normPt->Y;
					n3->X -= normPt->X;
					n3->Y -= normPt->Y;
					n4->X -= normPt->X;
					n4->Y -= normPt->Y;
				}

				void RobustLineIntersector::NormalizeToEnvCentre(Coordinate ^n00, Coordinate ^n01, Coordinate ^n10, Coordinate ^n11, Coordinate ^normPt)
				{
					double minX0 = n00->X < n01->X ? n00->X : n01->X;
					double minY0 = n00->Y < n01->Y ? n00->Y : n01->Y;
					double maxX0 = n00->X > n01->X ? n00->X : n01->X;
					double maxY0 = n00->Y > n01->Y ? n00->Y : n01->Y;

					double minX1 = n10->X < n11->X ? n10->X : n11->X;
					double minY1 = n10->Y < n11->Y ? n10->Y : n11->Y;
					double maxX1 = n10->X > n11->X ? n10->X : n11->X;
					double maxY1 = n10->Y > n11->Y ? n10->Y : n11->Y;

					double intMinX = minX0 > minX1 ? minX0 : minX1;
					double intMaxX = maxX0 < maxX1 ? maxX0 : maxX1;
					double intMinY = minY0 > minY1 ? minY0 : minY1;
					double intMaxY = maxY0 < maxY1 ? maxY0 : maxY1;

					double intMidX = (intMinX + intMaxX) / 2.0;
					double intMidY = (intMinY + intMaxY) / 2.0;
					normPt->X = intMidX;
					normPt->Y = intMidY;

					n00->X -= normPt->X;
					n00->Y -= normPt->Y;
					n01->X -= normPt->X;
					n01->Y -= normPt->Y;
					n10->X -= normPt->X;
					n10->Y -= normPt->Y;
					n11->X -= normPt->X;
					n11->Y -= normPt->Y;
				}

				double RobustLineIntersector::SmallestInAbsValue(double x1, double x2, double x3, double x4)
				{
					double x = x1;
					double xabs = Math::Abs(x);
					if (Math::Abs(x2) < xabs)
					{
						x = x2;
						xabs = Math::Abs(x2);
					}
					if (Math::Abs(x3) < xabs)
					{
						x = x3;
						xabs = Math::Abs(x3);
					}
					if (Math::Abs(x4) < xabs)
					{
						x = x4;
					}
					return x;
				}

				bool RobustLineIntersector::IsInSegmentEnvelopes(Coordinate ^intPt)
				{
					Envelope ^env0 = gcnew Envelope(InputLines[0, 0], InputLines[0, 1]);
					Envelope ^env1 = gcnew Envelope(InputLines[1, 0], InputLines[1, 1]);
					return env0->Contains(env0, intPt) && env1->Contains(env1, intPt);
				}
			}
		}
	}
}
