#include "Category.h"
#include "Range.h"
#include "EditorSettings.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Category::Category()
		{

		}

		Category::Category(Nullable<double> startValue, Nullable<double> endValue)
		{
			_range = gcnew Range(startValue, endValue);
		}

		Category::Category(double value)
		{
			_range = gcnew Range(value, value);
		}

		void Category::ApplySnapping(IntervalSnapMethods method, int numDigits, List<double> ^values)
		{
			switch (method)
			{
				case IntervalSnapMethods::None:
					break;
				case IntervalSnapMethods::SignificantFigures:
					if (Maximum.HasValue)
					{
						int digits = numDigits;
						double max = safe_cast<double>(Maximum);
						int md = safe_cast<int>(Math::Ceiling(Math::Log10(max)));
						md -= digits;
						double norm = Math::Pow(10, md);
						double val = safe_cast<double>(Maximum);
						Maximum = norm * Math::Round(val / norm);
					}
					if (Minimum.HasValue)
					{
						int digits = numDigits;
						double min = safe_cast<double>(Minimum);
						int md = safe_cast<int>(Math::Ceiling(Math::Log10(min)));
						md -= digits;
						double norm = Math::Pow(10, md);
						double val = safe_cast<double>(Minimum);
						Minimum = norm * Math::Round(val / norm);
					}
					break;
				case IntervalSnapMethods::Rounding:
					if (Maximum.HasValue)
					{
						Maximum = Math::Round(safe_cast<double>(Maximum), numDigits);
					}
					if (Minimum.HasValue)
					{
						Minimum = Math::Round(safe_cast<double>(Minimum), numDigits);
					}
					break;
				case IntervalSnapMethods::DataValue:
					if (Maximum.HasValue)
					{
						Maximum = NearestValue(safe_cast<double>(Maximum), values);
					}
					if (Minimum.HasValue)
					{
						Minimum = NearestValue(safe_cast<double>(Minimum), values);
					}
					break;
			}
		}

		double Category::NearestValue(double value, List<double> ^values)
		{
			if (values == nullptr || values->Count == 0)
			{
				return 0;
			}
			int indx = values->BinarySearch(value);
			if (indx >= 0)
			{
				return values[indx];
			}
			int iHigh = -indx;
			if (iHigh >= 0 && iHigh < values->Count)
			{
				double high = values[iHigh];
				int iLow = -indx - 1;
				if (iLow >= 0 && iLow < values->Count && iLow != iHigh)
				{
					double low = values[iLow];
					return value - low < high - value ? low : high;
				}
			}
			int iLow2 = -indx - 1;
			if (iLow2 >= 0 && iLow2 < values->Count)
			{
				return values[iLow2];
			}
			return 0;
		}

		void Category::ApplyMinMax(EditorSettings ^settings)
		{
			LegendText = Range->ToString(settings->IntervalSnapMethod, settings->IntervalRoundingDigits);
		}

		bool Category::Contains(double value)
		{
			return _range == nullptr || _range->Contains(value);
		}

		String ^Category::ToString()
		{
			return _range->ToString();
		}

		String ^Category::ToString(IntervalSnapMethods method, int digits)
		{
			return _range->ToString(method, digits);
		}

		Nullable<double> Category::Maximum::get()
		{
			return _range != nullptr ? _range->Maximum : nullptr;
		}

		void Category::Maximum::set(Nullable<double> value)
		{
			if (_range == nullptr)
			{
				_range = gcnew Range(nullptr, value);
				return;
			}
			_range->Maximum = value;

		}

		Nullable<double> Category::Minimum::get()
		{
			return _range != nullptr ? _range->Minimum : nullptr;
		}

		void Category::Minimum::set(Nullable<double> value)
		{
			if (_range == nullptr)
			{
				_range = gcnew Range(value, nullptr);
				return;
			}
			_range->Minimum = value;
		}

		TopoGraphicxGIS::Drawing::Range ^Category::Range::get()
		{
			return _range;
		}

		void Category::Range::set(TopoGraphicxGIS::Drawing::Range ^value)
		{
			_range = value;
		}

		String ^Category::Status::get()
		{
			return _status;
		}

		void Category::Status::set(String ^value)
		{
			_status = value;
		}

		Object ^Category::Tag::get()
		{
			return _tag;
		}

		void Category::Tag::set(Object ^value)
		{
			_tag = value;
		}
	}
}
