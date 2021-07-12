using namespace System;

#include "TaggedLineString.h"
#include "TaggedLineSegment.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{

				TaggedLineString::TaggedLineString(LineString ^parentLine) : TaggedLineString(parentLine, 2)
				{
				}

				TaggedLineString::TaggedLineString(LineString ^parentLine, int minimumSize)
				{
					_parentLine = parentLine;
					_minimumSize = minimumSize;
					Init();
				}

				int TaggedLineString::MinimumSize::get()
				{
					return _minimumSize;
				}

				LineString ^TaggedLineString::Parent::get()
				{
					return _parentLine;
				}

				IList<Coordinate^> ^TaggedLineString::ParentCoordinates::get()
				{
					return _parentLine->Coordinates;
				}

				array<Coordinate^> ^TaggedLineString::ResultCoordinates::get()
				{
					return ExtractCoordinates(_resultSegs);
				}

				int TaggedLineString::ResultSize::get()
				{
					int resultSegsSize = _resultSegs->Count;
					return resultSegsSize == 0 ? 0 : resultSegsSize + 1;
				}

				TaggedLineSegment ^TaggedLineString::GetSegment(int i)
				{
					return _segs[i];
				}

				void TaggedLineString::Init()
				{
					IList<Coordinate^> ^pts = _parentLine->Coordinates;
					_segs = gcnew array<TaggedLineSegment^>(pts->Count - 1);
					for (int i = 0; i < pts->Count - 1; i++)
					{
						TaggedLineSegment ^seg = gcnew TaggedLineSegment(pts[i], pts[i + 1], _parentLine, i);
						_segs[i] = seg;
					}
				}

				array<TaggedLineSegment^> ^TaggedLineString::Segments::get()
				{
					return _segs;
				}

				void TaggedLineString::AddToResult(LineSegment ^seg)
				{
					_resultSegs->Add(seg);
				}

				ILineString ^TaggedLineString::AsLineString()
				{
					return _parentLine->Factory->CreateLineString(ExtractCoordinates(_resultSegs));
				}

				ILinearRing ^TaggedLineString::AsLinearRing()
				{
					return _parentLine->Factory->CreateLinearRing(ExtractCoordinates(_resultSegs));
				}

				array<Coordinate^> ^TaggedLineString::ExtractCoordinates(IList ^segs)
				{
					array<Coordinate^> ^pts = gcnew array<Coordinate^>(segs->Count + 1);
					LineSegment ^seg = nullptr;
					for (int i = 0; i < segs->Count; i++)
					{
						seg = safe_cast<LineSegment^>(segs[i]);
						pts[i] = seg->CP0;
					}
					// add last point
					if (seg != nullptr)
					{
						pts[pts->Length - 1] = seg->cP1;
					}
					return pts;
				}
			}
		}
	}
}
