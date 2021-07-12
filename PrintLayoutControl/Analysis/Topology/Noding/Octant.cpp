#include "Octant.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				Octants Octant::GetOctant(double dx, double dy)
				{
					if (dx == 0.0 && dy == 0.0)
					{
						throw gcnew ArgumentException("Cannot compute the octant for point ( " + dx + ", " + dy + " )");
					}

					double adx = Math::Abs(dx);
					double ady = Math::Abs(dy);

					if (dx >= 0)
					{
						if (dy >= 0)
						{
							if (adx >= ady)
							{
								return Octants::Zero;
							}
							else
							{
								return Octants::One;
							}
						}
						else // dy < 0
						{
							if (adx >= ady)
							{
								return Octants::Seven;
							}
							else
							{
								return Octants::Six;
							}
						}
					}
					else // dx < 0
					{
						if (dy >= 0)
						{
							if (adx >= ady)
							{
								return Octants::Three;
							}
							else
							{
								return Octants::Two;
							}
						}
						else // dy < 0
						{
							if (adx >= ady)
							{
								return Octants::Four;
							}
							else
							{
								return Octants::Five;
							}
						}
					}
				}

				Octants Octant::GetOctant(Coordinate ^p0, Coordinate ^p1)
				{
					double dx = p1->X - p0->X;
					double dy = p1->Y - p0->Y;
					if (dx == 0.0 && dy == 0.0)
					{
						throw gcnew ArgumentException("Cannot compute the octant for two identical points " + p0);
					}
					return GetOctant(dx, dy);
				}
			}
		}
	}
}
