#include "EdgeEndBundleStar.h"
#include "EdgeEndBundle.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Relate
				{

					EdgeEndBundleStar::EdgeEndBundleStar()
					{
					}

					void EdgeEndBundleStar::Insert(EdgeEnd ^e)
					{
						EdgeEndBundle ^eb = safe_cast<EdgeEndBundle^>(EdgeMap[e]);
						if (eb == nullptr)
						{
							eb = gcnew EdgeEndBundle(e);
							InsertEdgeEnd(e, eb);
						}
						else
						{
							eb->Insert(e);
						}

					}

					void EdgeEndBundleStar::UpdateIM(IntersectionMatrix ^im)
					{
						for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
						{
							EdgeEndBundle ^esb = safe_cast<EdgeEndBundle^>(it->Current);
							esb->UpdateIM(im);
						}
					}
				}
			}
		}
	}
}
