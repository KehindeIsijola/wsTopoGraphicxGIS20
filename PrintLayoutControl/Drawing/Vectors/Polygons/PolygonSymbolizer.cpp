#include "PolygonSymbolizer.h"
#include "Patterns/IPattern.h"
#include "Patterns/SimplePattern.h"
#include "../Lines/LineSymbolizer.h"
#include "Patterns/GradientPattern.h"
#include "Patterns/PicturePattern.h"
#include "../Lines/ILineSymbolizer.h"
#include "Patterns/ISimplePattern.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PolygonSymbolizer::PolygonSymbolizer()
		{
			_patterns = gcnew CopyList<IPattern^>();
			_patterns->Add(gcnew SimplePattern());
		}

		PolygonSymbolizer::PolygonSymbolizer(Color ^fillColor, Color ^outlineColor)
		{
			_patterns = gcnew CopyList<IPattern^>();
			_patterns->Add(gcnew SimplePattern(fillColor));
			OutlineSymbolizer = gcnew LineSymbolizer(outlineColor, 1);

		}

		PolygonSymbolizer::PolygonSymbolizer(Color ^fillColor, Color ^outlineColor, double outlineWidth)
		{
			_patterns = gcnew CopyList<IPattern^>();
			_patterns->Add(gcnew SimplePattern(fillColor));
			OutlineSymbolizer = gcnew LineSymbolizer(outlineColor, outlineWidth);
		}

		PolygonSymbolizer::PolygonSymbolizer(Color ^startColor, Color ^endColor, double angle, GradientTypes style)
		{
			_patterns = gcnew CopyList<IPattern^>();
			_patterns->Add(gcnew GradientPattern(startColor, endColor, angle, style));
		}

		PolygonSymbolizer::PolygonSymbolizer(Color ^startColor, Color ^endColor, double angle, GradientTypes style, Color ^outlineColor, double outlineWidth)
		{
			_patterns = gcnew CopyList<IPattern^>();
			_patterns->Add(gcnew GradientPattern(startColor, endColor, angle, style));
			OutlineSymbolizer = gcnew LineSymbolizer(outlineColor, outlineWidth);
		}

		PolygonSymbolizer::PolygonSymbolizer(Image ^picture, WrapMode ^wrap, double angle)
		{
			_patterns = gcnew CopyList<IPattern^>();
			_patterns->Add(gcnew PicturePattern(picture, wrap, angle));
		}

		PolygonSymbolizer::PolygonSymbolizer(Image ^picture, WrapMode ^wrap, double angle, Color ^outlineColor, double outlineWidth)
		{
			_patterns = gcnew CopyList<IPattern^>();
			_patterns->Add(gcnew PicturePattern(picture, wrap, angle));
			OutlineSymbolizer = gcnew LineSymbolizer(outlineColor, outlineWidth);
		}

		PolygonSymbolizer::PolygonSymbolizer(IEnumerable<IPattern^> ^patterns)
		{
			_patterns = gcnew CopyList<IPattern^>();
			for each (IPattern ^pattern in patterns)
			{
				_patterns->Add(pattern);
			}
		}

		PolygonSymbolizer::PolygonSymbolizer(Color ^fillColor)
		{
			_patterns = gcnew CopyList<IPattern^>();
			_patterns->Add(gcnew SimplePattern(fillColor));
		}

		PolygonSymbolizer::PolygonSymbolizer(bool selected)
		{
			_patterns = gcnew CopyList<IPattern^>();
			if (selected)
			{
				_patterns->Add(gcnew SimplePattern(Color::Cyan));
				OutlineSymbolizer = gcnew LineSymbolizer(Color::DarkCyan, 1);
			}
			else
			{
				_patterns->Add(gcnew SimplePattern());
			}
		}

		PolygonSymbolizer::PolygonSymbolizer(bool selected, IEnvelope ^extents)
		{
			_patterns = gcnew CopyList<IPattern^>();
			if (selected)
			{
				_patterns->Add(gcnew SimplePattern(Color::Cyan));
				OutlineSymbolizer = gcnew LineSymbolizer(Color::DarkCyan, 1);
			}
			else
			{
				_patterns->Add(gcnew SimplePattern());
			}
		}

		void PolygonSymbolizer::SetOutline(Color ^outlineColor, double width)
		{
			if (_patterns == nullptr)
			{
				return;
			}
			if (_patterns->Count == 0)
			{
				return;
			}
			for each (IPattern ^pattern in _patterns)
			{
				pattern->Outline->SetFillColor(outlineColor);
				pattern->Outline->SetWidth(width);
				pattern->UseOutline = true;
			}
			FeatureSymbolizer::SetOutline(outlineColor, width);
		}

		double PolygonSymbolizer::GetOutlineWidth()
		{
			if (_patterns == nullptr)
			{
				return 0;
			}
			if (_patterns->Count == 0)
			{
				return 0;
			}
			double w = 0;
			for each (IPattern ^pattern in _patterns)
			{
				double tempWidth = pattern->Outline->GetWidth();
				if (tempWidth > w)
				{
					w = tempWidth;
				}
			}
			return w;
		}

		void PolygonSymbolizer::SetOutlineWidth(double width)
		{

			if (_patterns == nullptr)
			{
				return;
			}
			if (_patterns->Count == 0)
			{
				return;
			}
			for each (IPattern ^pattern in _patterns)
			{
				pattern->Outline->SetWidth(width);
			}

		}

		ILineSymbolizer ^PolygonSymbolizer::OutlineSymbolizer::get()
		{
			if (_patterns == nullptr)
			{
				return nullptr;
			}
			if (_patterns->Count == 0)
			{
				return nullptr;
			}
			return _patterns[_patterns->Count - 1]->Outline;
		}

		void PolygonSymbolizer::OutlineSymbolizer::set(ILineSymbolizer ^value)
		{
			if (_patterns == nullptr)
			{
				return;
			}
			if (_patterns->Count == 0)
			{
				return;
			}
			_patterns[_patterns->Count - 1]->Outline = value;
		}

		IList<IPattern^> ^PolygonSymbolizer::Patterns::get()
		{
			return _patterns;
		}

		void PolygonSymbolizer::Patterns::set(IList<IPattern^> ^value)
		{
			//if (_patterns != null) OnIgnorePatternEvents();
			_patterns = value;
			//if (_patterns != null) OnHandlePatternEvents();
		}

		Color ^PolygonSymbolizer::GetFillColor()
		{
			if (_patterns == nullptr)
			{
				return Color::Empty;
			}
			if (_patterns->Count == 0)
			{
				return Color::Empty;
			}
			return _patterns[_patterns->Count - 1]->GetFillColor();
		}

		void PolygonSymbolizer::SetFillColor(Color ^color)
		{
			if (_patterns == nullptr)
			{
				return;
			}
			if (_patterns->Count == 0)
			{
				return;
			}
			ISimplePattern ^sp = dynamic_cast<ISimplePattern^>(_patterns[_patterns->Count - 1]);
			if (sp == nullptr)
			{
				sp = gcnew SimplePattern();
				_patterns[_patterns->Count - 1] = sp;
			}
			sp->FillColor = color;
		}

		void PolygonSymbolizer::Patterns_ItemChanged(Object ^sender, EventArgs ^e)
		{
			OnItemChanged();
		}

		void PolygonSymbolizer::OnHandlePatternEvents()
		{
			IChangeEventList<IPattern^> ^patterns = dynamic_cast<IChangeEventList<IPattern^>^>(_patterns);
			if (patterns != nullptr)
			{
				patterns->ItemChanged += Patterns_ItemChanged;
			}
		}

		void PolygonSymbolizer::OnIgnorePatternEvents()
		{
			IChangeEventList<IPattern^> ^patterns = dynamic_cast<IChangeEventList<IPattern^>^>(_patterns);
			if (patterns != nullptr)
			{
				patterns->ItemChanged -= Patterns_ItemChanged;
			}
		}

		void PolygonSymbolizer::Draw(Graphics ^g, Rectangle ^target)
		{
			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddRectangle(target);
			for each (IPattern ^pattern in _patterns)
			{
				pattern->Bounds = gcnew RectangleF(target->X, target->Y, target->Width, target->Height);
				pattern->FillPath(g, gp);
			}
			for each (IPattern ^pattern in _patterns)
			{
				if (pattern->Outline != nullptr)
				{
					pattern->Outline->DrawPath(g, gp, 1);
				}
			}
			delete gp;
		}
	}
}
