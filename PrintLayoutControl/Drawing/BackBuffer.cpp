#include "BackBuffer.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		BackBuffer::BackBuffer(int width, int height)
		{
			_image = gcnew Bitmap(width, height);
			_extents = gcnew Envelope();
			_originalThreadID = System::Threading::Thread::CurrentThread->GetHashCode();
		}

		void BackBuffer::Clear()
		{
			Graphics ^g = Graphics->FromImage(_image);
			g->FillRectangle(Brushes::White, gcnew Rectangle(0, 0, _image->Width, _image->Height));
			delete g;
		}

		void BackBuffer::Draw2D(Graphics ^g, IEnvelope ^bounds)
		{
			// Ensure we have something on the backbuffer that we want to draw
			if (_extents == nullptr)
			{
				return;
			}
			if (_extents->Width == 0 || _extents->Height == 0)
			{
				return;
			}
			if (bounds->Intersects(_extents) == false)
			{
				return;
			}

			IEnvelope ^sourceBounds = bounds->Intersection(_extents);
			RectangleF ^sourceRect = ProjToPixel(sourceBounds);
			//RectangleF destRect = new RectangleF(0, 0,Convert.ToSingle(sourceBounds.Width), Convert.ToSingle(sourceBounds.Height));

			float sx = Convert::ToSingle(_extents->Width / bounds->Width);
			float sy = Convert::ToSingle(_extents->Height / bounds->Height);
			float tx = 0.0f;
			float ty = 0.0f;

			if (bounds->Minimum.X < _extents->Minimum.X)
			{
				tx = Convert::ToSingle((bounds->Minimum.X - _extents->Minimum.X) * Width / bounds->Width);
			}
			if (bounds->Maximum.Y > _extents->Maximum.Y)
			{
				ty = Convert::ToSingle((bounds->Maximum.Y - _extents->Maximum.Y) * Height / bounds->Height);
			}
			RectangleF ^destRect = gcnew RectangleF(-tx, ty, sourceRect->Width * sx, sourceRect->Height * sy);
			g->DrawImage(_image, destRect, sourceRect, GraphicsUnit::Pixel);

		}

		IEnvelope ^BackBuffer::Extents::get()
		{
			return _extents;
		}

		void BackBuffer::Extents::set(IEnvelope ^value)
		{
			_extents = value;
			//System.Diagnostics.Debug.WriteLine("Buffer Extents Set.");
		}

		Graphics ^BackBuffer::Graphics::get()
		{
			return Graphics->FromImage(_image);
		}

		int BackBuffer::Height::get()
		{
			return _image->Height;
		}

		Bitmap ^BackBuffer::Image::get()
		{
			return _image;
		}

		void BackBuffer::Image::set(Bitmap ^value)
		{
//C# TO C++ CONVERTER NOTE: The following 'lock' block is replaced by its C++/CLI equivalent:
//			lock (this)
			System::Threading::Monitor::Enter(this);
			try
			{
				_image = value;

			}
			finally
			{
				System::Threading::Monitor::Exit(this);
			}
		}

		Coordinate ^BackBuffer::PixelToProj(PointF ^testPoint)
		{
			Coordinate ^coord = gcnew Coordinate();
			coord->X = testPoint->X * _extents->Width / _image->Width + _extents->Minimum.X;
			coord->Y = _extents->Maximum.Y - testPoint->Y * _extents->Height / _image->Height;
			return coord;
		}

		IEnvelope ^BackBuffer::PixelToProj(RectangleF ^testExtents)
		{
			Coordinate ^UL = PixelToProj(gcnew PointF(testExtents->Left, testExtents->Top));
			Coordinate ^LR = PixelToProj(gcnew PointF(testExtents->Right, testExtents->Bottom));
			IEnvelope ^result = gcnew Envelope(UL->X, UL->Y, (LR->X - UL->X), (LR->Y - UL->Y));
			return result;
		}

		RectangleF ^BackBuffer::ProjToPixel(IEnvelope ^testExtents)
		{
			RectangleF ^result = gcnew RectangleF(0.0F, 0.0F, _image->Width, _image->Height);
			if (_extents == nullptr || _extents->IsNull)
			{
				return result;
			}

			PointF ^UL = ProjToPixel(gcnew Coordinate(testExtents->Minimum.X, testExtents->Maximum.Y));
			PointF ^LR = ProjToPixel(gcnew Coordinate(testExtents->Maximum.X, testExtents->Minimum.Y));

			return gcnew RectangleF(UL->X, UL->Y, (LR->X - UL->X), (LR->Y - UL->Y));

		}

		PointF ^BackBuffer::ProjToPixel(Coordinate ^coord)
		{
			PointF ^pt = gcnew PointF();
			pt->X = Convert::ToSingle(((coord->X - _extents->Minimum.X) * _image->Width / _extents->Width));
			pt->Y = Convert::ToSingle(((_extents->Maximum.Y - coord->Y) * _image->Height / _extents->Height));
			return pt;
		}

		bool BackBuffer::InvokeRequired::get()
		{
			if (System::Threading::Thread::CurrentThread->GetHashCode() != _originalThreadID)
			{
				return true;
			}
			return false;
		}

		int BackBuffer::Width::get()
		{
			return _image->Width;
		}

		Graphics ^BackBuffer::WorldGraphics::get()
		{
			return Graphics->FromImage(_image);

			// The following code was made obsolete by the introduction of a draw window
			//if (_extents.IsNull) return result;
			//System.Drawing.Drawing2D.Matrix m = new System.Drawing.Drawing2D.Matrix();
			//float sx = Convert.ToSingle(_extents.Width / (double)_image.Width);
			//float sy = Convert.ToSingle(_extents.Height / (double)_image.Height);
			//m.Scale(1/sx, -1/sy);
			//float dx = Convert.ToSingle(_extents.Minimum.X);
			//float dy = Convert.ToSingle(_extents.Maximum.Y);
			//m.Translate(-dx, -dy);
			//result.Transform = m;
			//RectangleF clipRect = new RectangleF(Convert.ToSingle(_extents.Minimum.X), Convert.ToSingle(_extents.Maximum.Y), Convert.ToSingle(_extents.Width), Convert.ToSingle(_extents.Height));
			////result.Clip = new Region(clipRect);
			//return result;
		}

		void BackBuffer::OnExtentsChanged()
		{
			ExtentsChanged(this, gcnew EventArgs());
		}

		IEnvelope ^BackBuffer::Envelope::get()
		{
			return _extents;
		}
	}
}
