#include "BreakSliderEventArgs.h"
#include "BreakSlider.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		BreakSliderEventArgs::BreakSliderEventArgs(BreakSlider ^slider)
		{
			_slider = slider;
		}

		BreakSlider ^BreakSliderEventArgs::Slider::get()
		{
			return _slider;
		}

		void BreakSliderEventArgs::Slider::set(BreakSlider ^value)
		{
			_slider = value;
		}
	}
}
