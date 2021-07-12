#include "SymbolSizeChooser.h"
#include "SizeBox.h"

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
using namespace System::Windows::Forms;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		SymbolSizeChooser::SymbolSizeChooser()
		{

			Configure();

		}

		SymbolSizeChooser::SymbolSizeChooser(ISymbol ^symbol)
		{
			Configure();

		}

		void SymbolSizeChooser::Configure()
		{

			_boxes = gcnew List<SizeBox^>();
			_numBoxes = 4;
			_minSize = gcnew Size2D(4, 4);
			_maxSize = gcnew Size2D(30, 30);
			_selectedSize = _minSize->Copy();
			_boxSize = gcnew Size(36, 36);
			_boxBackColor = SystemColors::Control;
			_boxSelectionColor = SystemColors::Highlight;
			_symbol = gcnew SimpleSymbol();
			_orientation = Orientation->Horizontal;
			_roundingRadius = 6;
			RefreshBoxes();
		}

		void SymbolSizeChooser::RefreshBoxes()
		{
			_boxes = gcnew List<SizeBox^>();
			for (int i = 0; i < NumBoxes; i++)
			{
				CreateBox(i);
			}
			Invalidate();
		}

		void SymbolSizeChooser::CreateBox(int i)
		{
			SizeBox ^sb = gcnew SizeBox();
			int x = 1;
			int y = 1;
			if (_orientation == Orientation->Horizontal)
			{
				x = (_boxSize->Width + 2) * i + 1;
			}
			else
			{
				y = (_boxSize->Height + 2) * i + 1;
			}
			sb->Bounds = gcnew Rectangle(x, y, _boxSize->Width, _boxSize->Height);
			sb->BackColor = _boxBackColor;
			sb->SelectionColor = _boxSelectionColor;
			sb->RoundingRadius = _roundingRadius;

			if (i == 0)
			{
				if (_minSize != nullptr)
				{
					sb->Size = _minSize->Copy();
				}
				else
				{
					sb->Size = gcnew Size2D(4, 4);
				}
			}
			else if (i == _numBoxes - 1)
			{
				if (_maxSize != nullptr)
				{
					sb->Size = _maxSize->Copy();
				}
				else
				{
					sb->Size = gcnew Size2D(32,32);
				}
			}
			else
			{
				if (_minSize != nullptr && _maxSize != nullptr)
				{
					// because of the elses, we know that the number must be greater than 2, and that the current item is not the min or max
					// Use squaring so that bigger sizes have larger differences between them.
					double cw = (_maxSize->Width - _minSize->Width) / (_numBoxes);
					double ch = (_maxSize->Height - _minSize->Height) / (_numBoxes);
					sb->Size = gcnew Size2D(_minSize->Width + cw * i, _minSize->Height + ch * i);
				}
				else
				{
					sb->Size = gcnew Size2D(16, 16);
				}
			}

			_boxes->Add(sb);
		}

		Color ^SymbolSizeChooser::BoxBackColor::get()
		{
			return _boxBackColor;
		}

		void SymbolSizeChooser::BoxBackColor::set(Color ^value)
		{
			_boxBackColor = value;
			if (!_isInitializing)
			{
				RefreshBoxes();
			}
		}

		Color ^SymbolSizeChooser::BoxSelectionColor::get()
		{
			return _boxSelectionColor;
		}

		void SymbolSizeChooser::BoxSelectionColor::set(Color ^value)
		{
			_boxSelectionColor = value;
			if (!_isInitializing)
			{
				RefreshBoxes();
			}
		}

		Size ^SymbolSizeChooser::BoxSize::get()
		{
			return _boxSize;
		}

		void SymbolSizeChooser::BoxSize::set(Size ^value)
		{
			_boxSize = value;
			if (!_isInitializing)
			{
				RefreshBoxes();
			}
		}

		Size2D ^SymbolSizeChooser::MaximumSymbolSize::get()
		{
			return _maxSize;
		}

		void SymbolSizeChooser::MaximumSymbolSize::set(Size2D ^value)
		{
			_maxSize = value;
			if (!_isInitializing)
			{
				RefreshBoxes();
			}
		}

		Size2D ^SymbolSizeChooser::MinimumSymbolSize::get()
		{
			return _minSize;
		}

		void SymbolSizeChooser::MinimumSymbolSize::set(Size2D ^value)
		{
			_minSize = value;
			if (!_isInitializing)
			{
				RefreshBoxes();
			}
		}

		Orientation ^SymbolSizeChooser::Orientation::get()
		{
			return _orientation;
		}

		void SymbolSizeChooser::Orientation::set(Orientation ^value)
		{
			_orientation = value;
			if (!_isInitializing)
			{
				RefreshBoxes();
			}
		}

		int SymbolSizeChooser::NumBoxes::get()
		{
			return _numBoxes;
		}

		void SymbolSizeChooser::NumBoxes::set(int value)
		{
			_numBoxes = value;
			if (!_isInitializing)
			{
				RefreshBoxes();
			}
		}

		ISymbol ^SymbolSizeChooser::Symbol::get()
		{
			return _symbol;
		}

		void SymbolSizeChooser::Symbol::set(ISymbol ^value)
		{
			_symbol = value;
			for each (SizeBox ^sb in _boxes)
			{
				if (_symbol->Size == sb->Size)
				{
					sb->IsSelected = true;
				}
				else
				{
					sb->IsSelected = false;
				}
			}
			if (!_isInitializing)
			{
				Invalidate();
			}
		}

		int SymbolSizeChooser::RoundingRadius::get()
		{
			return _roundingRadius;
		}

		void SymbolSizeChooser::RoundingRadius::set(int value)
		{
			_roundingRadius = value;
			if (!_isInitializing)
			{
				RefreshBoxes();
			}
		}

		Size2D ^SymbolSizeChooser::SelectedSize::get()
		{
			return _selectedSize;
		}

		void SymbolSizeChooser::SelectedSize::set(Size2D ^value)
		{
			_selectedSize = value;
			if (!_isInitializing)
			{
				Invalidate();
			}
		}

		void SymbolSizeChooser::OnSelectedSizeChanged()
		{
			SelectedSizeChanged(this, gcnew EventArgs());
		}

		void SymbolSizeChooser::OnMouseDown(MouseEventArgs ^e)
		{
			Control::OnMouseDown(e);
		}

		void SymbolSizeChooser::OnMouseUp(MouseEventArgs ^e)
		{
			bool changed = false;
			for each (SizeBox ^sb in _boxes)
			{
				if (sb->Bounds->Contains(e->Location))
				{
					if (sb->IsSelected == false)
					{
						sb->IsSelected = true;
						_selectedSize = sb->Size->Copy();
						_symbol->Size->Height = sb->Size->Height;
						_symbol->Size->Width = sb->Size->Width;
						changed = true;
					}
				}
				else
				{
					if (sb->IsSelected)
					{
						sb->IsSelected = false;
					}
				}
			}
			Invalidate();
			if (changed)
			{
				OnSelectedSizeChanged();
			}
			Control::OnMouseUp(e);
		}

		void SymbolSizeChooser::OnDraw(Graphics ^g, Rectangle ^clip)
		{
			for each (SizeBox ^sb in _boxes)
			{
				sb->Draw(g, clip, _symbol);
			}
		}

		void SymbolSizeChooser::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void SymbolSizeChooser::OnPaint(PaintEventArgs ^e)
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

		void SymbolSizeChooser::UpdateControl()
		{
			_selectedSize = _symbol->Size;
		}

		void SymbolSizeChooser::BeginInit()
		{
			_isInitializing = true;
		}

		void SymbolSizeChooser::EndInit()
		{
			_isInitializing = false;
			RefreshBoxes();
		}
	}
}
