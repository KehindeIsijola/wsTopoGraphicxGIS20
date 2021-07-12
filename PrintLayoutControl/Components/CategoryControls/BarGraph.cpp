#include "BarGraph.h"
#include "ColorRange.h"
#include "TextFont.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		BarGraph::BarGraph(int width, int height)
		{
			_numColumns = 40;
			_font = gcnew TextFont();
			_titleFont = gcnew TextFont(20.0f);
			_title = "Statistical Breaks:";
			_countTextWidth = 15;
			_axisTextHeight = 30;
			_minHeight = 20;
			_width = width;
			_height = height;
			_minimum = 0;
			_maximum = 100;
			_colorRanges = gcnew List<ColorRange^>();
		}

		Rectangle ^BarGraph::GetGraphBounds()
		{
			return gcnew Rectangle(_countTextWidth, _titleHeight + 5, _width - _countTextWidth - 10, _height - _axisTextHeight - 10 - _titleHeight);
		}

		array<int> ^BarGraph::Bins::get()
		{
			return _bins;
		}

		void BarGraph::Bins::set(array<int> ^value)
		{
			_bins = value;
		}

		List<ColorRange^> ^BarGraph::ColorRanges::get()
		{
			return _colorRanges;
		}

		void BarGraph::ColorRanges::set(List<ColorRange^> ^value)
		{
			_colorRanges = value;
		}

		TextFont ^BarGraph::Font::get()
		{
			return _font;
		}

		void BarGraph::Font::set(TextFont ^value)
		{
			_font = value;
		}

		int BarGraph::Height::get()
		{
			return _height;
		}

		void BarGraph::Height::set(int value)
		{
			_height = value;
		}

		bool BarGraph::LogY::get()
		{
			return _logY;
		}

		void BarGraph::LogY::set(bool value)
		{
			_logY = value;
		}

		int BarGraph::MaxBinCount::get()
		{
			return _maxBinCount;
		}

		void BarGraph::MaxBinCount::set(int value)
		{
			_maxBinCount = value;
		}

		double BarGraph::Maximum::get()
		{
			return _maximum;
		}

		void BarGraph::Maximum::set(double value)
		{
			_maximum = value;
		}

		double BarGraph::Mean::get()
		{
			return _mean;
		}

		void BarGraph::Mean::set(double value)
		{
			_mean = value;
		}

		double BarGraph::StandardDeviation::get()
		{
			return _std;
		}

		void BarGraph::StandardDeviation::set(double value)
		{
			_std = value;
		}

		int BarGraph::MinHeight::get()
		{
			return _minHeight;
		}

		void BarGraph::MinHeight::set(int value)
		{
			_minHeight = value;
		}

		double BarGraph::Minimum::get()
		{
			return _minimum;
		}

		void BarGraph::Minimum::set(double value)
		{
			_minimum = value;
		}

		int BarGraph::NumColumns::get()
		{
			return _numColumns;
		}

		void BarGraph::NumColumns::set(int value)
		{
			if (value < 0)
			{
				value = 0;
			}
			_numColumns = value;
		}

		ColorRange ^BarGraph::SelectedRange::get()
		{
			return _selectedRange;
		}

		void BarGraph::SelectedRange::set(ColorRange ^value)
		{
			_selectedRange = value;
		}

		bool BarGraph::ShowMean::get()
		{
			return _showMean;
		}

		void BarGraph::ShowMean::set(bool value)
		{
			_showMean = value;
		}

		bool BarGraph::ShowStandardDeviation::get()
		{
			return _showStandardDeviation;
		}

		void BarGraph::ShowStandardDeviation::set(bool value)
		{
			_showStandardDeviation = value;
		}

		String ^BarGraph::Title::get()
		{
			return _title;
		}

		void BarGraph::Title::set(String ^value)
		{
			_title = value;
		}

		TextFont ^BarGraph::TitleFont::get()
		{
			return _titleFont;
		}

		void BarGraph::TitleFont::set(TextFont ^value)
		{
			_titleFont = value;
		}

		int BarGraph::Width::get()
		{
			return _width;
		}

		void BarGraph::Width::set(int value)
		{
			_width = value;
		}

		void BarGraph::Draw(Graphics ^g, Rectangle ^clip)
		{
			DrawText(g);
			Rectangle ^gb = GetGraphBounds();
			DrawSelectionHighlight(g, clip, gb);
			DrawColumns(g, clip);
			g->DrawRectangle(Pens::Black, gb);
			if (_showMean)
			{
				Pen ^p = gcnew Pen(Color::Blue);
				p->DashStyle = DashStyle::Dash;
				float x = GetPosition(_mean);
				if (x > -32000 && x < 32000)
				{
					g->DrawLine(p, x, gb->Top, x, gb->Bottom);
				}
				delete p;
			}
			if (_showStandardDeviation)
			{
				Pen ^p = gcnew Pen(Color::Red);
				p->DashStyle = DashStyle::Dash;
				for (int i = 1; i < 6; i++)
				{
					double h = _mean + _std * i;
					double l = _mean - _std * i;
					if (h < _maximum && h > _minimum)
					{
						float x = GetPosition(h);
						if (x > -32000 && x < 32000)
						{
							g->DrawLine(p, x, gb->Top, x, gb->Bottom);
						}
					}
					if (l < _maximum && l > _minimum)
					{
						float x = GetPosition(l);
						if (x > -32000 && x < 32000)
						{
							g->DrawLine(p, x, gb->Top, x, gb->Bottom);
						}
					}
				}
				delete p;
			}

		}

		void BarGraph::DrawColumns(Graphics ^g, Rectangle ^clip)
		{
			if (_numColumns == 0 || _maxBinCount == 0)
			{
				return;
			}
			Rectangle ^gb = GetGraphBounds();
			float dX = (gb->Width) / safe_cast<float>(_numColumns);
			float dY = (gb->Height) / safe_cast<float>(_maxBinCount);
			if (_maxBinCount == 0)
			{
				return;
			}
			if (_logY)
			{
				dY = safe_cast<float>((gb->Height) / Math::Log(_maxBinCount));
			}
			for (int i = 0; i < _numColumns; i++)
			{
				if (_bins[i] == 0)
				{
					continue;
				}
				float h = dY * _bins[i];
				if (_logY)
				{
					h = safe_cast<float>((dY) * Math::Log(_bins[i]));
				}
				if (h < _minHeight)
				{
					h = _minHeight;
				}
				RectangleF ^rect = gcnew RectangleF(dX * i + gb->X, gb->Height - h + gb->Y, dX, h);
				if (!clip->IntersectsWith(rect))
				{
					continue;
				}
				Color ^light = Color::LightGray;
				Color ^dark = Color::DarkGray;
				double centerValue = CenterValue(i);

				if (_colorRanges != nullptr)
				{
					for each (ColorRange ^item in _colorRanges)
					{
						if (!item->Contains(centerValue))
						{
							continue;
						}
						Color ^c = item->Color;
						light = c->Lighter(.2f);
						dark = c->Darker(.2f);
						break;
					}
				}

				LinearGradientBrush ^lgb = gcnew LinearGradientBrush(rect, light, dark, LinearGradientMode::Horizontal);
				g->FillRectangle(lgb, rect->X, rect->Y, rect->Width, rect->Height);
				delete lgb;
			}

		}

		float BarGraph::GetPosition(double value)
		{
			Rectangle ^gb = GetGraphBounds();
			return safe_cast<float>(gb->Width * (value - _minimum) / (_maximum - _minimum) + gb->X);

		}

		double BarGraph::GetValue(float position)
		{
			Rectangle ^gb = GetGraphBounds();
			return ((position - gb->X) / gb->Width) * (_maximum - _minimum) + _minimum;
		}

		void BarGraph::DrawSelectionHighlight(Graphics ^g, Rectangle ^clip, Rectangle ^gb)
		{
			if (_selectedRange == nullptr)
			{
				return;
			}

			int index = _colorRanges->IndexOf(_selectedRange);
			if (index < 0)
			{
				return;
			}
			float left = gb->Left;
			if (_selectedRange->Range->Maximum < _minimum)
			{
				return;
			}
			if (_selectedRange->Range->Minimum > _maximum)
			{
				return;
			}
			if (_selectedRange->Range->Minimum != nullptr)
			{
				float rangeLeft = GetPosition(_selectedRange->Range->Minimum->Value);
				if (rangeLeft > left)
				{
					left = rangeLeft;
				}
			}
			float right = gb->Right;
			if (_selectedRange->Range->Maximum != nullptr)
			{
				float rangeRight = GetPosition(_selectedRange->Range->Maximum->Value);
				if (rangeRight < right)
				{
					right = rangeRight;
				}
			}
			Rectangle ^selectionRect = gcnew Rectangle(safe_cast<int>(left), gb->Top, safe_cast<int>(right - left), gb->Height);
			if (!clip->IntersectsWith(selectionRect))
			{
				return;
			}
			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddRoundedRectangle(selectionRect, 2);
			if (selectionRect->Width != 0 && selectionRect->Height != 0)
			{
				LinearGradientBrush ^lgb = gcnew LinearGradientBrush(selectionRect, Color::FromArgb(241, 248, 253), Color::FromArgb(213, 239, 252), LinearGradientMode::ForwardDiagonal);
				g->FillPath(lgb, gp);
				delete lgb;
			}


			delete gp;
		}

		double BarGraph::CenterValue(int binIndex)
		{
			return _minimum + (_maximum - _minimum) * (binIndex + .5) / NumColumns;
		}

		String ^BarGraph::Format(double value)
		{
			if (Math::Abs(value) < 1)
			{
				return value.ToString("E4");
			}
			if (value < 1E10)
			{
				return value.ToString("#,###");
			}
			return value.ToString("E4");
		}

		void BarGraph::DrawText(Graphics ^g)
		{
			_titleHeight = safe_cast<int>(Math::Ceiling(g->MeasureString("My", _titleFont->GetFont())->Height));
			Font ^fnt = _font->GetFont();
			String ^min = Format(_minimum);
			SizeF ^minSize = g->MeasureString(min, fnt);
			String ^max = Format(_maximum);
			SizeF ^maxSize = g->MeasureString(max, fnt);
			String ^mid = Format((_maximum + _minimum) / 2);
			SizeF ^midSize = g->MeasureString(mid, fnt);
			_axisTextHeight = safe_cast<int>(Math::Ceiling(Math::Max(Math::Max(minSize->Height, maxSize->Height), midSize->Height)));
			_axisTextHeight += 10;

			String ^ const one = "1";
			SizeF ^oneSize = g->MeasureString(one, fnt);
			String ^count = Format(_maxBinCount);
			SizeF ^countSize = g->MeasureString(count, fnt);
			SizeF ^halfSize = gcnew SizeF(0,0);
			String ^halfCount = "";
			if (_maxBinCount > 1)
			{
				halfCount = Format(_maxBinCount / 2.0f);
				if (_logY)
				{
					halfCount = Format(Math::Exp(Math::Log(_maxBinCount) / 2));
				}
				halfSize = g->MeasureString(halfCount, fnt);
			}

			_countTextWidth = safe_cast<int>(Math::Ceiling(Math::Max(Math::Max(oneSize->Width, countSize->Width), halfSize->Width)));
			_countTextWidth += 20;

			Rectangle ^gb = GetGraphBounds();

			_font->Draw(g, min, gb->X, gb->Bottom + 15);
			g->DrawLine(Pens::Black, gb->Left, gb->Bottom, gb->Left, gb->Bottom + 10);
			_font->Draw(g, max, gb->Right - maxSize->Width, gb->Bottom + 15);
			g->DrawLine(Pens::Black, gb->Left + gb->Width / 2, gb->Bottom, gb->Left + gb->Width / 2, gb->Bottom + 10);
			_font->Draw(g, mid, gb->X + gb->Width / 2 - midSize->Width / 2, gb->Bottom + 15);
			g->DrawLine(Pens::Black, gb->Right, gb->Bottom, gb->Right, gb->Bottom + 10);
			float dY;
			if (_maxBinCount == 0)
			{
				dY = _minHeight;
			}
			else
			{
				dY = (gb->Height) / safe_cast<float>(_maxBinCount);
			}
			float oneH = Math::Max(dY, _minHeight);
			_font->Draw(g, one, gb->Left - oneSize->Width - 15, gb->Bottom - oneSize->Height / 2 - oneH);
			g->DrawLine(Pens::Black, gb->Left - 10, gb->Bottom - oneH, gb->Left, gb->Bottom - oneH);
			if (_maxBinCount > 1)
			{
				_font->Draw(g, count, gb->Left - countSize->Width - 15, gb->Top);
				g->DrawLine(Pens::Black, gb->Left - 20, gb->Top, gb->Left, gb->Top);

				_font->Draw(g, halfCount, gb->Left - halfSize->Width - 15, gb->Top + gb->Height / 2 - halfSize->Height / 2);
				g->DrawLine(Pens::Black, gb->Left - 10, gb->Top + gb->Height / 2, gb->Left, gb->Top + gb->Height / 2);
			}
			SizeF ^titleSize = g->MeasureString(_title, _titleFont->GetFont());
			_titleFont->Draw(g, _title, gb->X + gb->Width / 2 - titleSize->Width / 2, 2.5f);
		}

		BarGraph::~BarGraph()
		{
			delete _font;
			delete _titleFont;
		}
	}
}
