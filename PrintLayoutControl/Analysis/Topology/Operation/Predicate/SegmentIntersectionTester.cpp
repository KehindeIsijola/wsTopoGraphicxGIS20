using namespace System;

#include "SegmentIntersectionTester.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Predicate
				{

					bool SegmentIntersectionTester::HasIntersectionWithLineStrings(IList<Coordinate^> ^seq, IList ^lines)
					{
						for (IEnumerator ^i = lines->GetEnumerator(); i->MoveNext();)
						{
							LineString ^line = safe_cast<LineString^>(i->Current);
							HasIntersection(seq, line->Coordinates);
							if (_hasIntersection)
							{
								break;
							}
						}
						return _hasIntersection;
					}

					void SegmentIntersectionTester::HasIntersection(IList<Coordinate^> ^seq0, IList<Coordinate^> ^seq1)
					{
						for (int i = 1; i < seq0->Count && !_hasIntersection; i++)
						{
							_pt00 = seq0[i - 1];
							_pt01 = seq0[i];
							for (int j = 1; j < seq1->Count && !_hasIntersection; j++)
							{
								_pt10 = seq1[j - 1];
								_pt11 = seq1[j];
								_li->ComputeIntersection(_pt00, _pt01, _pt10, _pt11);
								if (_li->HasIntersection)
								{
									_hasIntersection = true;
								}
							}
						}
						return;
					}
				}
			}
		}
	}
}
