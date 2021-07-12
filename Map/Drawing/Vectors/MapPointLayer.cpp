#include "MapPointLayer.h"
#include "ClipArgs.h"
#include "../MapArgs.h"
#include "../Labels/MapLabelLayer.h"
#include "../Labels/IMapLabelLayer.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapPointLayer::MapPointLayer(IFeatureSet ^featureSet) : PointLayer(featureSet)
		{
			// this simply handles the default case where no status messages are requested
			Configure();
			OnFinishedLoading();
		}

		MapPointLayer::MapPointLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container) : PointLayer(featureSet, container, nullptr)
		{
			Configure();
			OnFinishedLoading();
		}

		MapPointLayer::MapPointLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container, bool notFinished) : PointLayer(featureSet, container, nullptr)
		{
			Configure();
			if (notFinished == false)
			{
				OnFinishedLoading();
			}
		}

		void MapPointLayer::Configure()
		{

			DrawingFilter->ChunkSize = 50000;

		}

		void MapPointLayer::Clear(List<Rectangle^> ^rectangles, Color ^color)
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

		bool MapPointLayer::CreateLayerFromSelectedFeatures([System::Runtime::InteropServices::Out] IFeatureLayer ^%result)
		{
			MapPointLayer ^temp;
			bool resultOk = CreateLayerFromSelectedFeatures(temp);
			result = temp;
			return resultOk;
		}

		bool MapPointLayer::CreateLayerFromSelectedFeatures([System::Runtime::InteropServices::Out] MapPointLayer ^%result)
		{
			result = nullptr;
			if (SelectedFeatures->Count == 0)
			{
				return false;
			}
			FeatureSet ^fs = SelectedFeatures::ToFeatureSet();
			result = gcnew MapPointLayer(fs);
			return true;
		}

		void MapPointLayer::DrawFeatures(MapArgs ^args, List<IFeature^> ^features, List<Rectangle^> ^clipRectangles, bool useChunks)
		{
			if (useChunks == false || features->Count < ChunkSize)
			{
				DrawFeatures(args, features);
				return;
			}

			int count = features->Count;
			int numChunks = safe_cast<int>(Math::Ceiling(count / safe_cast<double>(ChunkSize)));
			for (int chunk = 0; chunk < numChunks; chunk++)
			{
				int groupSize = ChunkSize;
				if (chunk == numChunks - 1)
				{
					groupSize = count - chunk * ChunkSize;
				}
				List<IFeature^> ^subset = features->GetRange(chunk * ChunkSize, groupSize);
				DrawFeatures(args, subset);
				if (numChunks <= 0 || chunk >= numChunks - 1)
				{
					continue;
				}
				FinishDrawing();
				OnBufferChanged(clipRectangles);
				System::Windows::Forms::Application::DoEvents();
			}
		}

		void MapPointLayer::DrawRegions(MapArgs ^args, List<IEnvelope^> ^regions)
		{
			// First determine the number of features we are talking about based on region.
			List<IFeature^> ^drawList = gcnew List<IFeature^>();
			for each (IEnvelope ^region in regions)
			{
				if (region != nullptr)
				{
					drawList->AddRange(DataSet->Select(region));
				}
			}
			List<Rectangle^> ^clipRects = args->ProjToPixel(regions);
			DrawFeatures(args, drawList, clipRects, true);
		}

		void MapPointLayer::FinishDrawing()
		{
			OnFinishDrawing();
			if (_stencil != nullptr && _stencil != _backBuffer)
			{
				delete _stencil;
			}
			_stencil = _backBuffer;
		}

		void MapPointLayer::StartDrawing(bool preserve)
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

		void MapPointLayer::OnBufferChanged(List<Rectangle^> ^clipRectangles)
		{
			if (BufferChanged != nullptr)
			{
				ClipArgs ^e = gcnew ClipArgs(clipRectangles);
				BufferChanged(this, e);
			}
		}

		void MapPointLayer::OnCreateLabels()
		{
			LabelLayer = gcnew MapLabelLayer(this);
		}

		void MapPointLayer::OnFinishDrawing()
		{
		}

		void MapPointLayer::OnStartDrawing()
		{

		}

		void MapPointLayer::DrawFeatures(MapArgs ^e, IEnumerable<IFeature^> ^features)
		{
			Graphics ^g = (e->Device != nullptr) ? e->Device : Graphics::FromImage(_backBuffer);

			double minX = e->MinX;
			double maxY = e->MaxY;
			double dx = e->Dx;
			double dy = e->Dy;
			IDictionary<IFeature^, IDrawnState^> ^states = DrawingFilter::DrawnStates;
			for each (IPointCategory ^category in Symbology::Categories)
			{
				for each (IFeature ^feature in features)
				{
					if (states->ContainsKey(feature) == false)
					{
						continue;
					}
					IDrawnState ^ds = states[feature];
					if (ds == nullptr)
					{
						continue;
					}
					if (!ds->IsVisible)
					{
						continue;
					}
					if (ds->SchemeCategory == nullptr)
					{
						continue;
					}
					IPointCategory ^pc = dynamic_cast<IPointCategory^>(ds->SchemeCategory);
					if (pc == nullptr)
					{
						continue;
					}
					if (pc != category)
					{
						continue;
					}
					IPointSymbolizer ^ps = pc->Symbolizer;
					if (ds->IsSelected)
					{
						ps = pc->SelectionSymbolizer;
					}
					if (ps == nullptr)
					{
						continue;
					}
					g->SmoothingMode = ps->Smoothing ? SmoothingMode::AntiAlias : SmoothingMode::None;

					array<array<double>^> ^vertices = feature->ParentFeatureSet.Vertices;
					ShapeRange ^range = feature->ShapeIndex;
					for (int i = range->StartIndex; i <= range->EndIndex; i++)
					{
						System::Drawing::Point ^pt = gcnew System::Drawing::Point();
						pt->X = Convert::ToInt32((vertices[i][0] - minX) * dx);
						pt->Y = Convert::ToInt32((maxY - vertices[i][1]) * dy);
						double scaleSize = 1;
						if (ps->ScaleMode == ScaleModes::Geographic)
						{
							scaleSize = e->ImageRectangle->Width / e->GeographicExtents->Width;
						}
						Matrix ^old = g->Transform;
						Matrix ^shift = g->Transform;
						shift->Translate(pt->X, pt->Y);
						g->Transform = shift;
						ps->Draw(g, scaleSize);
						g->Transform = old;

					}

				}
			}

			if (e->Device == nullptr)
			{
				delete g;
			}

		}

		Image ^MapPointLayer::BackBuffer::get()
		{
			return _backBuffer;
		}

		void MapPointLayer::BackBuffer::set(Image ^value)
		{
			_backBuffer = value;
		}

		Image ^MapPointLayer::Buffer::get()
		{
			return _stencil;
		}

		void MapPointLayer::Buffer::set(Image ^value)
		{
			_stencil = value;
		}

		IEnvelope ^MapPointLayer::BufferEnvelope::get()
		{
			return _bufferExtent;
		}

		void MapPointLayer::BufferEnvelope::set(IEnvelope ^value)
		{
			_bufferExtent = value;
		}

		Rectangle ^MapPointLayer::BufferRectangle::get()
		{
			return _bufferRectangle;
		}

		void MapPointLayer::BufferRectangle::set(Rectangle ^value)
		{
			_bufferRectangle = value;
		}

		IMapLabelLayer ^MapPointLayer::LabelLayer::get()
		{
			return dynamic_cast<IMapLabelLayer^>(PointLayer::LabelLayer);
		}

		void MapPointLayer::LabelLayer::set(IMapLabelLayer ^value)
		{
			PointLayer::LabelLayer = value;
		}

		MapPointLayer ^MapPointLayer::OpenFile(String ^filename, IProgressHandler ^progressHandler)
		{
			ILayer ^fl = Components->LayerManager.DefaultLayerManager.OpenLayer(filename, progressHandler);
			return dynamic_cast<MapPointLayer^>(fl);

		}

		MapPointLayer ^MapPointLayer::OpenFile(String ^filename)
		{
			IFeatureLayer ^fl = Components->LayerManager.DefaultLayerManager.OpenVectorLayer(filename);
			return dynamic_cast<MapPointLayer^>(fl);

		}
	}
}
