#include "EdgeEndBuilder.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace System::Diagnostics;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Geometries;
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

					EdgeEndBuilder::EdgeEndBuilder()
					{
					}

					IList ^EdgeEndBuilder::ComputeEdgeEnds(IEnumerator ^edges)
					{
						IList ^l = gcnew ArrayList();
						for (IEnumerator ^i = edges; i->MoveNext();)
						{
							Edge ^e = safe_cast<Edge^>(i->Current);
							ComputeEdgeEnds(e, l);
						}
						return l;
					}

					void EdgeEndBuilder::ComputeEdgeEnds(Edge ^edge, IList ^l)
					{
						EdgeIntersectionList ^eiList = edge->EdgeIntersectionList;
						// ensure that the list has entries for the first and last point of the edge
						eiList->AddEndpoints();

						IEnumerator ^it = eiList->GetEnumerator();
						EdgeIntersection ^eiPrev = nullptr;
						EdgeIntersection ^eiCurr = nullptr;
						// no intersections, so there is nothing to do
						if (!it->MoveNext())
						{
							return;
						}
						EdgeIntersection ^eiNext = safe_cast<EdgeIntersection^>(it->Current);
						do
						{
							eiPrev = eiCurr;
							eiCurr = eiNext;
							eiNext = nullptr;

							if (it->MoveNext())
							{
								eiNext = safe_cast<EdgeIntersection^>(it->Current);
							}

							if (eiCurr != nullptr)
							{
								CreateEdgeEndForPrev(edge, l, eiCurr, eiPrev);
								CreateEdgeEndForNext(edge, l, eiCurr, eiNext);
							}
						} while (eiCurr != nullptr);
					}

					void EdgeEndBuilder::CreateEdgeEndForPrev(Edge ^edge, IList ^l, EdgeIntersection ^eiCurr, EdgeIntersection ^eiPrev)
					{
						int iPrev = eiCurr->SegmentIndex;
						if (eiCurr->Distance == 0.0)
						{
							// if at the start of the edge there is no previous edge
							if (iPrev == 0)
							{
								return;
							}
							iPrev--;
						}
						Coordinate ^pPrev = edge->GetCoordinate(iPrev);
						// if prev intersection is past the previous vertex, use it instead
						if (eiPrev != nullptr && eiPrev->SegmentIndex >= iPrev)
						{
							pPrev = eiPrev->Coordinate;
						}

						Label ^label = gcnew Label(edge->Label);
						// since edgeStub is oriented opposite to it's parent edge, have to flip sides for edge label
						label->Flip();
						EdgeEnd ^e = gcnew EdgeEnd(edge, eiCurr->Coordinate, pPrev, label);
						l->Add(e);
					}

					void EdgeEndBuilder::CreateEdgeEndForNext(Edge ^edge, IList ^l, EdgeIntersection ^eiCurr, EdgeIntersection ^eiNext)
					{
						int iNext = eiCurr->SegmentIndex + 1;
						// if there is no next edge there is nothing to do            
						if (iNext >= edge->NumPoints && eiNext == nullptr)
						{
							return;
						}

						Coordinate ^pNext = edge->GetCoordinate(iNext);
						// if the next intersection is in the same segment as the current, use it as the endpoint
						if (eiNext != nullptr && eiNext->SegmentIndex == eiCurr->SegmentIndex)
						{
							pNext = eiNext->Coordinate;
						}

						EdgeEnd ^e = gcnew EdgeEnd(edge, eiCurr->Coordinate, pNext, gcnew Label(edge->Label));
						l->Add(e);
					}
				}
			}
		}
	}
}
