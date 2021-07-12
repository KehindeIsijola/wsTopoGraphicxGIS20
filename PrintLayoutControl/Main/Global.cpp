#include "Global.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Main
	{

		Brush ^Global::HighlightBrush(Rectangle ^box, Color ^selectionHighlight)
		{
			float med = selectionHighlight->GetBrightness();
			float bright = med + 0.05f;
			if (bright > 1.0f)
			{
				bright = 1.0f;
			}
			float dark = med - 0.05f;
			if (dark < 0.0f)
			{
				dark = 0.0f;
			}
			Color ^brtCol = ColorFromHSL(selectionHighlight->GetHue(), selectionHighlight->GetSaturation(), bright);
			Color ^drkCol = ColorFromHSL(selectionHighlight->GetHue(), selectionHighlight->GetSaturation(), dark);
			return gcnew System::Drawing::Drawing2D::LinearGradientBrush(box, brtCol, drkCol, System::Drawing::Drawing2D::LinearGradientMode::Vertical);
		}

		void Global::DrawRoundedRectangle(Graphics ^g, Pen ^pen, Rectangle ^rect)
		{
			int l = rect->Left;
			int r = rect->Right;
			int t = rect->Top;
			int b = rect->Bottom;
			g->DrawLine(pen, l + 1, t, r - 1, t);
			g->DrawLine(pen, l + 1, b, r - 1, b);
			g->DrawLine(pen, l, t + 1, l, b - 1);
			g->DrawLine(pen, r, t + 1, r, b - 1);

			g->DrawLine(pen, l, t + 2, l + 2, t);
			g->DrawLine(pen, r - 2, t, r, t + 2);
			g->DrawLine(pen, l, b - 2, l + 2, b);
			g->DrawLine(pen, r, b - 2, r - 2, b);
		}

generic<typename T>
		T Global::ConvertT(double value)
		{
			T test = T();
			if (safe_cast<Byte>(test) != nullptr)
			{
				return SafeCastTo<T>(Convert::ToByte(value));
			}
			if (safe_cast<short>(test) != nullptr)
			{
				return SafeCastTo<T>(Convert::ToInt16(value));
			}
			if (safe_cast<int>(test) != nullptr)
			{
				return SafeCastTo<T>(Convert::ToInt32(value));
			}
			if (safe_cast<Int64>(test) != nullptr)
			{
				return SafeCastTo<T>(Convert::ToInt64(value));
			}

			if (safe_cast<float>(test) != nullptr)
			{
				return SafeCastTo<T>(Convert::ToSingle(value));
			}
			if (safe_cast<double>(test) != nullptr)
			{
				return SafeCastTo<T>(Convert::ToDouble(value));
			}

			if (safe_cast<UInt16>(test) != nullptr)
			{
				return SafeCastTo<T>(Convert::ToUInt16(value));
			}
			if (safe_cast<UInt32>(test) != nullptr)
			{
				return SafeCastTo<T>(Convert::ToUInt32(value));
			}
			if (safe_cast<UInt64>(test) != nullptr)
			{
				return SafeCastTo<T>(Convert::ToInt64(value));
			}

			return T();

		}

generic<typename T>
		Type ^Global::GetNumericType(T variable)
		{
			Object ^test = variable;
			if (dynamic_cast<Byte>(test) != nullptr)
			{
				return Byte::typeid;
			}
			if (dynamic_cast<short>(test) != nullptr)
			{
				return short::typeid;
			}
			if (dynamic_cast<int>(test) != nullptr)
			{
				return int::typeid;
			}
			if (dynamic_cast<Int64>(test) != nullptr)
			{
				return Int64::typeid;
			}

			if (dynamic_cast<float>(test) != nullptr)
			{
				return float::typeid;
			}
			if (dynamic_cast<double>(test) != nullptr)
			{
				return double::typeid;
			}

			if (dynamic_cast<UInt16>(test) != nullptr)
			{
				return UInt16::typeid;
			}
			if (dynamic_cast<UInt32>(test) != nullptr)
			{
				return UInt32::typeid;
			}
			if (dynamic_cast<UInt64>(test) != nullptr)
			{
				return UInt64::typeid;
			}
			throw gcnew ArgumentException("The specified value was not a standard numeric format");
		}

generic<typename T>
		T Global::MaximumValue()
		{
			T value = T();
			if (safe_cast<Byte>(value) != nullptr)
			{
				return SafeCastTo<T>(Byte::MaxValue);
			}
			if (safe_cast<short>(value) != nullptr)
			{
				return SafeCastTo<T>(short::MaxValue);
			}
			if (safe_cast<int>(value) != nullptr)
			{
				return SafeCastTo<T>(int::MaxValue);
			}
			if (safe_cast<Int64>(value) != nullptr)
			{
				return SafeCastTo<T>(Int64::MaxValue);
			}

			if (safe_cast<float>(value) != nullptr)
			{
				return SafeCastTo<T>(float::MaxValue);
			}
			if (safe_cast<double>(value) != nullptr)
			{
				return SafeCastTo<T>(double::MaxValue);
			}

			if (safe_cast<UInt16>(value) != nullptr)
			{
				return SafeCastTo<T>(UInt16::MaxValue);
			}
			if (safe_cast<UInt32>(value) != nullptr)
			{
				return SafeCastTo<T>(UInt32::MaxValue);
			}
			if (safe_cast<UInt64>(value) != nullptr)
			{
				return SafeCastTo<T>(UInt64::MaxValue);
			}

			return T();
		}

generic<typename T>
		T Global::MinimumValue()
		{
			T value = T();
			if (safe_cast<Byte>(value) != nullptr)
			{
				return SafeCastTo<T>(Byte::MinValue);
			}
			if (safe_cast<short>(value) != nullptr)
			{
				return SafeCastTo<T>(short::MinValue);
			}
			if (safe_cast<int>(value) != nullptr)
			{
				return SafeCastTo<T>(int::MinValue);
			}
			if (safe_cast<Int64>(value) != nullptr)
			{
				return SafeCastTo<T>(Int64::MinValue);
			}

			if (safe_cast<float>(value) != nullptr)
			{
				return SafeCastTo<T>(float::MinValue);
			}
			if (safe_cast<double>(value) != nullptr)
			{
				return SafeCastTo<T>(double::MinValue);
			}

			if (safe_cast<UInt16>(value) != nullptr)
			{
				return SafeCastTo<T>(UInt16::MinValue);
			}
			if (safe_cast<UInt32>(value) != nullptr)
			{
				return SafeCastTo<T>(UInt32::MinValue);
			}
			if (safe_cast<UInt64>(value) != nullptr)
			{
				return SafeCastTo<T>(UInt64::MinValue);
			}

			return T();
		}

		Byte Global::GetByte(Object ^Expression)
		{
			Byte retNum;
			if (Byte::TryParse(GetString(Expression), System::Globalization::NumberStyles::Any, Globalization::CulturePreferences::CultureInformation::NumberFormat, retNum))
			{
				return retNum;
			}
			return 0;
		}

		double Global::GetDouble(Object ^expression)
		{
			double retNum;
			return Double::TryParse(GetString(expression), System::Globalization::NumberStyles::Any, Globalization::CulturePreferences::CultureInformation::NumberFormat, retNum) ? retNum : double::NaN;
		}

		float Global::GetFloat(Object ^expression)
		{
			float retNum;
			return Single::TryParse(GetString(expression), System::Globalization::NumberStyles::Any, Globalization::CulturePreferences::CultureInformation::NumberFormat, retNum) ? retNum : 0.0F;
		}

		int Global::GetInteger(Object ^expression)
		{
			int retNum;
			return Int32::TryParse(GetString(expression), System::Globalization::NumberStyles::Any, Globalization::CulturePreferences::CultureInformation::NumberFormat, retNum) ? retNum : 0;
		}

		Rectangle ^Global::GetRectangle(Point ^a, Point ^b)
		{
			int x = Math::Min(a->X, b->X);
			int y = Math::Min(a->Y, b->Y);
			int w = Math::Abs(a->X - b->X);
			int h = Math::Abs(a->Y - b->Y);
			return gcnew Rectangle(x, y, w, h);
		}

		double Global::GetShort(Object ^expression)
		{
			short retNum;
			if (Int16::TryParse(GetString(expression), System::Globalization::NumberStyles::Any, Globalization::CulturePreferences::CultureInformation::NumberFormat, retNum))
			{
				return retNum;
			}
			return 0;
		}

		String ^Global::GetString(Object ^Expression)
		{
			return Convert::ToString(Expression, Globalization::CulturePreferences::CultureInformation::NumberFormat);
		}

		bool Global::IsByte(Object ^Expression)
		{
			Byte retNum;
			bool isNum = Byte::TryParse(GetString(Expression), System::Globalization::NumberStyles::Any, Globalization::CulturePreferences::CultureInformation::NumberFormat, retNum);
			return isNum;
		}

		bool Global::IsDouble(Object ^expression)
		{
			double retNum;

			bool isNum = Double::TryParse(GetString(expression), System::Globalization::NumberStyles::Any, Globalization::CulturePreferences::CultureInformation::NumberFormat, retNum);
			return isNum;
		}

		bool Global::IsFloat(Object ^expression)
		{
			float retNum;
			bool isNum = Single::TryParse(GetString(expression), System::Globalization::NumberStyles::Any, Globalization::CulturePreferences::CultureInformation::NumberFormat, retNum);
			return isNum;
		}

		bool Global::IsInteger(Object ^expression)
		{
			int retNum;
			bool isNum = Int32::TryParse(GetString(expression), System::Globalization::NumberStyles::Any, Globalization::CulturePreferences::CultureInformation::NumberFormat, retNum);
			return isNum;
		}

		bool Global::IsShort(Object ^expression)
		{
			short retNum;
			bool isNum = Int16::TryParse(GetString(expression), System::Globalization::NumberStyles::Any, Globalization::CulturePreferences::CultureInformation::NumberFormat, retNum);
			return isNum;
		}

		Color ^Global::RandomColor()
		{
			return Color::FromArgb(DefaultRandom->Next(0, 255), DefaultRandom->Next(0, 255), DefaultRandom->Next(0, 255));
		}

		Color ^Global::RandomTranslucent(float opacity)
		{
			int alpha = Convert::ToInt32(opacity * 255);
			if (alpha > 255)
			{
				alpha = 255;
			}
			if (alpha < 0)
			{
				alpha = 0;
			}
			return Color::FromArgb(alpha, DefaultRandom->Next(0, 255), DefaultRandom->Next(0, 255), DefaultRandom->Next(0, 255));
		}

		Color ^Global::RandomLightColor(float opacity)
		{
			int alpha = Convert::ToInt32(opacity * 255);
			if (alpha > 255)
			{
				alpha = 255;
			}
			if (alpha < 0)
			{
				alpha = 0;
			}
			return Color::FromArgb(alpha, ColorFromHSL(DefaultRandom->Next(0, 360), (safe_cast<double>(DefaultRandom->Next(0, 255)) / 256), (safe_cast<double>(DefaultRandom->Next(123, 255)) / 256)));
		}

		Color ^Global::RandomDarkColor(float opacity)
		{
			int alpha = Convert::ToInt32(opacity * 255);
			if (alpha > 255)
			{
				alpha = 255;
			}
			if (alpha < 0)
			{
				alpha = 0;
			}
			return Color::FromArgb(alpha, ColorFromHSL(DefaultRandom->Next(0, 360), (safe_cast<double>(DefaultRandom->Next(0, 255)) / 256), (safe_cast<double>(DefaultRandom->Next(0, 123)) / 256)));
		}

		Color ^Global::ColorFromHSL(double hue, double saturation, double brightness)
		{
			double normalizedHue = hue / 360;

			double red, green, blue;

			if (brightness == 0)
			{
				red = green = blue = 0;
			}
			else
			{
				if (saturation == 0)
				{
					red = green = blue = brightness;
				}
				else
				{
					double temp2;
					if (brightness <= 0.5)
					{
						temp2 = brightness * (1.0 + saturation);
					}
					else
					{
						temp2 = brightness + saturation - (brightness * saturation);
					}

					double temp1 = 2.0 * brightness - temp2;

					array<double> ^temp3 = gcnew array<double> {normalizedHue + 1.0 / 3.0, normalizedHue, normalizedHue - 1.0 / 3.0};
					array<double> ^color = gcnew array<double> {0, 0, 0};
					for (int i = 0; i < 3; i++)
					{
						if (temp3[i] < 0)
						{
							temp3[i] += 1.0;
						}

						if (temp3[i] > 1)
						{
							temp3[i] -= 1.0;
						}

						if (6.0 * temp3[i] < 1.0)
						{
							color[i] = temp1 + (temp2 - temp1) * temp3[i] * 6.0;
						}
						else if (2.0 * temp3[i] < 1.0)
						{
							color[i] = temp2;
						}
						else if (3.0 * temp3[i] < 2.0)
						{
							color[i] = (temp1 + (temp2 - temp1) * ((2.0 / 3.0) - temp3[i]) * 6.0);
						}
						else
						{
							color[i] = temp1;
						}
					}

					red = color[0];
					green = color[1];
					blue = color[2];

				}

			}
			if (red > 1)
			{
				red = 1;
			}
			if (red < 0)
			{
				red = 0;
			}
			if (green > 1)
			{
				green = 1;
			}
			if (green < 0)
			{
				green = 0;
			}
			if (blue > 1)
			{
				blue = 1;
			}
			if (blue < 0)
			{
				blue = 0;
			}
			return Color::FromArgb(safe_cast<int>(255 * red), safe_cast<int>(255 * green), safe_cast<int>(255 * blue));






		}

generic<typename T>
		T Global::SafeCastTo(Object ^obj)
		{
			if (obj == nullptr)
			{
				return T();
			}
			if (!(dynamic_cast<T>(obj) != nullptr))
			{
				return T();
			}
			return safe_cast<T>(obj);
		}

generic<typename T>
		T Global::ParseEnum(String ^text)
		{
			return SafeCastTo<T>(Enum::Parse(T::typeid, text));
		}
	}
}
