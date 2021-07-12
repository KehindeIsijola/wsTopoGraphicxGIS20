using namespace System;

#include "GeoBackBuffer.h"

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Imaging;
namespace TopoGraphicxGIS
{
	namespace GeoMap
	{

		GeoBackBuffer::GeoBackBuffer(Rectangle ^ClientRectangle)
		{
			// make the back buffer 3 times the size of the map on the screen
			_image = gcnew Bitmap(ClientRectangle->Width * 3, ClientRectangle->Height * 3, PixelFormat::Format32bppArgb);
			_bufferRectangle = gcnew Rectangle(0, 0, ClientRectangle->Width * 3, ClientRectangle->Height * 3);
			_editImage = gcnew Bitmap(ClientRectangle->Width * 3, ClientRectangle->Height * 3, PixelFormat::Format32bppArgb);
			_clientRectangle = ClientRectangle;
			_sourceRectangle = gcnew Rectangle(_clientRectangle->Width, _clientRectangle->Height, _clientRectangle->Width, _clientRectangle->Height);
		}

		void GeoBackBuffer::Clear(Rectangle ^clipRectangle, Color ^BackgroundColor)
		{
			Rectangle ^clip = clipRectangle;
			if (clipRectangle->IsEmpty)
			{
				clip = _sourceRectangle;
			}

			Graphics ^g = Graphics::FromImage(_editImage);
			Brush ^b = gcnew SolidBrush(BackgroundColor);
			g->FillRectangle(b, clip);
			delete b;
			delete g;
		}

		void GeoBackBuffer::Draw(Graphics ^g, Rectangle ^clipRectangle)
		{
			Rectangle ^temp = ClientToBuffer(clipRectangle);
			Rectangle ^clip = Rectangle::Intersect(temp, _bufferRectangle);
			Rectangle ^result = BufferToClient(clip);
			g->DrawImage(_image, result, clip, GraphicsUnit::Pixel);
		}

		Rectangle ^GeoBackBuffer::ClientToBuffer(Rectangle ^rect)
		{
			Rectangle ^result = rect;
			System::Drawing::Point ^tl = gcnew System::Drawing::Point(rect->X, rect->Y);
			System::Drawing::Point ^br = gcnew System::Drawing::Point(rect->Right, rect->Bottom);
			tl = ClientToBuffer(tl);
			br = ClientToBuffer(br);
			return gcnew Rectangle(tl->X, tl->Y, br->X - tl->X, br->Y - tl->Y);
		}

		Rectangle ^GeoBackBuffer::BufferToClient(Rectangle ^rect)
		{
			if (_sourceRectangle->IsEmpty)
			{
				return rect;
			}
			if (_sourceRectangle->Width == 0 || _sourceRectangle->Height == 0)
			{
				return rect;
			}
			System::Drawing::Point ^tl = gcnew System::Drawing::Point(rect->X, rect->Y);
			System::Drawing::Point ^br = gcnew System::Drawing::Point(rect->Right, rect->Bottom);
			tl = BufferToClient(tl);
			br = BufferToClient(br);
			return gcnew Rectangle(tl->X, tl->Y, br->X - tl->X, br->Y - tl->Y);
		}

		System::Drawing::Point ^GeoBackBuffer::ClientToBuffer(System::Drawing::Point ^position)
		{
			System::Drawing::Point ^result = gcnew System::Drawing::Point();
			result->X = (position->X * _sourceRectangle->Width) / _clientRectangle->Width + _sourceRectangle->X;
			result->Y = (position->Y * _sourceRectangle->Height) / _clientRectangle->Height + _sourceRectangle->Y;
			return result;
		}

		System::Drawing::Point ^GeoBackBuffer::BufferToClient(System::Drawing::Point ^position)
		{
			System::Drawing::Point ^result = gcnew System::Drawing::Point();
			result->X = ((position->X - _sourceRectangle->X) * _clientRectangle->Width) / _sourceRectangle->Width;
			result->Y = ((position->Y - _sourceRectangle->Y) * _clientRectangle->Height) / _sourceRectangle->Height;
			return result;
		}

		Bitmap ^GeoBackBuffer::Image::get()
		{
			return _image;
		}

		void GeoBackBuffer::Image::set(Bitmap ^value)
		{
			_image = value;
		}

		Rectangle ^GeoBackBuffer::ClientRectangle::get()
		{
			return _clientRectangle;
		}

		void GeoBackBuffer::ClientRectangle::set(Rectangle ^value)
		{
			_clientRectangle = value;
		}

		Rectangle ^GeoBackBuffer::SourceRectangle::get()
		{
			return _sourceRectangle;
		}

		void GeoBackBuffer::SourceRectangle::set(Rectangle ^value)
		{
			_sourceRectangle = value;
		}

		Graphics ^GeoBackBuffer::CreateGraphics()
		{
			// Draw to the edit image, not the master image.  Otherwise we could have a conflict
			// where we are trying to draw to the map and update the image at the same time.
			_editImage = gcnew Bitmap(_image->Width, _image->Height, PixelFormat::Format32bppArgb);
			Graphics ^g = Graphics::FromImage(_editImage);
			g->DrawImageUnscaled(_image, 0, 0);
			Matrix ^m = gcnew Matrix();
			m->Translate(safe_cast<float>(_sourceRectangle->X), safe_cast<float>(_sourceRectangle->Y));
			m->Scale(safe_cast<float>(_clientRectangle->Width) / safe_cast<float>(_sourceRectangle->Width), safe_cast<float>(_clientRectangle->Height) / safe_cast<float>(_sourceRectangle->Height));
			g->Transform = m;
			return g;

		}

		void GeoBackBuffer::Update()
		{
			if (_image != nullptr)
			{
				delete _image;
			}
			_image = _editImage;
		}
	}
}
