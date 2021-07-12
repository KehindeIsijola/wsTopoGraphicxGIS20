#include "BreakSliderGraph.h"
#include "BreakSliderEventArgs.h"
#include "StatisticalEventArgs.h"
#include "BreakSlider.h"
#include "../CategoryControls/BarGraph.h"
#include "../CategoryControls/ColorRange.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		BreakSliderGraph::BreakSliderGraph()
		{
			_graph = gcnew BarGraph(Width, Height);
			_maxSampleSize = 10000;
			_breaks = gcnew List<BreakSlider^>();
			_selectedBreakColor = Color::Red;
			_breakColor = Color::Blue;
			TitleFont = gcnew Font("Arial", 20, FontStyle::Bold);
			_borderStyle = BorderStyle->Fixed3D;
			_contextMenu = gcnew ContextMenu();
			_contextMenu->MenuItems->Add("Reset Zoom",ResetZoomClicked);
			_contextMenu->MenuItems->Add("Zoom To Categories", CategoryZoomClicked);
			_statistics = gcnew Statistics();
		}

		void BreakSliderGraph::CategoryZoomClicked(Object ^sender, EventArgs ^e)
		{
			ZoomToCategoryRange();
		}

		void BreakSliderGraph::ZoomToCategoryRange()
		{
			if (_graph == nullptr)
			{
				return;
			}
			Statistics ^stats;
			Nullable<double> min = Nullable<double>();
			Nullable<double> max = Nullable<double>();
			if (_isRaster)
			{
				if (_raster == nullptr)
				{
					return;
				}
				stats = _rasterSymbolizer->Scheme->Statistics;
				min = _rasterSymbolizer->Scheme->Categories[0].Minimum;
				max = _rasterSymbolizer->Scheme->Categories[_rasterSymbolizer->Scheme->Categories->Count - 1].Maximum;
			}
			else
			{
				if (_scheme == nullptr)
				{
					return;
				}
				stats = _scheme->Statistics;
				IEnumerable<IFeatureCategory^> ^cats = _scheme->GetCategories();
				min = cats->First().Minimum;
				max = cats->Last().Maximum;
			}
			_graph->Minimum = (!min.HasValue || min.Value < stats->Minimum) ? stats->Minimum: min.Value;
			_graph->Maximum = (!max.HasValue || max.Value > stats->Maximum) ? stats->Maximum: max.Value;
			FillBins();
			UpdateBreaks();
			Invalidate();
		}

		void BreakSliderGraph::ResetZoomClicked(Object ^sender, EventArgs ^e)
		{
			ResetZoom();
		}

		void BreakSliderGraph::ResetZoom()
		{
			ResetExtents();
			FillBins();
			UpdateBreaks();
			Invalidate();
		}

		void BreakSliderGraph::ResetBreaks()
		{
			if (_fieldName == nullptr)
			{
				return;
			}
			if (_table == nullptr)
			{
				return;
			}
			if (_scheme == nullptr)
			{
				return;
			}
			if (_scheme->EditorSettings == nullptr)
			{
				return;
			}
			_scheme->CreateCategories(_table);
			ResetZoom();
		}

		void BreakSliderGraph::SelectBreak(BreakSlider ^slider)
		{
			if (_selectedSlider != nullptr)
			{
				_selectedSlider->Selected = false;
			}
			_selectedSlider = slider;

			if (_selectedSlider != nullptr)
			{
				_selectedSlider->Selected = true;
				_graph->SelectedRange = _selectedSlider->Range;
			}
		}

		void BreakSliderGraph::OnResize(EventArgs ^e)
		{
			_graph->Width = Width;
			_graph->Height = Height;
			Control::OnResize(e);
			Invalidate();
		}

		void BreakSliderGraph::DoMouseWheel(int delta, float x)
		{
			double val = _graph->GetValue(x);

			if (delta > 0)
			{
				_graph->Minimum = _graph->Minimum + (val - _graph->Minimum) / 2;
				_graph->Maximum = _graph->Maximum - (_graph->Maximum - val) / 2;
			}
			else
			{
				_graph->Minimum = _graph->Minimum - (val - _graph->Minimum);
				_graph->Maximum = _graph->Maximum + (_graph->Maximum - val);
			}
			if (_isRaster)
			{
				if (_graph->Minimum < _rasterSymbolizer->Scheme->Statistics.Minimum)
				{
					_graph->Minimum = _rasterSymbolizer->Scheme->Statistics.Minimum;
				}
				if (_graph->Maximum > _rasterSymbolizer->Scheme->Statistics.Maximum)
				{
					_graph->Maximum = _rasterSymbolizer->Scheme->Statistics.Maximum;
				}
			}
			else
			{
				if (_graph->Minimum < _scheme->Statistics.Minimum)
				{
					_graph->Minimum = _scheme->Statistics.Minimum;
				}
				if (_graph->Maximum > _scheme->Statistics.Maximum)
				{
					_graph->Maximum = _scheme->Statistics.Maximum;
				}

			}

			FillBins();
			UpdateBreaks();
			Invalidate();
		}

		void BreakSliderGraph::OnMouseDown(MouseEventArgs ^e)
		{
			Focus();
			if (e->Button == MouseButtons::Right)
			{
				_contextMenu->Show(this, e->Location);
				return;
			}

			for each (BreakSlider ^slider in _breaks)
			{
				if (!slider->Bounds->Contains(e->Location) && !slider->HandleBounds->Contains(e->Location))
				{
					continue;
				}
				// not sure if this works right.  Hopefully, just the little rectangles form a double region.

				Region ^rg = gcnew Region();
				if (_selectedSlider != nullptr)
				{
					rg->Union(_selectedSlider->Bounds);
					_selectedSlider->Selected = false;
				}
				_selectedSlider = slider;
				slider->Selected = true;
				rg->Union(_selectedSlider->Bounds);
				Invalidate(rg);
				_isDragging = true;
				OnSliderMoving();
				return;
			}

			if (_selectedSlider != nullptr)
			{
				_selectedSlider->Selected = false;
			}
			_selectedSlider = nullptr;
			Control::OnMouseDown(e);
		}

		void BreakSliderGraph::OnSliderMoving()
		{
			SliderMoving(this, gcnew BreakSliderEventArgs(_selectedSlider));
		}

		void BreakSliderGraph::OnMouseMove(MouseEventArgs ^e)
		{
			if (_isDragging)
			{
				Region ^rg = gcnew Region();
				Rectangle ^gb = _graph->GetGraphBounds();
				if (_selectedSlider != nullptr)
				{
					rg->Union(_selectedSlider->Bounds);
					int x = e->X;
					int index = _breaks->IndexOf(_selectedSlider);
					if (x > gb->Right)
					{
						x = gb->Right;
					}
					if (x < gb->Left)
					{
						x = gb->Left;
					}
					if (index > 0)
					{
						if (x < _breaks[index - 1]->Position + 2)
						{
							x = safe_cast<int>(_breaks[index - 1]->Position) + 2;
						}
					}
					if (index < _breaks->Count - 1)
					{
						if (x > _breaks[index + 1]->Position - 2)
						{
							x = safe_cast<int>(_breaks[index + 1]->Position) - 2;
						}
					}
					_selectedSlider->Position = x;
					rg->Union(_selectedSlider->Bounds);
					Invalidate(rg);
				}
				return;
			}
			bool overSlider = false;
			for each (BreakSlider ^slider in _breaks)
			{
				if (slider->Bounds->Contains(e->Location) || slider->HandleBounds->Contains(e->Location))
				{
					overSlider = true;
				}
			}
			if (_dragCursor && !overSlider)
			{
				Cursor = Cursors::Arrow;
				_dragCursor = false;
			}
			if (!_dragCursor && overSlider)
			{
				_dragCursor = true;
				Cursor = Cursors::SizeWE;
			}


			Control::OnMouseMove(e);
		}

		void BreakSliderGraph::OnMouseUp(MouseEventArgs ^e)
		{
			if (_isDragging)
			{

				_isDragging = false;

				_selectedSlider->Category->Maximum = _selectedSlider->Value;
				if (_isRaster)
				{
					_rasterSymbolizer->Scheme->ApplySnapping(_selectedSlider->Category);
					_selectedSlider->Category->ApplyMinMax(_rasterSymbolizer->Scheme->EditorSettings);
				}
				else
				{
					_scheme->ApplySnapping(_selectedSlider->Category);
					_selectedSlider->Category->ApplyMinMax(_scheme->EditorSettings);
				}


				if (_selectedSlider->NextCategory != nullptr)
				{
					_selectedSlider->NextCategory->Minimum = _selectedSlider->Value;
					if (_isRaster)
					{
						_rasterSymbolizer->Scheme->ApplySnapping(_selectedSlider->NextCategory);
						_selectedSlider->Category->ApplyMinMax(_rasterSymbolizer->Scheme->EditorSettings);
					}
					else
					{
						_scheme->ApplySnapping(_selectedSlider->NextCategory);
						_selectedSlider->NextCategory->ApplyMinMax(_scheme->EditorSettings);
					}

				}
				OnSliderMoved();
				Invalidate();
				return;
			}
			BreakSlider ^s = GetBreakAt(e->Location);
			SelectBreak(s);
			OnSliderSelected(s);
			Invalidate();

			Control::OnMouseUp(e);
		}

		void BreakSliderGraph::UpdateCategory(BreakSlider ^slider)
		{
			slider->Category->Maximum = slider->Value;
			slider->Category->ApplyMinMax(_scheme->EditorSettings);
			int index = _breaks->IndexOf(slider);
			if (index < 0)
			{
				return;
			}
			if (index < _breaks->Count - 1)
			{
				_breaks[index + 1]->Category->Minimum = slider->Value;
				_breaks[index + 1]->Category->ApplyMinMax(_scheme->EditorSettings);
			}
		}

		BreakSlider ^BreakSliderGraph::GetBreakAt(Point ^location)
		{
			if (location->X < 0)
			{
				return nullptr;
			}
			for each (BreakSlider ^slider in _breaks)
			{
				if (slider->Position < location->X)
				{
					continue;
				}
				return slider;
			}
			return nullptr;
		}

		void BreakSliderGraph::OnSliderMoved()
		{
			SliderMoved(this, gcnew BreakSliderEventArgs(_selectedSlider));
		}

		void BreakSliderGraph::OnDraw(Graphics ^g, Rectangle ^clip)
		{
			if (Height <= 1 || Width <= 1)
			{
				return;
			}

			// Draw text first because the text is used to auto-fit the remaining graph.
			_graph->Draw(g, clip);

			if (_borderStyle == BorderStyle->Fixed3D)
			{
				g->DrawLine(Pens::White, 0, Height - 1, Width - 1, Height - 1);
				g->DrawLine(Pens::White, Width - 1, 0, Width - 1, Height - 1);
				g->DrawLine(Pens::Gray, 0, 0, 0, Height - 1);
				g->DrawLine(Pens::Gray, 0, 0, Width - 1, 0);
			}
			if (_borderStyle == BorderStyle->FixedSingle)
			{
				g->DrawRectangle(Pens::Black, 0, 0, Width - 1, Height - 1);
			}

			if (_breaks == nullptr)
			{
				return;
			}
			Rectangle ^gb = _graph->GetGraphBounds();
			for each (BreakSlider ^slider in _breaks)
			{
				slider->Setup(gb, _graph->Minimum, _graph->Maximum);

				if (slider->Bounds->IntersectsWith(clip))
				{
					slider->Draw(g);
				}
			}

		}

		void BreakSliderGraph::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void BreakSliderGraph::OnPaint(PaintEventArgs ^e)
		{
			Rectangle ^clip = e->ClipRectangle;
			if (clip->IsEmpty)
			{
				clip = ClientRectangle;
			}
			Bitmap ^bmp = gcnew Bitmap(clip->Width, clip->Height);
			Graphics ^g = Graphics::FromImage(bmp);
			g->TranslateTransform(-clip->X, -clip->Y);
			g->Clip = gcnew Region(clip);
			g->Clear(BackColor);
			g->SmoothingMode = SmoothingMode::AntiAlias;
			OnDraw(g, clip);
			delete g;
			e->Graphics.DrawImage(bmp, clip, gcnew Rectangle(0, 0, clip->Width, clip->Height), GraphicsUnit::Pixel);
		}

		BorderStyle ^BreakSliderGraph::BorderStyle::get()
		{
			return _borderStyle;
		}

		void BreakSliderGraph::BorderStyle::set(BorderStyle ^value)
		{
			_borderStyle = value;
		}

		List<BreakSlider^> ^BreakSliderGraph::Breaks::get()
		{
			return _breaks;
		}

		Color ^BreakSliderGraph::BreakColor::get()
		{
			return _breakColor;
		}

		void BreakSliderGraph::BreakColor::set(Color ^value)
		{
			_breakColor = value;
			if (_breaks == nullptr)
			{
				return;
			}
			for each (BreakSlider ^slider in _breaks)
			{
				slider->Color = value;
			}
		}

		Color ^BreakSliderGraph::BreakSelectedColor::get()
		{
			return _selectedBreakColor;
		}

		void BreakSliderGraph::BreakSelectedColor::set(Color ^value)
		{
			_selectedBreakColor = value;
			if (_breaks == nullptr)
			{
				return;
			}
			for each (BreakSlider ^slider in _breaks)
			{
				slider->SelectColor = value;
			}
		}

		Color ^BreakSliderGraph::FontColor::get()
		{
			if (_graph != nullptr)
			{
				return _graph->Font->Color;
			}
			return Color::Black;
		}

		void BreakSliderGraph::FontColor::set(Color ^value)
		{
			if (_graph != nullptr)
			{
				_graph->Font->Color = value;
			}
		}

		int BreakSliderGraph::NumColumns::get()
		{
			if (_graph == nullptr)
			{
				return 0;
			}
			return _graph->NumColumns;
		}

		void BreakSliderGraph::NumColumns::set(int value)
		{
			if (_graph == nullptr)
			{
				return;
			}
			_graph->NumColumns = value;
			FillBins();
			UpdateBreaks();
			Invalidate();
		}

		IntervalMethods ^BreakSliderGraph::IntervalMethod::get()
		{
			if (_scheme == nullptr)
			{
				return IntervalMethods::EqualInterval;
			}
			if (_scheme->EditorSettings == nullptr)
			{
				return IntervalMethods::EqualInterval;
			}
			return _scheme->EditorSettings.IntervalMethod;
		}

		void BreakSliderGraph::IntervalMethod::set(IntervalMethods ^value)
		{
			if (_scheme == nullptr)
			{
				return;
			}
			if (_scheme->EditorSettings == nullptr)
			{
				return;
			}
			_scheme->EditorSettings->IntervalMethod = value;
			UpdateBreaks();
		}

		bool BreakSliderGraph::ShowMean::get()
		{
			return _graph != nullptr && _graph->ShowMean;
		}

		void BreakSliderGraph::ShowMean::set(bool value)
		{
			if (_graph != nullptr)
			{
				_graph->ShowMean = value;
				Invalidate();
			}
		}

		bool BreakSliderGraph::ShowStandardDeviation::get()
		{
			return _graph != nullptr && _graph->ShowStandardDeviation;
		}

		void BreakSliderGraph::ShowStandardDeviation::set(bool value)
		{
			if (_graph != nullptr)
			{
				_graph->ShowStandardDeviation = value;
				Invalidate();
			}
		}

		DataTable ^BreakSliderGraph::Table::get()
		{
			return _table;
		}

		void BreakSliderGraph::Table::set(DataTable ^value)
		{
			_table = value;
			UpdateBins();
		}

		String ^BreakSliderGraph::Title::get()
		{
			return (_graph != nullptr) ? _graph->Title : nullptr;
		}

		void BreakSliderGraph::Title::set(String ^value)
		{
			if (_graph != nullptr)
			{
				_graph->Title = value;
			}
		}

		Color ^BreakSliderGraph::TitleColor::get()
		{
			return (_graph != nullptr) ? _graph->TitleFont->Color : Color::Black;
		}

		void BreakSliderGraph::TitleColor::set(Color ^value)
		{
			if (_graph != nullptr)
			{
				_graph->TitleFont->Color = value;
			}
		}

		Font ^BreakSliderGraph::TitleFont::get()
		{
			return _graph == nullptr ? nullptr : _graph->TitleFont->GetFont();
		}

		void BreakSliderGraph::TitleFont::set(Font ^value)
		{
			if (_graph != nullptr)
			{
				_graph->TitleFont->SetFont(value);
			}
		}

		String ^BreakSliderGraph::Fieldname::get()
		{
			return _fieldName;
		}

		void BreakSliderGraph::Fieldname::set(String ^value)
		{
			_fieldName = value;
			UpdateBins();
		}

		String ^BreakSliderGraph::NormalizationField::get()
		{
			return _normalizationField;
		}

		void BreakSliderGraph::NormalizationField::set(String ^value)
		{
			_normalizationField = value;
			UpdateBins();
		}

		int BreakSliderGraph::MinHeight::get()
		{
			return (_graph != nullptr) ? _graph->MinHeight : 20;
		}

		void BreakSliderGraph::MinHeight::set(int value)
		{
			if (_graph != nullptr)
			{
				_graph->MinHeight = value;
			}
		}

		int BreakSliderGraph::MaximumSampleSize::get()
		{
			return _maxSampleSize;
		}

		void BreakSliderGraph::MaximumSampleSize::set(int value)
		{
			_maxSampleSize = value;
		}

		Statistics ^BreakSliderGraph::Statistics::get()
		{
			if (_isRaster)
			{
				return _statistics;
			}
			return _scheme == nullptr ? nullptr : _scheme->Statistics;
		}

		IFeatureScheme ^BreakSliderGraph::Scheme::get()
		{
			return _scheme;
		}

		void BreakSliderGraph::Scheme::set(IFeatureScheme ^value)
		{
			_scheme = value;
			_isRaster = false;
			ResetExtents();
			UpdateBreaks();
		}

		IRasterLayer ^BreakSliderGraph::RasterLayer::get()
		{
			return _rasterLayer;
		}

		void BreakSliderGraph::RasterLayer::set(IRasterLayer ^value)
		{
			_rasterLayer = value;
			if (value == nullptr)
			{
				return;
			}
			_isRaster = true;
			_raster = _rasterLayer->DataSet;
			_rasterSymbolizer = _rasterLayer->Symbolizer;
			ResetExtents();
			UpdateBins();

			UpdateBreaks();
		}

		bool BreakSliderGraph::LogY::get()
		{
			return _graph != nullptr && _graph->LogY;
		}

		void BreakSliderGraph::LogY::set(bool value)
		{
			if (_graph != nullptr)
			{
				_graph->LogY = value;
				Invalidate();
			}
		}

		void BreakSliderGraph::ResetExtents()
		{
			if (_graph == nullptr)
			{
				return;
			}
			Statistics ^stats;
			if (_isRaster)
			{
				if (_raster == nullptr)
				{
					return;
				}
				stats = _rasterSymbolizer->Scheme->Statistics;
			}
			else
			{
				if (_scheme == nullptr)
				{
					return;
				}
				stats = _scheme->Statistics;
			}
			_graph->Minimum = stats->Minimum;
			_graph->Maximum = stats->Maximum;
			_graph->Mean = stats->Mean;
			_graph->StandardDeviation = stats->StandardDeviation;
		}

		void BreakSliderGraph::UpdateRasterBreaks()
		{
			if (_rasterLayer == nullptr)
			{
				return;
			}
			IColorCategory ^selectedBrk = nullptr;
			if (_selectedSlider != nullptr)
			{
				selectedBrk = dynamic_cast<IColorCategory^>(_selectedSlider->Category);
			}
			_breaks->Clear();
			Statistics ^stats = _rasterSymbolizer->Scheme->Statistics;
			Rectangle ^gb = _graph->GetGraphBounds();
			_graph->ColorRanges->Clear();
			for each (IColorCategory ^category in _rasterSymbolizer->Scheme->Categories)
			{
				ColorRange ^cr = gcnew ColorRange(category->LowColor, category->Range);
				_graph->ColorRanges->Add(cr);
				BreakSlider ^bs = gcnew BreakSlider(gb, _graph->Minimum, _graph->Maximum, cr);
				bs->Color = _breakColor;
				bs->SelectColor = _selectedBreakColor;
				if (selectedBrk != nullptr && category == selectedBrk)
				{
					bs->Selected = true;
					_selectedSlider = bs;
					_graph->SelectedRange = cr;
				}
				if (category->Maximum != nullptr)
				{

					bs->Value = double::Parse(category->Maximum.ToString());
				}
				else
				{
					bs->Value = stats->Maximum;
				}
				bs->Category = category;
				_breaks->Add(bs);

			}
			_breaks->Sort();
			// Moving a break generally affects both a maximum and a minimum.
			// Point to the next category to actuate that.
			for (int i = 0; i < _breaks->Count - 1; i++)
			{
				_breaks[i]->NextCategory = _breaks[i + 1]->Category;
				// We use the maximums to set up breaks.  Minimums should simply 
				// be set to work with the maximums of the previous category.
				_breaks[i + 1]->Category->Minimum = _breaks[i]->Value;
			}

			if (_breaks->Count == 0)
			{
				return;
			}
			int breakIndex = 0;
			BreakSlider ^nextSlider = _breaks[breakIndex];
			int count = 0;
			if (_graph == nullptr || _graph->Bins == nullptr)
			{
				return;
			}
			for each (double value in _values)
			{
				if (value < nextSlider->Value)
				{
					count++;
					continue;
				}
				nextSlider->Count = count;
				while (value > nextSlider->Value)
				{
					breakIndex++;
					if (breakIndex >= _breaks->Count)
					{
						break;
					}
					nextSlider = _breaks[breakIndex];
				}
				count = 0;
			}
		}

		void BreakSliderGraph::UpdateBreaks()
		{
			if (_isRaster)
			{
				UpdateRasterBreaks();
				return;
			}

			if (_scheme == nullptr)
			{
				return;
			}
			IFeatureCategory ^selectedCat = nullptr;
			if (_selectedSlider != nullptr)
			{
				selectedCat = dynamic_cast<IFeatureCategory^>(_selectedSlider->Category);
			}
			_breaks->Clear();
			Statistics ^stats = _scheme->Statistics;
			Rectangle ^gb = _graph->GetGraphBounds();
			_graph->ColorRanges->Clear();
			for each (IFeatureCategory ^category in _scheme->GetCategories())
			{
				ColorRange ^cr = gcnew ColorRange(category->GetColor(), category->Range);
				_graph->ColorRanges->Add(cr);
				BreakSlider ^bs = gcnew BreakSlider(gb, _graph->Minimum, _graph->Maximum,cr);
				bs->Color = _breakColor;
				bs->SelectColor = _selectedBreakColor;
				if (selectedCat != nullptr && category == selectedCat)
				{
					bs->Selected = true;
					_selectedSlider = bs;
					_graph->SelectedRange = cr;
				}
				if (category->Maximum != nullptr)
				{

					bs->Value = double::Parse(category->Maximum.ToString());
				}
				else
				{
					bs->Value = stats->Maximum;
				}
				bs->Category = category;
				_breaks->Add(bs);

			}
			_breaks->Sort();
			// Moving a break generally affects both a maximum and a minimum.
			// Point to the next category to actuate that.
			for (int i = 0; i < _breaks->Count - 1; i++)
			{
				_breaks[i]->NextCategory = _breaks[i + 1]->Category;
				// We use the maximums to set up breaks.  Minimums should simply 
				// be set to work with the maximums of the previous category.
				_breaks[i + 1]->Category->Minimum = _breaks[i]->Value;
			}

			if (_breaks->Count == 0)
			{
				return;
			}
			int breakIndex = 0;
			BreakSlider ^nextSlider = _breaks[breakIndex];
			int count = 0;
			if (_graph == nullptr || _graph->Bins == nullptr)
			{
				return;
			}
			for each (double value in _values)
			{
				if (value < nextSlider->Value)
				{
					count++;
					continue;
				}
				nextSlider->Count = count;
				while (value > nextSlider->Value)
				{
					breakIndex++;
					if (breakIndex >= _breaks->Count)
					{
						break;
					}
					nextSlider = _breaks[breakIndex];
				}
				count = 0;
			}

		}

		void BreakSliderGraph::UpdateBins()
		{
			if (_isRaster)
			{
				if (_raster == nullptr)
				{
					return;
				}
				ReadValues();
				FillBins();
				UpdateBreaks();
				return;
			}
			if (_table == nullptr)
			{
				return;
			}
			if (!IsValidField(_fieldName))
			{
				return;
			}
			ReadValues();
			FillBins();
			UpdateBreaks();
		}

		bool BreakSliderGraph::IsValidField(String ^fieldName)
		{
			if (fieldName == nullptr)
			{
				return false;
			}
			return _table != nullptr && _table->Columns->Contains(fieldName);
		}

		void BreakSliderGraph::ReadValues()
		{
			if (_isRaster)
			{
				_values = _raster->GetRandomValues(_rasterSymbolizer->EditorSettings.MaxSampleCount);
				_statistics->Calculate(_values);
				if (_values == nullptr)
				{
					return;
				}
				return;
			}
			_values = _scheme->Values;
			if (_values == nullptr)
			{
				return;
			}
			_scheme->Statistics.Calculate(_values);

		}

		void BreakSliderGraph::FillBins()
		{
			if (_values == nullptr)
			{
				return;
			}
			double min = _graph->Minimum;
			double max = _graph->Maximum;
			if (min == max)
			{
				min = min - 10;
				max = max + 10;
			}

			double binSize = (max - min) / _graph->NumColumns;
			int numBins = _graph->NumColumns;
			array<int> ^bins = gcnew array<int>(numBins);
			int maxBinCount = 0;
			for each (double val in _values)
			{
				if (val < min || val > max)
				{
					continue;
				}
				int index = safe_cast<int>(Math::Ceiling((val - min) / binSize));
				if (index >= numBins)
				{
					index = numBins - 1;
				}
				bins[index]++;
				if (bins[index] > maxBinCount)
				{
					maxBinCount = bins[index];
				}
			}
			_graph->MaxBinCount = maxBinCount;
			_graph->Bins = bins;
		}

		void BreakSliderGraph::OnStatisticsUpdated()
		{
			StatisticsUpdated(this, gcnew StatisticalEventArgs(_scheme->Statistics));
		}

		void BreakSliderGraph::OnSliderSelected(BreakSlider ^slider)
		{
			SliderSelected(this, gcnew BreakSliderEventArgs(slider));
		}

		void BreakSliderGraph::DisposeObject(bool disposing)
		{
			if (_graph != nullptr)
			{
				delete _graph;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}
	}
}
