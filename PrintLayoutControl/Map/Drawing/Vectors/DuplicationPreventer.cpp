#include "DuplicationPreventer.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		List<Point^> ^DuplicationPreventer::Clean(List<PointF^> ^points)
		{
			List<System::Drawing::Point^> ^result = gcnew List<Point^>();
			Point ^previous = Point::Empty;
			bool isFirst = true;
			for each (PointF ^point in points)
			{
				System::Drawing::Point ^pt = gcnew Point();
				pt->X = Convert::ToInt32(point->X);
				pt->Y = Convert::ToInt32(point->Y);
				if (isFirst || pt->X != previous->X || pt->Y != previous->Y)
				{
					isFirst = false;
					previous = pt;
					result->Add(pt);
				}
			}
			return result;
		}

		List<Point^> ^DuplicationPreventer::Clean(List<array<double>^> ^points)
		{
			List<System::Drawing::Point^> ^result = gcnew List<Point^>();
			Point ^previous = Point::Empty;
			bool isFirst = true;
			for each (array<double> ^point in points)
			{
				if (double::IsNaN(point[X]) || double::IsNaN(point[Y]))
				{
					continue;
				}
				System::Drawing::Point ^pt = gcnew Point();
				pt->X = Convert::ToInt32(point[X]);
				pt->Y = Convert::ToInt32(point[Y]);
				if (isFirst || pt->X != previous->X || pt->Y != previous->Y)
				{
					isFirst = false;
					previous = pt;
					result->Add(pt);
				}
			}
			return result;
		}
	}
}
