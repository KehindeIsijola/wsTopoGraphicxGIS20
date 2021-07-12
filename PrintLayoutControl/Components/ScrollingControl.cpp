#include "ScrollingControl.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ScrollingControl::ScrollingControl()
		{
			InitializeComponent();
			_backcolorBrush = gcnew SolidBrush(Control::BackColor);
			_controlBrush = gcnew SolidBrush(SystemColors::Control);
			if (Control::BackgroundImage != nullptr)
			{
				_backImageBrush = gcnew TextureBrush(Control::BackgroundImage);
			}
		}

		void ScrollingControl::InitializeComponent()
		{
			scrVertical = gcnew VScrollBar();
			scrHorizontal = gcnew HScrollBar();
			lblCorner = gcnew Label();
			SuspendLayout();
			// 
			// scrVertical
			// 
			scrVertical->Anchor = (AnchorStyles->Top | AnchorStyles::Bottom) | AnchorStyles::Right;
			scrVertical->Location = gcnew Point(170, 0);
			scrVertical->Name = "scrVertical";
			scrVertical->Size = gcnew Size(17, 411);
			scrVertical->TabIndex = 0;
			scrVertical->Scroll += scrVertical_Scroll;
			// 
			// scrHorizontal
			// 
			scrHorizontal->Anchor = (AnchorStyles::Bottom | AnchorStyles->Left) | AnchorStyles::Right;
			scrHorizontal->Location = gcnew Point(0, 411);
			scrHorizontal->Name = "scrHorizontal";
			scrHorizontal->Size = gcnew Size(169, 17);
			scrHorizontal->TabIndex = 1;
			scrHorizontal->Scroll += scrHorizontal_Scroll;
			//
			// lblCorner
			//
			lblCorner->Anchor = AnchorStyles::Bottom | AnchorStyles::Right;
			lblCorner->Location = gcnew Point(169, 411);
			lblCorner->AutoSize = false;
			lblCorner->Text = nullptr;
			lblCorner->Size = gcnew Size(18, 17);
			lblCorner->BackColor = SystemColors::Control;
			// 
			// ScrollingControl
			// 
			Controls->Add(scrHorizontal);
			Controls->Add(scrVertical);
			Controls->Add(lblCorner);
			Name = "ScrollingControl";
			Size = gcnew Size(187, 428);
			ResumeLayout(false);

		}

		void ScrollingControl::scrHorizontal_Scroll(Object ^sender, ScrollEventArgs ^e)
		{
			OnVerticalScroll(sender, e);

		}

		void ScrollingControl::scrVertical_Scroll(Object ^sender, ScrollEventArgs ^e)
		{
			OnHorizontalScroll(sender, e);

		}

		void ScrollingControl::OnVerticalScroll(Object ^sender, ScrollEventArgs ^e)
		{
			_controlRectangle->X = scrHorizontal->Value;
			Initialize();
			Invalidate();
		}

		void ScrollingControl::OnHorizontalScroll(Object ^sender, ScrollEventArgs ^e)
		{
			_controlRectangle->Y = scrVertical->Value;
			Initialize();
			Invalidate();
		}

		Rectangle ^ScrollingControl::ClientToDocument(Rectangle ^rect)
		{
			return gcnew Rectangle(rect->X + _controlRectangle->X, rect->Y + _controlRectangle->Y, rect->Width, rect->Height);
		}

		Rectangle ^ScrollingControl::DocumentToClient(Rectangle ^rect)
		{
		   return gcnew Rectangle(rect->X - _controlRectangle->X, rect->Y - _controlRectangle->Y, rect->Width, rect->Height);
		}

		void ScrollingControl::ResetScroll()
		{
			_controlRectangle->Width = ClientRectangle->Width;
			_controlRectangle->Height = ClientRectangle->Height;
			int dw = _documentRectangle->Width;
			int dh = _documentRectangle->Height;
			int cw = Width;
			int ch = Height;
			if (dw == 0 || dh == 0)
			{
				return; // prevent divide by 0
			}
			if (cw == 0 || ch == 0)
			{
				return;
			}
			scrHorizontal->LargeChange = (cw * cw) / dw;
			scrVertical->LargeChange = (ch * ch) / dh;
			scrHorizontal->Maximum = dw;
			scrVertical->Maximum = dh;
			if (dw <= cw)
			{
				scrHorizontal->Visible = false;
			}
			else
			{
				if (scrHorizontal->Enabled)
				{
					scrHorizontal->Visible = true;
				}
			}
			if (dh <= ch)
			{
				scrVertical->Visible = false;
			}
			else
			{
				if (scrVertical->Enabled)
				{
					scrVertical->Visible = true;
				}
			}
			if (scrVertical->Visible || scrHorizontal->Visible)
			{
				lblCorner->Visible = true;
			}
			else
			{
				lblCorner->Visible = false;
			}


		}

		Color ^ScrollingControl::BackColor::get()
		{
			return Control::BackColor;
		}

		void ScrollingControl::BackColor::set(Color ^value)
		{
			if (_backcolorBrush != nullptr)
			{
				delete _backcolorBrush;
			}
			_backcolorBrush = gcnew SolidBrush(value);
			Control::BackColor = value;
		}

		Image ^ScrollingControl::BackgroundImage::get()
		{
			return Control::BackgroundImage;
		}

		void ScrollingControl::BackgroundImage::set(Image ^value)
		{
			Control::BackgroundImage = value;
			if (_backImageBrush != nullptr)
			{
				delete _backImageBrush;
			}
			_backImageBrush = gcnew TextureBrush(BackgroundImage);
			Size ^s = _pageSize;
			if (s->Width < BackgroundImage->Width)
			{
				s->Width = BackgroundImage->Width;
			}
			if (s->Height < BackgroundImage->Height)
			{
				s->Height = BackgroundImage->Height;
			}
			_pageSize = s;

		}

		Rectangle ^ScrollingControl::ControlRectangle::get()
		{
			return _controlRectangle;
		}

		void ScrollingControl::ControlRectangle::set(Rectangle ^value)
		{
			_controlRectangle = value;
		}

		Rectangle ^ScrollingControl::DocumentRectangle::get()
		{
			return _documentRectangle;
		}

		void ScrollingControl::DocumentRectangle::set(Rectangle ^value)
		{
			_documentRectangle = value;
		}

		bool ScrollingControl::IsInitialized::get()
		{
			return _isInitialized;
		}

		void ScrollingControl::IsInitialized::set(bool value)
		{
			_isInitialized = value;
		}

		bool ScrollingControl::HorizontalScrollEnabled::get()
		{
			return scrHorizontal->Enabled;
		}

		void ScrollingControl::HorizontalScrollEnabled::set(bool value)
		{
			scrHorizontal->Enabled = value;
		}

		Bitmap ^ScrollingControl::Page::get()
		{
			return _page;
		}

		void ScrollingControl::Page::set(Bitmap ^value)
		{
			_page = value;
		}

		bool ScrollingControl::ResetOnResize::get()
		{
			return _resetOnResize;
		}

		void ScrollingControl::ResetOnResize::set(bool value)
		{
			_resetOnResize = value;
		}

		bool ScrollingControl::VerticalScrollEnabled::get()
		{
			return scrVertical->Enabled;
		}

		void ScrollingControl::VerticalScrollEnabled::set(bool value)
		{
			scrVertical->Enabled = value;
		}

		void ScrollingControl::OnPaintBackground(PaintEventArgs ^pevent)
		{
			// Do Nothing
		}

		void ScrollingControl::OnPaint(PaintEventArgs ^e)
		{

			Rectangle ^clip = e->ClipRectangle;
			if (clip->IsEmpty)
			{
				clip = ClientRectangle;
			}
			if (IsInitialized == false || _page == nullptr)
			{
				Initialize(); // redraw the entire page buffer if necessary
			}

			Bitmap ^buffer = gcnew Bitmap(clip->Width, clip->Height);
			Graphics ^g = Graphics::FromImage(buffer);
			System::Drawing::Drawing2D::Matrix ^mat = gcnew System::Drawing::Drawing2D::Matrix();
			mat->Translate(-clip->X, -clip->Y); // draw in "client" coordinates
			g->Transform = mat;

			OnDraw(gcnew PaintEventArgs(g, clip)); // draw content to the small temporary buffer.

			delete g;
			e->Graphics.DrawImage(buffer, clip); // draw from our small, temporary buffer to the screen
			delete buffer;
		}

		void ScrollingControl::OnDrawBackground(PaintEventArgs ^e)
		{
		  //  e.Graphics.FillRectangle(_backcolorBrush, e.ClipRectangle);

		  //  e.Graphics.DrawImage(_page, e.ClipRectangle, ClientToPage(e.ClipRectangle), GraphicsUnit.Pixel);


		}

		void ScrollingControl::OnDraw(PaintEventArgs ^e)
		{
			if (_firstDrawing == false)
			{
				ResetScroll();
				_firstDrawing = true;
			}
			e->Graphics.FillRectangle(_backcolorBrush, e->ClipRectangle); // in client coordinates, the clip-rectangle is the area to clear
			e->Graphics.DrawImage(_page, e->ClipRectangle, e->ClipRectangle, GraphicsUnit::Pixel);
		}

		void ScrollingControl::DisposeObject(bool disposing)
		{
			if (_backcolorBrush != nullptr)
			{
				delete _backcolorBrush;
			}
			if (_controlBrush != nullptr)
			{
				delete _controlBrush;
			}
			if (_backImageBrush != nullptr)
			{
				delete _backImageBrush;
			}
			if (_page != nullptr)
			{
				delete _page;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void ScrollingControl::OnInitialize(PaintEventArgs ^e)
		{
			Initialized(this, e);
		}

		void ScrollingControl::OnResize(EventArgs ^e)
		{
			Control::OnResize(e);
			ResetScroll();

		}

		void ScrollingControl::Initialize()
		{

			if (_documentRectangle->IsEmpty)
			{
				_documentRectangle = ClientRectangle;
			}
			if (_controlRectangle->IsEmpty)
			{
				_controlRectangle = ClientRectangle;
			}
			else
			{
				_controlRectangle->Width = ClientRectangle->Width;
				_controlRectangle->Height = ClientRectangle->Height;
			}

			_page = gcnew Bitmap(Width, Height);

			Graphics ^g = Graphics::FromImage(_page);
			g->Clear(BackColor);
			if (BackgroundImage != nullptr)
			{
				if (BackgroundImageLayout == ImageLayout::None)
				{
					g->DrawImage(BackgroundImage, ClientRectangle, _controlRectangle, GraphicsUnit::Pixel);
				}
				if (BackgroundImageLayout == ImageLayout::Center)
				{
					int x = (Width - BackgroundImage->Width) / 2;
					int y = (Height - BackgroundImage->Height) / 2;
					g->DrawImage(BackgroundImage, gcnew Point(x, y));
				}
				if (BackgroundImageLayout == ImageLayout::Stretch || BackgroundImageLayout == ImageLayout::Zoom)
				{
					g->DrawImage(BackgroundImage, ClientRectangle);
				}
				if (BackgroundImageLayout == ImageLayout::Tile)
				{
					//g.DrawImage(BackgroundImage, new System.Drawing.Point(0, 0));

					g->FillRectangle(_backImageBrush, ClientRectangle);

				}
			}
			Matrix ^mat = g->Transform;
			Matrix ^oldMat = g->Transform;
			mat->Translate(-_controlRectangle->X, -_controlRectangle->Y);
			g->Transform = mat;
			OnInitialize(gcnew PaintEventArgs(g, ClientRectangle));
			g->Transform = oldMat;
			delete g;
		}
	}
}
