#include "HRect.h"
#include "HPoint.h"

using namespace System;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace KDTree
			{

				HRect::HRect(int numDimensions)
				{
					_min = gcnew HPoint(numDimensions);
					_max = gcnew HPoint(numDimensions);
				}

				HRect::HRect(HPoint ^vmin, HPoint ^vmax)
				{

					_min = vmin->Copy();
					_max = vmax->Copy();
				}

				Object ^HRect::Clone()
				{

					return gcnew HRect(_min, _max);
				}

				HRect ^HRect::Copy()
				{
					return gcnew HRect(_min, _max);
				}

				HPoint ^HRect::Closest(HPoint ^t)
				{
					int len = t->NumOrdinates;
					HPoint ^p = gcnew HPoint(len);

					for (int i = 0; i < len; ++i)
					{
						if (t[i] <= _min[i])
						{
							p[i] = _min[i];
						}
						else if (t[i] >= _max[i])
						{
							p[i] = _max[i];
						}
						else
						{
							p[i] = t[i];
						}
					}
					return p;
				}

				HPoint ^HRect::Farthest(HPoint ^t)
				{
					int len = t->NumOrdinates;
					HPoint ^p = gcnew HPoint(len);

					for (int i = 0; i < len; ++i)
					{
						if (t[i] <= _min[i])
						{
							p[i] = _max[i];
						}
						else if (t[i] >= _max[i])
						{
							p[i] = _min[i];
						}
						else
						{
							// Calculating the closest position always uses the point, but
							// to calculate the furthest position, we actually want to
							// pick the furhter of two extremes, in order to pick up the
							// diagonal distance.
							// p[i] = t[i];
							if (t[i] - _min[i] > _max[i] - t[i])
							{
								p[i] = _min[i];
							}
							else
							{
								p[i] = _max[i];
							}
						}
					}
					return p;
				}

				HRect ^HRect::InfiniteHRect(int d)
				{

					HPoint ^vmin = gcnew HPoint(d);
					HPoint ^vmax = gcnew HPoint(d);

					for (int i = 0; i < d; ++i)
					{
						vmin[i] = Double::NegativeInfinity;
						vmax[i] = Double::PositiveInfinity;
					}

					return gcnew HRect(vmin, vmax);
				}

				HRect ^HRect::Intersection(HRect ^region)
				{

					HPoint ^newmin = gcnew HPoint(_min->NumOrdinates);
					HPoint ^newmax = gcnew HPoint(_min->NumOrdinates);

					for (int i = 0; i < _min->NumOrdinates; ++i)
					{
						newmin[i] = Math::Max(_min[i], region->_min[i]);
						newmax[i] = Math::Min(_max[i], region->_max[i]);
						if (newmin[i] >= newmax[i])
						{
							return nullptr;
						}
					}

					return gcnew HRect(newmin, newmax);
				}

				double HRect::HyperVolume::get()
				{

					double a = 1;

					for (int i = 0; i < _min->NumOrdinates; ++i)
					{
						a *= (_max[i] - _min[i]);
					}

					return a;
				}

				String ^HRect::ToString()
				{
					return _min + "\n" + _max + "\n";
				}

				HPoint ^HRect::Minimum::get()
				{
					return _min;
				}

				void HRect::Minimum::set(HPoint ^value)
				{
					_min = value;
				}

				HPoint ^HRect::Maximum::get()
				{
					return _max;
				}

				void HRect::Maximum::set(HPoint ^value)
				{
					_max = value;
				}

				int HRect::NumOrdinates::get()
				{
					return _min->NumOrdinates;
				}
			}
		}
	}
}
