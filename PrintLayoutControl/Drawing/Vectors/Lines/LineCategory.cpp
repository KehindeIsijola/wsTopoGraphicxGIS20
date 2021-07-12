#include "LineCategory.h"
#include "LineSymbolizer.h"
#include "ILineSymbolizer.h"
#include "Strokes/ISimpleStroke.h"
#include "Strokes/IStroke.h"

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Design;
using namespace System::ComponentModel;
using namespace System;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LineCategory::LineCategory()
		{
			Symbolizer = gcnew LineSymbolizer();
			SelectionSymbolizer = gcnew LineSymbolizer(true);
		}

		LineCategory::LineCategory(Color ^fillColor, Color ^borderColor, double width, DashStyle ^dash, LineCap ^caps)
		{
			Symbolizer = gcnew LineSymbolizer(fillColor, borderColor, width, dash, caps);
			SelectionSymbolizer = gcnew LineSymbolizer(Color::Cyan, Color::DarkCyan, width, dash, caps);
		}

		LineCategory::LineCategory(Color ^color, double width)
		{
			Symbolizer = gcnew LineSymbolizer(color, width);
			SelectionSymbolizer = gcnew LineSymbolizer(Color::Cyan, width);
		}

		LineCategory::LineCategory(IEnvelope ^extent)
		{
			Symbolizer = gcnew LineSymbolizer(extent, false);
			SelectionSymbolizer = gcnew LineSymbolizer(extent, true);
		}

		LineCategory::LineCategory(ILineSymbolizer ^lineSymbolizer)
		{
			Symbolizer = lineSymbolizer;
			ILineSymbolizer ^select = lineSymbolizer->Copy();
			SelectionSymbolizer = select;
			if (select->Strokes != nullptr && select->Strokes->Count > 0)
			{
				ISimpleStroke ^ss = dynamic_cast<ISimpleStroke^>(select->Strokes[select->Strokes->Count - 1]);
				if (ss != nullptr)
				{
					ss->Color = Color::Cyan;
				}
			}
		}

		Color ^LineCategory::GetColor()
		{
			if (Symbolizer == nullptr || Symbolizer->Strokes == nullptr || Symbolizer->Strokes->Count == 0)
			{
				return Color::Gray;
			}
			IStroke ^p = Symbolizer->Strokes[0];
			return p->GetColor();
		}

		void LineCategory::SetColor(Color ^color)
		{
			if (Symbolizer == nullptr || Symbolizer->Strokes == nullptr || Symbolizer->Strokes->Count == 0)
			{
				return;
			}
			Symbolizer->Strokes[0]->SetColor(color);

		}

		ILineSymbolizer ^LineCategory::Symbolizer::get()
		{
			return dynamic_cast<ILineSymbolizer^>(FeatureCategory::Symbolizer);
		}

		void LineCategory::Symbolizer::set(ILineSymbolizer ^value)
		{
			FeatureCategory::Symbolizer = value;
		}

		ILineSymbolizer ^LineCategory::SelectionSymbolizer::get()
		{
			return dynamic_cast<ILineSymbolizer^>(FeatureCategory::SelectionSymbolizer);
		}

		void LineCategory::SelectionSymbolizer::set(ILineSymbolizer ^value)
		{
			FeatureCategory::SelectionSymbolizer = value;
		}
	}
}
