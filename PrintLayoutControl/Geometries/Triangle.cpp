#include "Triangle.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Coordinate ^Triangle::P2::get()
		{
			return p2;
		}

		void Triangle::P2::set(Coordinate ^value)
		{
			p2 = value;
		}

		Coordinate ^Triangle::P1::get()
		{
			return p1;
		}

		void Triangle::P1::set(Coordinate ^value)
		{
			p1 = value;
		}

		Coordinate ^Triangle::P0::get()
		{
			return p0;
		}

		void Triangle::P0::set(Coordinate ^value)
		{
			p0 = value;
		}

		Triangle::Triangle(Coordinate ^p0, Coordinate ^p1, Coordinate ^p2)
		{
			this->p0 = p0;
			this->p1 = p1;
			this->p2 = p2;
		}

		Coordinate ^Triangle::InCentre::get()
		{
			// the lengths of the sides, labelled by their opposite vertex
			double len0 = P1->Distance(P2);
			double len1 = P0->Distance(P2);
			double len2 = P0->Distance(P1);
			double circum = len0 + len1 + len2;

			double inCentreX = (len0 * P0->X + len1 * P1->X + len2 * P2->X) / circum;
			double inCentreY = (len0 * P0->Y + len1 * P1->Y + len2 * P2->Y) / circum;
			return gcnew Coordinate(inCentreX, inCentreY);
		}
	}
}
