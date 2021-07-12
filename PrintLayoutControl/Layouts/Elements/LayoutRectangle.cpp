
#include "LayoutRectangle.h"
#include "../LayoutEnums.h"

using namespace System;
using namespace System::Drawing;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{

			Color LayoutRectangle::BackColor::get()
			{
				return _backColor;
			}

			void LayoutRectangle::BackColor::set(System::Drawing::Color value)
			{
				_backColor = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			Color LayoutRectangle::Color::get()
			{
				return _color;
			}

			void LayoutRectangle::Color::set(System::Drawing::Color value)
			{
				_color = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			float LayoutRectangle::OutlineWidth::get()
			{
				return _outlineWidth;
			}

			void LayoutRectangle::OutlineWidth::set(float value)
			{
				_outlineWidth = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			LayoutRectangle::LayoutRectangle()
			{
				Name = "Rectangle";
				_color = System::Drawing::Color::Black;
				_backColor = System::Drawing::Color::Transparent;
				_outlineWidth = 2;
				ResizeStyle = Layout::ResizeStyle::HandledInternally;
			}

			void LayoutRectangle::Draw(Graphics ^g, bool printing)
			{
				RectangleF ^fillRect = gcnew RectangleF();
				Pen ^outlinePen = nullptr;
				RectangleF ^outline = fillRect;

				//Sets up the rectangles and pen if its needed
				if (_outlineWidth > 0)
				{
					outlinePen = gcnew Pen(_color, _outlineWidth);
					fillRect->Inflate(-outlinePen->Width, -outlinePen->Width);
					outline = Rectangle;
					outline->Inflate(-outlinePen->Width / 2, -outlinePen->Width / 2);
				}

				Brush ^fillBrush = gcnew SolidBrush(_backColor);
				g->FillRectangle(fillBrush, *fillRect);
				delete fillBrush;

				//Draws the outline if its needed
				if (_outlineWidth <= 0)
				{
					return;
				}
				if (outlinePen == nullptr)
				{
					return;
				}
				g->DrawRectangle(outlinePen, outline->X, outline->Y, outline->Width, outline->Height);
				delete outlinePen;
			}
		}
	}
}
