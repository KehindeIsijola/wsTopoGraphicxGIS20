#include "EdgeNodingValidator.h"
#include "Edge.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Noding;
namespace MapWindow
{
	namespace GeometriesGraph
	{

		IList ^EdgeNodingValidator::ToSegmentStrings(IList ^edges)
		{
			// convert Edges to SegmentStrings
			IList ^segStrings = gcnew ArrayList();
			for (IEnumerator ^i = edges->GetEnumerator(); i->MoveNext();)
			{
				Edge ^e = safe_cast<Edge^>(i->Current);
				segStrings->Add(gcnew SegmentString(e->Coordinates, e));
			}
			return segStrings;
		}

		EdgeNodingValidator::EdgeNodingValidator(IList ^edges)
		{
			nv = gcnew NodingValidator(ToSegmentStrings(edges));
		}

		void EdgeNodingValidator::checkValid()
		{
			nv->CheckValid();
		}
	}
}
