#include "GradientPattern.h"
#include "../../../ColorEM.h"
#include "../../../GraphicsPathEM.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		GradientPattern::GradientPattern()
		{
			_gradientType = GradientTypes::Linear;
			_colors = gcnew array<Color^>(2);
			_colors[0] = Global::RandomLightColor(1.0F);
			_colors[1] = TopoGraphicxGIS::Drawing::ColorEM::Darker(_colors[0], .3F);
			_positions = gcnew array<float> {0.0F, 1.0F};
			_angle = -45;
		}

		GradientPattern::GradientPattern(Color ^startColor, Color ^endColor)
		{
			_gradientType = GradientTypes::Linear;
			_colors = gcnew array<Color^>(2);
			_colors[0] = startColor;
			_colors[1] = endColor;
			_positions = gcnew array<float> {0.0F, 1.0F};
			_angle = -45;
		}

		GradientPattern::GradientPattern(Color ^startColor, Color ^endColor, double angle)
		{
			_gradientType = GradientTypes::Linear;
			_colors = gcnew array<Color^>(2);
			_colors[0] = startColor;
			_colors[1] = endColor;
			_positions = gcnew array<float> {0.0F, 1.0F};
			_angle = angle;
		}

		GradientPattern::GradientPattern(Color ^startColor, Color ^endColor, double angle, GradientTypes style)
		{
			_gradientType = style;
			_colors = gcnew array<Color^>(2);
			_colors[0] = startColor;
			_colors[1] = endColor;
			_positions = gcnew array<float> {0.0F, 1.0F};
			_angle = angle;
		}

		Color ^GradientPattern::GetFillColor()
		{
			Color ^l = _colors[0];
			Color ^h = _colors[_colors->Length - 1];
			int a = (l->A + h->A) / 2;
			int r = (l->R + h->R) / 2;
			int g = (l->G + h->G) / 2;
			int b = (l->B + h->B) / 2;
			return Color::FromArgb(a,r,g,b);
		}

		void GradientPattern::SetFillColor(Color ^color)
		{
			if (_colors == nullptr || _colors->Length == 0)
			{
				return;
			}
			if (_colors->Length == 1)
			{
				_colors[0] = color;
				return;
			}
			Color ^l = _colors[0];
			Color ^h = _colors[_colors->Length - 1];
			int da = (h->A - l->A) / 2;
			int dr = (h->R - l->R) / 2;
			int dg = (h->G - l->G) / 2;
			int db = (h->B - l->B) / 2;
			_colors[0] = Color::FromArgb(ByteSize(color->A - da), ByteSize(color->R - dr), ByteSize(color->G - dg), ByteSize(color->B - db));
			_colors[_colors->Length - 1] = Color::FromArgb(ByteSize(color->A + da), ByteSize(color->R + dr), ByteSize(color->G + dg), ByteSize(color->B + db));

		}

		int GradientPattern::ByteSize(int value)
		{
			if (value > 255)
			{
				return 255;
			}
			return value < 0 ? 0 : value;
		}

		double GradientPattern::Angle::get()
		{
			return _angle;
		}

		void GradientPattern::Angle::set(double value)
		{
			_angle = value;
		}

		array<Color^> ^GradientPattern::Colors::get()
		{
			return _colors;
		}

		void GradientPattern::Colors::set(array<Color^> ^value)
		{
			_colors = value;
		}

		array<float> ^GradientPattern::Positions::get()
		{
			return _positions;
		}

		void GradientPattern::Positions::set(array<float> ^value)
		{
			_positions = value;
		}

		GradientTypes GradientPattern::GradientType::get()
		{
			return _gradientType;
		}

		void GradientPattern::GradientType::set(GradientTypes value)
		{
			_gradientType = value;
		}

		void GradientPattern::FillPath(Graphics ^g, GraphicsPath ^gp)
		{
			RectangleF ^bounds = Bounds;
			if (bounds->IsEmpty)
			{
				bounds = TopoGraphicxGIS::Drawing::GraphicsPathEM::GetBounds(gp);
			}
			if (bounds->Width == 0 || bounds->Height == 0)
			{
				return;
			}
			if (_gradientType == GradientTypes::Linear)
			{
				LinearGradientBrush ^b = gcnew LinearGradientBrush(bounds, _colors[0], _colors[_colors->Length - 1], safe_cast<float>(-_angle));
				ColorBlend ^cb = gcnew ColorBlend();
				cb->Positions = _positions;
				cb->Colors = _colors;
				b->InterpolationColors = cb;
				g->FillPath(b, gp);
				delete b;

			}
			else if (_gradientType == GradientTypes::Circular)
			{
				GraphicsPath ^round = gcnew GraphicsPath();
				PointF ^center = gcnew PointF(bounds->X + bounds->Width / 2, bounds->Y + bounds->Height / 2);
				float x = safe_cast<float>(center->X - Math::Sqrt(2) * bounds->Width / 2);
				float y = safe_cast<float>(center->Y - Math::Sqrt(2) * bounds->Height / 2);
				float w = safe_cast<float>(bounds->Width * Math::Sqrt(2));
				float h = safe_cast<float>(bounds->Height * Math::Sqrt(2));
				RectangleF ^circum = gcnew RectangleF(x, y, w, h);
				round->AddEllipse(circum);
				PathGradientBrush ^pgb = gcnew PathGradientBrush(round);
				ColorBlend ^cb = gcnew ColorBlend();
				cb->Colors = _colors;
				cb->Positions = _positions;
				pgb->InterpolationColors = cb;
				g->FillPath(pgb, gp);
				delete pgb;
			}
			else if (_gradientType == GradientTypes::Rectangular)
			{
				GraphicsPath ^rect = gcnew GraphicsPath();
				array<PointF^> ^points = gcnew array<PointF^>(5);
				PointF ^center = gcnew PointF(bounds->X + bounds->Width / 2, bounds->Y + bounds->Height / 2);
				double a = bounds->Width / 2;
				double b = bounds->Height / 2;
				double angle = _angle;
				if (angle < 0)
				{
					angle = 360 + angle;
				}
				angle = angle % 90;
				angle = 2 * (Math::PI * angle / 180);
				double x = a * Math::Cos(angle);
				double y = -b - a * Math::Sin(angle);
				points[0] = gcnew PointF(safe_cast<float>(x) + center->X, safe_cast<float>(y) + center->Y);
				x = a + b * Math::Sin(angle);
				y = b * Math::Cos(angle);
				points[1] = gcnew PointF(safe_cast<float>(x) + center->X, safe_cast<float>(y) + center->Y);
				x = -a * Math::Cos(angle);
				y = b + a * Math::Sin(angle);
				points[2] = gcnew PointF(safe_cast<float>(x) + center->X, safe_cast<float>(y) + center->Y);
				x = -a - b * Math::Sin(angle);
				y = -b * Math::Cos(angle);
				points[3] = gcnew PointF(safe_cast<float>(x) + center->X, safe_cast<float>(y) + center->Y);
				points[4] = points[0];
				rect->AddPolygon(points);
				PathGradientBrush ^pgb = gcnew PathGradientBrush(rect);
				ColorBlend ^cb = gcnew ColorBlend();
				cb->Colors = _colors;
				cb->Positions = _positions;
				pgb->InterpolationColors = cb;
				g->FillPath(pgb, gp);
				delete pgb;
			}

		}
	}
}
