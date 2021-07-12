#include "Symbol.h"
#include "../../../Size2D.h"
#include "../../../Position2D.h"
#include "CharacterSymbol.h"
#include "PictureSymbol.h"
#include "SimpleSymbol.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Symbol::Symbol()
		{
			_size = gcnew Size2D(4,4);
			_offset = gcnew Position2D(0,0);
		}

		Symbol::Symbol(SymbolTypes type)
		{
			SetInnerSymbol(type);
		}

		Color ^Symbol::GetColor()
		{
			return Color::Gray;
		}

		void Symbol::SetColor(Color ^color)
		{

		}

		void Symbol::CopyPlacement(ISymbol ^symbol)
		{
			if (_innerSymbol != nullptr)
			{
				_innerSymbol->CopyPlacement(symbol);
				return;
			}
			_size = symbol->Size->Copy();
			_offset = symbol->Offset->Copy();
			_angle = symbol->Angle;
		}

		void Symbol::Draw(Graphics ^g, double scaleWidth)
		{
			if (_innerSymbol != nullptr)
			{
				_innerSymbol->Draw(g, scaleWidth);
				return;
			}
			Matrix ^old = g->Transform;
			Matrix ^adjust = g->Transform;
			float dx = safe_cast<float>(scaleWidth * _offset->X);
			float dy = safe_cast<float>(scaleWidth * _offset->Y);
			adjust->Translate(dx, -dy);
			adjust->Rotate(safe_cast<float>(_angle));
			g->Transform = adjust;

			OnDraw(g, scaleWidth);

			g->Transform = old;
		}

		Size2D ^Symbol::GetBoundingSize()
		{
			if (_innerSymbol != nullptr)
			{
				return _innerSymbol->GetBoundingSize();
			}

			// x and y represent the magnitude of the separation from the center
			double x = 0;
			double y = 0;


			double dx = _size->Width / 2;
			double dy = _size->Height / 2;
			array<Position2D^> ^corners = gcnew array<Position2D^>(4);
			corners[TOP_LEFT] = gcnew Position2D(-dx, dy);
			corners[TOP_RIGHT] = gcnew Position2D(dx, dy);
			corners[BOTTOM_LEFT] = gcnew Position2D(-dx, -dy);
			corners[BOTTOM_RIGHT] = gcnew Position2D(dx, -dy);

			double radians = _angle * Math::PI / 180;

			for (int i = 0; i < 4; i++)
			{
				Position2D ^corner = corners[i];
				Position2D ^rotated = gcnew Position2D();
				rotated->X = corner->X * Math::Cos(radians) - corner->Y * Math::Sin(radians);
				rotated->Y = corner->X * Math::Sin(radians) + corner->Y * Math::Cos(radians);

				Position2D ^shifted = gcnew Position2D();
				shifted->X = rotated->X + _offset->X;
				shifted->Y = rotated->Y + _offset->Y;

				if (Math::Abs(shifted->X) > x)
				{
					x = Math::Abs(shifted->X);
				}
				if (Math::Abs(shifted->Y) > y)
				{
					y = Math::Abs(shifted->Y);
				}

			}

			// Since x and y represent a "distance" from (0,0), the size has to be twice that.
			return gcnew Size2D(2 * x, 2 * y);


		}

		void Symbol::Scale(double value)
		{
			if (_innerSymbol != nullptr)
			{
				_innerSymbol->Scale(value);
				return;
			}

			OnScale(value);
		}

		void Symbol::Select()
		{
			if (_innerSymbol != nullptr)
			{
				_innerSymbol->Select();
			}
			// We don't really have access to any symbology tools here
		}

		double Symbol::Angle::get()
		{
			if (_innerSymbol != nullptr)
			{
				return _innerSymbol->Angle;
			}
			return _angle;
		}

		void Symbol::Angle::set(double value)
		{
			if (_innerSymbol != nullptr)
			{
				_innerSymbol->Angle = value;
				return;
			}
			_angle = value;
		}

		Position2D ^Symbol::Offset::get()
		{
			if (_innerSymbol != nullptr)
			{
				return _innerSymbol->Offset;
			}
			return _offset;
		}

		void Symbol::Offset::set(Position2D ^value)
		{
			if (_innerSymbol != nullptr)
			{
				_innerSymbol->Offset = value;
			}
			_offset = value;
		}

		Size2D ^Symbol::Size::get()
		{
			if (_innerSymbol != nullptr)
			{
				return _innerSymbol->Size;
			}
			return _size;
		}

		void Symbol::Size::set(Size2D ^value)
		{
			if (_innerSymbol != nullptr)
			{
				_innerSymbol->Size = value;
			}
			_size = value;

		}

		SymbolTypes Symbol::SymbolType::get()
		{
			if (_innerSymbol != nullptr)
			{
				return _innerSymbol->SymbolType;
			}
			return _symbolType;
		}

		void Symbol::SymbolType::set(SymbolTypes value)
		{
			// If we are acting as a base class, _innerSymbol is null, so handle that case differently.
			if (_innerSymbol == nullptr)
			{
				_symbolType = value;
				return;
			}
			SetInnerSymbol(value);
		}

		void Symbol::OnDraw(Graphics ^g, double scaleSize)
		{
			float dx = safe_cast<float>(scaleSize * _size->Width / 2);
			float dy = safe_cast<float>(scaleSize * _size->Height / 2);
			g->FillRectangle(Brushes::LightBlue, gcnew RectangleF(-dx, -dy, dx * 2, dy * 2));
		}

		void Symbol::OnRandomize(Random ^generator)
		{
			// randomize the randomizeables like size and offset.
			Descriptor::OnRandomize(generator);

			// finish up by handling the angle, which is doesn't implement IRandomizable
			_angle = safe_cast<float>(generator->NextDouble() * 360 - 180);


		}

		void Symbol::OnScale(double value)
		{

			_size->Width = _size->Width * value;
			_size->Height = _size->Height * value;
			_offset->X = _offset->X * value;
			_offset->Y = _offset->Y * value;
		}

		void Symbol::SetInnerSymbol(SymbolTypes type)
		{
			ISymbol ^newSymbol = nullptr;
			// If this class is acting as a wrapper class, then it should update the internal IStroke.
			switch (type)
			{
				case SymbolTypes::Character:
					newSymbol = gcnew CharacterSymbol();
					break;
				case SymbolTypes::Picture:
					newSymbol = gcnew PictureSymbol();
					break;
				case SymbolTypes::Simple:
					newSymbol = gcnew SimpleSymbol();
					break;
			}
			if (newSymbol != nullptr)
			{
				if (_innerSymbol != nullptr)
				{
					newSymbol->CopyPlacement(_innerSymbol);
				}
			}
			_innerSymbol = newSymbol;

		}
	}
}
