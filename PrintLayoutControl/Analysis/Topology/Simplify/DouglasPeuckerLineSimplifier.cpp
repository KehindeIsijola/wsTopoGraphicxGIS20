using namespace System;

#include "DouglasPeuckerLineSimplifier.h"

using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{

				IList<Coordinate^> ^DouglasPeuckerLineSimplifier::Simplify(IList<Coordinate^> ^pts, double distanceTolerance)
				{
					DouglasPeuckerLineSimplifier ^simp = gcnew DouglasPeuckerLineSimplifier(pts);
					simp->_distanceTolerance = distanceTolerance;
					return simp->Simplify();
				}

				DouglasPeuckerLineSimplifier::DouglasPeuckerLineSimplifier(IList<Coordinate^> ^pts)
				{
					_pts = pts;
				}

				array<Coordinate^> ^DouglasPeuckerLineSimplifier::Simplify()
				{
					_usePt = gcnew array<bool>(_pts->Count);
					for (int i = 0; i < _pts->Count; i++)
					{
						_usePt[i] = true;
					}

					SimplifySection(0, _pts->Count - 1);
					CoordinateList ^coordList = gcnew CoordinateList();
					for (int i = 0; i < _pts->Count; i++)
					{
						if (_usePt[i])
						{
							coordList->Add(gcnew Coordinate(_pts[i]));
						}
					}
					return coordList->ToCoordinateArray();
				}

				void DouglasPeuckerLineSimplifier::SimplifySection(int i, int j)
				{
					if ((i + 1) == j)
					{
						return;
					}
					_seg->P0 = _pts[i];
					_seg->P1 = _pts[j];
					double maxDistance = -1.0;
					int maxIndex = i;
					for (int k = i + 1; k < j; k++)
					{
						double distance = _seg->Distance(_pts[k]);
						if (distance > maxDistance)
						{
							maxDistance = distance;
							maxIndex = k;
						}
					}
					if (maxDistance <= _distanceTolerance)
					{
						for (int k = i + 1; k < j; k++)
						{
							_usePt[k] = false;
						}
					}
					else
					{
						SimplifySection(i, maxIndex);
						SimplifySection(maxIndex, j);
					}
				}
			}
		}
	}
}
