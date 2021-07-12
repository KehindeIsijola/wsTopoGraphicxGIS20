#include "Map.h"
#include "C:/TopoGraphicxGIS20/Geometries/Envelope.h"


using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Imaging;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
//using namespace TopoGraphicxGIS::Serialization;
//namespace Point = System::Drawing::Point;

namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapControl::MapControl()
		{
			InitializeComponent();
			Configure();
		}

		void MapControl::OnLoad(EventArgs ^e)
		{
			if (ParentForm != nullptr)
			{
				ParentForm->ResizeEnd += this->ParentForm_ResizeEnd;
			}
		}

		void MapControl::ParentForm_ResizeEnd(Object ^sender, EventArgs ^e)
		{
			if (MapFrame != nullptr)
			{
				MapFrame->ResetExtents();
			}
		}

		void MapControl::Configure()
		{
			
			Mapframe = MapFrame(this, gcnew Envelope(-180, 180, -90, 90));


			_resizing = false;

			_basicFunctions = gcnew Dictionary<String^, IMapFunction^>
			{
				{"Pan", gcnew PanFunction(this)},
				{"Zoom", gcnew ZoomFunction(this)}
			};
			SelectFunction ^s = gcnew SelectFunction(this);
			_basicFunctions->Add("Select", s);
			_basicFunctions->Add("ClickZoom", gcnew ClickZoomFunction(this));
			_basicFunctions->Add("LabelSelect", gcnew LabelSelectFunction(this));
			_basicFunctions->Add("Info", gcnew IdentifyFunction(this));
			_collisionDetection = false;
			CursorMode = ToolModes::Pan;

		}

		void MapControl::GeoMapFrameItemChanged(Object ^sender, EventArgs ^e)
		{

			Invalidate();
		}

		void MapControl::GeoMapFrameUpdateMap(Object ^sender, EventArgs ^e)
		{
			Invalidate();
		}

		void MapControl::GeoMapFrameScreenUpdated(Object ^sender, EventArgs ^e)
		{
			Invalidate();
		}

		bool MapControl::ClearSelection(Geometries::Envelope ^affectedArea)
		{
			affectedArea = gcnew Geometries::Envelope();
			if (MapFrame == nullptr)
			{
				return false;
			}
			return MapFrame->ClearSelection(affectedArea);
		}

		bool MapControl::Select(Geometries::Envelope tolerant, Geometries::Envelope strict, SelectionModes mode, /*[System::Runtime::InteropServices::Out]*/ Geometries::Envelope ^affectedArea)
		{
			affectedArea = gcnew Geometries::Envelope();
			if (Mapframe == nullptr)
			{
				return false;
			}
			return MapFrame::Select(tolerant, strict, mode, affectedArea);

		}

		bool MapControl::InvertSelection(Geometries::Envelope tolerant, Geometries::Envelope strict, SelectionModes mode, /*[System::Runtime::InteropServices::Out]*/ Geometries::Envelope ^affectedArea)
		{
			affectedArea = gcnew Geometries::Envelope();
			if (MapFrame == nullptr)
			{
				return false;
			}
			return MapFrame->InvertSelection(tolerant, strict, mode, affectedArea);

		}

		bool MapControl::UnSelect(Geometries::Envelope tolerant, Geometries::Envelope strict, SelectionModes mode, /*[System::Runtime::InteropServices::Out]*/ Geometries::Envelope ^affectedArea)
		{
			affectedArea = gcnew Geometries::Envelope();
			if (MapFrame == nullptr)
			{
				return false;
			}
			return MapFrame->UnSelect(tolerant, strict, mode, affectedArea);

		}

		void MapControl::OpenLayer()
		{
			List<IDataSet^> ^sets = Components::DataManager::DefaultDataManager::OpenFiles();
			if (sets == nullptr || sets->Count == 0)
			{
				return;
			}
			for each (IDataSet ^set in sets)
			{
				if (set == nullptr)
				{
					return;
				}

				IFeatureSet ^fs = dynamic_cast<IFeatureSet^>(set);
				if (fs != nullptr)
				{
					Layers->Add(fs);
					continue;
				}
				IImageData ^id = dynamic_cast<IImageData^>(set);
				if (id != nullptr)
				{
					Layers->Add(id);
					continue;
				}
				IRaster ^r = dynamic_cast<IRaster^>(set);
				if (r != nullptr)
				{
					Layers->Add(r);
					Extents = r->Bounds.Envelope;
					continue;
				}

			}



		}

		void MapControl::Print(Graphics ^device, System::Drawing::Rectangle ^targetRectangle)
		{
			MapFrame->Print(device, targetRectangle);
		}

		void MapControl::Print(Graphics ^device, System::Drawing::Rectangle ^targetRectangle, Geometries::Envelope ^targetEnvelope)
		{
			Mapframe->Print(device, targetRectangle, targetEnvelope);
		}

		void MapControl::ResetBuffer()
		{
			_geoMapFrame->ResetBuffer();
		}

		void MapControl::SaveLayer()
		{
			MapPointLayer ^gp = dynamic_cast<MapPointLayer^>(_geoMapFrame->Layers[0]);
			if (gp == nullptr)
			{
				MessageBox::Show("Ensure that the top layer is the point layer you wish to save.");
				return;
			}

			SaveFileDialog ^sfd = gcnew SaveFileDialog();
			sfd->Filter = "Shapefiles (*.shp)|*.shp";
			if (sfd->ShowDialog(this) != DialogResult::OK)
			{
				return;
			}

			gp->DataSet.SaveAs(sfd->FileName, false);
		}

		void MapControl::ZoomToMaxExtent()
		{
			Extents = Envelope;
		}

		bool MapControl::SelectionEnabled::get()
		{
			if (MapFrame == nullptr)
			{
				return false;
			}
			return MapFrame->SelectionEnabled;
		}

		void MapControl::SelectionEnabled::set(bool value)
		{
			if (MapFrame == nullptr)
			{
				return;
			}
			MapFrame->SelectionEnabled = value;

		}

		bool MapControl::CollectAfterDraw::get()
		{
			return _collectAfterDraw;
		}

		void MapControl::CollectAfterDraw::set(bool value)
		{
			_collectAfterDraw = value;
		}

		Dictionary<String^, IMapFunction^> ^MapControl::MapTools::get()
		{
			return _basicFunctions;
		}

		void MapControl::MapTools::set(Dictionary<String^, IMapFunction^> ^value)
		{
			_basicFunctions = value;
		}

		ToolModes ^MapControl::CursorMode::get()
		{
			return _geoToolMode;
		}

		void MapControl::CursorMode::set(ToolModes ^value)
		{
			_geoToolMode = value;
			switch (_geoToolMode)
			{
				case ToolModes::Info:
					Cursor = Cursors::Cross;
					break;
				case ToolModes::Label:
					Cursor = Cursors::IBeam;
					break;
				case ToolModes::None:
					Cursor = Cursors::Arrow;
					break;
				case ToolModes::Pan:
					Cursor = Cursors::SizeAll;
					break;
				case ToolModes->Select:
					Cursor = Cursors::Hand;
					break;
				case ToolModes::Zoom:
					Cursor = Cursors::Arrow;
					break;
			}
			for each (IMapFunction ^gt in MapTools->Values)
			{
				gt->Deactivate();
				if (_geoToolMode == ToolModes::None)
				{
					continue;
				}
				ZoomFunction ^zf = dynamic_cast<ZoomFunction^>(gt);
				if (zf != nullptr)
				{
					zf->Activate();
					continue;
				}
				if (_geoToolMode == ToolModes::Pan)
				{
					PanFunction ^pf = dynamic_cast<PanFunction^>(gt);
					if (pf != nullptr)
					{
						pf->Activate();
						continue;
					}
				}
				if (_geoToolMode == ToolModes::Info)
				{
					IdentifyFunction ^idF = dynamic_cast<IdentifyFunction^>(gt);
					if (idF != nullptr)
					{
						idF->Activate();
						continue;
					}
				}
				if (_geoToolMode == ToolModes->Select)
				{
					SelectFunction ^sf = dynamic_cast<SelectFunction^>(gt);
					if (sf != nullptr)
					{
						sf->Activate();
						continue;
					}
				}
				if (_geoToolMode == ToolModes::Label)
				{
					LabelSelectFunction ^ls = dynamic_cast<LabelSelectFunction^>(gt);
					if (ls != nullptr)
					{
						ls->Activate();
						continue;
					}
				}
				if (_geoToolMode == ToolModes::Zoom)
				{
					ClickZoomFunction ^cls = dynamic_cast<ClickZoomFunction^>(gt);
					if (cls != nullptr)
					{
						cls->Activate();
						continue;
					}
				}
			}
		}

		Image ^MapControl::BufferedImage::get()
		{
			return _geoMapFrame->BufferImage;
		}

		void MapControl::BufferedImage::set(Image ^value)
		{
			_geoMapFrame->BufferImage = value;
		}

		bool MapControl::CollisionDetection::get()
		{
			return _collisionDetection;
		}

		void MapControl::CollisionDetection::set(bool value)
		{
			_collisionDetection = true;
		}

		Envelope ^MapControl::Envelope::get()
		{
			return _geoMapFrame->Envelope;
		}

		Envelope ^MapControl::Extents::get()
		{
			return _geoMapFrame->ViewExtents;
		}

		void MapControl::Extents::set(Geometries::Envelope ^value)
		{
			Geometries::Envelope ^ext = value->Copy();
			if (_geoMapFrame->ExtendBuffer)
			{
				ext->ExpandBy(ext->Width, ext->Height);
			}
			_geoMapFrame->Extents = ext;


			Invalidate();
		}

		bool MapControl::ExtendBuffer::get()
		{
			return MapFrame->ExtendBuffer;
		}

		void MapControl::ExtendBuffer::set(bool value)
		{
			MapFrame->ExtendBuffer = value;
		}

		MapFrame ^MapControl::Mapframe::get()
		{
			return _geoMapFrame;
		}

		void MapControl::Mapframe::set(MapFrame ^value)
		{
			OnExcludeMapFrame(_geoMapFrame);
			_geoMapFrame = value;
			OnIncludeMapFrame(_geoMapFrame);
			MapFrame->ResetBuffer();
			Invalidate();
		}

		void MapControl::OnExcludeMapFrame(IMapFrame ^mapFrame)
		{
			if (mapFrame == nullptr)
			{
				return;
			}
			mapFrame->UpdateMap -= GeoMapFrameUpdateMap;
			mapFrame->ScreenUpdated -= GeoMapFrameScreenUpdated;
			mapFrame->ItemChanged -= GeoMapFrameItemChanged;
			mapFrame->BufferChanged -= _geoMapFrame_BufferChanged;
			mapFrame->SelectionChanging -= _geoMapFrame_SelectionChanging;
			mapFrame->SelectionChanged -= _geoMapFrame_SelectionChanged;
			if (Legend != nullptr)
			{
				Legend->RemoveMapFrame(mapFrame, true);
			}
		}

		void MapControl::OnIncludeMapFrame(IMapFrame ^mapFrame)
		{
			if (mapFrame == nullptr)
			{
				if (Legend == nullptr)
				{
					return;
				}
				Legend->RefreshNodes();
				return;
			}
			mapFrame->Parent = this;
			mapFrame->UpdateMap += GeoMapFrameUpdateMap;
			mapFrame->ScreenUpdated += GeoMapFrameScreenUpdated;
			mapFrame->ItemChanged += GeoMapFrameItemChanged;
			mapFrame->BufferChanged += _geoMapFrame_BufferChanged;
			mapFrame->SelectionChanging += _geoMapFrame_SelectionChanging;
			mapFrame->SelectionChanged += _geoMapFrame_SelectionChanged;
			if (Legend == nullptr)
			{
				return;
			}
			Legend->AddMapFrame(mapFrame);

		}

		void MapControl::_geoMapFrame_SelectionChanged(Object ^sender, EventArgs ^e)
		{
			OnSelectionChanged();
		}

		void MapControl::_geoMapFrame_SelectionChanging(Object ^sender, FeatureLayerSelectionEventArgs ^e)
		{
			OnSelectionChanging(sender, e);
		}

		void MapControl::OnSelectionChanging(Object ^sender, FeatureLayerSelectionEventArgs ^e)
		{
			SelectionChanging(sender, e);
		}

		void MapControl::OnSelectionChanged()
		{
			SelectionChanged(this, gcnew EventArgs());
		}

		void MapControl::_geoMapFrame_BufferChanged(Object ^sender, ClipArgs ^e)
		{
			Rectangle ^view = Mapframe->View;
			for each (Rectangle ^clip in e->ClipRectangles)
			{
				if (clip->IsEmpty == false)
				{
					Rectangle mapClip = Rectangle(clip->X - view->X, clip->Y - view->Y, clip->Width, clip->Height);
					Invalidate(mapClip);
				}
			}
		}

		IMapLayerCollection ^MapControl::Layers::get()
		{
			if (_geoMapFrame != nullptr)
			{
				return _geoMapFrame->Layers;
			}
			return nullptr;
		}

		ILegend ^MapControl::Legend::get()
		{
			return _legend;
		}

		void MapControl::Legend::set(ILegend ^value)
		{
			_legend = value;
			if (_legend != nullptr)
			{
				_legend->AddMapFrame(_geoMapFrame);
			}
		}

		IFrame ^MapControl::IBasicMap_MapFrame::get()
		{
			return _geoMapFrame;
		}

		IProgressHandler ^MapControl::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void MapControl::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
		}

		void MapControl::OnPaintBackground(PaintEventArgs ^e)
		{
			//base.OnPaintBackground(e);
		}

		void MapControl::OnPaint(PaintEventArgs ^e)
		{
			if (_geoMapFrame->IsPanning)
			{
				return;
			}

			System::Drawing::Rectangle ^clip = e->ClipRectangle;
			if (clip->IsEmpty)
			{
				clip = ClientRectangle;
			}
			Bitmap ^stencil = gcnew Bitmap(clip->Width, clip->Height, PixelFormat::Format32bppArgb);
			Graphics ^g = Graphics::FromImage(stencil);
			Brush ^b = gcnew SolidBrush(BackColor);
			g->FillRectangle(b, System::Drawing::Rectangle(0, 0, stencil->Width, stencil->Height));
			delete b;
			Matrix ^m = gcnew Matrix();
			m->Translate(-clip->X, -clip->Y);
			g->Transform = m;


			_geoMapFrame->Draw(gcnew PaintEventArgs(g, e->ClipRectangle));

			MapDrawArgs ^args = gcnew MapDrawArgs(g, clip, _geoMapFrame);
			for each (IMapFunction ^tool in _basicFunctions->Values)
			{
				if (tool->Enabled)
				{
					tool->Draw(args);
				}
			}
			delete g;

			e->Graphics.DrawImageUnscaled(stencil, clip->X, clip->Y);
			delete stencil;
			if (_collectAfterDraw)
			{
				GC::Collect();
			}
		}

		Bitmap ^MapControl::SnapShot()
		{
			System::Drawing::Rectangle clip = ClientRectangle;
			Bitmap ^stencil = gcnew Bitmap(clip.Width, clip->Height, PixelFormat::Format32bppArgb);
			Graphics ^g = Graphics::FromImage(stencil);
			g->FillRectangle(Brushes::White, System::Drawing::Rectangle(0, 0, stencil->Width, stencil->Height));

			// Translate the buffer so that drawing occurs in client coordinates, regardless of whether
			// there is a clip rectangle or not.
			Matrix ^m = gcnew Matrix();
			m->Translate(-clip.X, -clip.Y);
			g->Transform = m;

			_geoMapFrame->Draw(gcnew PaintEventArgs(g, clip));
			delete g;
			return stencil;
		}

		Bitmap ^MapControl::SnapShot(int width)
		{
			int height = safe_cast<int>(width * (MapFrame->Extents.Height / MapFrame->Extents.Width));
			Bitmap ^bmp = gcnew Bitmap(height, width);
			Graphics ^g = Graphics::FromImage(bmp);
			g->Clear(Color::White);
			_geoMapFrame->Print(g, gcnew System::Drawing::Rectangle(0, 0, width, height));
			delete g;
			return bmp;
		}

		void MapControl::OnMouseDoubleClick(MouseEventArgs ^e)
		{
			GeoMouseArgs ^args = gcnew GeoMouseArgs(e, this);
			for each (IMapFunction ^tool in _basicFunctions->Values)
			{
				if (tool->Enabled)
				{
					tool->DoMouseDoubleClick(args);
					if (args->Handled)
					{
						break;
					}
				}

			}

			UserControl::OnMouseDoubleClick(e);
		}

		void MapControl::OnMouseDown(MouseEventArgs ^e)
		{
			GeoMouseArgs ^args = gcnew GeoMouseArgs(e, this);
			for each (IMapFunction ^tool in _basicFunctions->Values)
			{
				if (tool->Enabled)
				{
					tool->DoMouseDown(args);
					if (args->Handled)
					{
						break;
					}
				}
			}

			UserControl::OnMouseDown(e);
		}

		void MapControl::OnMouseUp(MouseEventArgs ^e)
		{
			GeoMouseArgs ^args = gcnew GeoMouseArgs(e, this);
			if (_resizing && e->Button == MouseButtons.Left)
			{
				_resizing = false;
				OnResized();
			}
			for each (IMapFunction ^tool in _basicFunctions->Values)
			{
				if (tool->Enabled)
				{
					tool->DoMouseUp(args);
					if (args->Handled)
					{
						break;
					}
				}
			}
			UserControl::OnMouseUp(e);
		}

		void MapControl::OnResized()
		{
			_geoMapFrame->ResetBuffer();
			if (Resized == nullptr)
			{
				return;
			}
			Resized(this, gcnew EventArgs());
		}

		void MapControl::OnMouseMove(MouseEventArgs ^e)
		{
			GeoMouseArgs ^args = gcnew GeoMouseArgs(e, this);
			for each (IMapFunction ^tool in _basicFunctions->Values)
			{

				if (tool->Enabled)
				{
					tool->DoMouseMove(args);
					if (args->Handled)
					{
						break;
					}
				}
			}
			GeoMouseMove(this, gcnew GeoMouseArgs(e, this));
			UserControl::OnMouseMove(e);
		}

		void MapControl::OnMouseWheel(MouseEventArgs ^e)
		{
			GeoMouseArgs ^args = gcnew GeoMouseArgs(e, this);
			for each (IMapFunction ^tool in _basicFunctions->Values)
			{
				if (tool->Enabled)
				{
					tool->DoMouseWheel(args);
					if (args->Handled)
					{
						break;
					}
				}
			}
			UserControl::OnMouseWheel(e);
		}

		void MapControl::RefreshMap(System::Drawing::Rectangle ^clipRectangle)
		{
			Geometries::Envelope ^region = _geoMapFrame->BufferToProj(clipRectangle);
			_geoMapFrame->Invalidate(region);
		}

		void MapControl::OnFinishedRefresh(EventArgs ^e)
		{
			FinishedRefresh(this, e);
		}

		Coordinate ^MapControl::PixelToProj(System::Drawing::Point position)
		{
			if (ExtendBuffer)
			{
				System::Drawing::Point loc = position;
				loc.X += Width;
				loc.Y += Height;
				return _geoMapFrame->PixelToProj(loc);
			}
			return _geoMapFrame->PixelToProj(position);
		}

		Geometries::Envelope ^MapControl::PixelToProj(System::Drawing::Rectangle ^rect)
		{
			if (ExtendBuffer)
			{
				Rectangle ^r2 = rect;
				r2->X += Width;
				r2->Y += Height;
				return _geoMapFrame->PixelToProj(r2);
			}
			return _geoMapFrame->PixelToProj(rect);
		}

		System::Drawing::Point ^MapControl::ProjToPixel(Coordinate ^location)
		{
			if (ExtendBuffer)
			{

				System::Drawing::Point ^loc = _geoMapFrame->ProjToPixel(location);
				loc->X -= Width;
				loc->Y -= Height;
				return loc;
			}
			return _geoMapFrame->ProjToPixel(location);
		}

		System::Drawing::Rectangle ^MapControl::ProjToPixel(Geometries::Envelope ^env)
		{
			if (ExtendBuffer)
			{

				System::Drawing::Rectangle ^rect = _geoMapFrame->ProjToPixel(env);
				rect->X -= Width;
				rect->Y -= Height;
				return rect;
			}
			return _geoMapFrame->ProjToPixel(env);
		}

		void MapControl::ZoomIn()
		{
			Mapframe->ZoomIn();
		}

		void MapControl::ZoomOut()
		{
			Mapframe->ZoomOut();
		}

		void MapControl::OnResize(EventArgs ^e)
		{
			if (_geoMapFrame == nullptr)
			{
				return;
			}
			_geoMapFrame->Invalidate();
			Invalidate(); // invalidate using the existing back buffer
			_resizing = true;
			UserControl::OnResize(e);
		}

		void MapControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void MapControl::InitializeComponent()
		{
			this->SuspendLayout();
			// 
			// Map
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::White;
			this->Name = "Map";
			this->Size = System::Drawing::Size(433, 361);
			this->ResumeLayout(false);

		}
	}
}
