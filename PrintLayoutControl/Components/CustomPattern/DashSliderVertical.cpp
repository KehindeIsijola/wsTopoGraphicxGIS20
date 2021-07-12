#include "DashSliderVertical.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		DashSliderVertical::DashSliderVertical() : DashSlider(System::Windows::Forms::Orientation::Vertical)
		{

		}

		RectangleF ^DashSliderVertical::Bounds::get()
		{
			RectangleF ^result = gcnew RectangleF();
			if (Image != nullptr)
			{
				result->X = 0;
				result->Y = Position->Y - Image->Height / 2;
				result->Width = Image->Width;
				result->Height = Image->Height;
			}
			else
			{
				result->X = 0;
				result->Y = Position->Y - Size->Height / 2;
				result->Width = Size->Width;
				result->Height = (Size->Height * 3) / 2;
			}
			return result;
		}

		void DashSliderVertical::Draw(Graphics ^g, Rectangle ^clipRectangle)
		{
			DrawVertical(g, clipRectangle);
		}

		void DashSliderVertical::DrawVertical(Graphics ^g, Rectangle ^clipRectangle)
		{
			g->SmoothingMode = SmoothingMode::AntiAlias;
			if (Image != nullptr)
			{
				g->DrawImage(Image, 0, Position->Y - Image->Height / 2);
			}
			else
			{
				float y = Position->Y;
				float dy = Size->Height / 2;
				float dx = Size->Width;
				array<PointF^> ^trianglePoints = gcnew array<PointF^>(4);
				trianglePoints[0] = gcnew PointF(dx, y);
				trianglePoints[1] = gcnew PointF(0, y - dy);
				trianglePoints[2] = gcnew PointF(0, y + dy);
				trianglePoints[3] = gcnew PointF(dx, y);
				LinearGradientBrush ^br = CreateGradientBrush(Color, gcnew PointF(0, y - dy), gcnew PointF(dx, y + dy));
				g->FillPolygon(br, trianglePoints);
				delete br;
				g->DrawPolygon(Pens::Black, trianglePoints);
			}
		}
	}
}
