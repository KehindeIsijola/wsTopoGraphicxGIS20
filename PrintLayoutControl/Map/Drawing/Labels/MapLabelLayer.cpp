#include "MapLabelLayer.h"
#include "../Vectors/ClipArgs.h"
#include "../MapArgs.h"
#include "../Vectors/IMapFeatureLayer.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Linq;
using namespace System::Data;
using namespace System::ComponentModel;
namespace Point = TopoGraphicxGIS::Geometries::Point;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapLabelLayer::MapLabelLayer()
		{
			Configure();
		}

		MapLabelLayer::MapLabelLayer(IFeatureSet ^inFeatureSet) : LabelLayer(inFeatureSet)
		{
			Configure();
		}

		MapLabelLayer::MapLabelLayer(IFeatureLayer ^inFeatureLayer) : LabelLayer(inFeatureLayer)
		{
			Configure();
		}

		void MapLabelLayer::Configure()
		{
			ExistingLabels = gcnew List<RectangleF^>();
			_chunkSize = 10000;

		}

		void MapLabelLayer::Clear(List<Rectangle^> ^rectangles, Color ^color)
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

		void MapLabelLayer::DrawRegions(MapArgs ^args, List<IEnvelope^> ^regions)
		{
			if (FeatureSet == nullptr)
			{
				return;
			}
			// First determine the number of features we are talking about based on region.
			List<IFeature^> ^drawList = gcnew List<IFeature^>();
			for each (IEnvelope ^region in regions)
			{
				if (region != nullptr)
				{
					// We need to consider labels that go off the screen.  figure a region
					// that is larger.
					IEnvelope ^r = region->Copy();
					r->ExpandBy(region->Width, region->Height);
					// Use union to prevent duplicates.  No sense in drawing more than we have to.
					drawList = drawList->Union(FeatureSet->Select(r))->ToList();
				}
			}
			List<Rectangle^> ^clipRects = args->ProjToPixel(regions);
			DrawFeatures(args, drawList, clipRects, true);
		}

		void MapLabelLayer::DrawFeatures(MapArgs ^args, List<IFeature^> ^features, List<Rectangle^> ^clipRectangles, bool useChunks)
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
				  //  FinishDrawing();
					OnBufferChanged(clipRectangles);
					System::Windows::Forms::Application::DoEvents();
					//this.StartDrawing();
				}
			}
		}

		void MapLabelLayer::DrawFeatures(MapArgs ^e, IEnumerable<IFeature^> ^features)
		{
			Graphics ^g = (e->Device != nullptr) ? e->Device : Graphics::FromImage(_backBuffer);

			// Only draw features that are currently visible.

			if (DrawnStates == nullptr)
			{
				CreateLabels();
			}
			Dictionary<IFeature^, LabelDrawState^> ^drawStates = DrawnStates;
			if (drawStates == nullptr)
			{
				return;
			}
			//Sets the graphics objects smoothing modes
			g->TextRenderingHint = System::Drawing->Text->TextRenderingHint.AntiAlias;
			g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
			FeatureTypes ^type = features->First().FeatureType;
			for each (ILabelCategory ^category in Symbology::Categories)
			{
				auto cat = category; // prevent access to unmodified closure problems
				List<IFeature^> ^catFeatures = (from feature in features where drawStates->ContainsKey(feature) && drawStates[feature]->Category == cat select feature)->ToList();
				// Now that we are restricted to a certain category, we can look at
				// priority
				if (category->Symbolizer.PriorityField != "FID")
				{
					Feature->ComparisonField = cat->Symbolizer.PriorityField;
					catFeatures->Sort();
					// When preventing collisions, we want to do high priority first.
					// otherwise, do high priority last.
					if (cat->Symbolizer.PreventCollisions)
					{
						if (!cat->Symbolizer.PrioritizeLowValues)
						{
							catFeatures->Reverse();
						}
					}
					else
					{
						if (cat->Symbolizer.PrioritizeLowValues)
						{
							catFeatures->Reverse();
						}
					}

				}
				for each (IFeature ^feature in catFeatures)
				{
					switch (type)
					{
						case FeatureTypes::Polygon:
							DrawPolygonFeature(e, g, feature, drawStates[feature]->Category, drawStates[feature]->Selected, ExistingLabels);
							break;
						case FeatureTypes::Line:
							DrawLineFeature(e, g, feature, drawStates[feature]->Category, drawStates[feature]->Selected, ExistingLabels);
							break;
						case FeatureTypes::Point:
							DrawPointFeature(e, g, feature, drawStates[feature]->Category, drawStates[feature]->Selected, ExistingLabels);
							break;

					}

				}
			}


			if (e->Device == nullptr)
			{
				delete g;
			}
		}

		bool MapLabelLayer::Collides(RectangleF ^rectangle, IEnumerable<RectangleF^> ^drawnRectangles)
		{
			for each (RectangleF ^drawnRectangle in drawnRectangles)
			{
				if (rectangle->IntersectsWith(drawnRectangle))
				{
					return true;
				}
			}
			return false;
		}

		void MapLabelLayer::DrawPolygonFeature(MapArgs ^e, Graphics ^g, IFeature ^f, ILabelCategory ^category, bool selected, List<RectangleF^> ^existingLabels)
		{
			ILabelSymbolizer ^symb = category->Symbolizer;
			if (selected)
			{
				symb = category->SelectionSymbolizer;
			}

			//Gets the features text and calculate the label size
			String ^txt = GetLabelText(f, category);
			if (txt == nullptr)
			{
				return;
			}
			SizeF ^labelSize = g->MeasureString(txt, symb->GetFont());

			if (f->NumGeometries == 1)
			{
				RectangleF ^labelBounds = PlacePolygonLabel(f->BasicGeometry, e, labelSize, symb);
				CollisionDraw(txt, g, symb, e, labelBounds, existingLabels);
			}
			else
			{
				if (symb->LabelParts == LabelParts::LabelAllParts)
				{
					for (int n = 0; n < f->NumGeometries; n++)
					{
						RectangleF ^labelBounds = PlacePolygonLabel(f->GetBasicGeometryN(n), e, labelSize, symb);
						CollisionDraw(txt, g, symb, e, labelBounds, existingLabels);
					}
				}
				else
				{
					double largestArea = 0;
					IPolygon ^largest = nullptr;
					for (int n = 0; n < f->NumGeometries; n++)
					{
						IPolygon ^pg = dynamic_cast<IPolygon^>(Geometry::FromBasicGeometry(f->GetBasicGeometryN(n)));
						if (pg == nullptr)
						{
							continue;
						}
						double tempArea = pg->Area;
						if (largestArea < tempArea)
						{
							largestArea = tempArea;
							largest = pg;
						}
					}
					RectangleF ^labelBounds = PlacePolygonLabel(largest, e, labelSize, symb);
					CollisionDraw(txt, g, symb, e, labelBounds, existingLabels);
				}
			}

			//Depending on the labeling strategy we do diff things

		}

		void MapLabelLayer::CollisionDraw(String ^txt, Graphics ^g, ILabelSymbolizer ^symb, MapArgs ^e, RectangleF ^labelBounds, List<RectangleF^> ^existingLabels)
		{
			if (labelBounds == RectangleF::Empty || !e->ImageRectangle->IntersectsWith(labelBounds))
			{
				return;
			}
			if (symb->PreventCollisions)
			{
				if (!Collides(labelBounds, existingLabels))
				{
					DrawLabel(g, txt, labelBounds, symb);
					existingLabels->Add(labelBounds);
				}
			}
			else
			{
				DrawLabel(g, txt, labelBounds, symb);
			}
		}

		RectangleF ^MapLabelLayer::PlacePolygonLabel(IBasicGeometry ^geom, MapArgs ^e, SizeF ^labelSize, ILabelSymbolizer ^symb)
		{

			IPolygon ^pg = dynamic_cast<IPolygon^>(Geometry::FromBasicGeometry(geom));
			if (pg == nullptr)
			{
				return RectangleF::Empty;
			}
			Coordinate ^c;
			switch (symb->LabelMethod)
			{
				case LabelMethod::Centroid:
					c = pg->Centroid.Coordinates[0];
					break;
				case LabelMethod::InteriorPoint:
					c = pg->InteriorPoint.Coordinate;
					break;
				default:
					c = geom->Envelope.Center();
					break;
			}
			if (e->GeographicExtents->Contains(c) == false)
			{
				return RectangleF::Empty;
			}
			PointF ^adjustment = Position(symb, labelSize);
			float x = Convert::ToSingle((c->X - e->MinX) * e->Dx) + adjustment->X;
			float y = Convert::ToSingle((e->MaxY - c->Y) * e->Dy) + adjustment->Y;
			RectangleF ^result = gcnew RectangleF(x, y, labelSize->Width, labelSize->Height);
			return result;
		}

		void MapLabelLayer::DrawPointFeature(MapArgs ^e, Graphics ^g, IFeature ^f, ILabelCategory ^category, bool selected, List<RectangleF^> ^existingLabels)
		{
			ILabelSymbolizer ^symb = category->Symbolizer;
			if (selected)
			{
				symb = category->SelectionSymbolizer;
			}

			//Gets the features text and calculate the label size
			String ^txt = GetLabelText(f, category);
			if (txt == nullptr)
			{
				return;
			}
			SizeF ^labelSize = g->MeasureString(txt, symb->GetFont());

			//Depending on the labeling strategy we do diff things
			if (symb->LabelParts == LabelParts::LabelAllParts)
			{
				for (int n = 0; n < f->NumGeometries; n++)
				{
					RectangleF ^labelBounds = PlacePointLabel(f, e, labelSize, symb);
					CollisionDraw(txt, g, symb, e, labelBounds, existingLabels);
				}
			}
			else
			{
				RectangleF ^labelBounds = PlacePointLabel(f, e, labelSize, symb);
				CollisionDraw(txt, g, symb, e, labelBounds, existingLabels);

			}
		}

		RectangleF ^MapLabelLayer::PlacePointLabel(IBasicGeometry ^f, MapArgs ^e, SizeF ^labelSize, ILabelSymbolizer ^symb)
		{
			Coordinate ^c = f->GetBasicGeometryN(1).Coordinates[0];
			if (e->GeographicExtents->Contains(c) == false)
			{
				return RectangleF::Empty;
			}
			PointF ^adjustment = Position(symb, labelSize);
			float x = Convert::ToSingle((c->X - e->MinX) * e->Dx) + adjustment->X;
			float y = Convert::ToSingle((e->MaxY - c->Y) * e->Dy) + adjustment->Y;
			return gcnew RectangleF(x, y, labelSize->Width, labelSize->Height);
		}

		void MapLabelLayer::DrawLineFeature(MapArgs ^e, Graphics ^g, IFeature ^f, ILabelCategory ^category, bool selected, List<RectangleF^> ^existingLabels)
		{
			ILabelSymbolizer ^symb = category->Symbolizer;
			if (selected)
			{
				symb = category->SelectionSymbolizer;
			}

			//Gets the features text and calculate the label size
			String ^txt = GetLabelText(f, category);
			if (txt == nullptr)
			{
				return;
			}
			SizeF ^labelSize = g->MeasureString(txt, symb->GetFont());

			if (f->NumGeometries == 1)
			{
				RectangleF ^labelBounds = PlaceLineLabel(f->BasicGeometry, labelSize, e, symb);
				CollisionDraw(txt, g, symb, e, labelBounds, existingLabels);

			}
			else
			{
				//Depending on the labeling strategy we do diff things
				if (symb->LabelParts == LabelParts::LabelAllParts)
				{
					for (int n = 0; n < f->NumGeometries; n++)
					{
						RectangleF ^labelBounds = PlaceLineLabel(f->GetBasicGeometryN(n), labelSize, e, symb);
						CollisionDraw(txt, g, symb, e, labelBounds, existingLabels);

					}
				}
				else
				{
					double longestLine = 0;
					int longestIndex = 0;
					for (int n = 0; n < f->NumGeometries; n++)
					{
						ILineString ^ls = dynamic_cast<ILineString^>(f->GetBasicGeometryN(n));
						double tempLength = 0;
						if (ls != nullptr)
						{
							tempLength = ls->Length;
						}
						if (longestLine < tempLength)
						{
							longestLine = tempLength;
							longestIndex = n;
						}
					}
					RectangleF ^labelBounds = PlaceLineLabel(f->GetBasicGeometryN(longestIndex), labelSize, e, symb);
					CollisionDraw(txt, g, symb, e, labelBounds, existingLabels);

				}
			}



		}

		RectangleF ^MapLabelLayer::PlaceLineLabel(IBasicGeometry ^lineString, SizeF ^labelSize, MapArgs ^e, ILabelSymbolizer ^symb)
		{
			ILineString ^ls = dynamic_cast<ILineString^>(Geometry::FromBasicGeometry(lineString));
			if (ls == nullptr)
			{
				return RectangleF::Empty;
			}
			Coordinate ^c;
			if (symb->LabelMethod == LabelMethod::Centroid)
			{
				c = ls->Centroid.Coordinate;
			}
			else if (symb->LabelMethod == LabelMethod::InteriorPoint)
			{
				c = ls->InteriorPoint.Coordinate;
			}
			else
			{
				c = ls->Envelope.Center();
			}

			PointF ^adjustment = Position(symb, labelSize);
			float x = Convert::ToSingle((c->X - e->MinX) * e->Dx) + adjustment->X;
			float y = Convert::ToSingle((e->MaxY - c->Y) * e->Dy) + adjustment->Y;
			return gcnew RectangleF(x, y, labelSize->Width, labelSize->Height);
		}

		PointF ^MapLabelLayer::Position(ILabelSymbolizer ^symb, SizeF ^size)
		{
			ContentAlignment ^orientation = symb->Orientation;
			float x = symb->OffsetX;
			float y = -symb->OffsetY;
			switch (orientation)
			{
				case ContentAlignment::TopLeft:
					return gcnew PointF(-size->Width + x, -size->Height + y);
				case ContentAlignment::TopCenter:
					return gcnew PointF(-size->Width / 2 + x, -size->Height + y);
				case ContentAlignment::TopRight:
					return gcnew PointF(0 + x, -size->Height + y);
				case ContentAlignment::MiddleLeft:
					return gcnew PointF(-size->Width + x, -size->Height / 2 + y);
				case ContentAlignment::MiddleCenter:
					return gcnew PointF(-size->Width / 2 + x, -size->Height / 2 + y);
				case ContentAlignment::MiddleRight:
					return gcnew PointF(0 + x, -size->Height / 2 + y);
				case ContentAlignment::BottomLeft:
					return gcnew PointF(-size->Width + x, 0 + y);
				case ContentAlignment::BottomCenter:
					return gcnew PointF(-size->Width / 2 + x, 0 + y);
				case ContentAlignment::BottomRight:
					return gcnew PointF(0 + x, 0 + y);
			}
			return gcnew PointF(0,0);
		}

		void MapLabelLayer::DrawLabel(Graphics ^g, String ^labelText, RectangleF ^labelBounds, ILabelSymbolizer ^symb)
		{
			//Sets up the brushes and such for the labeling
			Brush ^foreBrush = gcnew SolidBrush(symb->FontColor);
			Font ^textFont = symb->GetFont();
			StringFormat ^format = gcnew StringFormat();
			format->Alignment = symb->Alignment;
			Pen ^borderPen = gcnew Pen(symb->BorderColor);
			Brush ^backBrush = gcnew SolidBrush(symb->BackColor);
			Brush ^haloBrush = gcnew SolidBrush(symb->HaloColor);
			Pen ^haloPen = gcnew Pen(symb->HaloColor);
			haloPen->Width = 2;
			haloPen->Alignment = System::Drawing::Drawing2D::PenAlignment::Outset;
			Brush ^shadowBrush = gcnew SolidBrush(symb->DropShadowColor);

			//Text graphics path
			System::Drawing::Drawing2D::GraphicsPath ^gp = gcnew System::Drawing::Drawing2D::GraphicsPath();
			gp->AddString(labelText, textFont->FontFamily, safe_cast<int>(textFont->Style), textFont->SizeInPoints * 96.0F / 72.0F, labelBounds, format);

			//Draws the text outline
			if (symb->BackColorEnabled && symb->BackColor != Color::Transparent)
			{
				if (symb->FontColor == Color::Transparent)
				{
					System::Drawing::Drawing2D::GraphicsPath ^backgroundGP = gcnew System::Drawing::Drawing2D::GraphicsPath();
					backgroundGP->AddRectangle(labelBounds);
					backgroundGP->FillMode = System::Drawing::Drawing2D::FillMode::Alternate;
					backgroundGP->AddPath(gp, true);
					g->FillPath(backBrush, backgroundGP);
					delete backgroundGP;
				}
				else
				{
					g->FillRectangle(backBrush, labelBounds);
				}
			}

			//Draws the border if its enabled
			if (symb->BorderVisible && symb->BorderColor != Color::Transparent)
			{
				g->DrawRectangle(borderPen, labelBounds->X, labelBounds->Y, labelBounds->Width, labelBounds->Height);
			}

			//Draws the drop shadow                      
			if (symb->DropShadowEnabled && symb->DropShadowColor != Color::Transparent)
			{
				System::Drawing::Drawing2D::Matrix ^gpTrans = gcnew System::Drawing::Drawing2D::Matrix();
				gpTrans->Translate(symb->DropShadowPixelOffset.X, symb->DropShadowPixelOffset.Y);
				gp->Transform(gpTrans);
				g->FillPath(shadowBrush, gp);
				gpTrans = gcnew System::Drawing::Drawing2D::Matrix();
				gpTrans->Translate(-symb->DropShadowPixelOffset.X, -symb->DropShadowPixelOffset.Y);
				gp->Transform(gpTrans);
			}

			//Draws the text halo
			if (symb->HaloEnabled && symb->HaloColor != Color::Transparent)
			{
				g->DrawPath(haloPen, gp);
			}

			//Draws the text if its not transparent
			if (symb->FontColor != Color::Transparent)
			{
				g->FillPath(foreBrush, gp);
			}

			//Cleans up the rest of the drawing objects
			delete shadowBrush;
			delete borderPen;
			delete foreBrush;
			delete backBrush;
			delete haloBrush;
			delete haloPen;
		}

		String ^MapLabelLayer::GetLabelText(IFeature ^feature, ILabelCategory ^category)
		{
			String ^result = category->Expression;
			if (result != nullptr)
			{
				for each (DataColumn ^dc in feature->DataRow.Table->Columns)
				{
					result = result->Replace("[" + dc->ColumnName + "]", feature->DataRow[dc->ColumnName].ToString());
				}
			}
			return result;
		}

		void MapLabelLayer::FinishDrawing()
		{
			OnFinishDrawing();
			if (_stencil != nullptr && _stencil != _backBuffer)
			{
				delete _stencil;
			}
			_stencil = _backBuffer;
			FeatureLayer->Invalidate();
		}

		void MapLabelLayer::StartDrawing(bool preserve)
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

		Image ^MapLabelLayer::BackBuffer::get()
		{
			return _backBuffer;
		}

		void MapLabelLayer::BackBuffer::set(Image ^value)
		{
			_backBuffer = value;
		}

		Image ^MapLabelLayer::Buffer::get()
		{
			return _stencil;
		}

		void MapLabelLayer::Buffer::set(Image ^value)
		{
			_stencil = value;
		}

		IEnvelope ^MapLabelLayer::BufferEnvelope::get()
		{
			return _bufferExtent;
		}

		void MapLabelLayer::BufferEnvelope::set(IEnvelope ^value)
		{
			_bufferExtent = value;
		}

		Rectangle ^MapLabelLayer::BufferRectangle::get()
		{
			return _bufferRectangle;
		}

		void MapLabelLayer::BufferRectangle::set(Rectangle ^value)
		{
			_bufferRectangle = value;
		}

		int MapLabelLayer::ChunkSize::get()
		{
			return _chunkSize;
		}

		void MapLabelLayer::ChunkSize::set(int value)
		{
			_chunkSize = value;
		}

		IMapFeatureLayer ^MapLabelLayer::FeatureLayer::get()
		{
			return dynamic_cast<IMapFeatureLayer^>(LabelLayer::FeatureLayer);
		}

		void MapLabelLayer::FeatureLayer::set(IMapFeatureLayer ^value)
		{
			LabelLayer::FeatureLayer = value;
		}

		bool MapLabelLayer::IsInitialized::get()
		{
			return _isInitialized;
		}

		void MapLabelLayer::IsInitialized::set(bool value)
		{
			_isInitialized = value;
		}

		void MapLabelLayer::OnBufferChanged(List<Rectangle^> ^clipRectangles)
		{
			if (BufferChanged != nullptr)
			{
				ClipArgs ^e = gcnew ClipArgs(clipRectangles);
				BufferChanged(this, e);
			}
		}

		void MapLabelLayer::OnFinishDrawing()
		{
		}

		void MapLabelLayer::OnStartDrawing()
		{

		}
	}
}
