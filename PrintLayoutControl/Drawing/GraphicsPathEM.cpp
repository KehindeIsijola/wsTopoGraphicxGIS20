using namespace System;

#include "GraphicsPathEM.h"

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		void GraphicsPathEM::AddRoundedRectangle(GraphicsPath ^self, Rectangle ^bounds, int radius)
		{
			if (radius * 2 > bounds->Width)
			{
				self->AddEllipse(bounds);
				return;
			}
			if (radius <= 0)
			{
				self->AddRectangle(bounds);
				return;
			}
			int w = radius * 2;
			Rectangle ^br = gcnew Rectangle(bounds->Right - w, bounds->Bottom - w, w, w);
			Rectangle ^bl = gcnew Rectangle(bounds->Left, bounds->Bottom - w, w, w);
			Rectangle ^tl = gcnew Rectangle(bounds->Left, bounds->Top, w, w);
			Rectangle ^tr = gcnew Rectangle(bounds->Right - w, bounds->Top, w, w);
			self->AddArc(br, 0, 90.0F);
			self->AddLine(gcnew Point(bounds->Right - radius, bounds->Bottom), gcnew Point(bounds->Left + radius, bounds->Bottom));
			self->AddArc(bl, 90.0F, 90.0F);
			self->AddLine(gcnew Point(bounds->Left, bounds->Bottom - radius), gcnew Point(bounds->Left, bounds->Top + radius));
			self->AddArc(tl, 180.0F, 90.0F);
			self->AddLine(gcnew Point(bounds->Left + radius, bounds->Top), gcnew Point(bounds->Right - radius, bounds->Top));
			self->AddArc(tr, 270.0F, 90.0F);
			self->AddLine(gcnew Point(bounds->Right, bounds->Top + radius), gcnew Point(bounds->Right, bounds->Bottom - radius));
			self->CloseFigure();
		}

		void GraphicsPathEM::AddRoundedRectangleTopLeft(GraphicsPath ^self, Rectangle ^bounds, int radius)
		{
			if (radius * 2 > bounds->Width)
			{
				self->AddArc(bounds, 180.0F, 90.0F);
				return;
			}
			int w = radius * 2;
			Rectangle ^tl = gcnew Rectangle(bounds->Left, bounds->Top, w, w);
			self->AddLine(gcnew Point(bounds->Left, bounds->Bottom - radius), gcnew Point(bounds->Left, bounds->Top + radius));
			self->AddArc(tl, 180.0F, 90.0F);
			self->AddLine(gcnew Point(bounds->Left + radius, bounds->Top), gcnew Point(bounds->Right - radius, bounds->Top));

		}

		void GraphicsPathEM::AddRoundedRectangleBottomRight(GraphicsPath ^self, Rectangle ^bounds, int radius)
		{
			if (radius * 2 > bounds->Width)
			{
				self->AddArc(bounds, 0.0F, 90.0F);
			}
			int w = radius * 2;
			Rectangle ^br = gcnew Rectangle(bounds->Right - w, bounds->Bottom - w, w, w);
			self->AddLine(gcnew Point(bounds->Right, bounds->Top + radius), gcnew Point(bounds->Right, bounds->Bottom - radius));
			self->AddArc(br, 0, 90.0F);
			self->AddLine(gcnew Point(bounds->Right - radius, bounds->Bottom), gcnew Point(bounds->Left + radius, bounds->Bottom));

		}

		RectangleF ^GraphicsPathEM::GetBounds(GraphicsPath ^self)
		{
			array<PointF^> ^points = self->PathPoints;
			if (points->Length == 0)
			{
				return RectangleF::Empty;
			}
			float xMin = float::PositiveInfinity;
			float xMax = float::NegativeInfinity;
			float yMin = float::PositiveInfinity;
			float yMax = float::NegativeInfinity;
			for each (PointF ^point in points)
			{
				if (xMin > point->X)
				{
					xMin = point->X;
				}
				if (xMax < point->X)
				{
					xMax = point->X;
				}
				if (yMin > point->Y)
				{
					yMin = point->Y;
				}
				if (yMax < point->Y)
				{
					yMax = point->Y;
				}
			}
			float dx = xMax - xMin;
			float dy = yMax - yMin;
			return gcnew RectangleF(xMin, xMax, dx, dy);
		}
	}
}
