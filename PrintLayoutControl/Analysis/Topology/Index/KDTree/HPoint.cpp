#include "HPoint.h"

using namespace System;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace KDTree
			{

				HPoint::HPoint(int numDimensions)
				{
					_numDimensions = numDimensions;
				}

				HPoint::HPoint(array<double> ^inCoord)
				{
					_numDimensions = inCoord->Length;
					if (_numDimensions > 0)
					{
						X = inCoord[0];
					}
					if (_numDimensions > 1)
					{
						Y = inCoord[1];
					}
					if (_numDimensions > 2)
					{
						Z = inCoord[2];
					}
				}

				double HPoint::HyperDistance(HPoint ^p)
				{
					return Math::Sqrt(SquareHyperDistance(p));
				}

				double HPoint::SquareHyperDistance(HPoint ^p)
				{
					int maxOrdinate = Math::Min(p->NumOrdinates, NumOrdinates);
					double dist = 0;
					for (int i = 0; i < maxOrdinate; i++)
					{
						double diff = (p[i] - this[i]);
						dist += (diff * diff);
					}
					return dist;
				}

				array<double> ^HPoint::Values::get()
				{
					return ToArray();
				}

				void HPoint::Values::set(array<double> ^value)
				{
					if (value->Length > 0)
					{
						X = value[0];
					}
					if (value->Length > 1)
					{
						Y = value[1];
					}
					if (value->Length > 2)
					{
						Z = value[2];
					}
				}

				double HPoint::SquareDistance(HPoint ^x, HPoint ^y)
				{


					HPoint ^a = x;
					HPoint ^b = y;

					int minOrdinate = Math::Min(x->NumOrdinates, y->NumOrdinates);
					double dist = 0;

					if (a != nullptr && b != nullptr)
					{
						// if we can calculate using direct access to the internal coord variable,
						// it will be slightly faster.
						for (int i = 0; i < minOrdinate; ++i)
						{
							double diff = (a[i] - b[i]);
							dist += (diff * diff);
						}
					}
					else
					{
						// otherwise, just use the standard ICoordinate accessors
						for (int i = 0; i < minOrdinate; ++i)
						{
							double diff = (x[i] - y[i]);
							dist += (diff * diff);
						}
					}

					return dist;

				}

				double HPoint::EuclideanDistance(HPoint ^x, HPoint ^y)
				{

					return Math::Sqrt(SquareDistance(x, y));
				}
			}
		}
	}
}
