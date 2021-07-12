#include "ColorRampBuilder.h"
#include "ILegendItem.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Xml;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		ColorRampBuilder::ColorRampBuilder()
		{
			_colorBreaks = gcnew ColorBreakList();
			Configure();
		}

		ColorRampBuilder::ColorRampBuilder(ILegendItem ^parent)
		{
			_parent = parent;
			_colorBreaks = gcnew ColorBreakList(parent);
			Configure();
		}

		ColorRampBuilder::ColorRampBuilder(double minimum, double maximum)
		{
			_colorBreaks = gcnew ColorBreakList();
			_minimum = minimum;
			_maximum = maximum;
			Configure();
		}

		ColorRampBuilder::ColorRampBuilder(double minimum, double maximum, ILegendItem ^parent)
		{
			_parent = parent;
			_colorBreaks = gcnew ColorBreakList(parent);
			_minimum = minimum;
			_maximum = maximum;
			Configure();
		}

		void ColorRampBuilder::Configure()
		{
			_opacity = 1;
			_gradientModel = GradientModels::Linear;
			_colorBreaks->ItemChanged += _colorBreaks_ItemChanged;
			ColorScheme = ColorSchemes::FallLeaves;
		}

		IRasterCategory ^ColorRampBuilder::AddColorBreak(IComparable ^value)
		{
			IRasterCategory ^cb = gcnew RasterCategory();
			cb->LowValue = value;
			cb->HighValue = value;
			cb->LowColor = Color::DarkGray;
			cb->HighColor = Color::WhiteSmoke;
			cb->GradientModel = _gradientModel;
			cb->NumberFormat = _numberFormat;
			cb->DecimalCount = _decimalCount;
			_colorBreaks->Add(cb);
			OnColorSchemeChanged();
			OnSymbologyChange();
			return cb;
		}

		IRasterCategory ^ColorRampBuilder::AddColorBreak(IComparable ^startValue, IComparable ^endValue)
		{
			IRasterCategory ^cb = gcnew RasterCategory(startValue, endValue);
			cb->LowColor = Color::DarkGray;
			cb->HighColor = Color::WhiteSmoke;
			cb->GradientModel = _gradientModel;
			cb->NumberFormat = _numberFormat;
			cb->DecimalCount = _decimalCount;
			cb->LegendText = cb->LowValue + " - " + cb->HighValue;
			_colorBreaks->Add(cb);
			OnColorSchemeChanged();
			OnSymbologyChange();
			return cb;

		}

		Object ^ColorRampBuilder::Clone()
		{
			return Copy();
		}

		IColorRampBuilder ^ColorRampBuilder::Copy()
		{
			ColorRampBuilder ^clone = safe_cast<ColorRampBuilder^>(MemberwiseClone());
			clone->ColorBreaks = gcnew ColorBreakList();
			for each (IRasterCategory ^cb in _colorBreaks)
			{
				clone->ColorBreaks->Add(cb->Copy());
			}
			return clone;
		}

		void ColorRampBuilder::CreateHueRamp(int numBreaks, Color ^fromColor, bool isContinuous, bool isAscending)
		{
			double step = (Maximum - Minimum) / numBreaks;
			double hueStep = safe_cast<double>(360) / numBreaks;
			double startHue = fromColor->GetHue();
			double saturation = fromColor->GetSaturation();
			double brightness = fromColor->GetBrightness();
			int alpha = ByteRange(_opacity * 255);
			_colorBreaks->Clear();
			for (int brk = 0; brk < numBreaks; brk++)
			{
				IRasterCategory ^cb = AddColorBreak(Minimum + step * brk, Minimum + step * (brk + 1));
				double leftHue;
				double midHue;
				double rightHue;
				if (isAscending)
				{
					leftHue = (startHue + (hueStep * brk)) % 360;
					midHue = (startHue + hueStep * (brk + 0.5)) % 360;
					rightHue = (startHue + hueStep * (brk + 1)) % 360;
				}
				else
				{
					leftHue = (startHue - (hueStep * brk));
					if (leftHue < 0)
					{
						leftHue += 360;
					}
					midHue = (startHue - hueStep * (brk - 0.5));
					if (midHue < 0)
					{
						midHue += 360;
					}
					rightHue = (startHue - hueStep * (brk - 1));
					if (rightHue < 0)
					{
						rightHue += 360;
					}
				}
				if (isContinuous)
				{
					cb->LowColor = Color::FromArgb(alpha, Global::ColorFromHSL(leftHue, saturation, brightness));
					cb->HighColor = Color::FromArgb(alpha, Global::ColorFromHSL(rightHue, saturation, brightness));
				}
				else
				{
					cb->LowColor = Color::FromArgb(alpha, Global::ColorFromHSL(midHue, saturation, brightness));
					cb->HighColor = cb->LowColor;
				}

			}
			OnColorSchemeChanged();
			OnSymbologyChange();

		}

		void ColorRampBuilder::Open(String ^filename)
		{
			XmlDocument ^doc = gcnew XmlDocument();
			doc->Load(filename);
			XmlElement ^root = doc->DocumentElement;
			ColorBreaks->Clear();
			if (root != nullptr)
			{
				if (root->Attributes["SchemeType"]->InnerText == "Grid")
				{
					for each (XmlNode ^brk in root->ChildNodes)
					{
						IRasterCategory ^cb = AddColorBreak(Convert::ToDouble(brk->Attributes["LowValue"].InnerText), Convert::ToDouble(brk->Attributes["HighValue"].InnerText));
						cb->GradientModel = safe_cast<GradientModels>(int::Parse(brk->Attributes["GradientModel"].InnerText));
						cb->LegendText = brk->Attributes["Caption"].InnerText;
						cb->LowColor = Color::FromArgb(int::Parse(brk->Attributes["LowColor"].InnerText));
						cb->HighColor = Color::FromArgb(int::Parse(brk->Attributes["HighColor"].InnerText));
					}
				}
			}
			OnColorSchemeChanged();
			OnSymbologyChange();
		}

		void ColorRampBuilder::Save(String ^filename)
		{
			XmlDocument ^doc = gcnew XmlDocument();
			XmlElement ^root = doc->CreateElement("ColoringScheme");
			XmlElement ^brk;
			XmlAttribute ^caption;
			XmlAttribute ^lValue;
			XmlAttribute ^hValue;
			XmlAttribute ^lColor;
			XmlAttribute ^hColor;
			XmlAttribute ^gradientModel;

			XmlAttribute ^schemeType = doc->CreateAttribute("SchemeType");
			schemeType->InnerText = "Grid";
			root->Attributes->Append(schemeType);
			for each (IRasterCategory ^cb in ColorBreaks)
			{
				brk = doc->CreateElement("Break");
				caption = doc->CreateAttribute("Caption");
				lValue = doc->CreateAttribute("LowValue");
				hValue = doc->CreateAttribute("HighValue");
				lColor = doc->CreateAttribute("LowColor");
				hColor = doc->CreateAttribute("HighColor");
				gradientModel = doc->CreateAttribute("GradientModel");
				caption->InnerText = cb->LegendText;
				lValue->InnerText = cb->LowValue.ToString();
				hValue->InnerText = cb->HighValue.ToString();
				lColor->InnerText = cb->LowColor.ToArgb().ToString();
				hColor->InnerText = cb->HighColor.ToArgb().ToString();
				gradientModel->InnerText = (safe_cast<int>(cb->GradientModel)).ToString();
				brk->Attributes->Append(caption);
				brk->Attributes->Append(lValue);
				brk->Attributes->Append(hValue);
				brk->Attributes->Append(lColor);
				brk->Attributes->Append(hColor);
				brk->Attributes->Append(gradientModel);
				root->AppendChild(brk);
			}
			doc->AppendChild(root);
			doc->Save(filename);
		}

		void ColorRampBuilder::CreateRamp(int numBreaks, Color ^LowColor, Color ^HighColor, bool isContinuous)
		{

			double step = (Maximum - Minimum) / numBreaks;
			double rStep = (HighColor->R - safe_cast<double>(LowColor->R)) / numBreaks;
			double bStep = (HighColor->B - safe_cast<double>(LowColor->B)) / numBreaks;
			double gStep = (HighColor->G - safe_cast<double>(LowColor->G)) / numBreaks;
			int opacity = ByteRange(_opacity * 255);
			_colorBreaks->Clear();
			for (int brk = 0; brk < numBreaks; brk++)
			{
				IRasterCategory ^cb = AddColorBreak(Minimum + step * brk, Minimum + step * (brk + 1));
				if (isContinuous)
				{
					cb->LowColor = Color::FromArgb(opacity, ByteRange(rStep * brk), ByteRange(rStep * brk), ByteRange(rStep * brk));
					cb->HighColor = Color::FromArgb(opacity, ByteRange(rStep * (brk + 1)), ByteRange(gStep * (brk + 1)), ByteRange(bStep * (brk + 1)));
				}
				else
				{
					cb->LowColor = Color::FromArgb(opacity, ByteRange(rStep * (brk + .5)), ByteRange(gStep * (brk + .5)), ByteRange(bStep * (brk + .5)));
					cb->HighColor = cb->LowColor;
				}

			}
			OnColorSchemeChanged();
			OnSymbologyChange();
		}

		void ColorRampBuilder::CreateRandomBreaks(int numBreaks)
		{

			Random ^rnd = gcnew Random();
			double step = (Maximum - Minimum) / numBreaks;

			int opacity = ByteRange(_opacity * 255);
			_colorBreaks->Clear();
			for (int brk = 0; brk < numBreaks; brk++)
			{
				IRasterCategory ^cb = AddColorBreak(Minimum + step * brk, Minimum + step * (brk + 1));

				cb->LowColor = Color::FromArgb(opacity, rnd->Next(0, 255), rnd->Next(0, 255), rnd->Next(0, 255));
				cb->HighColor = cb->LowColor;
				cb->GradientModel = _gradientModel; // sets it to match this color scheme
			}
			OnColorSchemeChanged();
			OnSymbologyChange();
		}

		void ColorRampBuilder::CreateSaturationRamp(int numBreaks, Color ^fromColor, bool isContinuous, bool isAscending)
		{

			_colorBreaks->Clear();

			double step = (Maximum - Minimum) / numBreaks;
			double saturationStep = 1.0 / numBreaks;
			double hue = fromColor->GetHue();
			double brightness = fromColor->GetBrightness();
			int alpha = ByteRange(_opacity * 255);
			for (int brk = 0; brk < numBreaks; brk++)
			{
				IRasterCategory ^cb = AddColorBreak(Minimum + step * brk, Minimum + step * (brk + 1));
				double leftSaturation;
				double midSaturation;
				double rightSaturation;
				if (isAscending)
				{
					leftSaturation = (saturationStep * brk);
					if (leftSaturation > 1)
					{
						leftSaturation = 1;
					}
					if (leftSaturation < 0)
					{
						leftSaturation = 0;
					}
					midSaturation = (saturationStep * (brk + 0.5));
					if (midSaturation > 1)
					{
						midSaturation = 1;
					}
					if (midSaturation < 0)
					{
						midSaturation = 0;
					}
					rightSaturation = (saturationStep * (brk + 1));
					if (rightSaturation > 1)
					{
						rightSaturation = 1;
					}
					if (rightSaturation < 0)
					{
						rightSaturation = 0;
					}
				}
				else
				{
					leftSaturation = (1 - saturationStep * brk);
					if (leftSaturation > 1)
					{
						leftSaturation = 1;
					}
					if (leftSaturation < 0)
					{
						leftSaturation = 0;
					}
					midSaturation = (1 - saturationStep * (brk + 0.5));
					if (midSaturation > 1)
					{
						midSaturation = 1;
					}
					if (midSaturation < 0)
					{
						midSaturation = 0;
					}
					rightSaturation = (1 - saturationStep * (brk + 1));
					if (rightSaturation > 1)
					{
						rightSaturation = 1;
					}
					if (rightSaturation < 0)
					{
						rightSaturation = 0;
					}
				}
				if (isContinuous)
				{
					cb->LowColor = Color::FromArgb(alpha, Global::ColorFromHSL(hue, leftSaturation, brightness));
					cb->HighColor = Color::FromArgb(alpha, Global::ColorFromHSL(hue, rightSaturation, brightness));
				}
				else
				{
					cb->LowColor = Color::FromArgb(alpha, Global::ColorFromHSL(hue, midSaturation, brightness));
					cb->HighColor = cb->LowColor;
				}

			}
			OnColorSchemeChanged();
			OnSymbologyChange();

		}

		void ColorRampBuilder::CreateShadingRamp(int numBreaks, Color ^fromColor, bool isContinuous, bool isAscending)
		{
			Color ^startColor;
			Color ^endColor;
			if (isAscending)
			{

				startColor = Global::ColorFromHSL(fromColor->GetHue(), fromColor->GetSaturation(), 0);
				endColor = Global::ColorFromHSL(fromColor->GetHue(), fromColor->GetSaturation(), 1);
			}
			else
			{
				startColor = Global::ColorFromHSL(fromColor->GetHue(), fromColor->GetSaturation(), 1);
				endColor = Global::ColorFromHSL(fromColor->GetHue(), fromColor->GetSaturation(), 0);
			}
			CreateRamp(numBreaks, startColor, endColor, isContinuous);

		}

		ILegendItem ^ColorRampBuilder::Parent::get()
		{
			return _parent;
		}

		void ColorRampBuilder::Parent::set(ILegendItem ^value)
		{
			_parent = value;
			if (_colorBreaks != nullptr)
			{
				_colorBreaks->Parent = value;
			}
		}

		IColorBreakList ^ColorRampBuilder::ColorBreaks::get()
		{
			return _colorBreaks;
		}

		void ColorRampBuilder::ColorBreaks::set(IColorBreakList ^value)
		{
			_colorBreaks = value;
			_colorBreaks->ItemChanged += _colorBreaks_ItemChanged;
			OnSymbologyChange();
			OnColorSchemeChanged();
		}

		ColorSchemes ColorRampBuilder::ColorScheme::get()
		{
			return _colorScheme;
		}

		void ColorRampBuilder::ColorScheme::set(ColorSchemes value)
		{
			_colorScheme = value;
			IRasterCategory ^cb;
			if (ColorBreaks == nullptr)
			{
				ColorBreaks = gcnew ColorBreakList();
			}
			int alpha = ByteRange(Convert::ToInt32(_opacity * 255.0F));
			// this part should be overridden in the type specific version
			switch (value)
			{
				case ColorSchemes::Summer_Mountains:
					_colorBreaks->Clear();
					cb = AddColorBreak(Minimum, (Minimum + Maximum) / 2);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 10, 100, 10);
					cb->HighColor = Color::FromArgb(alpha, 153, 125, 25);
					cb = AddColorBreak((Minimum + Maximum) / 2, Maximum);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 153, 125, 25);
					cb->HighColor = Color::FromArgb(alpha, 255, 255, 255);
					break;
				case ColorSchemes::FallLeaves:
					_colorBreaks->Clear();
					cb = AddColorBreak(Minimum, (Minimum + Maximum) / 2);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 10, 100, 10);
					cb->HighColor = Color::FromArgb(alpha, 199, 130, 61);
					cb = AddColorBreak((Minimum + Maximum) / 2, Maximum);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 199, 130, 61);
					cb->HighColor = Color::FromArgb(alpha, 241, 220, 133);
					break;
				case ColorSchemes::Desert:
					_colorBreaks->Clear();
					cb = AddColorBreak(Minimum, (Minimum + Maximum) / 2);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 211, 206, 97);
					cb->HighColor = Color::FromArgb(alpha, 139, 120, 112);
					cb = AddColorBreak((Minimum + Maximum) / 2, Maximum);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 139, 120, 112);
					cb->HighColor = Color::FromArgb(alpha, 255, 255, 255);
					break;
				case ColorSchemes::Glaciers:
					_colorBreaks->Clear();
					cb = AddColorBreak(Minimum, (Minimum + Maximum) / 2);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 105, 171, 224);
					cb->HighColor = Color::FromArgb(alpha, 162, 234, 240);
					cb = AddColorBreak((Minimum + Maximum) / 2, Maximum);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 162, 234, 240);
					cb->HighColor = Color::FromArgb(alpha, 255, 255, 255);
					break;
				case ColorSchemes::Meadow:
					_colorBreaks->Clear();
					cb = AddColorBreak(Minimum, (Minimum + Maximum) / 2);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 68, 128, 71);
					cb->HighColor = Color::FromArgb(alpha, 43, 91, 30);
					cb = AddColorBreak((Minimum + Maximum) / 2, Maximum);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 43, 91, 30);
					cb->HighColor = Color::FromArgb(alpha, 167, 220, 168);
					break;
				case ColorSchemes::Valley_Fires:
					_colorBreaks->Clear();
					cb = AddColorBreak(Minimum, (Minimum + Maximum) / 2);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 164, 0, 0);
					cb->HighColor = Color::FromArgb(alpha, 255, 128, 64);
					cb = AddColorBreak((Minimum + Maximum) / 2, Maximum);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 255, 128, 64);
					cb->HighColor = Color::FromArgb(alpha, 255, 255, 191);
					break;
				case ColorSchemes::DeadSea:
					_colorBreaks->Clear();
					cb = AddColorBreak(Minimum, (Minimum + Maximum) / 2);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 51, 137, 208);
					cb->HighColor = Color::FromArgb(alpha, 226, 227, 166);
					cb = AddColorBreak((Minimum + Maximum) / 2, Maximum);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 226, 227, 166);
					cb->HighColor = Color::FromArgb(alpha, 151, 146, 117);
					break;
				case ColorSchemes::Highway:
					_colorBreaks->Clear();
					cb = AddColorBreak(Minimum, (Minimum + Maximum) / 2);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 51, 137, 208);
					cb->HighColor = Color::FromArgb(alpha, 214, 207, 124);
					cb = AddColorBreak((Minimum + Maximum) / 2, Maximum);
					cb->IsNumeric = true;
					cb->LowColor = Color::FromArgb(alpha, 214, 207, 124);
					cb->HighColor = Color::FromArgb(alpha, 54, 152, 69);
					break;
				default:
					break;

			}
			OnSymbologyChange();
			OnColorSchemeChanged();
		}

		bool ColorRampBuilder::ColorSchemeHasChanged::get()
		{
			return _colorSchemeHasChanged;
		}

		void ColorRampBuilder::ColorSchemeHasChanged::set(bool value)
		{
			_colorSchemeHasChanged = value;
		}

		int ColorRampBuilder::DecimalCount::get()
		{
			return _decimalCount;
		}

		void ColorRampBuilder::DecimalCount::set(int value)
		{
			_decimalCount = value;
			for each (IRasterCategory ^brk in _colorBreaks)
			{
				brk->DecimalCount = value;
			}
			OnSymbologyChange();
			OnColorSchemeChanged();
		}

		GradientModels ColorRampBuilder::GradientModel::get()
		{
			return _gradientModel;
		}

		void ColorRampBuilder::GradientModel::set(GradientModels value)
		{
			_gradientModel = value;
			_colorSchemeHasChanged = true;
			OnSymbologyChange();
			OnColorSchemeChanged();
		}

		bool ColorRampBuilder::SymbologyHasChanged::get()
		{
			return _symbologyHasChanged;
		}

		void ColorRampBuilder::SymbologyHasChanged::set(bool value)
		{
			_symbologyHasChanged = value;
		}

		double ColorRampBuilder::Maximum::get()
		{
			return _maximum;
		}

		double ColorRampBuilder::Minimum::get()
		{
			return _minimum;
		}

		float ColorRampBuilder::Opacity::get()
		{
			return _opacity;
		}

		void ColorRampBuilder::Opacity::set(float value)
		{
			_opacity = value;
			_colorSchemeHasChanged = true;
			OnSymbologyChange();
			OnColorSchemeChanged();
		}

		NumberFormats ^ColorRampBuilder::NumberFormat::get()
		{
			return _numberFormat;
		}

		void ColorRampBuilder::NumberFormat::set(NumberFormats ^value)
		{
			_numberFormat = value;
			for each (IRasterCategory ^brk in _colorBreaks)
			{
				brk->NumberFormat = value;
			}
			OnSymbologyChange(); // this doesn't affect the bitmap construction
		}

		void ColorRampBuilder::_colorBreaks_ItemChanged(Object ^sender, EventArgs ^e)
		{
			// if someone changes any of the individual colorbreaks, we should update the view.
			OnSymbologyChange();
			OnColorSchemeChanged();
		}

		void ColorRampBuilder::OnColorSchemeChanged()
		{
			_colorSchemeHasChanged = true;
			ColorSchemeChanged(this, gcnew EventArgs());
		}

		void ColorRampBuilder::OnSymbologyChange()
		{
			_symbologyHasChanged = true;
			SymbologyChanged(this, gcnew EventArgs());
		}

		int ColorRampBuilder::ByteRange(double value)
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
	}
}
