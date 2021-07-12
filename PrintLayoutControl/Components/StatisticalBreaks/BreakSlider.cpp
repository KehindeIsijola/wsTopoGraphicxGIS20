#include "BreakSlider.h"
#include "../CategoryControls/ColorRange.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		BreakSlider::BreakSlider(Rectangle ^graphBounds, double minimum, double maximum, ColorRange ^range)
		{
			_color = Color->Blue;
			_selectColor = Color->Red;
			_graphBounds = graphBounds;
			_min = minimum;
			_max = maximum;
			_range = range;
		}

		int BreakSlider::CompareTo(BreakSlider ^other)
		{
			return _value.CompareTo(other->_value);
		}

		void BreakSlider::Setup(Rectangle ^graphBounds, double min, double max)
		{
			_min = min;
			_max = max;
			_graphBounds = graphBounds;
		}

		void BreakSlider::Draw(Graphics ^g)
		{

			OnDraw(g);
		}

		void BreakSlider::OnDraw(Graphics ^g)
		{
			if (_value < _min || _value > _max)
			{
				return;
			}
			float pos = Position;
			RectangleF ^rectF = gcnew RectangleF(pos - 1, _graphBounds->Y, 3, _graphBounds->Height);
			RectangleF ^topF = gcnew RectangleF(pos - 4, _graphBounds->Y - 8, 8, 8);
			if (_selected)
			{
				LinearGradientBrush ^top = gcnew LinearGradientBrush(topF, _selectColor->Lighter(.2F), _selectColor->Darker(.2F), LinearGradientMode::ForwardDiagonal);
				g->FillEllipse(top, topF);
				delete top;

				LinearGradientBrush ^lgb = gcnew LinearGradientBrush(rectF, _selectColor->Lighter(.2f), _selectColor->Darker(.2f), LinearGradientMode::Horizontal);
				g->FillRectangle(lgb, rectF);
				delete lgb;
			}
			else
			{
				LinearGradientBrush ^top = gcnew LinearGradientBrush(topF, _color->Lighter(.2F), _color->Darker(.2F), LinearGradientMode::ForwardDiagonal);
				g->FillEllipse(top, topF);
				delete top;

				LinearGradientBrush ^lgb = gcnew LinearGradientBrush(rectF, _color->Lighter(.2f), _color->Darker(.2f), LinearGradientMode::Horizontal);
				g->FillRectangle(lgb, rectF);
				delete lgb;
			}

		}

		ColorRange ^BreakSlider::Range::get()
		{
			return _range;
		}

		void BreakSlider::Range::set(ColorRange ^value)
		{
			_range = value;
		}

		Rectangle ^BreakSlider::HandleBounds::get()
		{
			return gcnew Rectangle(safe_cast<int>(Position) - 4, _graphBounds->Y - 8, 8, 8);
		}

		Rectangle ^BreakSlider::Bounds::get()
		{
			return gcnew Rectangle(safe_cast<int>(Position) - 5, _graphBounds->Top + 5, 10, _graphBounds->Height - 5);
		}

		ICategory ^BreakSlider::Category::get()
		{
			return _category;
		}

		void BreakSlider::Category::set(ICategory ^value)
		{
			_category = value;
		}

		Color ^BreakSlider::Color::get()
		{
			return _color;
		}

		void BreakSlider::Color::set(Color ^value)
		{
			_color = value;
		}

		int BreakSlider::Count::get()
		{
			return _count;
		}

		void BreakSlider::Count::set(int value)
		{
			_count = value;
		}

		ICategory ^BreakSlider::NextCategory::get()
		{
			return _nextCategory;
		}

		void BreakSlider::NextCategory::set(ICategory ^value)
		{
			_nextCategory = value;
		}

		float BreakSlider::Position::get()
		{
			return safe_cast<float>(_graphBounds->Width * (_value - _min) / (_max - _min) + _graphBounds->X);
		}

		void BreakSlider::Position::set(float value)
		{
			_value = ((value - _graphBounds->X) / _graphBounds->Width) * (_max - _min) + _min;
			_range->Range->Maximum = _value;
			if (_nextCategory != nullptr)
			{
				_nextCategory->Range->Minimum = _value;
			}
		}

		bool BreakSlider::Selected::get()
		{
			return _selected;
		}

		void BreakSlider::Selected::set(bool value)
		{
			_selected = value;
		}

		Color ^BreakSlider::SelectColor::get()
		{
			return _selectColor;
		}

		void BreakSlider::SelectColor::set(Color ^value)
		{
			_selectColor = value;
		}

		double BreakSlider::Value::get()
		{
			return _value;
		}

		void BreakSlider::Value::set(double value)
		{
			_value = value;
		}
	}
}
