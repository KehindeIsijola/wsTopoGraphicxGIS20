#include "MapLineLayer.h"
#include "ClipArgs.h"
#include "../MapArgs.h"
#include "../Labels/IMapLabelLayer.h"
#include "../Labels/MapLabelLayer.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapLineLayer::MapLineLayer(IFeatureSet ^inFeatureSet) : LineLayer(inFeatureSet)
		{
			Configure();
			OnFinishedLoading();
		}

		MapLineLayer::MapLineLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container) : LineLayer(featureSet, container, nullptr)
		{
			Configure();
			OnFinishedLoading();
		}

		MapLineLayer::MapLineLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container, bool notFinished) : LineLayer(featureSet, container, nullptr)
		{
			Configure();
			if (notFinished == false)
			{
				OnFinishedLoading();
			}
		}

		void MapLineLayer::Configure()
		{
			BufferRectangle = gcnew Rectangle(0, 0, 3000, 3000);
			DrawingFilter->ChunkSize = 50000;
		}

		void MapLineLayer::Clear(List<Rectangle^> ^rectangles, Color ^color)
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

		bool MapLineLayer::CreateLayerFromSelectedFeatures([System::Runtime::InteropServices::Out] IFeatureLayer ^%result)
		{
			MapLineLayer ^temp;
			bool resultOk = CreateLayerFromSelectedFeatures(temp);
			result = temp;
			return resultOk;
		}

		bool MapLineLayer::CreateLayerFromSelectedFeatures([System::Runtime::InteropServices::Out] MapLineLayer ^%result)
		{
			result = nullptr;
			if (SelectedFeatures->Count == 0)
			{
				return false;
			}
			FeatureSet ^fs = SelectedFeatures::ToFeatureSet();
			result = gcnew MapLineLayer(fs);
			return true;
		}

		void MapLineLayer::DrawFeatures(MapArgs ^args, List<IFeature^> ^features, List<Rectangle^> ^clipRectangles, bool useChunks)
		{
			if (useChunks == false)
			{
				DrawFeatures(args, features);
				return;
			}

			int count = features->Count;
			int numChunks = safe_cast<int>(Math::Ceiling(count / safe_cast<double>(ChunkSize)));

			for (int chunk = 0; chunk < numChunks; chunk++)
			{
				int numFeatures = ChunkSize;
				if (chunk == numChunks - 1)
				{
					numFeatures = features->Count - (chunk * ChunkSize);
				}
				DrawFeatures(args, features->GetRange(chunk * ChunkSize, numFeatures));

				if (numChunks > 0 && chunk < numChunks - 1)
				{
				   // FinishDrawing();
					OnBufferChanged(clipRectangles);
					System::Windows::Forms::Application::DoEvents();
				   // this.StartDrawing();
				}
			}
		}

		void MapLineLayer::DrawRegions(MapArgs ^args, List<IEnvelope^> ^regions)
		{
			// First determine the number of features we are talking about based on region.
			List<IFeature^> ^drawList = gcnew List<IFeature^>();
			for each (IEnvelope ^region in regions)
			{
				if (region != nullptr)
				{
					// Use union to prevent duplicates.  No sense in drawing more than we have to.
					drawList = drawList->Union(DataSet->Select(region))->ToList();
				}
			}
			List<Rectangle^> ^clipRects = args->ProjToPixel(regions);
			DrawFeatures(args, drawList, clipRects, true);
		}

		void MapLineLayer::BuildLineString(GraphicsPath ^path, IBasicLineString ^ls, double minX, double maxY, double dx, double dy)
		{

			IList<Coordinate^> ^cs = ls->Coordinates;
			List<System::Drawing::Point^> ^points = gcnew List<System::Drawing::Point^>();
			System::Drawing::Point ^previousPoint = gcnew System::Drawing::Point();
			System::Drawing::Point ^pt;
			for (int iPoint = 0; iPoint < ls->NumPoints; iPoint++)
			{

				Coordinate ^c = cs[iPoint];
				pt = gcnew System::Drawing::Point();
				pt->X = Convert::ToInt32((c->X - minX) * dx);
				pt->Y = Convert::ToInt32((maxY - c->Y) * dy);
				if (previousPoint->IsEmpty == false)
				{
					if (pt->X != previousPoint->X || pt->Y != previousPoint->Y)
					{
						points->Add(pt);
					}
				}
				else
				{
					points->Add(pt);
				}

				previousPoint = pt;
			}

			if (points->Count < 2)
			{
				return;
			}
			array<System::Drawing::Point^> ^pointArray = points->ToArray();
			path->StartFigure();
			path->AddLines(pointArray);

		}

		Image ^MapLineLayer::BackBuffer::get()
		{
			return _backBuffer;
		}

		void MapLineLayer::BackBuffer::set(Image ^value)
		{
			_backBuffer = value;
		}

		Image ^MapLineLayer::Buffer::get()
		{
			return _stencil;
		}

		void MapLineLayer::Buffer::set(Image ^value)
		{
			_stencil = value;
		}

		IEnvelope ^MapLineLayer::BufferEnvelope::get()
		{
			return _bufferExtent;
		}

		void MapLineLayer::BufferEnvelope::set(IEnvelope ^value)
		{
			_bufferExtent = value;
		}

		Rectangle ^MapLineLayer::BufferRectangle::get()
		{
			return _bufferRectangle;
		}

		void MapLineLayer::BufferRectangle::set(Rectangle ^value)
		{
			_bufferRectangle = value;
		}

		IMapLabelLayer ^MapLineLayer::LabelLayer::get()
		{
			return dynamic_cast<IMapLabelLayer^>(LineLayer::LabelLayer);
		}

		void MapLineLayer::LabelLayer::set(IMapLabelLayer ^value)
		{
			LineLayer::LabelLayer = value;
		}

		int MapLineLayer::NumChunks::get()
		{
			if (DrawingFilter == nullptr)
			{
				return 0;
			}
			return DrawingFilter::NumChunks;
		}

		void MapLineLayer::OnBufferChanged(List<Rectangle^> ^clipRectangles)
		{
			if (BufferChanged != nullptr)
			{
				ClipArgs ^e = gcnew ClipArgs(clipRectangles);
				BufferChanged(this, e);
			}
		}

		void MapLineLayer::OnFinishDrawing()
		{
		}

		void MapLineLayer::OnCreateLabels()
		{
			LabelLayer = gcnew MapLabelLayer(this);
		}

		void MapLineLayer::OnStartDrawing()
		{

		}

		void MapLineLayer::DrawFeatures(MapArgs ^e, IEnumerable<IFeature^> ^features)
		{
			Graphics ^g;
			if (e->Device != nullptr)
			{
				g = e->Device; // A device on the MapArgs is optional, but overrides the normal buffering behaviors.
			}
			else
			{
				g = Graphics::FromImage(_backBuffer);
			}
			// Only draw features that are currently visible.
			IEnvelope ^drawExtents = e->PixelToProj(_drawingBounds);

			double minX = e->MinX;
			double maxY = e->MaxY;
			double dx = e->Dx;
			double dy = e->Dy;


			for (int selectState = 0; selectState < 2; selectState++)
			{
				for each (ILineCategory ^category in Symbology::Categories)
				{
					// Define the symbology based on the category and selection state
					ILineSymbolizer ^ls = category->Symbolizer;
					if (selectState == SELECTED)
					{
						ls = category->SelectionSymbolizer;
					}
					if (ls->Smoothing)
					{
						g->SmoothingMode = SmoothingMode::AntiAlias;
					}
					else
					{
						g->SmoothingMode = SmoothingMode::None;
					}


					// Determine the subset of the specified features that are visible and match the category
					ILineCategory ^lineCategory = category;
					int i = selectState;
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
					Func<IDrawnState^, bool> ^isMember = (state) =>
					{
						return state->SchemeCategory == lineCategory && state::IsVisible && state->IsSelected == (i == 1);
					};

					auto drawnFeatures = from feature in features where isMember(DrawingFilter[feature]) select feature;


					GraphicsPath ^graphPath = gcnew GraphicsPath();
					for each (IFeature ^f in drawnFeatures)
					{

						if (drawExtents->Contains(f->Envelope))
						{
							// This optimization only works if we are zoomed out far enough
							// that the whole linestring fits in the short integer
							// drawing window.  Otherwise, we need to crop the line.
							FastBuildLine(graphPath, f, minX, maxY, dx, dy);
						}
						else
						{
							for (int iPart = 0; iPart < f->NumGeometries; iPart++)
							{
								IBasicGeometry ^geom = f->GetBasicGeometryN(iPart);
								if (drawExtents->Contains(f->Envelope) == false)
								{
									geom = e->GeographicExtents->Intersection(geom);
								}
								// Cropped geometries can be either linestrings or multi-linestrings
								IBasicLineString ^bls = dynamic_cast<IBasicLineString^>(geom);
								if (bls != nullptr)
								{
									// the result is definitely in the linestring category
									BuildLineString(graphPath, bls, minX, maxY, dx, dy);
								}
								else
								{
									IMultiLineString ^intersect = dynamic_cast<MultiLineString^>(geom);
									if (intersect == nullptr)
									{
										continue;
									}
									for (int iLine = 0; iLine < intersect->NumGeometries; iLine++)
									{
										BuildLineString(graphPath, dynamic_cast<IBasicLineString^>(intersect->GetBasicGeometryN(iLine)), minX, maxY, dx, dy);
									}
								}
							}
						}
					}
					double scale = 1;
					if (ls->ScaleMode == ScaleModes::Geographic)
					{
						scale = e->ImageRectangle->Width / e->GeographicExtents->Width;
					}

					for each (IStroke ^stroke in ls->Strokes)
					{

						stroke->DrawPath(g, graphPath, scale);
					}

					delete graphPath;

				}
			}
			if (e->Device == nullptr)
			{
				delete g;
			}
		}

		void MapLineLayer::FastBuildLine(GraphicsPath ^graphPath, IFeature ^f, double minX, double maxY, double dx, double dy)
		{
			array<array<double>^> ^vertices = f->ParentFeatureSet.Vertices;
			ShapeRange ^shpx = f->ShapeIndex;
			for (int prt = 0; prt < shpx->Parts->Count; prt++)
			{
				PartRange ^prtx = shpx->Parts[prt];
				int start = prtx->StartIndex;
				int end = prtx->EndIndex;
				List<System::Drawing::Point^> ^partPoints = gcnew List<System::Drawing::Point^>();
				System::Drawing::Point ^previousPoint = gcnew System::Drawing::Point();
				for (int i = start; i <= end; i++)
				{
					if (double::IsNaN(vertices[i][0]) || double::IsNaN(vertices[i][1]))
					{
						continue;
					}
					System::Drawing::Point ^pt = gcnew System::Drawing::Point();
					pt->X = Convert::ToInt32((vertices[i][0] - minX) * dx);
					pt->Y = Convert::ToInt32((maxY - vertices[i][1]) * dy);


					if (i == 0 || (pt->X != previousPoint->X || pt->Y != previousPoint->Y))
					{
						// Don't add the same point twice
						partPoints->Add(pt);
						previousPoint = pt;
					}
				}
				if (partPoints->Count < 2)
				{
					continue; // we need two distinct points to make a line
				}
				graphPath->StartFigure();
				graphPath->AddLines(partPoints->ToArray());
			}
		}
	}
}
