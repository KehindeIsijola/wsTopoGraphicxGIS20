#include "Opp.h"

using namespace System;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Rectangle ^Opp::RectangleFromPoints(System::Drawing::Point ^pt1, System::Drawing::Point ^pt2)
		{
			int X = Math::Min(pt1->X, pt2->X);
			int Y = Math::Min(pt1->Y, pt2->Y);
			int W = Math::Max(pt1->X, pt2->X) - X;
			int H = Math::Max(pt1->Y, pt2->Y) - Y;
			return gcnew Rectangle(X, Y, W, H);
		}
	}
}
