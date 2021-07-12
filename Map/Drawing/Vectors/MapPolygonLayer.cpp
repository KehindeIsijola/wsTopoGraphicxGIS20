#include "MapPolygonLayer.h"
#include "ClipArgs.h"
#include "../MapArgs.h"
#include "../Labels/IMapLabelLayer.h"
#include "../Labels/MapLabelLayer.h"
#include "SoutherlandHodgman.h"
#include "DuplicationPreventer.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Linq;
using namespace System::Diagnostics;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapPolygonLayer::MapPolygonLayer(IFeatureSet ^inFeatureSet) : PolygonLayer(inFeatureSet)
		{
			Configure();
			OnFinishedLoading();
		}

		MapPolygonLayer::MapPolygonLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container) : PolygonLayer(featureSet, container, nullptr)
		{
			Configure();
			OnFinishedLoading();
		}

		MapPolygonLayer::MapPolygonLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container, bool notFinished) : PolygonLayer(featureSet, container, nullptr)
		{
			Configure();
			if (notFinished == false)
			{
				OnFinishedLoading();
			}
		}

		void MapPolygonLayer::Configure()
		{
			ChunkSize = 25000;
		}

		void MapPolygonLayer::Clear(List<Rectangle^> ^rectangles, Color ^color)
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

		bool MapPolygonLayer::CreateLayerFromSelectedFeatures([System::Runtime::InteropServices::Out] IFeatureLayer ^%result)
		{
			MapPolygonLayer ^temp;
			bool resultOk = CreateLayerFromSelectedFeatures(temp);
			result = temp;
			return resultOk;
		}

		bool MapPolygonLayer::CreateLayerFromSelectedFeatures([System::Runtime::InteropServices::Out] MapPolygonLayer ^%result)
		{
			result = nullptr;
			if (SelectedFeatures->Count == 0)
			{
				return false;
			}
			FeatureSet ^fs = SelectedFeatures::ToFeatureSet();
			result = gcnew MapPolygonLayer(fs);
			return true;
		}

		void MapPolygonLayer::DrawFeatures(MapArgs ^args, List<IFeature^> ^features, List<Rectangle^> ^clipRectangles, bool useChunks)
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
					FinishDrawing();
					OnBufferChanged(clipRectangles);
					System::Windows::Forms::Application::DoEvents();
					//this.StartDrawing();
				}
			}

		}

		void MapPolygonLayer::DrawRegions(MapArgs ^args, List<IEnvelope^> ^regions)
		{
			List<IFeature^> ^drawList = gcnew List<IFeature^>();

			for each (IEnvelope ^region in regions)
			{
				if (region != nullptr)
				{
					// Use union to prevent duplicate entries.  Duplicates play havoc with filling polygons.
					drawList = drawList->Union(DataSet->Select(region))->ToList();
				}
			}

			List<Rectangle^> ^clipRects = args->ProjToPixel(regions);
			DrawFeatures(args, drawList, clipRects, true);
		}

		void MapPolygonLayer::FinishDrawing()
		{
			if (_stencil != nullptr && _stencil != _backBuffer)
			{
				delete _stencil;
			}
			_stencil = _backBuffer;
		}

		void MapPolygonLayer::StartDrawing(bool preserve)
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

		Image ^MapPolygonLayer::BackBuffer::get()
		{
			return _backBuffer;
		}

		void MapPolygonLayer::BackBuffer::set(Image ^value)
		{
			_backBuffer = value;
		}

		Image ^MapPolygonLayer::Buffer::get()
		{
			return _stencil;
		}

		void MapPolygonLayer::Buffer::set(Image ^value)
		{
			_stencil = value;
		}

		IEnvelope ^MapPolygonLayer::BufferEnvelope::get()
		{
			return _bufferExtent;
		}

		void MapPolygonLayer::BufferEnvelope::set(IEnvelope ^value)
		{
			_bufferExtent = value;
		}

		Rectangle ^MapPolygonLayer::BufferRectangle::get()
		{
			return _bufferRectangle;
		}

		void MapPolygonLayer::BufferRectangle::set(Rectangle ^value)
		{
			_bufferRectangle = value;
		}

		IMapLabelLayer ^MapPolygonLayer::LabelLayer::get()
		{
			return dynamic_cast<IMapLabelLayer^>(PolygonLayer::LabelLayer);
		}

		void MapPolygonLayer::LabelLayer::set(IMapLabelLayer ^value)
		{
			PolygonLayer::LabelLayer = value;
		}

		void MapPolygonLayer::OnBufferChanged(List<Rectangle^> ^clipRectangles)
		{
			if (BufferChanged != nullptr)
			{
				ClipArgs ^e = gcnew ClipArgs(clipRectangles);
				BufferChanged(this, e);
			}
		}

		void MapPolygonLayer::OnCreateLabels()
		{
			LabelLayer = gcnew MapLabelLayer(this);
		}

		void MapPolygonLayer::OnStartDrawing()
		{

		}

		void MapPolygonLayer::DrawFeatures(MapArgs ^e, IEnumerable<IFeature^> ^features)
		{

			List<GraphicsPath^> ^fillPaths;
			List<GraphicsPath^> ^borderPaths;
			Stopwatch ^sw = gcnew Stopwatch();
			sw->Start();
			// First, use the coordinates to build the drawing paths
			BuildPaths(e, features, fillPaths, borderPaths);
			// Next draw all the paths using the various category symbols.
			DrawPaths(e, fillPaths, borderPaths);
			sw->Stop();
			Debug::WriteLine("Drawing time: " + sw->ElapsedMilliseconds);
			for each (GraphicsPath ^path in fillPaths)
			{
				delete path;
			}
			for each (GraphicsPath ^path in borderPaths)
			{
				delete path;
			}
		}

		void MapPolygonLayer::DrawPaths(MapArgs ^e, IList<GraphicsPath^> ^fillPaths, IList<GraphicsPath^> ^borderPaths)
		{
			Graphics ^g = (e->Device != nullptr) ? e->Device : Graphics::FromImage(_backBuffer);
			int numCategories = Symbology::Categories->Count;

			for (int selectState = 0; selectState < 2; selectState++)
			{
				int iCategory = 0;
				for each (IPolygonCategory ^category in Symbology::Categories)
				{
					IEnvelope ^catBounds;
					if (CategoryExtents->Keys->Contains(category))
					{
						catBounds = CategoryExtents[category];
					}
					else
					{
						catBounds = CalculateCategoryExtent(category);
					}
					if (catBounds == nullptr)
					{
						catBounds = Envelope;
					}
					RectangleF ^bounds = gcnew RectangleF();
					bounds->X = Convert::ToSingle((catBounds->X - e->MinX) * e->Dx);
					bounds->Y = Convert::ToSingle((e->MaxY - catBounds->Maximum.Y) * e->Dy);
					float r = Convert::ToSingle((catBounds->Right() - e->MinX) * e->Dx);
					bounds->Width = r - bounds->X;
					float b = Convert::ToSingle((e->MaxY - catBounds->Bottom()) * e->Dy);
					bounds->Height = b - bounds->Y;

					int index = selectState * numCategories + iCategory;
					// Define the symbology based on the category and selection state
					IPolygonSymbolizer ^ps = category->Symbolizer;
					if (selectState == Selected)
					{
						ps = category->SelectionSymbolizer;
					}
					if (ps->Smoothing)
					{
						g->SmoothingMode = SmoothingMode::AntiAlias;
					}
					else
					{
						g->SmoothingMode = SmoothingMode::None;
					}

					for each (IPattern ^pattern in ps->Patterns)
					{
						IGradientPattern ^gp = dynamic_cast<IGradientPattern^>(pattern);
						if (gp != nullptr)
						{
							gp->Bounds = bounds;
						}

						pattern->FillPath(g, fillPaths[index]);
					}

					double scale = 1;
					if (ps->ScaleMode == ScaleModes::Geographic)
					{
						scale = e->ImageRectangle->Width / e->GeographicExtents->Width;
					}
					for each (IPattern ^pattern in ps->Patterns)
					{
						if (pattern->UseOutline)
						{
							pattern->DrawPath(g, borderPaths[index], scale);
						}
					}



					iCategory++;
				} // category
			} // selectState


			for (int i = 0; i < Symbology::Categories->Count; i++)
			{
				fillPaths[i]->Dispose();
				borderPaths[i]->Dispose();
			}
			if (e->Device == nullptr)
			{
				delete g;
			}
		}

		void MapPolygonLayer::BuildPaths(MapArgs ^e, IEnumerable<IFeature^> ^features, List<GraphicsPath^> ^%fillPaths, List<GraphicsPath^> ^%borderPaths)
		{
			fillPaths = gcnew List<GraphicsPath^>();
			borderPaths = gcnew List<GraphicsPath^>();
			IEnvelope ^drawExtents = e->PixelToProj(_drawingBounds);
			for (int selectState = 0; selectState < 2; selectState++)
			{
				for each (IPolygonCategory ^category in Symbology::Categories)
				{

					// Determine the subset of the specified features that are visible and match the category
					IPolygonCategory ^polygonCategory = category;
					int i = selectState;
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
					Func<IDrawnState^, bool> ^isMember = (state) =>
					{
						return state->SchemeCategory == polygonCategory && state::IsVisible && state->IsSelected == (i == 1);
					};

					auto drawnFeatures = from feature in features where isMember(DrawingFilter[feature]) select feature;


					GraphicsPath ^fillPath = gcnew GraphicsPath();
					GraphicsPath ^borderPath = gcnew GraphicsPath();
					for each (IFeature ^f in drawnFeatures)
					{

						if (drawExtents->Contains(f->Envelope))
						{
							// This optimization only works if we are zoomed out far enough
							// that the whole linestring fits in the short integer
							// drawing window.  Otherwise, we need to crop the line.
							// FastBuildLine(graphPath, f, minX, maxY, dx, dy);
							BuildPolygon(f, fillPath, borderPath, e, false);
						}
						else
						{
							BuildPolygon(f, fillPath, borderPath, e, true);
						}
					}
					fillPath->FillMode = FillMode::Winding;
					fillPaths->Add(fillPath);
					borderPaths->Add(borderPath);
				}
			}
		}

		void MapPolygonLayer::BuildPolygon(IFeature ^f, GraphicsPath ^fillPath, GraphicsPath ^borderPath, MapArgs ^args, bool clip)
		{
			double minX = args->MinX;
			double maxY = args->MaxY;
			double dx = args->Dx;
			double dy = args->Dy;
			array<array<double>^> ^vertices = f->ParentFeatureSet.Vertices;
			ShapeRange ^shpx = f->ShapeIndex;
			for (int prt = 0; prt < f->ShapeIndex.Parts->Count; prt++)
			{
				PartRange ^prtx = shpx->Parts[prt];
				int start = prtx->StartIndex;
				int end = prtx->EndIndex;
				List<array<double>^> ^points = gcnew List<array<double>^>();

				for (int i = start; i <= end; i++)
				{
					array<double> ^pt = gcnew array<double>(2);
					pt[X] = (vertices[i][0] - minX) * dx;
					pt[Y] = (maxY - vertices[i][1]) * dy;
					points->Add(pt);
				}
				if (clip)
				{
					points = SoutherlandHodgman::Clip(points);
				}
				List<System::Drawing::Point^> ^intPoints = DuplicationPreventer::Clean(points);
				if (intPoints->Count < 2)
				{
					points->Clear();
					continue;
				}
				System::Drawing::Point ^previousPoint = intPoints[intPoints->Count - 1];
				borderPath->StartFigure();
				fillPath->StartFigure();

				array<System::Drawing::Point^> ^pointArray = intPoints->ToArray();

				borderPath->AddLines(pointArray);
				fillPath->AddLines(pointArray);
				points->Clear();

				if (prtx->Holes == nullptr || prtx->Holes->Count <= 0)
				{
					continue;
				}
				List<System::Drawing::Point^> ^tail = gcnew List<System::Drawing::Point^>();
				for (int hole = 0; hole < prtx->Holes->Count; hole++)
				{



					start = prtx->Holes[hole].StartIndex;
					end = prtx->Holes[hole].EndIndex;
					for (int i = start; i <= end; i++)
					{
						array<double> ^pt = gcnew array<double>(2);
						pt[X] = (vertices[i][0] - minX) * dx;
						pt[Y] = (maxY - vertices[i][1]) * dy;
						points->Add(pt);
					}
					if (clip)
					{
						points = SoutherlandHodgman::Clip(points);
					}
					intPoints = DuplicationPreventer::Clean(points);
					if (intPoints->Count < 2)
					{
						points->Clear();
						continue;
					}
					tail->Add(previousPoint);
					previousPoint = intPoints[intPoints->Count - 1];
					array<System::Drawing::Point^> ^holePointArray = intPoints->ToArray();
					borderPath->StartFigure(); // disconnect border only
					borderPath->AddLines(holePointArray);
					fillPath->AddLines(holePointArray);
					points->Clear();
				}

				if (tail->Count > 1) // The tail is unnecessary with only 1 point because the fill polygons are already connected
				{
					tail->Reverse(); // the tail is the magic that allows holes to not be filled.
					array<System::Drawing::Point^> ^tailArray = tail->ToArray();
					fillPath->AddLines(tailArray);
				}

				fillPath->CloseFigure(); // Close the figure
			}


		}
	}
}
