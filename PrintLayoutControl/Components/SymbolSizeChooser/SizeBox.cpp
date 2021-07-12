using namespace System;

#include "SizeBox.h"

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		void SizeBox::Draw(Graphics ^g, Rectangle ^clipRectangle, ISymbol ^symbol)
		{
			Color ^topLeft;
			Color ^bottomRight;
			if (_isSelected)
			{
				topLeft = _selectionColor->Darker(.3F);
				bottomRight = _selectionColor->Lighter(.3F);
			}
			else
			{
				topLeft = _backColor->Lighter(.3F);
				bottomRight = _backColor->Darker(.3F);
			}
			LinearGradientBrush ^b = gcnew LinearGradientBrush(_bounds, topLeft, bottomRight, LinearGradientMode::ForwardDiagonal);
			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddRoundedRectangle(Bounds, _roundingRadius);
			g->FillPath(b, gp);
			delete gp;
			delete b;

			Matrix ^old = g->Transform;
			Matrix ^shift = g->Transform;
			shift->Translate(_bounds->Left + _bounds->Width / 2, _bounds->Top + _bounds->Height / 2);
			g->Transform = shift;

			if (symbol != nullptr)
			{
				OnDrawSymbol(g, symbol);
			}

			g->Transform = old;
		}

		void SizeBox::OnDrawSymbol(Graphics ^g, ISymbol ^symbol)
		{
			ISymbol ^symbolTemp = symbol->Copy();
			symbolTemp->Size = _size;
			symbolTemp->Draw(g, 1);
		}

		Color ^SizeBox::BackColor::get()
		{
			return _backColor;
		}

		void SizeBox::BackColor::set(Color ^value)
		{
			_backColor = value;
		}

		Rectangle ^SizeBox::Bounds::get()
		{
			return _bounds;
		}

		void SizeBox::Bounds::set(Rectangle ^value)
		{
			_bounds = value;
		}

		Size2D ^SizeBox::Size::get()
		{
			return _size;
		}

		void SizeBox::Size::set(Size2D ^value)
		{
			_size = value;
		}

		bool SizeBox::IsSelected::get()
		{
			return _isSelected;
		}

		void SizeBox::IsSelected::set(bool value)
		{
			_isSelected = value;
		}

		Color ^SizeBox::SelectionColor::get()
		{
			return _selectionColor;
		}

		void SizeBox::SelectionColor::set(Color ^value)
		{
			_selectionColor = value;
		}

		int SizeBox::RoundingRadius::get()
		{
			return _roundingRadius;
		}

		void SizeBox::RoundingRadius::set(int value)
		{
			_roundingRadius = value;
		}
	}
}
