#include "SimpleStroke.h"
#include "../../../RandomEM.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		SimpleStroke::SimpleStroke()
		{
			_color = Global::RandomDarkColor(1);
			_width = 1;
		}

		SimpleStroke::SimpleStroke(double width)
		{
			Width = width;
		}

		SimpleStroke::SimpleStroke(Color ^color)
		{
			Color = color;
			_width = 1;
		}

		SimpleStroke::SimpleStroke(double width, Color ^color)
		{
			Width = width;
			Color = color;
		}

		Color ^SimpleStroke::GetColor()
		{
			return _color;
		}

		void SimpleStroke::SetColor(Color ^color)
		{
			_color = color;
		}

		Pen ^SimpleStroke::ToPen(double width)
		{
			float w = safe_cast<float>(width * Width);
			Pen ^result = gcnew Pen(Color, w);
			result->DashStyle = _dashStyle;
			if (_dashStyle == DashStyle->Custom)
			{
				result->DashPattern = gcnew array<float> {1.0F};
			}
			result->LineJoin = LineJoin::Round;
			result->StartCap = LineCap::Round;
			result->EndCap = LineCap::Round;
			return result;
		}

		Color ^SimpleStroke::Color::get()
		{
			return _color;
		}

		void SimpleStroke::Color::set(Color ^value)
		{
			_color = value;
		}

		DashStyle ^SimpleStroke::DashStyle::get()
		{
			return _dashStyle;
		}

		void SimpleStroke::DashStyle::set(DashStyle ^value)
		{
			_dashStyle = value;
		}

		float SimpleStroke::Opacity::get()
		{
			return _color->A / 255.0F;
		}

		void SimpleStroke::Opacity::set(float value)
		{
			float val = value;
			if (val > 1)
			{
				val = 1.0F;
			}
			if (val < 0)
			{
				val = 0.0F;
			}
			_color = Color->FromArgb(safe_cast<int>(val * 255), _color->R, Color->G, Color->B);
		}

		double SimpleStroke::Width::get()
		{
			return _width;
		}

		void SimpleStroke::Width::set(double value)
		{
			_width = value;
		}

		void SimpleStroke::OnRandomize(Random ^generator)
		{
			_color = TopoGraphicxGIS::Drawing::RandomEM::NextColor(generator);
			Opacity = TopoGraphicxGIS::Drawing::RandomEM::NextFloat(generator);
			_width = TopoGraphicxGIS::Drawing::RandomEM::NextFloat(generator, 10);
			_dashStyle = TopoGraphicxGIS::Drawing::RandomEM::NextEnum<DashStyle^>(generator);
			Stroke::OnRandomize(generator);
		}
	}
}
