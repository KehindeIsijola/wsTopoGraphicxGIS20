#include "TaggedLinesSimplifier.h"
#include "LineSegmentIndex.h"
#include "TaggedLineString.h"
#include "TaggedLineStringSimplifier.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Analysis::Topology::Algorithm;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{

				TaggedLinesSimplifier::TaggedLinesSimplifier()
				{
				}

				double TaggedLinesSimplifier::DistanceTolerance::get()
				{
					return distanceTolerance;
				}

				void TaggedLinesSimplifier::DistanceTolerance::set(double value)
				{
					distanceTolerance = value;
				}

				void TaggedLinesSimplifier::Simplify(IList ^taggedLines)
				{
					for (IEnumerator ^i = taggedLines->GetEnumerator(); i->MoveNext();)
					{
						inputIndex->Add(safe_cast<TaggedLineString^>(i->Current));
					}
					for (IEnumerator ^i = taggedLines->GetEnumerator(); i->MoveNext();)
					{
						TaggedLineStringSimplifier ^tlss = gcnew TaggedLineStringSimplifier(inputIndex, outputIndex);
						tlss->DistanceTolerance = distanceTolerance;
						tlss->Simplify(safe_cast<TaggedLineString^>(i->Current));
					}
				}
			}
		}
	}
}
