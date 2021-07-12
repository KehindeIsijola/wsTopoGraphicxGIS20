#include "DashSliderHorizontal.h"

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

		DashSliderHorizontal::DashSliderHorizontal() : DashSlider(System::Windows::Forms::Orientation::Horizontal)
		{

		}

		RectangleF ^DashSliderHorizontal::Bounds::get()
		{
			RectangleF ^result = gcnew RectangleF();
			if (Image != nullptr)
			{
				result->X = Position->X - Image->Width / 2;
				result->Y = 0;
				result->Width = Image->Width;
				result->Height = Image->Height;
			}
			else
			{
				result->X = Position->X - Size->Width / 2;
				result->Y = 0;
				result->Width = Size->Width;
				result->Height = Size->Height * 3 / 2;
			}
			return result;
		}

		void DashSliderHorizontal::Draw(Graphics ^g, Rectangle ^clipRectangle)
		{
			DrawHorizontal(g, clipRectangle);
		}

		void DashSliderHorizontal::DrawHorizontal(Graphics ^g, Rectangle ^clipRectangle)
		{
			g->SmoothingMode = SmoothingMode::AntiAlias;
			if (Image != nullptr)
			{
				g->DrawImage(Image, gcnew PointF(Position->X - Image->Width / 2, 0));
			}
			else
			{
				float x = Position->X;
				float dx = Size->Width / 2;
				float dy = Size->Height;

				array<PointF^> ^trianglePoints = gcnew array<PointF^>(4);
				trianglePoints[0] = gcnew PointF(x, dy);
				trianglePoints[1] = gcnew PointF(x - dx, 0);
				trianglePoints[2] = gcnew PointF(x + dx, 0);
				trianglePoints[3] = gcnew PointF(x, dy);
				LinearGradientBrush ^br = CreateGradientBrush(Color, gcnew PointF(x - dx, 0), gcnew PointF(x + dx, dy));
				g->FillPolygon(br, trianglePoints);
				delete br;
				g->DrawPolygon(Pens::Black, trianglePoints);
			}
		}
	}
}
