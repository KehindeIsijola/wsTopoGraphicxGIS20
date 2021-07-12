using namespace System;

#include "SweepLineSegment.h"
#include "../Edge.h"
#include "SegmentIntersector.h"

using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{

			SweepLineSegment::SweepLineSegment(Edge ^edge, int ptIndex)
			{
				_edge = edge;
				_ptIndex = ptIndex;
				_pts = edge->Coordinates;
			}

			double SweepLineSegment::MinX::get()
			{
				double x1 = _pts[_ptIndex]->X;
				double x2 = _pts[_ptIndex + 1]->X;
				return x1 < x2 ? x1 : x2;
			}

			double SweepLineSegment::MaxX::get()
			{
				double x1 = _pts[_ptIndex]->X;
				double x2 = _pts[_ptIndex + 1]->X;
				return x1 > x2 ? x1 : x2;
			}

			void SweepLineSegment::ComputeIntersections(SweepLineSegment ^ss, SegmentIntersector ^si)
			{
				si->AddIntersections(_edge, _ptIndex, ss->_edge, ss->_ptIndex);
			}
		}
	}
}
