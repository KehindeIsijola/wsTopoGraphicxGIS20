#include "LineSegmentIndex.h"
#include "TaggedLineString.h"
#include "TaggedLineSegment.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Index;
using namespace MapWindow::Analysis::Topology::Index::Quadtree;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{

				LineSegmentIndex::LineSegmentIndex()
				{
				}

				void LineSegmentIndex::Add(TaggedLineString ^line)
				{
					array<TaggedLineSegment^> ^segs = line->Segments;
					for (int i = 0; i < segs->Length - 1; i++)
					{
						TaggedLineSegment ^seg = segs[i];
						Add(seg);
					}
				}

				void LineSegmentIndex::Add(LineSegment ^seg)
				{
					index->Insert(gcnew Envelope(seg->P0, seg->P1), seg);
				}

				void LineSegmentIndex::Remove(LineSegment ^seg)
				{
					index->Remove(gcnew Envelope(seg->P0, seg->P1), seg);
				}

				IList ^LineSegmentIndex::Query(LineSegment ^querySeg)
				{
					Envelope ^env = gcnew Envelope(querySeg->P0, querySeg->P1);

					LineSegmentVisitor ^visitor = gcnew LineSegmentVisitor(querySeg);
					index->Query(env, visitor);
					IList ^itemsFound = visitor->Items;

					return itemsFound;
				}

				LineSegmentVisitor::LineSegmentVisitor(LineSegment ^querySeg)
				{
					this->querySeg = querySeg;
				}

				void LineSegmentVisitor::VisitItem(Object ^item)
				{
					LineSegment ^seg = safe_cast<LineSegment^>(item);
					if (Envelope::Intersects(seg->P0, seg->P1, querySeg->P0, querySeg->P1))
					{
						items->Add(item);
					}
				}

				ArrayList ^LineSegmentVisitor::Items::get()
				{
					return items;
				}
			}
		}
	}
}
