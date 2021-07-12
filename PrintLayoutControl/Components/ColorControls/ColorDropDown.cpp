#include "ColorDropDown.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Text;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ColorDropDown::ColorDropDown()
		{

			// Fill the color array with known colors
			_colors = Enum::GetValues(KnownColor::typeid);
			_boxPen = Pens::Black;

			DrawMode = DrawMode->OwnerDrawFixed;
			DropDownStyle = ComboBoxStyle::DropDownList;

			if (DesignMode == false)
			{
				for each (KnownColor ^kc in _colors)
				{
					this->Items->Add(kc);
				}
			}

		}

		void ColorDropDown::DisposeObject(bool disposing)
		{
			_colors = nullptr;
			if (_backBrush != nullptr)
			{
				delete _backBrush;
			}
			if (_foreBrush != nullptr)
			{
				delete _foreBrush;
			}
			// Do not dispose these because they are system members
			// if(_boxPen != null) _boxPen.Dispose();
			// if(_fillBrush != null) _fillBrush.Dispose();
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);

		}

		DrawMode ^ColorDropDown::DrawMode::get()
		{
			return System::Windows::Forms::ComboBox::DrawMode;
		}

		void ColorDropDown::DrawMode::set(DrawMode ^value)
		{
			System::Windows::Forms::ComboBox::DrawMode = value;
		}

		Color ^ColorDropDown::Value::get()
		{
			Color ^col = Color::Empty;

			if (dynamic_cast<System::Drawing::KnownColor^>(this->SelectedItem) != nullptr)
			{

				// the color to draw
				col = Color::FromKnownColor(safe_cast<System::Drawing::KnownColor^>(this->SelectedItem));
			}
			if (dynamic_cast<System::Drawing::Color^>(this->SelectedItem) != nullptr)
			{
				col = safe_cast<Color^>(this->SelectedItem);
			}
			return col;
		}

		void ColorDropDown::Value::set(Color ^value)
		{
			Color ^col;

			for each (Object ^item in Items)
			{
				if (dynamic_cast<KnownColor^>(item) != nullptr)
				{
					col = Color::FromKnownColor((safe_cast<KnownColor^>(item)));
					if (col == value)
					{
						SelectedItem = item;
						return;
					}
				}
				if (dynamic_cast<Color^>(item) != nullptr)
				{
					col = safe_cast<Color^>(item);
					if (col == value)
					{
						SelectedItem = item;
						return;
					}
				}
			}
			Items->Add(value);
			SelectedIndex = Items->Count - 1;
		}

		ComboBoxStyle ^ColorDropDown::DropDownStyle::get()
		{
			return System::Windows::Forms::ComboBox::DropDownStyle;
		}

		void ColorDropDown::DropDownStyle::set(ComboBoxStyle ^value)
		{
			System::Windows::Forms::ComboBox::DropDownStyle = value;
		}

		void ColorDropDown::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void ColorDropDown::OnDrawItem(DrawItemEventArgs ^e)
		{
			if (IsDisposed)
			{
				return;
			}
			if (Visible == false)
			{
				return;
			}
			if (e->Index == -1)
			{
				return; // no items to draw
			}
			Color ^col = Color::Empty;
			String ^name = "Empty";
			if (dynamic_cast<System::Drawing::KnownColor^>(this->Items[e->Index]) != nullptr)
			{

				// the color to draw
				col = Color::FromKnownColor(safe_cast<System::Drawing::KnownColor^>(this->Items[e->Index]));
				name = col->Name;
			}
			if (dynamic_cast<System::Drawing::Color^>(this->Items[e->Index]) != nullptr)
			{
				col = safe_cast<Color^>(this->Items[e->Index]);
				name = "R: " + col->R.ToString() + " G: " + col->G.ToString() + " B: " + col->B.ToString();
			}
			// by erasing and drawing off-camera, we avoid flicker
			Bitmap ^bmp = gcnew Bitmap(e->Bounds->Width, e->Bounds->Height);
			Graphics ^backBuffer = Graphics::FromImage(bmp);

			// erase by drawing the background
			if (_backBrush == nullptr)
			{
				_backBrush = gcnew SolidBrush(e->BackColor);
			}
			if (_foreBrush == nullptr)
			{
				_foreBrush = gcnew SolidBrush(e->ForeColor);
			}
			if ((safe_cast<SolidBrush^>(_backBrush))->Color != e->BackColor)
			{
				_backBrush = gcnew SolidBrush(e->BackColor);
			}
			if ((safe_cast<SolidBrush^>(_foreBrush))->Color != e->ForeColor)
			{
				_foreBrush = gcnew SolidBrush(e->ForeColor);
			}

			backBuffer->FillRectangle(_backBrush, gcnew Rectangle(0,0,e->Bounds->Width, e->Bounds->Height));

			// draw the color box
			Rectangle ^colorBox = gcnew Rectangle(1, 1, 25, e->Bounds->Height - 2);
			Brush ^colBrush = gcnew SolidBrush(col);
			backBuffer->FillRectangle(colBrush, colorBox);
			delete colBrush;
			backBuffer->DrawRectangle(_boxPen, colorBox);

			// label the color
			backBuffer->DrawString(name, this->Font, _foreBrush, 32.0F, 1);

			// now that we have drawn the item, add it to the front
			e->Graphics.DrawImage(bmp, e->Bounds.X, e->Bounds.Y);



		}

		void ColorDropDown::InitializeComponent()
		{
			this->SuspendLayout();
			// 
			// ColorDropDown
			// 
			this->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->ResumeLayout(false);

		}
	}
}
