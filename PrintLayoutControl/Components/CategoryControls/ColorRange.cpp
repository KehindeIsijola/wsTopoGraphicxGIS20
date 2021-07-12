using namespace System;

#include "ColorRange.h"

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ColorRange::ColorRange()
		{
			_color = Color->Gray;
			_range = gcnew Range(nullptr, nullptr);
		}

		ColorRange::ColorRange(Color ^color)
		{
			_color = color;
			_range = gcnew Range(nullptr, nullptr);
		}

		ColorRange::ColorRange(Color ^color, Range ^range)
		{
			_color = color;
			_range = range;
		}

		ColorRange::ColorRange(Color ^color, Nullable<double> min, Nullable<double> max)
		{
			_color = color;
			_range = gcnew Range(min, max);
		}

		bool ColorRange::Contains(double value)
		{
			return _range->Contains(value);
		}

		Color ^ColorRange::Color::get()
		{
			return _color;
		}

		void ColorRange::Color::set(Color ^value)
		{
			_color = value;
		}

		Range ^ColorRange::Range::get()
		{
			return _range;
		}

		void ColorRange::Range::set(Range ^value)
		{
			_range = value;
		}
	}
}
