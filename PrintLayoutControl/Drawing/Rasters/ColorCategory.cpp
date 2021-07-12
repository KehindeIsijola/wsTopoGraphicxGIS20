#include "ColorCategory.h"
#include "../SymbolModes.h"
#include "../LegendType.h"
#include "../Range.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		ColorCategory::ColorCategory()
		{
			_contextMenuItems = gcnew List<MenuItem^>();
			_contextMenuItems->Add(gcnew MenuItem("Remove Break", Remove_Break));
			_contextMenuItems->Add(gcnew MenuItem("Edit Break", Edit_Break));
		}

		void ColorCategory::OnEditItem(HandledEventArgs ^e)
		{
			EditItem(this, e);
		}

		void ColorCategory::Edit_Break(Object ^sender, EventArgs ^e)
		{
			// Allow this action to be overridden by the event
			HandledEventArgs ^result = gcnew HandledEventArgs(false);
			OnEditItem(result);
			if (result->Handled)
			{
				return;
			}

			_editCopy = this->Copy();
			ColorPicker ^frm = gcnew ColorPicker(_editCopy);
			frm->ChangesApplied += ColorPicker_ChangesApplied;

		}

		void ColorCategory::ColorPicker_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			CopyProperties(_editCopy);
			OnItemChanged(this);
		}

		void ColorCategory::Remove_Break(Object ^sender, EventArgs ^e)
		{
			OnRemoveItem();
		}

		ColorCategory::ColorCategory(double value) : Category(value)
		{
			Configure();
		}

		ColorCategory::ColorCategory(double value, Color ^color) : Category(value)
		{
			_lowColor = color;
			_highColor = color;
			Configure();
		}

		ColorCategory::ColorCategory(Nullable<double> startValue, Nullable<double> endValue) : Category(startValue, endValue)
		{

		}

		ColorCategory::ColorCategory(Nullable<double> startValue, Nullable<double> endValue, Color ^lowColor, Color ^highColor) : Category(startValue, endValue)
		{
			_highColor = highColor;
			_lowColor = lowColor;
			Configure();
		}

		void ColorCategory::Configure()
		{
			Category::LegendSymbolMode = SymbolModes::Symbol;
			LegendType = LegendTypes::Symbol;
		}

		Color ^ColorCategory::CalculateColor(double value)
		{
			if (!Range->Contains(value))
			{
				return Color::Transparent;
			}
			if (!Minimum.HasValue || !Maximum.HasValue)
			{
				return !Range->Minimum.HasValue ? HighColor : LowColor;
			}

			// From here on we have a double that falls in the range somewhere

			double lowVal = Minimum.Value;
			double range = Math::Abs(Maximum.Value - lowVal);
			double p = 0; // the portion of the range, where 0 is LowValue & 1 is HighValue
			double ht;
			switch (GradientModel)
			{
				case GradientModels::Linear:
					p = (value - lowVal) / range;
					break;
				case GradientModels::Exponential:
					ht = value;
					if (ht < 1)
					{
						ht = 1.0;
					}
					if (range > 1)
					{
						p = (Math::Pow(ht - lowVal, 2) / Math::Pow(range, 2));
					}
					else
					{
						return LowColor;
					}
					break;
				case GradientModels::Logarithmic:
					ht = value;
					if (ht < 1)
					{
						ht = 1.0;
					}
					if (range > 1.0 && ht - lowVal > 1.0)
					{
						p = Math::Log(ht - lowVal) / Math::Log(range);
					}
					else
					{
						return LowColor;
					}
					break;
			}

			int alpha = ByteRange(LowColor->A + Math::Round((HighColor->A - LowColor->A) * p));
			int red = ByteRange(LowColor->R + Math::Round((HighColor->R - LowColor->R) * p));
			int green = ByteRange(LowColor->G + Math::Round((HighColor->G - LowColor->G) * p));
			int blue = ByteRange(LowColor->B + Math::Round((HighColor->B - LowColor->B) * p));
			return Color::FromArgb(alpha, red, green, blue);

		}

		int ColorCategory::ByteRange(double value)
		{
			int rounded = safe_cast<int>(Math::Round(value));
			if (rounded > 255)
			{
				return 255;
			}
			if (rounded < 0)
			{
				return 0;
			}
			return rounded;
		}

		GradientModels ColorCategory::GradientModel::get()
		{
			return _gradientModel;
		}

		void ColorCategory::GradientModel::set(GradientModels value)
		{
			_gradientModel = value;
		}

		Color ^ColorCategory::HighColor::get()
		{
			return _highColor;
		}

		void ColorCategory::HighColor::set(Color ^value)
		{
			_highColor = value;
		}

		bool ColorCategory::IsBiValue::get()
		{
			if (!Range->Minimum.HasValue || !Range->Maximum.HasValue)
			{
				return false;
			}
			return true;
		}

		Color ^ColorCategory::LowColor::get()
		{
			return _lowColor;
		}

		void ColorCategory::LowColor::set(Color ^value)
		{
			_lowColor = value;
		}

		void ColorCategory::LegendSymbol_Painted(Graphics ^g, Rectangle ^box)
		{
			if (box->Height == 0)
			{
				return;
			}
			Brush ^b = gcnew System::Drawing::Drawing2D::LinearGradientBrush(box, _lowColor, _highColor, System::Drawing::Drawing2D::LinearGradientMode::Horizontal);
			g->FillRectangle(b, box);
			g->DrawRectangle(Pens::Black, box);
		}
	}
}
