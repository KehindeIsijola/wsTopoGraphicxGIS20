#include "PredefinedLineSymbolControl.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::ComponentModel;
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		PredefinedLineSymbolControl::PredefinedLineSymbolControl()
		{
			_symbolizerList = gcnew List<CustomLineSymbolizer^>();
			_provider = gcnew CustomLineSymbolProvider();
			//_symbolizerList = _provider.GetAllSymbols();

			Configure();
		}

		PredefinedLineSymbolControl::PredefinedLineSymbolControl(CustomLineSymbolProvider ^prov)
		{
			_provider = prov;
		}

		PredefinedLineSymbolControl::PredefinedLineSymbolControl(IWindowsFormsEditorService ^editorService, List<CustomLineSymbolizer^> ^symbols)
		{
			_editorService = editorService;
			_provider = gcnew CustomLineSymbolProvider();
			_symbolizerList = symbols;
			Configure();
		}

		void PredefinedLineSymbolControl::Configure()
		{
			_symbolizerList = _provider->GetAllSymbols();

			_cellSize = gcnew Size(50, 50);
			_textFont = gcnew Font("Arial", 9);
			_cellMargin = 4;
			_numColumns = GetMaxNumColumns();
			_dynamicColumns = true;
			_selectionBackColor = Color::LightGray;
			_selectionForeColor = Color::White;
			DocumentRectangle = gcnew Rectangle(0, 0, _cellSize->Width * 16, _cellSize->Height * 16);
			ResetScroll();
		}

		void PredefinedLineSymbolControl::AddSymbolizer(CustomLineSymbolizer ^newSymbolizer)
		{
			_symbolizerList->Add(newSymbolizer);
			SelectedIndex = _symbolizerList->Count - 1;
		}

		Size ^PredefinedLineSymbolControl::CellSize::get()
		{
			return _cellSize;
		}

		void PredefinedLineSymbolControl::CellSize::set(Size ^value)
		{
			_cellSize = value;
			Invalidate();
		}

		int PredefinedLineSymbolControl::CellMargin::get()
		{
			return _cellMargin;
		}

		void PredefinedLineSymbolControl::CellMargin::set(int value)
		{
			_cellMargin = value;
		}

		Rectangle ^PredefinedLineSymbolControl::DocumentRectangle::get()
		{
			return VerticalScrollControl::DocumentRectangle;
		}

		void PredefinedLineSymbolControl::DocumentRectangle::set(Rectangle ^value)
		{
			VerticalScrollControl::DocumentRectangle = value;
		}

		List<CustomLineSymbolizer^> ^PredefinedLineSymbolControl::SymbolizerList::get()
		{
			return _symbolizerList;
		}

		void PredefinedLineSymbolControl::SymbolizerList::set(List<CustomLineSymbolizer^> ^value)
		{
			_symbolizerList = value;
		}

		String ^PredefinedLineSymbolControl::DefaultCategoryFilter::get()
		{
			return _defaultCategoryFilter;
		}

		void PredefinedLineSymbolControl::DefaultCategoryFilter::set(String ^value)
		{
			_defaultCategoryFilter = value;
		}

		bool PredefinedLineSymbolControl::ShowSymbolNames::get()
		{
			return _showSymbolNames;
		}

		void PredefinedLineSymbolControl::ShowSymbolNames::set(bool value)
		{
			_showSymbolNames = value;
		}

		Font ^PredefinedLineSymbolControl::TextFont::get()
		{
			return _textFont;
		}

		void PredefinedLineSymbolControl::TextFont::set(Font ^value)
		{
			_textFont = value;
		}

		bool PredefinedLineSymbolControl::DynamicColumns::get()
		{
			return _dynamicColumns;
		}

		void PredefinedLineSymbolControl::DynamicColumns::set(bool value)
		{
			_dynamicColumns = value;
		}

		bool PredefinedLineSymbolControl::IsSelected::get()
		{
			return _isSelected;
		}

		void PredefinedLineSymbolControl::IsSelected::set(bool value)
		{
			_isSelected = value;
			if (!_isSelected)
			{
				_selectedIndex = -1;
			}

		}

		int PredefinedLineSymbolControl::SelectedIndex::get()
		{
			return _selectedIndex;
		}

		void PredefinedLineSymbolControl::SelectedIndex::set(int value)
		{
			if (_selectedIndex >= _symbolizerList->Count)
			{
				_selectedIndex = 0;
			}
			_selectedIndex = value;
			OnSymbolSelected();
		}

		int PredefinedLineSymbolControl::NumColumns::get()
		{
			return _numColumns;
		}

		int PredefinedLineSymbolControl::NumRows::get()
		{
			if (_numColumns == 0)
			{
				return _symbolizerList->Count;
			}
			return safe_cast<int>(Math::Ceiling(_symbolizerList->Count / safe_cast<double>(_numColumns)));
		}

		Color ^PredefinedLineSymbolControl::SelectionBackColor::get()
		{
			return _selectionBackColor;
		}

		void PredefinedLineSymbolControl::SelectionBackColor::set(Color ^value)
		{
			_selectionBackColor = value;
		}

		Color ^PredefinedLineSymbolControl::SelectionForeColor::get()
		{
			return _selectionForeColor;
		}

		void PredefinedLineSymbolControl::SelectionForeColor::set(Color ^value)
		{
			_selectionForeColor = value;
		}

		CustomLineSymbolizer ^PredefinedLineSymbolControl::SelectedSymbolizer::get()
		{
			if (_symbolizerList->Count == 0 || SelectedIndex < 0)
			{
				return nullptr;
			}

			if (_selectedIndex >= _symbolizerList->Count)
			{
				_selectedIndex = _symbolizerList->Count - 1;
			}
			return _symbolizerList[_selectedIndex];
		}

		String ^PredefinedLineSymbolControl::CategoryFilter::get()
		{
			return _mapCategory;
		}

		void PredefinedLineSymbolControl::CategoryFilter::set(String ^value)
		{
			if (value == nullptr)
			{
				_mapCategory = String::Empty;
			}
			else if (value->ToLower() == _defaultCategoryFilter->ToLower())
			{
				_mapCategory = String::Empty;
			}
			else
			{
				_mapCategory = value;
			}
			_symbolizerList = _provider->GetSymbolsByCategory(_mapCategory);
			_selectedIndex = 0;

			Invalidate();
		}

		bool PredefinedLineSymbolControl::ContainsSymbolizer(ILineSymbolizer ^symbolizer)
		{
			for each (ILineSymbolizer ^sym in _symbolizerList)
			{
				if (symbolizer == sym)
				{
					return true;
				}
			}
			return false;
		}

		void PredefinedLineSymbolControl::Save(String ^fileName)
		{
		   //_provider.Save(fileName);
		}

		void PredefinedLineSymbolControl::Load(String ^fileName)
		{
			//_symbolizerList = (List<CustomLineSymbolizer>)_provider.Load(fileName);
			//Refresh();
		}

		void PredefinedLineSymbolControl::OnMouseUp(System::Windows::Forms::MouseEventArgs ^e)
		{

			if (e->X < 0)
			{
				return;
			}
			if (e->Y < 0)
			{
				return;
			}
			int col = (e->X + ControlRectangle->X) / _cellSize->Width;
			int row = (e->Y + ControlRectangle->Y) / _cellSize->Height;

			if ((_numColumns * row + col) < 256)
			{
				_isSelected = true;
				_selectedIndex = (_numColumns * row + col);
				OnSymbolSelected();
			}
			Invalidate();
			VerticalScrollControl::OnMouseUp(e);
		}

		void PredefinedLineSymbolControl::OnSymbolSelected()
		{
			if (_editorService != nullptr)
			{
				_editorService->CloseDropDown();
			}
			SymbolSelected(this, gcnew EventArgs());
		}

		void PredefinedLineSymbolControl::OnInitialize(System::Windows::Forms::PaintEventArgs ^e)
		{
			if (_cellSize->Width == 0)
			{
				_cellSize->Width = 50;
				_cellSize->Height = 50;
			}


			if (_textFont == nullptr)
			{
				_textFont = gcnew Font("Arial", 9);
			}

			DocumentRectangle = gcnew Rectangle(0, 0, _numColumns * _cellSize->Width + 1, NumRows * _cellSize->Height + 1);

			if (_dynamicColumns)
			{
				int newColumns = (Width - 20) / _cellSize->Width;
				if (newColumns != _numColumns)
				{
					e->Graphics.FillRectangle(Brushes::White, e->ClipRectangle);
					_numColumns = newColumns;
					Invalidate();
					return;
				}
			}
			if (_numColumns == 0)
			{
				_numColumns = 1;
			}

			for (int i = 0; i < _symbolizerList->Count; i++)
			{
				int row = i / _numColumns;
				int col = i % _numColumns;

				CustomSymbolizer ^sym = _symbolizerList[i];
				Point ^pointLocation = gcnew Point(col * _cellSize->Width, row * _cellSize->Height);
				Rectangle ^rect = gcnew Rectangle(pointLocation, _cellSize);
				DrawSymbolizer(e->Graphics, rect, sym);
			}

			Brush ^backBrush = gcnew SolidBrush(_selectionBackColor);
			Brush ^foreBrush = gcnew SolidBrush(_selectionForeColor);

			if (_isSelected)
			{
				Rectangle ^sRect = GetSelectedRectangle();
				e->Graphics.FillRectangle(backBrush, sRect);
				if (SelectedSymbolizer != nullptr)
				{
					DrawSymbolizer(e->Graphics, sRect, SelectedSymbolizer);
					OnSymbolSelected();
				}
			}

			delete backBrush;
			delete foreBrush;
		}

		void PredefinedLineSymbolControl::OnResize(EventArgs ^e)
		{
			VerticalScrollControl::OnResize(e);
			Invalidate();
		}

		int PredefinedLineSymbolControl::GetMaxNumColumns()
		{
			return safe_cast<int>(Width / safe_cast<double>(_cellSize->Width + _cellMargin));
		}

		void PredefinedLineSymbolControl::DrawSymbolizer(Graphics ^g, Rectangle ^rect, ICustomSymbolizer ^sym)
		{
			int textHeight = GetStringHeight(g, sym->Name);
			int innerCellWidth = _cellSize->Width - 2 * _cellMargin;
			int innerCellHeight = _cellSize->Height - 2 * _cellMargin - textHeight;

			Rectangle ^newRect = gcnew Rectangle(rect->Left + CellMargin, rect->Top + CellMargin, innerCellWidth, innerCellHeight);
			sym->Symbolizer.Draw(g, newRect);

			if (_showSymbolNames)
			{
				StringFormat ^fmt = gcnew StringFormat();
				//fmt.Alignment = StringAlignment.Center;
				//fmt.LineAlignment = StringAlignment.Center;

				PointF ^textLocation = gcnew Point(rect->Left, rect->Bottom - textHeight);
				g->DrawString(sym->Name, _textFont, Brushes::Black, textLocation, fmt);
			}
		}

		int PredefinedLineSymbolControl::GetStringHeight(Graphics ^g, String ^str)
		{
			if (_showSymbolNames)
			{
				return Convert::ToInt32(g->MeasureString(str, _textFont)->Height);
			}
			return 0;
		}

		Rectangle ^PredefinedLineSymbolControl::GetSelectedRectangle()
		{
			int row = _selectedIndex / _numColumns;
			int col = _selectedIndex % _numColumns;

			return gcnew Rectangle(col * _cellSize->Width, row * _cellSize->Height, _cellSize->Width, CellSize->Height);
		}
	}
}
