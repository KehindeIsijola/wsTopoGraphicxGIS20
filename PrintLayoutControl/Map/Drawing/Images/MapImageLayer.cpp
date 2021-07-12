#include "MapImageLayer.h"
#include "../Vectors/ClipArgs.h"
#include "../MapArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapImageLayer::MapImageLayer(IImageData ^baseImage) : ImageLayer(baseImage)
		{
			Configure(baseImage);
		}

		MapImageLayer::MapImageLayer(IImageData ^baseImage, ICollection<ILayer^> ^container) : ImageLayer(baseImage, container)
		{
			Configure(baseImage);
		}

		void MapImageLayer::Configure(IImageData ^baseImage)
		{

			_baseImage = baseImage;
			_bufferRectangle = gcnew Rectangle(0, 0, _baseImage->Width, _baseImage->Height);
			RasterBounds ^rb = _baseImage->Bounds;
			_bufferExtent = _baseImage->Bounds.Envelope.Copy();
			ImageLayer::IsVisible = true;
			Envelope = _baseImage->Bounds.Envelope;
			ImageLayer::LegendText = System::IO::Path::GetFileName(baseImage->Filename);
			OnFinishedLoading();
		}

		void MapImageLayer::DrawRegions(MapArgs ^args, List<IEnvelope^> ^regions)
		{
			List<Rectangle^> ^clipRects = args->ProjToPixel(regions);
			DrawWindows(args, regions, clipRects);
		}

		Image ^MapImageLayer::BackBuffer::get()
		{
			return _backBuffer;
		}

		void MapImageLayer::BackBuffer::set(Image ^value)
		{
			_backBuffer = value;
		}

		Image ^MapImageLayer::Buffer::get()
		{
			return _stencil;
		}

		void MapImageLayer::Buffer::set(Image ^value)
		{
			_stencil = value;
		}

		IEnvelope ^MapImageLayer::BufferEnvelope::get()
		{
			return _bufferExtent;
		}

		void MapImageLayer::BufferEnvelope::set(IEnvelope ^value)
		{
			_bufferExtent = value;
		}

		Rectangle ^MapImageLayer::BufferRectangle::get()
		{
			return _bufferRectangle;
		}

		void MapImageLayer::BufferRectangle::set(Rectangle ^value)
		{
			_bufferRectangle = value;
		}

		bool MapImageLayer::IsInitialized::get()
		{
			return _isInitialized;
		}

		void MapImageLayer::IsInitialized::set(bool value)
		{
			_isInitialized = value;
		}

		void MapImageLayer::OnBufferChanged(List<Rectangle^> ^clipRectangles)
		{
			if (BufferChanged != nullptr)
			{
				ClipArgs ^e = gcnew ClipArgs(clipRectangles);
				BufferChanged(this, e);
			}
		}

		void MapImageLayer::OnFinishDrawing()
		{

		}

		void MapImageLayer::DrawWindows(MapArgs ^args, List<IEnvelope^> ^regions, List<Rectangle^> ^clipRectangles)
		{
			Graphics ^g = nullptr;
			if (args->Device != nullptr)
			{
				g = args->Device; // A device on the MapArgs is optional, but overrides the normal buffering behaviors.
			}
			else
			{
				if (_backBuffer == nullptr)
				{
					_backBuffer = gcnew Bitmap(_bufferRectangle->Width, _bufferRectangle->Height);
				}
				g = Graphics::FromImage(_backBuffer);
			}
			int numBounds = Math::Min(regions->Count, clipRectangles->Count);

			for (int i = 0; i < numBounds; i++)
			{
				Bitmap ^bmp = _baseImage->GetBitmap(regions[i], clipRectangles[i]);
				if (bmp != nullptr)
				{
					g->DrawImage(bmp, clipRectangles[i]);
				}
			}
			if (args->Device == nullptr)
			{
				delete g;
			}
		}
	}
}
