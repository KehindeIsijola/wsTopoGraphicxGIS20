#include "HCoordinate.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				Coordinate ^HCoordinate::Intersection(Geometries::Coordinate ^p1, Geometries::Coordinate ^p2, Geometries::Coordinate ^q1, Geometries::Coordinate ^q2)
				{
					HCoordinate ^l1 = gcnew HCoordinate(gcnew HCoordinate(p1), gcnew HCoordinate(p2));
					HCoordinate ^l2 = gcnew HCoordinate(gcnew HCoordinate(q1), gcnew HCoordinate(q2));
					HCoordinate ^intHCoord = gcnew HCoordinate(l1, l2);
					Geometries::Coordinate ^intPt = intHCoord->Coordinate;
					return intPt;
				}

				double HCoordinate::X::get()
				{
					return x;
				}

				void HCoordinate::X::set(double value)
				{
					x = value;
				}

				double HCoordinate::Y::get()
				{
					return y;
				}

				void HCoordinate::Y::set(double value)
				{
					y = value;
				}

				double HCoordinate::W::get()
				{
					return w;
				}

				void HCoordinate::W::set(double value)
				{
					w = value;
				}

				HCoordinate::HCoordinate()
				{
					x = 0.0;
					y = 0.0;
					w = 1.0;
				}

				HCoordinate::HCoordinate(double x, double y, double w)
				{
					this->x = x;
					this->y = y;
					this->w = w;
				}

				HCoordinate::HCoordinate(Geometries::Coordinate ^p)
				{
					x = p->X;
					y = p->Y;
					w = 1.0;
				}

				HCoordinate::HCoordinate(HCoordinate ^p1, HCoordinate ^p2)
				{
					x = p1->y * p2->w - p2->y * p1->w;
					y = p2->x * p1->w - p1->x * p2->w;
					w = p1->x * p2->y - p2->x * p1->y;
				}

				double HCoordinate::GetX()
				{
					double a = x / w;
					if ((Double::IsNaN(a)) || (Double::IsInfinity(a)))
					{
						throw gcnew NotRepresentableException();
					}
					return a;

				}

				double HCoordinate::GetY()
				{
					double a = y / w;
					if ((Double::IsNaN(a)) || (Double::IsInfinity(a)))
					{
						throw gcnew NotRepresentableException();
					}
					return a;
				}

				Coordinate ^HCoordinate::Coordinate::get()
				{
					return gcnew Geometries::Coordinate(GetX(), GetY());
				}
			}
		}
	}
}
