#include "SegmentStringDissolver.h"
#include "SegmentString.h"
#include "OrientedCoordinateArray.h"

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

				SegmentStringDissolver::SegmentStringDissolver(ISegmentStringMerger ^merger)
				{
					this->merger = merger;
				}

				SegmentStringDissolver::SegmentStringDissolver() : SegmentStringDissolver(nullptr)
				{
				}

				void SegmentStringDissolver::Dissolve(ICollection ^segStrings)
				{
					for each (Object ^obj in segStrings)
					{
						Dissolve(safe_cast<SegmentString^>(obj));
					}
				}

				void SegmentStringDissolver::Add(OrientedCoordinateArray ^oca, SegmentString ^segString)
				{
					ocaMap->Add(oca, segString);
				}

				void SegmentStringDissolver::Dissolve(SegmentString ^segString)
				{
					OrientedCoordinateArray ^oca = gcnew OrientedCoordinateArray(segString->Coordinates);
					SegmentString ^existing = FindMatching(oca, segString);
					if (existing == nullptr)
					{
						Add(oca, segString);
					}
					else
					{
						if (merger != nullptr)
						{
							bool isSameOrientation = CoordinateArrays->Equals(existing->Coordinates, segString->Coordinates);
							merger->Merge(existing, segString, isSameOrientation);
						}
					}
				}

				SegmentString ^SegmentStringDissolver::FindMatching(OrientedCoordinateArray ^oca, SegmentString ^segString)
				{
					return safe_cast<SegmentString^>(ocaMap[oca]);
				}

				ICollection ^SegmentStringDissolver::Dissolved::get()
				{
					return ocaMap->Values;
				}
			}
		}
	}
}
