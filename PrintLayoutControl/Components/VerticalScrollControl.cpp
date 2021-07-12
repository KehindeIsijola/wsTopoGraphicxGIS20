#include "VerticalScrollControl.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		VerticalScrollControl::VerticalScrollControl()
		{
			InitializeComponent();
			_backcolorBrush = gcnew SolidBrush(BackColor);
			_controlBrush = gcnew SolidBrush(SystemColors::Control);
			if (BackgroundImage != nullptr)
			{
				_backImageBrush = gcnew TextureBrush(BackgroundImage);
			}
		}

		void VerticalScrollControl::InitializeComponent()
		{
			this->scrVertical = gcnew System::Windows::Forms::VScrollBar();
			this->SuspendLayout();
			// 
			// scrVertical
			// 
			this->scrVertical->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Right)));
			this->scrVertical->Location = gcnew System::Drawing::Point(170, 0);
			this->scrVertical->Name = "scrVertical";
			this->scrVertical->Size = gcnew System::Drawing::Size(17, 425);
			this->scrVertical->TabIndex = 0;
			this->scrVertical->Scroll += gcnew ScrollEventHandler(this, &VerticalScrollControl::scrVertical_Scroll);
			// 
			// VerticalScrollControl
			// 
			this->Controls->Add(this->scrVertical);
			this->Name = "ScrollingControl";
			this->Size = gcnew System::Drawing::Size(187, 428);
			this->ResumeLayout(false);

		}

		void VerticalScrollControl::scrVertical_Scroll(Object ^sender, ScrollEventArgs ^e)
		{
			_controlRectangle->Y = scrVertical->Value;
			IsInitialized = false;
			Invalidate();
		}

		Rectangle ^VerticalScrollControl::ClientToDocument(Rectangle ^rect)
		{
			Rectangle ^result = rect;
			result->X += _controlRectangle->X;
			result->Y += _controlRectangle->Y;
			return result;
		}

		Rectangle ^VerticalScrollControl::DocumentToClient(Rectangle ^rect)
		{
			Rectangle ^result = rect;
			result->X -= _controlRectangle->X;
			result->Y -= _controlRectangle->Y;
			return result;
		}

		void VerticalScrollControl::ResetScroll()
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
			scrVertical->LargeChange = (ch * ch) / dh;
			scrVertical->Maximum = dh;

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



			//if (_documentRectangle.Width > 3 * Width || _documentRectangle.Height > 3 * Height)
			//{
			//    ResetPage();
			//}

		}

		Color ^VerticalScrollControl::BackColor::get()
		{
			return Control::BackColor;
		}

		void VerticalScrollControl::BackColor::set(Color ^value)
		{
			if (_backcolorBrush != nullptr)
			{
				delete _backcolorBrush;
			}
			_backcolorBrush = gcnew SolidBrush(value);
			Control::BackColor = value;
		}

		Image ^VerticalScrollControl::BackgroundImage::get()
		{
			return Control::BackgroundImage;
		}

		void VerticalScrollControl::BackgroundImage::set(Image ^value)
		{
			Control::BackgroundImage = value;
			if (_backImageBrush != nullptr)
			{
				delete _backImageBrush;
			}
			_backImageBrush = gcnew TextureBrush(BackgroundImage);
		}

		Rectangle ^VerticalScrollControl::ControlRectangle::get()
		{
			return _controlRectangle;
		}

		void VerticalScrollControl::ControlRectangle::set(Rectangle ^value)
		{
			_controlRectangle = value;
		}

		Rectangle ^VerticalScrollControl::DocumentRectangle::get()
		{
			return _documentRectangle;
		}

		void VerticalScrollControl::DocumentRectangle::set(Rectangle ^value)
		{
			_documentRectangle = value;
		}

		bool VerticalScrollControl::IsInitialized::get()
		{
			return _isInitialized;
		}

		void VerticalScrollControl::IsInitialized::set(bool value)
		{
			_isInitialized = value;
		}

		bool VerticalScrollControl::VerticalScrollEnabled::get()
		{
			return scrVertical->Enabled;
		}

		void VerticalScrollControl::VerticalScrollEnabled::set(bool value)
		{
			scrVertical->Enabled = value;
		}

		void VerticalScrollControl::OnPaintBackground(PaintEventArgs ^pevent)
		{
			// Do Nothing
		}

		void VerticalScrollControl::OnPaint(PaintEventArgs ^e)
		{

			Rectangle ^clip = e->ClipRectangle;
			if (clip->IsEmpty)
			{
				clip = ClientRectangle;
			}
			if (IsInitialized == false || _buffer == nullptr)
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

		void VerticalScrollControl::OnDrawBackground(PaintEventArgs ^e)
		{
		  //  e.Graphics.FillRectangle(_backcolorBrush, e.ClipRectangle);

		  //  e.Graphics.DrawImage(_page, e.ClipRectangle, ClientToPage(e.ClipRectangle), GraphicsUnit.Pixel);


		}

		void VerticalScrollControl::OnDraw(PaintEventArgs ^e)
		{
			if (_firstDrawing == false)
			{
				ResetScroll();
				_firstDrawing = true;
			}
			e->Graphics.FillRectangle(_backcolorBrush, e->ClipRectangle); // in client coordinates, the clip-rectangle is the area to clear
			e->Graphics.DrawImage(_buffer, e->ClipRectangle, e->ClipRectangle, GraphicsUnit::Pixel);
		}

		void VerticalScrollControl::DisposeObject(bool disposing)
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
			if (_buffer != nullptr)
			{
				delete _buffer;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void VerticalScrollControl::OnInitialize(PaintEventArgs ^e)
		{
			Initialized(this, e);
		}

		void VerticalScrollControl::OnResize(EventArgs ^e)
		{
			Control::OnResize(e);
		   // ResetPage();
			ResetScroll();
		}

		void VerticalScrollControl::Initialize()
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
				_controlRectangle->Height = ClientRectangle->Height;
			}

			_documentRectangle->Width = Width;
			_controlRectangle->Width = Width;
			_buffer = gcnew Bitmap(ClientRectangle->Width, ClientRectangle->Height);
			Graphics ^g = Graphics::FromImage(_buffer);
			g->FillRectangle(_backcolorBrush, ClientRectangle);
			if (BackgroundImage != nullptr)
			{
				if (BackgroundImageLayout == ImageLayout::None)
				{
					g->DrawImage(BackgroundImage, ClientRectangle, ClientToDocument(ClientRectangle), GraphicsUnit::Pixel);
				}
				if (BackgroundImageLayout == ImageLayout::Center)
				{
					int x = (Width - BackgroundImage->Width) / 2;
					int y = (Height - BackgroundImage->Height) / 2;
					g->DrawImage(BackgroundImage, gcnew System::Drawing::Point(x, y));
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
			g->TranslateTransform(-safe_cast<float>(_controlRectangle->X), -safe_cast<float>(_controlRectangle->Y));
			OnInitialize(gcnew PaintEventArgs(g, ClientRectangle));
			delete g;
		}
	}
}
