#include "PolygonCategory.h"
#include "PolygonSymbolizer.h"
#include "IPolygonSymbolizer.h"
#include "../../ScaleModes.h"
#include "Patterns/IPattern.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PolygonCategory::PolygonCategory()
		{
			Symbolizer = gcnew PolygonSymbolizer();
			SelectionSymbolizer = gcnew PolygonSymbolizer(true);
		}

		PolygonCategory::PolygonCategory(Color ^fillColor, Color ^outlineColor, double outlineWidth)
		{
			Symbolizer = gcnew PolygonSymbolizer(fillColor, outlineColor, outlineWidth);
			SelectionSymbolizer = gcnew PolygonSymbolizer(Color::Cyan, Color::DarkCyan, outlineWidth);
		}

		PolygonCategory::PolygonCategory(Image ^picture, WrapMode ^wrap, double angle)
		{
			Symbolizer = gcnew PolygonSymbolizer(picture, wrap, angle);
			SelectionSymbolizer = gcnew PolygonSymbolizer(Color::Cyan);
		}

		PolygonCategory::PolygonCategory(Image ^picture, WrapMode ^wrap, double angle, Color ^outlineColor, double outlineWidth)
		{
			Symbolizer = gcnew PolygonSymbolizer(picture, wrap, angle, outlineColor, outlineWidth);
			SelectionSymbolizer = gcnew PolygonSymbolizer(Color::Cyan, Color::DarkCyan);
		}

		PolygonCategory::PolygonCategory(Color ^startColor, Color ^endColor, double angle, GradientTypes style, Color ^outlineColor, double outlineWidth)
		{
			Symbolizer = gcnew PolygonSymbolizer(startColor, endColor, angle, style, outlineColor, outlineWidth);
			SelectionSymbolizer = gcnew PolygonSymbolizer(Color::LightCyan, Color::DarkCyan, angle, style, Color::DarkCyan, outlineWidth);
		}

		PolygonCategory::PolygonCategory(IEnvelope ^extent)
		{
			Symbolizer = gcnew PolygonSymbolizer(false, extent);
			SelectionSymbolizer = gcnew PolygonSymbolizer(true, extent);
		}

		PolygonCategory::PolygonCategory(IPolygonSymbolizer ^polygonSymbolizer)
		{
			Symbolizer = polygonSymbolizer;
			IPolygonSymbolizer ^select = polygonSymbolizer->Copy();
			select->OutlineSymbolizer->ScaleMode = ScaleModes::Symbolic;
		}

		Color ^PolygonCategory::GetColor()
		{
			if (Symbolizer == nullptr || Symbolizer->Patterns == nullptr || Symbolizer->Patterns->Count == 0)
			{
				return Color::Gray;
			}
			IPattern ^p = Symbolizer->Patterns[0];
			return p->GetFillColor();
		}

		void PolygonCategory::SetColor(Color ^color)
		{
			if (Symbolizer == nullptr || Symbolizer->Patterns == nullptr || Symbolizer->Patterns->Count == 0)
			{
				return;
			}
			Symbolizer->Patterns[0]->SetFillColor(color);
		}

		IPolygonSymbolizer ^PolygonCategory::Symbolizer::get()
		{
			return dynamic_cast<IPolygonSymbolizer^>(FeatureCategory::Symbolizer);
		}

		void PolygonCategory::Symbolizer::set(IPolygonSymbolizer ^value)
		{
			FeatureCategory::Symbolizer = value;
		}

		IPolygonSymbolizer ^PolygonCategory::SelectionSymbolizer::get()
		{
			return dynamic_cast<IPolygonSymbolizer^>(FeatureCategory::SelectionSymbolizer);
		}

		void PolygonCategory::SelectionSymbolizer::set(IPolygonSymbolizer ^value)
		{
			FeatureCategory::SelectionSymbolizer = value;
		}
	}
}
