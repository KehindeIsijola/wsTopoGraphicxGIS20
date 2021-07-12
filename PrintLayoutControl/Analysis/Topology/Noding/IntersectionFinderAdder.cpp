using namespace System;

#include "IntersectionFinderAdder.h"
#include "SegmentString.h"

using namespace System::Collections;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Index::Chain;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				IntersectionFinderAdder::IntersectionFinderAdder(LineIntersector ^li)
				{
					_li = li;
					_interiorIntersections = gcnew ArrayList();
				}

				IList ^IntersectionFinderAdder::InteriorIntersections::get()
				{
					return _interiorIntersections;
				}

				void IntersectionFinderAdder::ProcessIntersections(SegmentString ^e0, int segIndex0, SegmentString ^e1, int segIndex1)
				{
					// don't bother intersecting a segment with itself
					if (e0 == e1 && segIndex0 == segIndex1)
					{
						return;
					}

					Coordinate ^p00 = e0->Coordinates[segIndex0];
					Coordinate ^p01 = e0->Coordinates[segIndex0 + 1];
					Coordinate ^p10 = e1->Coordinates[segIndex1];
					Coordinate ^p11 = e1->Coordinates[segIndex1 + 1];

					_li->ComputeIntersection(p00, p01, p10, p11);

					if (_li->HasIntersection)
					{
						if (_li->IsInteriorIntersection())
						{
							for (int intIndex = 0; intIndex < _li->IntersectionNum; intIndex++)
							{
								_interiorIntersections->Add(_li->GetIntersection(intIndex));
							}

							e0->AddIntersections(_li, segIndex0);
							e1->AddIntersections(_li, segIndex1);
						}
					}
				}
			}
		}
	}
}
