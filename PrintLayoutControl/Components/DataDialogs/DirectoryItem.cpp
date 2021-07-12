#include "DirectoryItem.h"
#include "DialogImages.Designer.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::IO;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		DirectoryItem::DirectoryItem()
		{
			Configure(nullptr);

		}

		DirectoryItem::DirectoryItem(String ^path)
		{
			Configure(path);
		}

		void DirectoryItem::Configure(String ^path)
		{
			Width = 500;
			Height = 20;
			BackColor = Color::White;
			_fontColor = Color::Black;
			_highlightTimer = gcnew Timer();
			_highlightTimer->Interval = 10;
			//_highlightTimer.Tick += new EventHandler(_highlightTimer_Tick);
			if (path == nullptr)
			{
				return;
			}
			_path = path;
			array<String^> ^directoryParts = path->Split(System::IO::Path::DirectorySeparatorChar);
			_text = directoryParts[directoryParts->GetUpperBound(0)];
		}

		Color ^DirectoryItem::BackColor::get()
		{
			return _backColor;
		}

		void DirectoryItem::BackColor::set(Color ^value)
		{
			_backColor = value;
		}

		Rectangle ^DirectoryItem::Bounds::get()
		{
			return _box;
		}

		void DirectoryItem::Bounds::set(Rectangle ^value)
		{
			_box = value;
		}

		Rectangle ^DirectoryItem::ClientRectangle::get()
		{
			return gcnew Rectangle(0, 0, Width, Height);
		}

		Image ^DirectoryItem::CustomImage::get()
		{
			return _customImage;
		}

		void DirectoryItem::CustomImage::set(Image ^value)
		{
			_customImage = value;
		}

		Font ^DirectoryItem::Font::get()
		{
			return _font;
		}

		void DirectoryItem::Font::set(Font ^value)
		{
			_font = value;
		}

		Color ^DirectoryItem::FontColor::get()
		{
			return _fontColor;
		}

		void DirectoryItem::FontColor::set(Color ^value)
		{
			_fontColor = value;
		}

		Image ^DirectoryItem::Image::get()
		{
			switch (_itemType)
			{
				case ItemTypes::Custom:
					return _customImage;
				case ItemTypes::Folder:
					return DataDialogs::DialogImages::FolderOpen;
				case ItemTypes::Image:
					return DataDialogs::DialogImages::FileImage;
				case ItemTypes::Line:
					return DataDialogs::DialogImages::FileLine;
				case ItemTypes::Point:
					return DataDialogs::DialogImages::FilePoint;
				case ItemTypes::Polygon:
					return DataDialogs::DialogImages::FilePolygon;
				case ItemTypes::Raster:
					return DataDialogs::DialogImages::FileGrid;
			}
			return _customImage;
		}

		bool DirectoryItem::IsHighlighted::get()
		{
			return _isHighlighted;
		}

		void DirectoryItem::IsHighlighted::set(bool value)
		{
			if (_isHighlighted != value)
			{
				_isHighlighted = value;
				if (_isHighlighted == true)
				{
					_highlightTimer->Start();
				}
			}
		}

		bool DirectoryItem::IsOutlined::get()
		{
			return _isOutlined;
		}

		void DirectoryItem::IsOutlined::set(bool value)
		{
			_isOutlined = value;
		}

		bool DirectoryItem::IsSelected::get()
		{
			return _isSelected;
		}

		void DirectoryItem::IsSelected::set(bool value)
		{
			if (_isSelected != value)
			{
				_isSelected = value;
			}
		}

		ItemTypes DirectoryItem::ItemType::get()
		{
			return _itemType;
		}

		void DirectoryItem::ItemType::set(ItemTypes value)
		{
			_itemType = value;
			if (_itemType != ItemTypes::Custom)
			{
				_showImage = true;
			}
		}

		String ^DirectoryItem::Path::get()
		{
			return _path;
		}

		void DirectoryItem::Path::set(String ^value)
		{
			_path = value;
		}

		bool DirectoryItem::ShowImage::get()
		{
			return _showImage;
		}

		void DirectoryItem::ShowImage::set(bool value)
		{
			_showImage = value;
		}

		String ^DirectoryItem::Text::get()
		{
			return _text;
		}

		void DirectoryItem::Text::set(String ^value)
		{
			_text = value;
		}

		int DirectoryItem::Top::get()
		{
			return _box->Y;
		}

		void DirectoryItem::Top::set(int value)
		{
			_box->Y = value;
		}

		int DirectoryItem::Width::get()
		{
			return _box->Width;
		}

		void DirectoryItem::Width::set(int value)
		{
			_box->Width = value;
		}

		int DirectoryItem::Height::get()
		{
			return _box->Height;
		}

		void DirectoryItem::Height::set(int value)
		{
			_box->Height = value;
		}

		void DirectoryItem::Draw(PaintEventArgs ^e)
		{
			System::Drawing::Drawing2D::Matrix ^oldMatrix = e->Graphics.Transform;
			System::Drawing::Drawing2D::Matrix ^mat = gcnew System::Drawing::Drawing2D::Matrix();
			mat->Translate(this->Bounds->Left, this->Bounds->Top);
			e->Graphics->Transform = mat;
			OnDraw(e);
			e->Graphics->Transform = oldMatrix;
		}

		void DirectoryItem::OnDraw(PaintEventArgs ^e)
		{
			//System.Diagnostics.Debug.WriteLine("top: " + this.Top.ToString());
			int left = 1;
			Pen ^border = Pens::White;
			Pen ^innerBorder = Pens::White;
			Brush ^fill = Brushes::White;
			Pen ^dots = gcnew Pen(Color::Black);
			bool specialDrawing = false;
			dots->DashStyle = System::Drawing::Drawing2D::DashStyle::Dot;
			if (_isHighlighted == true && _isSelected == false)
			{
				border = gcnew Pen(Color::FromArgb(216, 240, 250));
				innerBorder = gcnew Pen(Color::FromArgb(248, 252, 254));
				fill = gcnew System::Drawing::Drawing2D::LinearGradientBrush(ClientRectangle, Color::FromArgb(245, 250, 253), Color::FromArgb(232, 245, 253), System::Drawing::Drawing2D::LinearGradientMode::Vertical);
				specialDrawing = true;
			}
			if (_isSelected == true && _isHighlighted == false)
			{
				border = gcnew Pen(Color::FromArgb(153, 222, 253));
				innerBorder = gcnew Pen(Color::FromArgb(231, 245, 253));
				fill = gcnew System::Drawing::Drawing2D::LinearGradientBrush(ClientRectangle, Color::FromArgb(241, 248, 253), Color::FromArgb(213, 239, 252), System::Drawing::Drawing2D::LinearGradientMode::Vertical);
				specialDrawing = true;
			}
			if (_isSelected == true && _isHighlighted == true)
			{
				border = gcnew Pen(Color::FromArgb(182, 230, 251));
				innerBorder = gcnew Pen(Color::FromArgb(242, 249, 253));
				fill = gcnew System::Drawing::Drawing2D::LinearGradientBrush(ClientRectangle, Color::FromArgb(232, 246, 253), Color::FromArgb(196, 232, 250), System::Drawing::Drawing2D::LinearGradientMode::Vertical);
				specialDrawing = true;
			}

			e->Graphics.FillRectangle(fill, gcnew Rectangle(1, 1, Width - 2, Height - 2));
			DrawRoundedRectangle(e->Graphics, innerBorder, gcnew Rectangle(2, 2, Width - 4, Height - 4));
			DrawRoundedRectangle(e->Graphics, border, gcnew Rectangle(1, 1, Width - 2, Height - 2));

			if (_isOutlined)
			{
				e->Graphics.DrawRectangle(dots, gcnew Rectangle(2, 2, Width - 4, Height - 4));
			}

			if (_showImage == true)
			{
				if (Height > 20)
				{
					e->Graphics.DrawImage(Image, gcnew Rectangle(1, 1, Height - 2, Height - 2));
				}
				else
				{
					e->Graphics.DrawImage(Image, gcnew Rectangle(1, 1, Image->Width, Image->Height));
				}
				left = Height + 2;
			}
			Brush ^b = gcnew SolidBrush(_fontColor);
			e->Graphics.DrawString(Text, Font, b, gcnew PointF(left, 1.0f));
			delete b;

			if (specialDrawing == true)
			{
				if (border != nullptr)
				{
					delete border;
				}
				if (innerBorder != nullptr)
				{
					delete innerBorder;
				}
				if (fill != nullptr)
				{
					delete fill;
				}
				if (dots != nullptr)
				{
					delete dots;
				}
			}

			//base.OnPaint(e);
		}

		void DirectoryItem::DrawRoundedRectangle(Graphics ^g, Pen ^pen, Rectangle ^rect)
		{
			int l = rect->Left;
			int r = rect->Right;
			int t = rect->Top;
			int b = rect->Bottom;
			g->DrawLine(pen, l + 1, t, r - 1, t);
			g->DrawLine(pen, l + 1, b, r - 1, b);
			g->DrawLine(pen, l, t + 1, l, b - 1);
			g->DrawLine(pen, r, t + 1, r, b - 1);

			g->DrawLine(pen, l, t + 2, l + 2, t);
			g->DrawLine(pen, r - 2, t, r, t + 2);
			g->DrawLine(pen, l, b - 2, l + 2, b);
			g->DrawLine(pen, r, b - 2, r - 2, b);

		}
	}
}
