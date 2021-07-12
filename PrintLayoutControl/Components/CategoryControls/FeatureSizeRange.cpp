#include "FeatureSizeRange.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		FeatureSizeRange::FeatureSizeRange()
		{

		}

		FeatureSizeRange::FeatureSizeRange(IFeatureSymbolizer ^symbolizer, double start, double end)
		{
			_symbolizer = symbolizer;
			_start = start;
			_end = end;
		}

		IFeatureSymbolizer ^FeatureSizeRange::GetSymbolizer(double size, Color ^color)
		{
			IFeatureSymbolizer ^copy = _symbolizer->Copy();
			// preserve aspect ratio, larger dimension specified
			IPointSymbolizer ^ps = dynamic_cast<IPointSymbolizer^>(copy);
			if (ps != nullptr)
			{
				Size2D ^s = ps->GetSize();
				double ratio = size / Math::Max(s->Width, s->Height);
				s->Width *= ratio;
				s->Height *= ratio;
				ps->SetSize(s);
				ps->SetFillColor(color);
			}
			ILineSymbolizer ^ls = dynamic_cast<ILineSymbolizer^>(copy);
			if (ls != nullptr)
			{
				ls->SetWidth(size);
				ls->SetFillColor(color);
			}
			return copy;
		}

		IFeatureSymbolizer ^FeatureSizeRange::Symbolizer::get()
		{
			return _symbolizer;
		}

		void FeatureSizeRange::Symbolizer::set(IFeatureSymbolizer ^value)
		{
			_symbolizer = value;
		}

		double FeatureSizeRange::Start::get()
		{
			return _start;
		}

		void FeatureSizeRange::Start::set(double value)
		{
			_start = value;
		}

		double FeatureSizeRange::End::get()
		{
			return _end;
		}

		void FeatureSizeRange::End::set(double value)
		{
			_end = value;
		}

		bool FeatureSizeRange::UseSizeRange::get()
		{
			return _useSizeRange;
		}

		void FeatureSizeRange::UseSizeRange::set(bool value)
		{
			_useSizeRange = value;
		}
	}
}
