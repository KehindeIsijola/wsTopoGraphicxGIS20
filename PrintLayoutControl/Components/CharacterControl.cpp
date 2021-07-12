#include "CharacterControl.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		CharacterControl::CharacterControl()
		{
			Configure();

		}

		CharacterControl::CharacterControl(IWindowsFormsEditorService ^editorService, ICharacterSymbol ^symbol)
		{
			_editorService = editorService;
			_symbol = symbol;
			Configure();
		}

		void CharacterControl::Configure()
		{
			Font = gcnew Font("TopoGraphicxGISSymbols", 18.0F, GraphicsUnit::Pixel);
			_typeSet = 0;
			_cellSize = gcnew Size(22, 22);
			_numColumns = 16;
			_dynamicColumns = true;
			_selectionBackColor = Color::CornflowerBlue;
			_selectionForeColor = Color::White;
			DocumentRectangle = gcnew Rectangle(0, 0, safe_cast<int>(_cellSize->Width) * 16, safe_cast<int>(_cellSize->Height) * 16);
			ResetScroll();
		}

		Size ^CharacterControl::CellSize::get()
		{
			return _cellSize;
		}

		void CharacterControl::CellSize::set(Size ^value)
		{
			_cellSize = value;
			// base.DocumentRectangle = new Rectangle(0, 0, (int)_cellSize.Width * 16, (int)_cellSize.Height * 16);
			Invalidate();
		}

		Rectangle ^CharacterControl::DocumentRectangle::get()
		{
			return VerticalScrollControl::DocumentRectangle;
		}

		void CharacterControl::DocumentRectangle::set(Rectangle ^value)
		{
			VerticalScrollControl::DocumentRectangle = value;
		}

		bool CharacterControl::DynamicColumns::get()
		{
			return _dynamicColumns;
		}

		void CharacterControl::DynamicColumns::set(bool value)
		{
			_dynamicColumns = value;
		}

		bool CharacterControl::IsSelected::get()
		{
			return _isSelected;
		}

		void CharacterControl::IsSelected::set(bool value)
		{
			_isSelected = value;
		}

		int CharacterControl::NumColumns::get()
		{
			return _numColumns;
		}

		void CharacterControl::NumColumns::set(int value)
		{
			_numColumns = value;
			Invalidate();
		}

		int CharacterControl::NumRows::get()
		{
			if (_numColumns == 0)
			{
				return 256;
			}
			return safe_cast<int>(Math::Ceiling(safe_cast<double>(256) / safe_cast<double>(_numColumns)));
		}

		Color ^CharacterControl::SelectionBackColor::get()
		{
			return _selectionBackColor;
		}

		void CharacterControl::SelectionBackColor::set(Color ^value)
		{
			_selectionBackColor = value;
		}

		Color ^CharacterControl::SelectionForeColor::get()
		{
			return _selectionForeColor;
		}

		void CharacterControl::SelectionForeColor::set(Color ^value)
		{
			_selectionForeColor = value;
		}

		Byte CharacterControl::TypeSet::get()
		{
			return _typeSet;
		}

		void CharacterControl::TypeSet::set(Byte value)
		{
			_typeSet = value;
		}

		Byte CharacterControl::SelectedChar::get()
		{
			return _selectedChar;
		}

		void CharacterControl::SelectedChar::set(Byte value)
		{
			_selectedChar = value;
		}

		String ^CharacterControl::SelectedString::get()
		{
			return (safe_cast<Char>(_selectedChar + _typeSet * 256)).ToString();
		}

		void CharacterControl::OnMouseUp(System::Windows::Forms::MouseEventArgs ^e)
		{
			if (_isPopup)
			{
				Rectangle ^pRect = GetPopupRectangle();
				Rectangle ^cRect = DocumentToClient(pRect);
				if (cRect->Contains(e->Location))
				{
					_isPopup = false; // make the popup vanish, but don't change the selection.
					cRect->Inflate(CellSize);
					Invalidate(cRect);
					OnPopupClicked();
					return;
				}
			}

			if (e->X < 0)
			{
				return;
			}
			if (e->Y < 0)
			{
				return;
			}
			int col = safe_cast<int>((e->X + ControlRectangle->X) / _cellSize->Width);
			int row = safe_cast<int>((e->Y + ControlRectangle->Y) / _cellSize->Height);
			if ((_numColumns * row + col) < 256)
			{
				_isSelected = true;
				_selectedChar = safe_cast<Byte>(_numColumns * row + col);
				_isPopup = true;
			}
			Invalidate();
			VerticalScrollControl::OnMouseUp(e);
		}

		void CharacterControl::OnPopupClicked()
		{
			if (_editorService != nullptr)
			{
				_symbol->Code = SelectedChar;
				_editorService->CloseDropDown();
			}
			PopupClicked(this, gcnew EventArgs());

		}

		void CharacterControl::OnInitialize(System::Windows::Forms::PaintEventArgs ^e)
		{
			DocumentRectangle = gcnew Rectangle(0, 0, safe_cast<int>(_numColumns * _cellSize->Width) + 1,safe_cast<int>(NumRows * _cellSize->Height) + 1);
			List<Char> ^validChars = gcnew List<Char>();
			if (_dynamicColumns)
			{
				int newColumns = (Width - 20) / safe_cast<int>(_cellSize->Width);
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
			Font ^smallFont = gcnew Font(Font::FontFamily, CellSize->Width * .8F, GraphicsUnit::Pixel);
			for (int i = 0; i < 256; i++)
			{
				int row = i / _numColumns;
				int col = i % _numColumns;
				String ^text = (safe_cast<Char>(_typeSet * 256 + i)).ToString();
				e->Graphics.DrawString(text, smallFont, Brushes::Black, gcnew System::Drawing::PointF(safe_cast<float>(col * _cellSize->Width), safe_cast<float>(row * _cellSize->Height)));
			}
			for (int col = 0; col <= _numColumns; col++)
			{
				e->Graphics.DrawLine(Pens::Black, gcnew PointF(col * _cellSize->Width, 0), gcnew PointF(col * _cellSize->Width, NumRows * _cellSize->Height));
			}
			for (int row = 0; row <= NumRows; row++)
			{
				e->Graphics.DrawLine(Pens::Black, gcnew PointF(0, row * _cellSize->Height), gcnew PointF(NumColumns * _cellSize->Width, row * _cellSize->Height));
			}

			Brush ^backBrush = gcnew SolidBrush(_selectionBackColor);
			Brush ^foreBrush = gcnew SolidBrush(_selectionForeColor);
			if (_isSelected)
			{
				Rectangle ^sRect = GetSelectedRectangle();
				e->Graphics.FillRectangle(backBrush, sRect);
				e->Graphics.DrawString(SelectedString, smallFont, foreBrush, gcnew PointF(safe_cast<float>(sRect->X), safe_cast<float>(sRect->Y)));
			}

			if (_isPopup)
			{
				Rectangle ^pRect = GetPopupRectangle();
				e->Graphics.FillRectangle(Brushes::Gray, gcnew Rectangle(pRect->X + 2, pRect->Y + 2, pRect->Width, pRect->Height));
				e->Graphics.FillRectangle(backBrush, pRect);
				e->Graphics.DrawRectangle(Pens::Black, pRect);
				Font ^bigFont = gcnew Font(Font::FontFamily, CellSize->Width * 2.7F, GraphicsUnit::Pixel);
				e->Graphics.DrawString(SelectedString, bigFont, foreBrush, gcnew PointF(safe_cast<float>(pRect->X), safe_cast<float>(pRect->Y)));
			}
			delete backBrush;
			delete foreBrush;
		}

		void CharacterControl::OnResize(EventArgs ^e)
		{
			_isPopup = false;
			VerticalScrollControl::OnResize(e);
			Invalidate();
		}

		Rectangle ^CharacterControl::GetPopupRectangle()
		{
			int pr = _selectedChar / _numColumns;
			int pc = _selectedChar % _numColumns;
			if (pc == 0)
			{
				pc = 1;
			}
			if (pc == _numColumns - 1)
			{
				pc = _numColumns - 2;
			}
			if (pr == 0)
			{
				pr = 1;
			}
			if (pr == NumRows - 1)
			{
				pr = NumRows - 2;
			}
			return gcnew Rectangle((pc - 1) * safe_cast<int>(CellSize->Width), (pr - 1) * safe_cast<int>(CellSize->Height), safe_cast<int>(CellSize->Width) * 3, safe_cast<int>(CellSize->Height) * 3);
		}

		Rectangle ^CharacterControl::GetSelectedRectangle()
		{
			int row = _selectedChar / _numColumns;
			int col = _selectedChar % _numColumns;

			return gcnew Rectangle(safe_cast<int>(col * _cellSize->Width + 1), safe_cast<int>(row * _cellSize->Height + 1), safe_cast<int>(_cellSize->Width - 1), safe_cast<int>(CellSize->Height - 1));
		}
	}
}
