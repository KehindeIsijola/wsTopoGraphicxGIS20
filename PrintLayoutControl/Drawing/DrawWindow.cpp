#include "DrawWindow.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		DrawWindow::DrawWindow()
		{
			_geographicView = gcnew Envelope(-180, 180, -90, 90);
		}

		DrawWindow::DrawWindow(double x1, double x2, double y1, double y2, double z1, double z2) : Envelope(x1, x2, y1, y2, z1, z2)
		{
			_geographicView = gcnew Envelope(x1, x2, y1, y2);
		}

		DrawWindow::DrawWindow(IEnvelope ^env) : Envelope(env)
		{
			_geographicView = env->Copy();
		}

		DrawWindow ^DrawWindow::Copy()
		{
			IEnvelope ^env = Envelope::Copy();
			DrawWindow ^dw = gcnew DrawWindow(env);
			dw->GeographicView = _geographicView;
			return dw;
		}

		Object ^DrawWindow::Clone()
		{
			return Copy();
		}

		PointF ^DrawWindow::ProjToDrawWindow(double inX, double inY)
		{
			double x = inX - Minimum::X;
			double y = inY - Minimum::Y;
			x = x / Envelope::Width;
			y = y / Envelope::Height;
			return gcnew PointF(Convert::ToSingle(x), Convert::ToSingle(y));
		}

		PointF ^DrawWindow::ProjToDrawWindow(Coordinate ^inCoord)
		{
			double x = inCoord->X - Minimum::X;
			double y = inCoord->Y - Minimum::Y;
			x = x / Envelope::Width;
			y = y / Envelope::Height;
			return gcnew PointF(Convert::ToSingle(x), Convert::ToSingle(y));
		}

		array<PointF^> ^DrawWindow::ProjToDrawWindow(List<Coordinate^> ^inCoords)
		{
			if (inCoords == nullptr || inCoords->Count == 0)
			{
				return nullptr;
			}
			double minX = Minimum::X;
			double minY = Minimum::Y;
			double w = Envelope::Width;
			double h = Envelope::Height;
			array<PointF^> ^result = gcnew array<PointF^>(inCoords->Count);
			for (int i = 0; i < inCoords->Count; i++)
			{
				double x = inCoords[i]->X - minX;
				double y = inCoords[i]->Y - minY;
				x = x / w;
				y = y / h;
				result[i] = gcnew PointF(Convert::ToSingle(x), Convert::ToSingle(y));
			}
			return result;
		}

		Coordinate ^DrawWindow::DrawWindowToProj(PointF ^inPoint)
		{
			double x = Convert::ToDouble(inPoint);
			double y = Convert::ToDouble(inPoint);
			x = Envelope::Width * x + Minimum::X;
			y = Envelope::Height * y + Minimum::Y;
			return gcnew Coordinate(x, y);
		}

		List<Coordinate^> ^DrawWindow::DrawWindowToProj(array<PointF^> ^inPoints)
		{
			List<Coordinate^> ^result = gcnew List<Coordinate^>();

			double minX = Minimum::X;
			double minY = Minimum::Y;
			double w = Envelope::Width;
			double h = Envelope::Height;
			for each (PointF ^point in inPoints)
			{

				double x = Convert::ToDouble(point);
				double y = Convert::ToDouble(point);
				x = w * x + minX;
				y = h * y + minY;
				result->Add(gcnew Coordinate(x, y));
			}
			return result;
		}

		RectangleF ^DrawWindow::ProjToDrawWindow(IEnvelope ^env)
		{
			PointF ^ul = ProjToDrawWindow(env->Minimum.X, env->Maximum.Y);
			PointF ^lr = ProjToDrawWindow(env->Maximum.X, env->Minimum.Y);
			return gcnew RectangleF(ul->X, ul->Y, lr->X - ul->X, ul->Y - lr->Y);
		}

		IEnvelope ^DrawWindow::DrawWindowToProj(RectangleF ^window)
		{
			PointF ^lr = gcnew PointF(window->Right, window->Bottom);
			return gcnew Envelope(DrawWindowToProj(window->Location), DrawWindowToProj(lr));
		}

		IEnvelope ^DrawWindow::GeographicView::get()
		{
			return _geographicView;
		}

		void DrawWindow::GeographicView::set(IEnvelope ^value)
		{
			_geographicView = value;
		}

		RectangleF ^DrawWindow::GetDrawWindowView()
		{
			return ProjToDrawWindow(_geographicView);
		}

		RectangleF ^DrawWindow::View::get()
		{
			return ProjToDrawWindow(_geographicView);
		}
	}
}
