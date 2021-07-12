#include "EditorSettings.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		EditorSettings::EditorSettings()
		{
			_hsl = true;
			_useColor = true;
			_startColor = Global::ColorFromHSL(5, .7, .7);
			_endColor = Global::ColorFromHSL(345, .8, .8);
			_maxSampleCount = 10000;
			_intervalMethod = IntervalMethods::EqualInterval;
			_rampColors = true;
			_intervalSnapMethod = IntervalSnapMethods::Rounding;
			_intervalRoundingDigits = 0;
			_numBreaks = 5;
		}

		Color ^EditorSettings::EndColor::get()
		{
			return _endColor;
		}

		void EditorSettings::EndColor::set(Color ^value)
		{
			_endColor = value;
		}

		String ^EditorSettings::ExcludeExpression::get()
		{
			return _excludeExpression;
		}

		void EditorSettings::ExcludeExpression::set(String ^value)
		{
			_excludeExpression = value;
		}

		bool EditorSettings::HueSatLight::get()
		{
			return _hsl;
		}

		void EditorSettings::HueSatLight::set(bool value)
		{
			_hsl = value;
		}

		int EditorSettings::HueShift::get()
		{
			return _hueShift;
		}

		void EditorSettings::HueShift::set(int value)
		{
			_hueShift = value;
		}

		IntervalMethods EditorSettings::IntervalMethod::get()
		{
			return _intervalMethod;
		}

		void EditorSettings::IntervalMethod::set(IntervalMethods value)
		{
			_intervalMethod = value;
		}

		int EditorSettings::MaxSampleCount::get()
		{
			return _maxSampleCount;
		}

		void EditorSettings::MaxSampleCount::set(int value)
		{
			_maxSampleCount = value;
		}

		int EditorSettings::NumBreaks::get()
		{
			return _numBreaks;
		}

		void EditorSettings::NumBreaks::set(int value)
		{
			_numBreaks = value;
		}

		bool EditorSettings::RampColors::get()
		{
			return _rampColors;
		}

		void EditorSettings::RampColors::set(bool value)
		{
			_rampColors = value;
		}

		Color ^EditorSettings::StartColor::get()
		{
			return _startColor;
		}

		void EditorSettings::StartColor::set(Color ^value)
		{
			_startColor = value;
		}

		bool EditorSettings::UseColorRange::get()
		{
			return _useColor;
		}

		void EditorSettings::UseColorRange::set(bool value)
		{
			_useColor = value;
		}

		IntervalSnapMethods EditorSettings::IntervalSnapMethod::get()
		{
			return _intervalSnapMethod;
		}

		void EditorSettings::IntervalSnapMethod::set(IntervalSnapMethods value)
		{
			_intervalSnapMethod = value;
		}

		int EditorSettings::IntervalRoundingDigits::get()
		{
			return _intervalRoundingDigits;
		}

		void EditorSettings::IntervalRoundingDigits::set(int value)
		{
			_intervalRoundingDigits = value;
		}
	}
}
