#include "DirectedEdgeStar.h"
#include "DirectedEdge.h"
#include "Edge.h"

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
			namespace Planargraph
			{

				DirectedEdgeStar::DirectedEdgeStar()
				{
				}

				void DirectedEdgeStar::Add(DirectedEdge ^de)
				{
					outEdges->Add(de);
					sorted = false;
				}

				void DirectedEdgeStar::Remove(DirectedEdge ^de)
				{
					outEdges->Remove(de);
				}

				IEnumerator ^DirectedEdgeStar::GetEnumerator()
				{
					SortEdges();
					return outEdges->GetEnumerator();
				}

				int DirectedEdgeStar::Degree::get()
				{
					return outEdges->Count;
				}

				Coordinate ^DirectedEdgeStar::Coordinate::get()
				{
					IEnumerator ^it = GetEnumerator();
					if (!it->MoveNext())
					{
						return nullptr;
					}
					DirectedEdge ^e = safe_cast<DirectedEdge^>(it->Current);
					return e->Coordinate;
				}

				IList ^DirectedEdgeStar::Edges::get()
				{
					SortEdges();
					return outEdges;
				}

				void DirectedEdgeStar::SortEdges()
				{
					if (!sorted)
					{
						ArrayList ^list = safe_cast<ArrayList^>(outEdges);
						list->Sort();
						sorted = true;
					}
				}

				int DirectedEdgeStar::GetIndex(Edge ^edge)
				{
					SortEdges();
					for (int i = 0; i < outEdges->Count; i++)
					{
						DirectedEdge ^de = safe_cast<DirectedEdge^>(outEdges[i]);
						if (de->Edge == edge)
						{
							return i;
						}
					}
					return -1;
				}

				int DirectedEdgeStar::GetIndex(DirectedEdge ^dirEdge)
				{
					SortEdges();
					for (int i = 0; i < outEdges->Count; i++)
					{
						DirectedEdge ^de = safe_cast<DirectedEdge^>(outEdges[i]);
						if (de == dirEdge)
						{
							return i;
						}
					}
					return -1;
				}

				int DirectedEdgeStar::GetIndex(int i)
				{
					int modi = i % outEdges->Count;
					//I don't think modi can be 0 (assuming i is positive) [Jon Aquino 10/28/2003] 
					if (modi < 0)
					{
						modi += outEdges->Count;
					}
					return modi;
				}

				DirectedEdge ^DirectedEdgeStar::GetNextEdge(DirectedEdge ^dirEdge)
				{
					int i = GetIndex(dirEdge);
					return safe_cast<DirectedEdge^>(outEdges[GetIndex(i + 1)]);
				}
			}
		}
	}
}
