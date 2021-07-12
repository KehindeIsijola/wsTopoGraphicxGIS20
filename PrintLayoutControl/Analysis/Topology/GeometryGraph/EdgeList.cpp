using namespace System;

#include "EdgeList.h"

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		void EdgeList::Remove(Edge ^e)
		{
			_edges->Remove(e);
		}

		void EdgeList::Add(Edge ^e)
		{
			_edges->Add(e);
			_index->Insert(e->Envelope, e);
		}

		void EdgeList::AddAll(Collections::ICollection ^edgeColl)
		{
			for (Collections::IEnumerator ^i = edgeColl->GetEnumerator(); i->MoveNext();)
			{
				Add(safe_cast<Edge^>(i->Current));
			}

		}

		Collections::IList ^EdgeList::Edges::get()
		{
			return _edges;
		}

		Edge ^EdgeList::FindEqualEdge(Edge ^e)
		{
			Collections::ICollection ^testEdges = _index->Query(e->Envelope);
			for (Collections::IEnumerator ^i = testEdges->GetEnumerator(); i->MoveNext();)
			{
				Edge ^testEdge = safe_cast<Edge^>(i->Current);
				if (testEdge->Equals(e))
				{
					return testEdge;
				}
			}
			return nullptr;
		}

		Collections::IEnumerator ^EdgeList::GetEnumerator()
		{
			return _edges->GetEnumerator();
		}

		Edge ^EdgeList::default::get(int index)
		{
			return Get(index);
		}

		Edge ^EdgeList::Get(int i)
		{
			return safe_cast<Edge^>(_edges[i]);
		}

		int EdgeList::FindEdgeIndex(Edge ^e)
		{
			for (int i = 0; i < _edges->Count; i++)
			{
				if (_edges[i]->Equals(e))
				{
					return i;
				}
			}
			return -1;
		}

		void EdgeList::Write(StreamWriter ^outstream)
		{
			outstream->Write("MULTILINESTRING ( ");
			for (int j = 0; j < _edges->Count; j++)
			{
				Edge ^e = safe_cast<Edge^>(_edges[j]);
				if (j > 0)
				{
					outstream->Write(",");
				}
				outstream->Write("(");
				Generic::IList<Coordinate^> ^pts = e->Coordinates;
				for (int i = 0; i < pts->Count; i++)
				{
					if (i > 0)
					{
						outstream->Write(",");
					}
					outstream->Write(pts[i]->X + " " + pts[i]->Y);
				}
				outstream->WriteLine(")");
			}
			outstream->Write(")  ");
		}
	}
}
