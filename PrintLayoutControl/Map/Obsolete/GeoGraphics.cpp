using namespace System;

#include "GeoGraphics.h"

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace GeoMap
	{

		GeoGraphics::GeoGraphics(Graphics ^inGraphics, IGeoMapFrame ^inMapFrame, Rectangle ^clipRectangle)
		{
			_chunk = inMapFrame->CurrentChunk;
			_device = inGraphics;
			//_envelope = inMapFrame.PixelToProj(clipRectangle);
			_envelope = inMapFrame->BufferToProj(clipRectangle);
			_mapFrame = inMapFrame;
		}

		void GeoGraphics::DrawImage(Image ^img, ICoordinate ^center, double width, double height)
		{
			Envelope ^env = gcnew Envelope(center->X - width / 2, center->X + width / 2, center->Y - height / 2, center->Y + height / 2);
			Rectangle ^r = _mapFrame->ProjToBuffer(env);
			_device->DrawImage(img, r);
		}

		void GeoGraphics::DrawImage(Image ^img, ICoordinate ^center, SizeF ^size)
		{
			System::Drawing::Point ^c = _mapFrame->ProjToBuffer(center);
			RectangleF ^r = gcnew RectangleF(safe_cast<float>(c->X) - size->Width / 2, safe_cast<float>(c->Y) - size->Height / 2, size->Width, size->Height);
			_device->DrawImage(img, r);
		}

		void GeoGraphics::DrawCharacter(ICharacterSymbol ^character, ICoordinate ^center, SizeF ^size)
		{
			System::Drawing::Point ^c = _mapFrame->ProjToBuffer(center);
			Font ^tempFont = gcnew Font(character->FontFamilyName, size->Height, character->Style, GraphicsUnit::Pixel);
			Brush ^brush = gcnew SolidBrush(character->Color);
			_device->TextContrast = 0;
			_device->TextRenderingHint = System::Drawing->Text->TextRenderingHint.AntiAlias;
			_device->DrawString(character->ToString(), tempFont, brush, c->X - size->Width / 2, c->Y - size->Height / 2);
			delete brush;
			delete tempFont;
		}

		void GeoGraphics::DrawCharacter(ICharacterSymbol ^character, ICoordinate ^center, ISize ^size)
		{

			Envelope ^env = gcnew Envelope(center->X - size->XSize / 2, center->X + size->XSize / 2, center->Y - size->YSize / 2, center->Y + size->YSize / 2);
			Rectangle ^r = ProjToBuffer(env);
			Font ^tempFont = gcnew Font(character->FontFamilyName, r->Height, character->Style, GraphicsUnit::Pixel);
			Brush ^brush = gcnew SolidBrush(character->Color);
			_device->TextContrast = 0;
			_device->TextRenderingHint = System::Drawing->Text->TextRenderingHint.AntiAlias;
			_device->DrawString(character->ToString(), tempFont, brush, r->Left, r->Top);
			delete brush;
			delete tempFont;
		}

		void GeoGraphics::FillRectangle(ICoordinate ^center, SizeF ^size, Color ^color)
		{
			System::Drawing::Point ^c = _mapFrame->ProjToBuffer(center);
			RectangleF ^r = gcnew RectangleF(safe_cast<float>(c->X) - size->Width / 2, safe_cast<float>(c->Y) - size->Height / 2, size->Width, size->Height);
			Brush ^b = gcnew SolidBrush(color);
			_device->FillRectangle(b, r);
			delete b;
		}

		ICoordinate ^GeoGraphics::PixelToProj(System::Drawing::Point ^position)
		{
			return _mapFrame->PixelToProj(position);
		}

		IEnvelope ^GeoGraphics::PixelToProj(Rectangle ^rect)
		{
			return _mapFrame->PixelToProj(rect);
		}

		System::Drawing::Point ^GeoGraphics::ProjToBuffer(ICoordinate ^location)
		{
			return _mapFrame->ProjToBuffer(location);
		}

		Rectangle ^GeoGraphics::ProjToBuffer(IEnvelope ^env)
		{
			return _mapFrame->ProjToBuffer(env);
		}

		System::Drawing::Point ^GeoGraphics::ProjToPixel(ICoordinate ^location)
		{
			return _mapFrame->ProjToPixel(location);
		}

		Rectangle ^GeoGraphics::ProjToPixel(IEnvelope ^env)
		{
			return _mapFrame->ProjToPixel(env);
		}

		IEnvelope ^GeoGraphics::Envelope::get()
		{
			return _envelope;
		}

		void GeoGraphics::Envelope::set(IEnvelope ^value)
		{
			_envelope = value;
		}

		int GeoGraphics::Stage::get()
		{
			return _stage;
		}

		void GeoGraphics::Stage::set(int value)
		{
			_stage = value;
		}

		int GeoGraphics::Chunk::get()
		{
			return _chunk;
		}

		void GeoGraphics::Chunk::set(int value)
		{
			_chunk = value;
		}

		Rectangle ^GeoGraphics::ClientRectangle::get()
		{
			return _mapFrame->ClientRectangle;
		}

		IGeoMapFrame ^GeoGraphics::MapFrame::get()
		{
			return _mapFrame;
		}
	}
}
