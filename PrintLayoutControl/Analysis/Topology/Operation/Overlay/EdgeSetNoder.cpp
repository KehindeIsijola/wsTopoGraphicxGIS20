#include "EdgeSetNoder.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::GeometriesGraph::Index;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Overlay
				{

					EdgeSetNoder::EdgeSetNoder(LineIntersector ^li)
					{
						this->li = li;
					}

					void EdgeSetNoder::AddEdges(IList ^edges)
					{
						// inputEdges.addAll(edges);
						for each (Object ^obj in edges)
						{
							inputEdges->Add(obj);
						}
					}

					IList ^EdgeSetNoder::NodedEdges::get()
					{
						EdgeSetIntersector ^esi = gcnew SimpleMCSweepLineIntersector();
						SegmentIntersector ^si = gcnew SegmentIntersector(li, true, false);
						esi->ComputeIntersections(inputEdges, si, true);

						IList ^splitEdges = gcnew ArrayList();
						IEnumerator ^i = inputEdges->GetEnumerator();
						while (i->MoveNext())
						{
							Edge ^e = safe_cast<Edge^>(i->Current);
							e->EdgeIntersectionList->AddSplitEdges(splitEdges);
						}
						return splitEdges;
					}
				}
			}
		}
	}
}
