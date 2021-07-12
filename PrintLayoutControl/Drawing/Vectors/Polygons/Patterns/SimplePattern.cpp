using namespace System;

#include "SimplePattern.h"
#include "../../Lines/Strokes/ISimpleStroke.h"
#include "../../../ColorEM.h"

using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		SimplePattern::SimplePattern()
		{
			Color ^c = Global::RandomLightColor(1.0F);
			Configure(c);
		}

		SimplePattern::SimplePattern(Color ^fillColor)
		{
			Outline = nullptr;
			Configure(fillColor);
		}

		void SimplePattern::Configure(Color ^fillColor)
		{
			if (Outline != nullptr)
			{
				if (Outline->Strokes->Count > 0)
				{
					ISimpleStroke ^ss = dynamic_cast<ISimpleStroke^>(Outline->Strokes[0]);
					if (ss != nullptr)
					{
						fillColor = TopoGraphicxGIS::Drawing::ColorEM::Lighter(ss->Color, .5F);
					}
				}
			}
			_fillColor = fillColor;
		}

		Color ^SimplePattern::GetFillColor()
		{
			return _fillColor;
		}

		void SimplePattern::SetFillColor(Color ^color)
		{
			_fillColor = color;
		}

		void SimplePattern::FillPath(Graphics ^g, System::Drawing::Drawing2D::GraphicsPath ^gp)
		{
			Brush ^b = gcnew SolidBrush(_fillColor);
			g->FillPath(b, gp);
			delete b;
		}

		Color ^SimplePattern::FillColor::get()
		{
			return _fillColor;
		}

		void SimplePattern::FillColor::set(Color ^value)
		{
			_fillColor = value;
		}

		float SimplePattern::Opacity::get()
		{
			return TopoGraphicxGIS::Drawing::ColorEM::GetOpacity(_fillColor);
		}

		void SimplePattern::Opacity::set(float value)
		{
			_fillColor = TopoGraphicxGIS::Drawing::ColorEM::ToTransparent(_fillColor, value);
		}
	}
}
