#include "ColorRangeEventArgs.h"

using namespace System;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ColorRangeEventArgs::ColorRangeEventArgs(Color ^startColor, Color ^endColor, int hueShift, bool hsl, bool useRange)
		{
			_startColor = startColor;
			_endColor = endColor;
			_hueShift = hueShift;
			_hsl = hsl;
			_useColorRange = useRange;
		}

		Color ^ColorRangeEventArgs::StartColor::get()
		{
			return _startColor;
		}

		void ColorRangeEventArgs::StartColor::set(Color ^value)
		{
			_startColor = value;
		}

		Color ^ColorRangeEventArgs::EndColor::get()
		{
			return _endColor;
		}

		void ColorRangeEventArgs::EndColor::set(Color ^value)
		{
			_endColor = value;
		}

		int ColorRangeEventArgs::HueShift::get()
		{
			return _hueShift;
		}

		void ColorRangeEventArgs::HueShift::set(int value)
		{
			_hueShift = value;
		}

		bool ColorRangeEventArgs::HSL::get()
		{
			return _hsl;
		}

		void ColorRangeEventArgs::HSL::set(bool value)
		{
			_hsl = value;
		}

		bool ColorRangeEventArgs::UseColorRange::get()
		{
			return _useColorRange;
		}

		void ColorRangeEventArgs::UseColorRange::set(bool value)
		{
			_useColorRange = value;
		}
	}
}
