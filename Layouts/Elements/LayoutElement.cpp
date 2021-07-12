#include "LayoutElement.h"

using namespace System;
using namespace System::Drawing;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{

			String ^LayoutElement::Name::get()
			{
				return _name;
			}

			void LayoutElement::Name::set(String ^value)
			{
				_name = value;
				OnInvalidate();
			}

			Bitmap ^LayoutElement::ThumbNail::get()
			{
				return _thumbNail;
			}

			void LayoutElement::ThumbNail::set(Bitmap ^value)
			{
				if (_thumbNail != nullptr)
				{
					delete _thumbNail;
				}
				_thumbNail = value;
				OnThumbnailChanged();
			}

			bool LayoutElement::Resizing::get()
			{
				return _resizing;
			}

			void LayoutElement::Resizing::set(bool value)
			{
				_resizing = value;
			}

			TopoGraphicxGIS::Layout::ResizeStyle LayoutElement::ResizeStyle::get()
			{
				return _resizeStyle;
			}

			void LayoutElement::ResizeStyle::set(TopoGraphicxGIS::Layout::ResizeStyle value)
			{
				_resizeStyle = value;
			}

			PointF ^LayoutElement::LocationF::get()
			{
				return _location;
			}

			void LayoutElement::LocationF::set(PointF ^value)
			{
				_location = value;
				OnInvalidate();
			}

			Point ^LayoutElement::Location::get()
			{
				return gcnew Point(Convert::ToInt32(_location.X), Convert::ToInt32(_location.Y));
			}

			void LayoutElement::Location::set(Point ^value)
			{
				_location = PointF(value->X, value->Y);
				OnInvalidate();
			}

			SizeF LayoutElement::Size::get()
			{
				return SizeF(_size.Width,_size.Height);
			}

			void LayoutElement::Size::set(SizeF value)
			{
				if (value.Width < 20)
				{
					value.Width = 20;
				}
				if (value.Height < 20)
				{
					value.Height = 20;
				}
				_size = value;
				OnSizeChanged();
				OnInvalidate();
				UpdateThumbnail();
			}

			RectangleF LayoutElement::Rectangle::get()
			{
				return RectangleF(_location, _size);
			}

			void LayoutElement::Rectangle::set(RectangleF value)
			{
				_location = value.Location;
				_size = value.Size;
				OnSizeChanged();
				OnInvalidate();
				UpdateThumbnail();
			}

			bool LayoutElement::IntersectsWith(PointF ^paperPoint)
			{
				return IntersectsWith(RectangleF(paperPoint->X, paperPoint->Y, 0.0F, 0.0F));
			}

			bool LayoutElement::IntersectsWith(RectangleF paperRectangle)
			{
				RectangleF rf = RectangleF(LocationF, Size);
				return (gcnew RectangleF(LocationF, Size))->IntersectsWith(paperRectangle);
			}

			void LayoutElement::RefreshElement()
			{
				OnSizeChanged();
				OnInvalidate();
				UpdateThumbnail();
			}

			String ^LayoutElement::ToString()
			{
				return _name;
			}

			void LayoutElement::OnInvalidate()
			{
				Invalidated(this, nullptr);
			}

			void LayoutElement::OnSizeChanged()
			{
				SizeChanged(this, nullptr);
			}

			void LayoutElement::OnThumbnailChanged()
			{
				ThumbnailChanged(this, nullptr);
			}

			void LayoutElement::UpdateThumbnail()
			{
				if (Resizing)
				{
					return;
				}
				Bitmap ^tempThumbNail = gcnew Bitmap(32, 32, System::Drawing::Imaging::PixelFormat::Format32bppArgb);
				Graphics ^graph = Graphics::FromImage(tempThumbNail);
				graph->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
				graph->TextRenderingHint = System::Drawing::Text::TextRenderingHint::AntiAliasGridFit;
				if ((Size.Width / tempThumbNail->Width) > (Size.Height / tempThumbNail->Height))
				{
					graph->ScaleTransform(32.0F / Size.Width, 32.0F / Size.Width);
					graph->TranslateTransform(-LocationF.X, -LocationF.Y);
				}
				else
				{
					graph->ScaleTransform(32.0F / Size.Height, 32.0F / Size.Height);
					graph->TranslateTransform(-LocationF.X, -LocationF.Y);
				}
				graph->Clip = gcnew Region(Rectangle);
				Draw(graph, false);
				delete graph;
				ThumbNail = tempThumbNail;
			}
		}
	}
}
