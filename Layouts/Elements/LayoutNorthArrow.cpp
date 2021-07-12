using namespace System;

#include "LayoutNorthArrow.h"
#include <cmath>

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{

			System::Drawing::Color ^LayoutNorthArrow::Color::get()
			{
				return _color;
			}

			void LayoutNorthArrow::Color::set(System::Drawing::Color ^value)
			{
				_color = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			TopoGraphicxGIS::Layout::Elements::NorthArrowStyle LayoutNorthArrow::NorthArrowStyle::get()
			{
				return _northArrowStyle;
			}

			void LayoutNorthArrow::NorthArrowStyle::set(TopoGraphicxGIS::Layout::Elements::NorthArrowStyle value)
			{
				_northArrowStyle = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			float LayoutNorthArrow::Rotation::get()
			{
				return _rotation;
			}

			void LayoutNorthArrow::Rotation::set(float value)
			{
				_rotation = fmod(value, 360.0);
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			LayoutNorthArrow::LayoutNorthArrow()
			{
				_color = Color->Black;
				_northArrowStyle = Layout::Elements::NorthArrowStyle::Default;
				Name = "North Arrow";
			}

			void LayoutNorthArrow::Draw(Graphics ^g, bool printing)
			{

				GraphicsPath ^gp = gcnew GraphicsPath();
				array<Point> ^pts;
				Matrix ^m = gcnew Matrix(Size->Width / 100.0F, 0.0F, 0.0F, Size->Height / 100.0F, Location->X, Location->Y);
				m->RotateAt(_rotation, PointF(50.0F, 50.0F), MatrixOrder::Prepend);

				Pen ^mypen = gcnew Pen(_color, 2.0F);
				SolidBrush ^fillBrush = gcnew SolidBrush(_color);
				mypen->LineJoin = LineJoin::Round;
				mypen->StartCap = LineCap::Round;
				mypen->EndCap = LineCap::Round;
				//All north arrows are defined as a graphics path in 100x100 size which is then scaled to fit the rectangle of the element
				switch (_northArrowStyle)
				{
					case (Layout::Elements::NorthArrowStyle::BlackArrow):

						gp->AddLine(50,5, 5,50);
						gp->AddLine(5, 50, 30, 50);
						gp->AddLine(30, 50, 30, 95);
						gp->AddLine(30, 95, 70, 95);
						gp->AddLine(70, 95, 70, 50);
						gp->AddLine(70, 50, 95, 50);
						gp->CloseFigure();
						gp->Transform(m);
						g->DrawPath(mypen, gp);
						g->FillPath(fillBrush, gp);

						//N
						gp = gcnew GraphicsPath();
						gp->AddLine(40, 80, 40, 45);
						gp->StartFigure();
						gp->AddLine(40, 45, 60, 80);
						gp->StartFigure();
						gp->AddLine(60, 80, 60, 45);
						gp->StartFigure();
						mypen->Color = Color->White;
						mypen->Width = Size->Width / 20;
						gp->Transform(m);
						g->DrawPath(mypen, gp);
						break;

					case (Layout::Elements::NorthArrowStyle::Default):

						//draw the outline
						gp->AddLine(40, 40, 5, 50);
						gp->AddLine(5, 50, 40, 60);
						gp->AddLine(40, 60, 50, 95);
						gp->AddLine(50, 95, 60, 60);
						gp->AddLine(60, 60, 95, 50);
						gp->AddLine(95, 50, 60, 40);
						gp->AddBezier(60.0F, 40.0F, 65.0F, 45.0F, 65.0F, 55.0F, 60.0F, 60.0F);
						gp->AddBezier(60.0F, 60.0F, 55.0F, 65.0F, 45.0F, 65.0F, 40.0F, 60.0F);
						gp->AddBezier(40.0F, 60.0F, 35.0F, 55.0F, 35.0F, 45.0F, 40.0F, 40.0F);
						gp->CloseFigure();

						//Draw the N
						gp->AddLine(45, 57, 45, 43);
						gp->StartFigure();
						gp->AddLine(45, 43, 55, 57);
						gp->StartFigure();
						gp->AddLine(55, 57, 55, 43);
						gp->StartFigure();
						gp->Transform(m);
						g->DrawPath(mypen, gp);

						//Draw the top arrow
						gp = gcnew GraphicsPath();
						gp->AddLine(50, 5, 60, 40);
						gp->AddBezier(60, 40, 55, 35, 45, 35, 40, 40);
						gp->CloseFigure();
						gp->Transform(m);
						g->DrawPath(mypen, gp);
						g->FillPath(fillBrush, gp);

						break;

					case (Layout::Elements::NorthArrowStyle::CenterStar):

						//Outline
						gp->AddLine(40, 40, 5, 50);
						gp->AddLine(5, 50, 40, 60);
						gp->AddLine(40, 60, 50, 95);
						gp->AddLine(50, 95, 60, 60);
						gp->AddLine(60, 60, 95, 50);
						gp->AddLine(95, 50, 60, 40);
						gp->AddBezier(60.0F, 40.0F, 65.0F, 45.0F, 65.0F, 55.0F, 60.0F, 60.0F);
						gp->AddBezier(60.0F, 60.0F, 55.0F, 65.0F, 45.0F, 65.0F, 40.0F, 60.0F);
						gp->AddBezier(40.0F, 60.0F, 35.0F, 55.0F, 35.0F, 45.0F, 40.0F, 40.0F);
						gp->AddBezier(40.0F, 40.0F, 45.0F, 35.0F, 55.0F, 35.0F, 60.0f, 40.0F);
						gp->AddLine(60, 40, 50, 5);
						gp->CloseFigure();

						//N
						gp->AddLine(47, 33, 47, 20);
						gp->StartFigure();
						gp->AddLine(47, 20, 53, 33);
						gp->StartFigure();
						gp->AddLine(53, 33, 53, 20);
						gp->StartFigure();
						gp->Transform(m);
						g->DrawPath(mypen, gp);

						//Draw the center circle
						gp = gcnew GraphicsPath();
						gp->AddLine(30, 30, 40, 50);
						gp->AddLine(40, 50, 30, 70);
						gp->AddLine(30, 70, 50, 60);
						gp->AddLine(50, 60, 70, 70);
						gp->AddLine(70, 70, 60, 50);
						gp->AddLine(60, 50, 70, 30);
						gp->AddLine(70, 30, 50,40);
						gp->CloseFigure();
						gp->Transform(m);
						g->DrawPath(mypen, gp);
						g->FillPath(fillBrush, gp);

						break;

					case (Layout::Elements::NorthArrowStyle::TriangleN):
						pts = gcnew array<Point^>(3);
						pts[0] = Point(50, 5);
						pts[1] = Point(5, 95);
						pts[2] = Point(95, 95);
						gp->AddLines(pts);
						gp->CloseFigure();
						gp->AddLine(40, 80, 40, 45);
						gp->StartFigure();
						gp->AddLine(40, 45, 60, 80);
						gp->StartFigure();
						gp->AddLine(60, 80, 60, 45);
						gp->StartFigure();
						gp->Transform(m);
						g->DrawPath(mypen, gp);
						break;

					case (Layout::Elements::NorthArrowStyle::TriangleHat):
						pts = gcnew array<Point>(3);
						pts[0] = Point(50, 5);
						pts[1] = Point(5, 60);
						pts[2] = Point(95, 60);
						gp->AddLines(pts);
						gp->CloseFigure();
						gp->AddLine(5, 95, 5, 65);
						gp->StartFigure();
						gp->AddLine(5, 65, 95, 95);
						gp->StartFigure();
						gp->AddLine(95, 95, 95, 65);
						gp->StartFigure();
						gp->Transform(m);
						g->DrawPath(mypen, gp);
						break;

					case (Layout::Elements::NorthArrowStyle::ArrowN):
						pts = gcnew array<Point>(3);
						pts[0] = Point(5,25);
						pts[1] = Point(50, 5);
						pts[2] = Point(95, 25);
						gp->AddLines(pts);
						gp->CloseFigure();
						gp->AddLine(50, 25, 50, 95);
						gp->StartFigure();
						gp->AddLine(5, 80, 5, 45);
						gp->StartFigure();
						gp->AddLine(5, 45, 95, 80);
						gp->StartFigure();
						gp->AddLine(95, 80, 95, 45);
						gp->StartFigure();
						gp->Transform(m);
						g->DrawPath(mypen, gp);
						break;
				}
				delete gp;
			}
		}
	}
}
