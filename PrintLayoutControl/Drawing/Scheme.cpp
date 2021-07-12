#include "Scheme.h"
#include "EditorSettings.h"
#include "Vectors/Statistics.h"
#include "SymbolModes.h"
#include "LegendType.h"
#include "ICategory.h"
#include "Vectors/IntervalMethods.h"
#include "RandomEM.h"
#include "Vectors/IntervalSnapMethods.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Scheme::Break::Break()
		{
			Name = "";
			Maximum = 0;
		}

		Scheme::Break::Break(String ^name)
		{
			Name = name;
			Maximum = 0;
		}

		Scheme::Scheme()
		{
			LegendItem::LegendSymbolMode = SymbolModes::None;
			LegendType = LegendTypes::Scheme;
			_statistics = gcnew Statistics();

		}

		ICategory ^Scheme::CreateNewCategory(Color ^fillColor, double size)
		{
			// This method should be overridden in child classes

			return nullptr;
		}

		void Scheme::CreateBreakCategories()
		{
			int count = EditorSettings->NumBreaks;
			if (EditorSettings->IntervalMethod == IntervalMethods::Quantile)
			{
				Breaks = GetQuantileBreaks(count);
			}
			else
			{
				Breaks = GetEqualBreaks(count);
			}
			ApplyBreakSnapping();
			SetBreakNames(Breaks);
			List<Color^> ^colorRamp = GetColorSet(count);
			List<double> ^sizeRamp = GetSizeSet(count);
			ClearCategories();
			int colorIndex = 0;
			Break ^prevBreak = nullptr;
			for each (Break ^brk in Breaks)
			{
				//get the color for the category
				Color ^randomColor = colorRamp[colorIndex];
				double randomSize = sizeRamp[colorIndex];
				ICategory ^cat = CreateNewCategory(randomColor, randomSize);

				if (cat != nullptr)
				{
					//cat.SelectionSymbolizer = _selectionSymbolizer.Copy();
					cat->LegendText = brk->Name;
					if (prevBreak != nullptr)
					{
						cat->Minimum = prevBreak->Maximum;
					}
					cat->Maximum = brk->Maximum;
					cat->Range->MaxIsInclusive = true;
					cat->ApplyMinMax(EditorSettings);
					AddCategory(cat);

				}
				prevBreak = brk;

				colorIndex++;
			}
		}

		List<double> ^Scheme::GetSizeSet(int count)
		{
			List<double> ^result = gcnew List<double>();
			for (int i = 0; i < count; i++)
			{
				result->Add(20);
			}
			return result;
		}

		List<Color^> ^Scheme::GetColorSet(int count)
		{
			List<Color^> ^colorRamp;
			if (EditorSettings->UseColorRange)
			{
				if (!EditorSettings->RampColors)
				{
					colorRamp = CreateRandomColors(count);
				}
				else if (!EditorSettings->HueSatLight)
				{

					colorRamp = CreateRampColors(count, EditorSettings->StartColor, EditorSettings->EndColor);
				}
				else
				{

					Color ^cStart = EditorSettings->StartColor;
					Color ^cEnd = EditorSettings->EndColor;
					colorRamp = CreateRampColors(count, cStart->GetSaturation(), cStart->GetBrightness(), safe_cast<int>(cStart->GetHue()), cEnd->GetSaturation(), cEnd->GetBrightness(), safe_cast<int>(cEnd->GetHue()), EditorSettings->HueShift, cStart->A, cEnd->A);
				}
			}
			else
			{
				colorRamp = GetDefaultColors(count);
			}
			return colorRamp;
		}

		List<Color^> ^Scheme::GetDefaultColors(int count)
		{
			return EditorSettings->RampColors ? CreateUnboundedRampColors(count) : CreateUnboundedRandomColors(count);
		}

		List<Color^> ^Scheme::CreateUnboundedRampColors(int numColors)
		{
			return CreateRampColors(numColors, .25f, .25f, 0, .75f, .75f, 360, 0, 255, 255);
		}

		List<Color^> ^Scheme::CreateUnboundedRandomColors(int numColors)
		{
			Random ^rnd = gcnew Random(DateTime::Now.Millisecond);
			List<Color^> ^result = gcnew List<Color^>(numColors);
			for (int i = 0; i < numColors; i++)
			{
				result->Add(TopoGraphicxGIS::Drawing::RandomEM::NextColor(rnd));
			}
			return result;
		}

		List<Color^> ^Scheme::CreateRandomColors(int numColors)
		{
			List<Color^> ^result = gcnew List<Color^>(numColors);
			Random ^rnd = gcnew Random(DateTime::Now.Millisecond);
			for (int i = 0; i < numColors; i++)
			{
				result->Add(CreateRandomColor(rnd));
			}
			return result;
		}

		Color ^Scheme::CreateRandomColor(Random ^rnd)
		{
			Color ^startColor = EditorSettings->StartColor;
			Color ^endColor = EditorSettings->EndColor;
			if (EditorSettings->HueSatLight)
			{
				double hLow = startColor->GetHue();
				double dH = endColor->GetHue() - hLow;
				double sLow = startColor->GetSaturation();
				double ds = endColor->GetSaturation() - sLow;
				double lLow = startColor->GetBrightness();
				double dl = endColor->GetBrightness() - lLow;
				double aLow = (startColor->A) / 255.0;
				double da = (endColor->A - aLow) / 255.0;
				return Main::Global::ColorFromHSL(rnd->NextDouble() * dH + hLow, rnd->NextDouble() * ds + sLow, rnd->NextDouble() * dl + lLow).ToTransparent(safe_cast<float>(rnd->NextDouble() * da + aLow));
			}
			int rLow = Math::Min(startColor->R, endColor->R);
			int rHigh = Math::Max(startColor->R, endColor->R);
			int gLow = Math::Min(startColor->G, endColor->G);
			int gHigh = Math::Max(startColor->G, endColor->G);
			int bLow = Math::Min(startColor->B, endColor->B);
			int bHigh = Math::Max(startColor->B, endColor->B);
			int iaLow = Math::Min(startColor->A, endColor->A);
			int aHigh = Math::Max(startColor->A, endColor->A);
			return Color::FromArgb(rnd->Next(iaLow,aHigh), rnd->Next(rLow, rHigh), rnd->Next(gLow, gHigh), rnd->Next(bLow, bHigh));
		}

		List<Color^> ^Scheme::CreateRampColors(int numColors, Color ^startColor, Color ^endColor)
		{
			List<Color^> ^result = gcnew List<Color^>(numColors);
			double dR = (endColor->R - safe_cast<double>(startColor->R)) / numColors;
			double dG = (endColor->G - safe_cast<double>(startColor->G)) / numColors;
			double dB = (endColor->B - safe_cast<double>(startColor->B)) / numColors;
			double dA = (endColor->A - safe_cast<double>(startColor->A)) / numColors;
			for (int i = 0; i < numColors; i++)
			{
				result->Add(Color::FromArgb(safe_cast<int>(startColor->A + dA * i), safe_cast<int>(startColor->R + dR * i), safe_cast<int>(startColor->G + dG * i), safe_cast<int>(startColor->B + dB * i)));
			}
			return result;
		}

		void Scheme::ApplySnapping(ICategory ^category)
		{
			category->ApplySnapping(EditorSettings->IntervalSnapMethod, EditorSettings->IntervalRoundingDigits, Values);
		}

		List<Break^> ^Scheme::GetEqualBreaks(int count)
		{
			List<Break^> ^result = gcnew List<Break^>();
			double min = Values[0];
			double dx = (Values[Values->Count - 1] - min) / count;

			for (int i = 0; i < count; i++)
			{
				Break ^brk = gcnew Break();
				// max
				if (i == count - 1)
				{
					brk->Maximum = Nullable<double>();
				}
				else
				{
					brk->Maximum = min + (i + 1) * dx;
				}
				result->Add(brk);
			}
			return result;
		}

		void Scheme::ApplyBreakSnapping()
		{
			if (Values == nullptr || Values->Count == 0)
			{
				return;
			}
			switch (EditorSettings->IntervalSnapMethod)
			{
				case IntervalSnapMethods::None:
					break;
				case IntervalSnapMethods::SignificantFigures:
					for each (Break ^item in Breaks)
					{
						if (!item->Maximum.HasValue)
						{
							continue;
						}
						double val = safe_cast<double>(item->Maximum);
						item->Maximum = SigFig(val, EditorSettings->IntervalRoundingDigits);
					}
					break;
				case IntervalSnapMethods::Rounding:
					for each (Break ^item in Breaks)
					{
						if (!item->Maximum.HasValue)
						{
							continue;
						}
						item->Maximum = Math::Round(safe_cast<double>(item->Maximum), EditorSettings->IntervalRoundingDigits);
					}
					break;
				case IntervalSnapMethods::DataValue:
					for each (Break ^item in Breaks)
					{
						if (!item->Maximum.HasValue)
						{
							continue;
						}
						item->Maximum = NearestValue(safe_cast<double>(item->Maximum), Values);
					}
					break;
			}
		}

		double Scheme::NearestValue(double value, List<double> ^values)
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

		double Scheme::SigFig(double value, int numFigures)
		{
			int md = safe_cast<int>(Math::Ceiling(Math::Log10(value)));
			md -= numFigures;
			double norm = Math::Pow(10, md);
			return norm * Math::Round(value / norm);
		}

		List<Break^> ^Scheme::GetQuantileBreaks(int count)
		{
			List<Break^> ^result = gcnew List<Break^>();
			int binSize = safe_cast<int>(Math::Ceiling(Values->Count / safe_cast<double>(count)));
			for (int iBreak = 1; iBreak <= count; iBreak++)
			{
				if (binSize * iBreak < Values->Count)
				{
					Break ^brk = gcnew Break();
					brk->Maximum = Values[binSize * iBreak];
					result->Add(brk);
				}
				else
				{
					// if num breaks is larger than number of members, this can happen
					Break ^brk = gcnew Break();
					brk->Maximum = Nullable<double>();
					result->Add(brk);
					break;
				}
			}
			return result;
		}

		void Scheme::SetBreakNames(IList<Break^> ^breaks)
		{
			for (int i = 0; i < breaks->Count; i++)
			{
				Break ^brk = breaks[i];
				if (breaks->Count == 1)
				{
					brk->Name = "All Values";
				}
				else if (i == 0)
				{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
					brk->Name = "<= " + brk->Maximum;
				}
				else if (i == breaks->Count - 1)
				{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
					brk->Name = "> " + breaks[i - 1]->Maximum;
				}
				else
				{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
					brk->Name = breaks[i - 1]->Maximum + " - " + brk->Maximum;
				}
			}
		}

		List<Color^> ^Scheme::CreateRampColors(int numColors, float minSat, float minLight, int minHue, float maxSat, float maxLight, int maxHue, int hueShift, int minAlpha, int maxAlpha)
		{
			List<Color^> ^result = gcnew List<Color^>(numColors);
			double ds = (maxSat - safe_cast<double>(minSat)) / numColors;
			double dh = (maxHue - safe_cast<double>(minHue)) / numColors;
			double dl = (maxLight - safe_cast<double>(minLight)) / numColors;
			double dA = (maxAlpha - safe_cast<double>(minAlpha)) / numColors;
			for (int i = 0; i < numColors; i++)
			{
				double h = (minHue + dh * i) + hueShift % 360;
				double s = minSat + ds * i;
				double l = minLight + dl * i;
				float a = safe_cast<float>(minAlpha + dA * i) / 255.0f;
				result->Add(Main::Global::ColorFromHSL(h, s, l).ToTransparent(a));
			}
			return result;
		}

		TopoGraphicxGIS::Drawing::EditorSettings ^Scheme::EditorSettings::get()
		{
			return _editorSettings;
		}

		void Scheme::EditorSettings::set(TopoGraphicxGIS::Drawing::EditorSettings ^value)
		{
			_editorSettings = value;
		}

		TopoGraphicxGIS::Drawing::Statistics ^Scheme::Statistics::get()
		{
			return _statistics;
		}

		void Scheme::Statistics::set(TopoGraphicxGIS::Drawing::Statistics ^value)
		{
			_statistics = value;
		}

		List<Break^> ^Scheme::Breaks::get()
		{
			return _breaks;
		}

		void Scheme::Breaks::set(List<Break^> ^value)
		{
			_breaks = value;
		}

		List<double> ^Scheme::Values::get()
		{
			return _values;
		}

		void Scheme::Values::set(List<double> ^value)
		{
			_values = value;
		}
	}
}
