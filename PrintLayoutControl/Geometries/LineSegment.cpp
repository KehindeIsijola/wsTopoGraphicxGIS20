#include "LineSegment.h"
#include "ILineSegmentBase.h"
#include "Envelope.h"

using namespace System;
using namespace System::Text;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Coordinate ^LineSegment::P1::get()
		{
			return _p1;
		}

		void LineSegment::P1::set(Coordinate ^value)
		{
			_p1 = value;
		}

		Coordinate ^LineSegment::cP1::get()
		{
			return gcnew Coordinate(_p1);
		}

		Coordinate ^LineSegment::P0::get()
		{
			return _p0;
		}

		void LineSegment::P0::set(Coordinate ^value)
		{
			_p0 = value;
		}

		Coordinate ^LineSegment::CP0::get()
		{
			return gcnew Coordinate(_p0);
		}

		LineSegment::LineSegment(Coordinate ^p0, Coordinate ^p1)
		{
			_p0 = p0;
			_p1 = p1;
		}

		LineSegment::LineSegment(ILineSegmentBase ^ls) : LineSegment(ls->P0, ls->P1)
		{
		}

		LineSegment::LineSegment() : LineSegment(gcnew Coordinate(), gcnew Coordinate())
		{
		}

		Coordinate ^LineSegment::GetCoordinate(int i)
		{
			if (i == 0)
			{
				return gcnew Coordinate(_p0);
			}
			return gcnew Coordinate(_p1);
		}

		void LineSegment::SetCoordinates(ILineSegmentBase ^ls)
		{
			SetCoordinates(ls->P0, ls->P1);
		}

		void LineSegment::SetCoordinates(Coordinate ^p0, Coordinate ^p1)
		{
			P0->X = p0->X;
			P0->Y = p0->Y;
			P1->X = p1->X;
			P1->Y = p1->Y;
		}

		double LineSegment::Length::get()
		{
			return (gcnew Coordinate(_p0))->Distance(P1);
		}

		bool LineSegment::IsHorizontal::get()
		{
			return P0->Y == P1->Y;
		}

		bool LineSegment::IsVertical::get()
		{
			return P0->X == P1->X;
		}

		int LineSegment::OrientationIndex(ILineSegmentBase ^seg)
		{
			int orient0 = CGAlgorithms::OrientationIndex(P0, P1, seg->P0);
			int orient1 = CGAlgorithms::OrientationIndex(P0, P1, seg->P1);
			// this handles the case where the points are Curve or collinear
			if (orient0 >= 0 && orient1 >= 0)
			{
				return Math::Max(orient0, orient1);
			}
			// this handles the case where the points are R or collinear
			if (orient0 <= 0 && orient1 <= 0)
			{
				return Math::Max(orient0, orient1);
			}
			// points lie on opposite sides ==> indeterminate orientation
			return 0;
		}

		void LineSegment::Reverse()
		{
			Coordinate ^temp = P0;
			P0 = P1;
			P1 = temp;
		}

		void LineSegment::Normalize()
		{
			if ((gcnew Coordinate(P1))->CompareTo(P0) < 0)
			{
				Reverse();
			}
		}

		double LineSegment::Angle::get()
		{
		   return Math::Atan2(P1->Y - P0->Y, P1->X - P0->X);
		}

		double LineSegment::Distance(ILineSegmentBase ^ls)
		{
			return CGAlgorithms::DistanceLineLine(CP0, cP1, gcnew Coordinate(ls->P0), gcnew Coordinate(ls->P1));
		}

		double LineSegment::Distance(Coordinate ^p)
		{
			return CGAlgorithms::DistancePointLine(gcnew Coordinate(p), CP0, cP1);
		}

		double LineSegment::DistancePerpendicular(Coordinate ^p)
		{
			return CGAlgorithms::DistancePointLinePerpendicular(gcnew Coordinate(p), CP0, cP1);
		}

		double LineSegment::ProjectionFactor(Coordinate ^p)
		{
			if (p->Equals(P0))
			{
				return 0.0;
			}
			if (p->Equals(P1))
			{
				return 1.0;
			}

			// Otherwise, use comp.graphics.algorithms Frequently Asked Questions method
			/*     	          AC dot AB
			            r = ------------
			                  ||AB||^2
			            r has the following meaning:
			            r=0 Point = A
			            r=1 Point = B
			            r<0 Point is on the backward extension of AB
			            r>1 Point is on the forward extension of AB
			            0<r<1 Point is interior to AB
			*/
			double dx = P1->X - P0->X;
			double dy = P1->Y - P0->Y;
			double len2 = dx * dx + dy * dy;
			double r = ((p->X - P0->X) * dx + (p->Y - P0->Y) * dy) / len2;
			return r;
		}

		Coordinate ^LineSegment::Project(Coordinate ^p)
		{
			if (p->Equals(P0) || p->Equals(P1))
			{
				return gcnew Coordinate(p);
			}

			double r = ProjectionFactor(p);
			Coordinate ^coord = gcnew Coordinate();
			coord->X = P0->X + r * (P1->X - P0->X);
			coord->Y = P0->Y + r * (P1->Y - P0->Y);
			return coord;
		}

		ILineSegment ^LineSegment::Project(ILineSegmentBase ^seg)
		{
			double pf0 = ProjectionFactor(seg->P0);
			double pf1 = ProjectionFactor(seg->P1);
			// check if segment projects at all
			if (pf0 >= 1.0 && pf1 >= 1.0)
			{
				return nullptr;
			}
			if (pf0 <= 0.0 && pf1 <= 0.0)
			{
				return nullptr;
			}

			Coordinate ^newp0 = Project(seg->P0);
			if (pf0 < 0.0)
			{
				newp0 = P0;
			}
			if (pf0 > 1.0)
			{
				newp0 = P1;
			}

			Coordinate ^newp1 = Project(seg->P1);
			if (pf1 < 0.0)
			{
				newp1 = P0;
			}
			if (pf1 > 1.0)
			{
				newp1 = P1;
			}

			return gcnew LineSegment(newp0, newp1);
		}

		Coordinate ^LineSegment::ClosestPoint(Coordinate ^p)
		{
			double factor = ProjectionFactor(p);
			if (factor > 0 && factor < 1)
			{
				return Project(p);
			}
			double dist0 = (gcnew Coordinate(_p0))->Distance(p);
			double dist1 = (gcnew Coordinate(P1))->Distance(p);
			if (dist0 < dist1)
			{
				return gcnew Coordinate(_p0);
			}
			return gcnew Coordinate(_p1);
		}

		array<Coordinate^> ^LineSegment::ClosestPoints(ILineSegmentBase ^line)
		{
			LineSegment ^myLine = gcnew LineSegment(line);

			// test for intersection
			Coordinate ^intPt = Intersection(line);

			if (intPt != nullptr)
			{
				return gcnew array<Coordinate^> {intPt, intPt};
			}

			/*
			*  if no intersection closest pair contains at least one endpoint.
			* Test each endpoint in turn.
			*/
			array<Coordinate^> ^closestPt = gcnew array<Coordinate^>(2);

			Coordinate ^close00 = gcnew Coordinate(ClosestPoint(line->P0));
			double minDistance = close00->Distance(line->P0);
			closestPt[0] = close00;
			closestPt[1] = gcnew Coordinate(line->P0);

			Coordinate ^close01 = gcnew Coordinate(ClosestPoint(line->P1));
			double dist = close01->Distance(line->P1);
			if (dist < minDistance)
			{
				minDistance = dist;
				closestPt[0] = close01;
				closestPt[1] = gcnew Coordinate(line->P1);
			}

			Coordinate ^close10 = gcnew Coordinate(myLine->ClosestPoint(P0));
			dist = close10->Distance(P0);
			if (dist < minDistance)
			{
				minDistance = dist;
				closestPt[0] = gcnew Coordinate(P0);
				closestPt[1] = close10;
			}

			Coordinate ^close11 = gcnew Coordinate(myLine->ClosestPoint(P1));
			dist = close11->Distance(P1);
			if (dist < minDistance)
			{
				closestPt[0] = gcnew Coordinate(P1);
				closestPt[1] = close11;
			}

			return closestPt;
		}

		Coordinate ^LineSegment::Intersection(ILineSegmentBase ^line)
		{
			LineIntersector ^li = gcnew RobustLineIntersector();
			li->ComputeIntersection(CP0, cP1, gcnew Coordinate(line->P0), gcnew Coordinate(line->P1));
			if (li->HasIntersection)
			{
			return li->GetIntersection(0);
			}
			return nullptr;
		}

		ILineSegment ^LineSegment::Intersection(Envelope ^inEnvelope)
		{

			return inEnvelope->Intersection(this);

		}

		bool LineSegment::Intersects(Envelope ^inEnvelope)
		{
			return inEnvelope->Intersects(this);
		}

		bool LineSegment::Equals(Object ^o)
		{
			if (o == nullptr)
			{
				return false;
			}
			if (!(dynamic_cast<ILineSegmentBase^>(o) != nullptr))
			{
				return false;
			}
			ILineSegmentBase ^other = safe_cast<ILineSegmentBase^>(o);
			return (_p0->X == other->P0->X && _p0->Y == other->P0->Y && _p1->X == other->P1->X && _p1->Y == other->P1->Y);
		}

		bool LineSegment::operator == (LineSegment ^obj1, ILineSegmentBase ^obj2)
		{
			return Equals(obj1, obj2);
		}

		bool LineSegment::operator != (LineSegment ^obj1, ILineSegmentBase ^obj2)
		{
			return !(obj1 == obj2);
		}

		int LineSegment::CompareTo(Object ^o)
		{
			ILineSegmentBase ^other = safe_cast<ILineSegmentBase^>(o);

			int comp0 = (gcnew Coordinate(_p0))->CompareTo(other->P0);
			if (comp0 != 0)
			{
				return comp0;
			}
			return (gcnew Coordinate(_p1))->CompareTo(other->P1);
		}

		bool LineSegment::EqualsTopologically(ILineSegmentBase ^other)
		{
			return (gcnew Coordinate(_p0))->Equals(other->P0) && (gcnew Coordinate(_p1))->Equals(other->P1) || (gcnew Coordinate(_p0))->Equals(other->P1) && (gcnew Coordinate(P1))->Equals(other->P0);
		}

		String ^LineSegment::ToString()
		{
			StringBuilder ^sb = gcnew StringBuilder("LINESTRING( ");
			sb->Append(P0->X)->Append(" ");
			sb->Append(P0->Y)->Append(", ");
			sb->Append(P1->X)->Append(" ");
			sb->Append(P1->Y)->Append(")");
			return sb->ToString();
		}

		int LineSegment::GetHashCode()
		{
			return __super::GetHashCode();
		}
	}
}
