#include "MapRasterLayer.h"
#include "../Vectors/ClipArgs.h"
#include "../MapArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapRasterLayer::MapRasterLayer(IRaster ^baseRaster, ImageData ^baseImage) : RasterLayer(baseRaster)
		{
			Configure(baseImage);
		}

		MapRasterLayer::MapRasterLayer(IRaster ^baseRaster, ImageData ^baseImage, ICollection<ILayer^> ^container) : RasterLayer(baseRaster, DataManager::DefaultDataManager::ProgressHandler, container)
		{
			Configure(baseImage);
		}

		void MapRasterLayer::Configure(ImageData ^baseImage)
		{
			_baseImage = baseImage;
			RasterLayer::OnItemChanged();
		}

		void MapRasterLayer::Clear(List<Rectangle^> ^rectangles, Color ^color)
		{
			if (_backBuffer == nullptr)
			{
				return;
			}
			Graphics ^g = Graphics::FromImage(_backBuffer);
			for each (Rectangle ^r in rectangles)
			{
				if (r->IsEmpty == false)
				{
					g->Clip = gcnew Region(r);
					g->Clear(color);
				}
			}
			delete g;
		}

		void MapRasterLayer::DrawRegions(MapArgs ^args, List<IEnvelope^> ^regions)
		{
			List<Rectangle^> ^clipRects = args->ProjToPixel(regions);
			DrawWindows(args, regions, clipRects);
		}

		void MapRasterLayer::FinishDrawing()
		{
			OnFinishDrawing();
			if (_stencil != nullptr && _stencil != _backBuffer)
			{
				delete _stencil;
			}
			_stencil = _backBuffer;
		}

		void MapRasterLayer::StartDrawing(bool preserve)
		{
			Bitmap ^backBuffer = gcnew Bitmap(BufferRectangle->Width, BufferRectangle->Height);
			if (Buffer != nullptr)
			{
				if (Buffer->Width == backBuffer->Width && Buffer->Height == backBuffer->Height)
				{
					if (preserve)
					{
						Graphics ^g = Graphics::FromImage(backBuffer);
						g->DrawImageUnscaled(Buffer, 0, 0);
					}
				}
			}
			if (BackBuffer != nullptr && BackBuffer != Buffer)
			{
				delete BackBuffer;
			}
			BackBuffer = backBuffer;
			OnStartDrawing();
		}

		Image ^MapRasterLayer::BackBuffer::get()
		{
			return _backBuffer;
		}

		void MapRasterLayer::BackBuffer::set(Image ^value)
		{
			_backBuffer = value;
		}

		Image ^MapRasterLayer::Buffer::get()
		{
			return _stencil;
		}

		void MapRasterLayer::Buffer::set(Image ^value)
		{
			_stencil = value;
		}

		IEnvelope ^MapRasterLayer::BufferEnvelope::get()
		{
			return _bufferExtent;
		}

		void MapRasterLayer::BufferEnvelope::set(IEnvelope ^value)
		{
			_bufferExtent = value;
		}

		Rectangle ^MapRasterLayer::BufferRectangle::get()
		{
			return _bufferRectangle;
		}

		void MapRasterLayer::BufferRectangle::set(Rectangle ^value)
		{
			_bufferRectangle = value;
		}

		bool MapRasterLayer::IsInitialized::get()
		{
			return _isInitialized;
		}

		void MapRasterLayer::IsInitialized::set(bool value)
		{
			_isInitialized = value;
		}

		void MapRasterLayer::OnBufferChanged(List<Rectangle^> ^clipRectangles)
		{
			if (BufferChanged != nullptr)
			{
				ClipArgs ^e = gcnew ClipArgs(clipRectangles);
				BufferChanged(this, e);
			}
		}

		void MapRasterLayer::OnFinishDrawing()
		{

		}

		void MapRasterLayer::OnItemChanged()
		{
			if (_baseImage == nullptr)
			{
				return;
			}
			String ^imgFile = _baseImage->Filename;
			_baseImage->Open(imgFile);
			RasterLayer::OnItemChanged();
		}

		void MapRasterLayer::OnStartDrawing()
		{

		}

		void MapRasterLayer::DrawWindows(MapArgs ^args, IList<IEnvelope^> ^regions, IList<Rectangle^> ^clipRectangles)
		{

			Graphics ^g;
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
