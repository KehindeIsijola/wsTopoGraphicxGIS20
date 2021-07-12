#include "stdafx.h"
#include "LayoutElement.h"
#include "GdiPlus.h"

			std::wstring LayoutElement::getName() const
			{
				return _name;
			}

			void LayoutElement::setName(const std::wstring &value)
			{
				_name = value;
				OnInvalidate();
			}

			CBitmap *LayoutElement::getThumbNail() const
			{
				return _thumbNail;
			}

			void LayoutElement::setThumbNail(CBitmap *value)
			{
				if (_thumbNail != nullptr)
				{
					delete _thumbNail;
				}
				_thumbNail = value;
				OnThumbnailChanged();
			}

			bool LayoutElement::getResizing() const
			{
				return _resizing;
			}

			void LayoutElement::setResizing(bool value)
			{
				_resizing = value;
			}

			ResizeStyle LayoutElement::getResizeStyle() const
			{
				return _resizeStyle;
			}

			void LayoutElement::setResizeStyle(MapWindow::Layout::ResizeStyle value)
			{
				_resizeStyle = value;
			}

			PointF *LayoutElement::getLocationF() const
			{
				return _location;
			}

			void LayoutElement::setLocationF(PointF *value)
			{
				_location = value;
				OnInvalidate();
			}

			Point *LayoutElement::getLocation() const
			{
				return new Point(static_cast<int>(_location->X), static_cast<int>(_location->Y));
			}

			void LayoutElement::setLocation(Point *value)
			{
				_location = new CPoint(value->X, value->Y);
				OnInvalidate();
			}

			SizeF *LayoutElement::getSize() const
			{
				return new SizeF(_size->Width,_size->Height);
			}

			void LayoutElement::setSize(CSize *value)
			{
				if (value->Width < 20)
				{
					value->Width = 20;
				}
				if (value->Height < 20)
				{
					value->Height = 20;
				}
				_size = value;
				OnSizeChanged();
				OnInvalidate();
				UpdateThumbnail();
			}

			RectangleF *LayoutElement::getRectangle() const
			{
				return new RectangleF(_location, _size);
			}

			void LayoutElement::setRectangle(RectangleF *value)
			{
				_location = value->Location;
				_size = value->Size;
				OnSizeChanged();
				OnInvalidate();
				UpdateThumbnail();
			}

			bool LayoutElement::IntersectsWith(CPoint *paperPoint)
			{
				Rectangle tempVar(paperPoint->X, paperPoint->Y, 0.0F, 0.0F);
				return IntersectsWith(&tempVar);
			}

			bool LayoutElement::IntersectsWith(RectangleF *paperRectangle)
			{
				RectangleF tempVar(getLocationF(), getSize());
				return (&tempVar)->IntersectsWith(paperRectangle);
			}

			void LayoutElement::RefreshElement()
			{
				OnSizeChanged();
				OnInvalidate();
				UpdateThumbnail();
			}

			std::wstring LayoutElement::ToString()
			{
				return _name;
			}

			void LayoutElement::OnInvalidate()
			{
				if (Invalidated != nullptr)
				{
					for (auto listener : Invalidated->listeners())
					{
						listener(this, nullptr);
					}
				}
			}

			void LayoutElement::OnSizeChanged()
			{
				if (SizeChanged != nullptr)
				{
					for (auto listener : SizeChanged->listeners())
					{
						listener(this, nullptr);
					}
				}
			}

			void LayoutElement::OnThumbnailChanged()
			{
				if (ThumbnailChanged != nullptr)
				{
					for (auto listener : ThumbnailChanged->listeners())
					{
						listener(this, nullptr);
					}
				}
			}

			void LayoutElement::UpdateThumbnail()
			{
				if (getResizing())
				{
					return;
				}
				CBitmap *tempThumbNail = new CBitmap(32, 32, System::Drawing::Imaging::PixelFormat::Format32bppArgb);
				Graphics *graph = Graphics::FromImage(tempThumbNail);
				graph->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
				graph->TextRenderingHint = System::Drawing->Text->TextRenderingHint.AntiAliasGridFit;
				if ((getSize()->Width / tempThumbNail->Width) > (getSize()->Height / tempThumbNail->Height))
				{
					graph->ScaleTransform(32.0F / getSize()->Width, 32.0F / getSize()->Width);
					graph->TranslateTransform(-getLocationF()->X, -getLocationF()->Y);
				}
				else
				{
					graph->ScaleTransform(32.0F / getSize()->Height, 32.0F / getSize()->Height);
					graph->TranslateTransform(-getLocationF()->X, -getLocationF()->Y);
				}
				graph->Clip = new Region(getRectangle());
				Draw(graph, false);
				delete graph;
				setThumbNail(tempThumbNail);
			}
		}
