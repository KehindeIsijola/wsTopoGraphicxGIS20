#include "LineSymbolizer.h"
#include "Strokes/IStroke.h"
#include "Strokes/SimpleStroke.h"
#include "Strokes/CartographicStroke.h"
#include "Strokes/ICartographicStroke.h"
#include "Strokes/ISimpleStroke.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LineSymbolizer::LineSymbolizer()
		{
			_strokes = gcnew CopyList<IStroke^>();
			_strokes->Add(gcnew SimpleStroke());
		}

		LineSymbolizer::LineSymbolizer(Color ^fillColor, Color ^borderColor, double width, DashStyle ^dash, LineCap ^caps)
		{
			_strokes = gcnew CopyList<IStroke^>();
			ICartographicStroke ^bs = gcnew CartographicStroke(borderColor);
			bs->Width = width;
			bs->StartCap = caps;
			bs->EndCap = caps;
			bs->DashStyle = dash;
			bs->CompoundArray = gcnew array<float>{0.0F, 0.2F, 0.8F, 1.0F};
			_strokes->Add(bs);

			ICartographicStroke ^cs = gcnew CartographicStroke(fillColor);
			cs->Width = width;
			cs->StartCap = caps;
			cs->EndCap = caps;
			cs->DashStyle = dash;
			cs->Width = width - 2;
			cs->CompoundArray = gcnew array<float>{.2F, .8F};
			_strokes->Add(cs);
		}

		LineSymbolizer::LineSymbolizer(IEnumerable<IStroke^> ^strokes)
		{
			_strokes = gcnew CopyList<IStroke^>();
			for each (IStroke ^stroke in strokes)
			{
				_strokes->Add(stroke);
			}
		}

		LineSymbolizer::LineSymbolizer(bool selected)
		{
			_strokes = gcnew CopyList<IStroke^>();
			if (selected)
			{
				_strokes->Add(gcnew CartographicStroke(Color::Cyan));
			}
			else
			{
				_strokes->Add(gcnew CartographicStroke());
			}
		}

		LineSymbolizer::LineSymbolizer(Color ^color, double width)
		{
			_strokes = gcnew CopyList<IStroke^>();
			_strokes->Add(gcnew SimpleStroke(width, color));
		}

		LineSymbolizer::LineSymbolizer(IEnvelope ^env, bool selected)
		{
			_strokes = gcnew CopyList<IStroke^>();
			ICartographicStroke ^myStroke = gcnew CartographicStroke();
			if (selected)
			{
				myStroke->Color = Color::Cyan;
			}
			myStroke->Width = 1;
			_strokes->Add(myStroke);
		}

		void LineSymbolizer::Draw(Graphics ^g, Rectangle ^target)
		{
			for each (IStroke ^stroke in _strokes)
			{
				Pen ^p = stroke->ToPen(1);
				g->DrawLine(p, gcnew System::Drawing::Point(target->X, target->Y + target->Height / 2), gcnew System::Drawing::Point(target->Right, target->Y + target->Height / 2));
				delete p;
			}
		}

		void LineSymbolizer::DrawPath(Graphics ^g, GraphicsPath ^gp, double scaleWidth)
		{
			for each (IStroke ^stroke in _strokes)
			{
				Pen ^p = stroke->ToPen(scaleWidth);
				g->DrawPath(p, gp);
				delete p;
			}
		}

		Color ^LineSymbolizer::GetFillColor()
		{

			if (_strokes == nullptr)
			{
				return Color::Empty;
			}
			if (_strokes->Count == 0)
			{
				return Color::Empty;
			}
			ISimpleStroke ^ss = dynamic_cast<ISimpleStroke^>(_strokes[_strokes->Count - 1]);
			return ss != nullptr ? ss->Color : Color::Empty;
		}

		void LineSymbolizer::SetFillColor(Color ^fillColor)
		{
			if (_strokes == nullptr)
			{
				return;
			}
			if (_strokes->Count == 0)
			{
				return;
			}
			ISimpleStroke ^ss = dynamic_cast<ISimpleStroke^>(_strokes[_strokes->Count - 1]);
			if (ss != nullptr)
			{
				ss->Color = fillColor;
			}

		}

		double LineSymbolizer::GetWidth()
		{

			double w = 0;
			if (_strokes == nullptr)
			{
				return 1;
			}
			for each (IStroke ^stroke in _strokes)
			{
				ISimpleStroke ^ss = dynamic_cast<ISimpleStroke^>(stroke);
				if (ss == nullptr)
				{
					continue;
				}
				if (ss->Width > w)
				{
					w = ss->Width;
				}
			}
			return w;
		}

		void LineSymbolizer::SetWidth(double width)
		{
			if (_strokes == nullptr)
			{
				return;
			}
			if (_strokes->Count == 0)
			{
				return;
			}
			double rat = width / GetWidth();
			for each (ISimpleStroke ^stroke in _strokes)
			{
				stroke->Width *= rat;
			}

		}

		void LineSymbolizer::SetOutline(Color ^outlineColor, double width)
		{
			double w = GetWidth();
			_strokes->Insert(0, gcnew SimpleStroke(w + 2 * width, Color::Black));
			FeatureSymbolizer::SetOutline(outlineColor, width);
		}

		IList<IStroke^> ^LineSymbolizer::Strokes::get()
		{
			return _strokes;
		}

		void LineSymbolizer::Strokes::set(IList<IStroke^> ^value)
		{
			_strokes = value;
		}
	}
}
