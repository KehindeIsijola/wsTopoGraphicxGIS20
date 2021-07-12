#include "MapFrame.h"

//using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapFrame::MapFrame()
		{
			LayerFrame::Extents = gcnew Geometries::Envelope(-180, 180, -90, 90);
			Configure();
		}

		MapFrame::MapFrame(Control ^inParent)
		{
			_parent = inParent;
			LayerFrame::Extents = gcnew Envelope(-180, 180, -90, 90);
			Configure();
		}

		MapFrame::MapFrame(Control ^inParent, Geometries::Envelope ^inEnvelope)
		{
			_parent = inParent;
			LayerFrame::Extents = inEnvelope;
			Configure();

		}

		void MapFrame::Configure()
		{
			CreateBuffer();
			LayerFrame::Layers = gcnew MapLayerCollection(this);
			_chunkTimer = gcnew Timer();
			_chunkTimer->Interval = 1;
			LayerFrame::IsSelected = true; // by default allow the map frame to be selected
		}

		void MapFrame::CreateBuffer()
		{
			if (_parent != nullptr)
			{
				_width = _parent->ClientSize.Width;
				_height = _parent->ClientSize.Height;
			}
			else
			{
				_width = 1000;
				_height = 800;
			}

			if (_extendBuffer)
			{
				_width = _width * 3;
				_height = _height * 3;
			}

			_backBuffer = gcnew Bitmap(_width, _height);

		}

		void MapFrame::OnCreateGroup()
		{
			MapGroup ^grp = gcnew MapGroup(Layers, this, ProgressHandler);
			grp->LegendText = "New Group";
		}

		void MapFrame::ResetExtents()
		{
			// Find the geographic extents that would be centered on the current view
			Envelope ^env = BufferToProj(View);
			if (_extendBuffer)
			{
				env->ExpandBy(env->Width, env->Height);
			}
			Extents = env;
		}

		void MapFrame::ResetBuffer()
		{

			CreateBuffer();
			ResetAspectRatio();
			// reset the view rectangle to represent the same region
			if (_extendBuffer)
			{
				_view = gcnew Rectangle(_width / 3, _height / 3, _width / 3, _height / 3);
			}
			else
			{
				_view = gcnew Rectangle(0, 0, _width, _height);
			}


			Initialize();


		}

		void MapFrame::Initialize(List<IEnvelope^> ^regions)
		{
			if (_backBuffer == nullptr)
			{
				_backBuffer = gcnew Bitmap(_width, _height);
			}
			Graphics ^bufferDevice = Graphics::FromImage(_backBuffer);
			MapArgs ^args = gcnew MapArgs(ClientRectangle, Extents, bufferDevice);
			System::Drawing::Drawing2D::GraphicsPath ^gp = gcnew System::Drawing::Drawing2D::GraphicsPath();
			for each (IEnvelope ^region in regions)
			{
				if (region == nullptr)
				{
					continue;
				}
				Rectangle ^rect = this->ProjToPixel(region);
				gp->StartFigure();
				gp->AddRectangle(rect);
			}
			bufferDevice->Clip = gcnew Region(gp);
			bufferDevice->Clear(Color::White);


			// First draw all the vector content
			for each (IMapLayer ^layer in Layers)
			{
				if (!layer->IsVisible)
				{
					continue;
				}
				if (layer->UseDynamicVisibility)
				{
					if (Extents->Width > layer->DynamicVisibilityWidth)
					{
						continue; // skip the geoLayer if we are zoomed out too far.
					}
				}
				layer->DrawRegions(args, regions);

			}
			// Then
			MapLabelLayer::ExistingLabels = gcnew List<System::Drawing::RectangleF^>();
			for each (IMapLayer ^layer in Layers)
			{
				InitializeLabels(regions, args, layer);
			}
			if (_buffer != nullptr && _buffer != _backBuffer)
			{
				delete _buffer;
			}
			_buffer = _backBuffer;
			bufferDevice->Clip = gcnew Region(ImageRectangle);
			delete gp;
			List<Rectangle^> ^rects = args->ProjToPixel(regions);
			OnBufferChanged(this, gcnew ClipArgs(rects));
		}

		void MapFrame::InitializeLabels(List<IEnvelope^> ^regions, MapArgs ^args, IRenderable ^layer)
		{

			IMapGroup ^grp = dynamic_cast<IMapGroup^>(layer);
			if (layer->IsVisible)
			{
				if (grp != nullptr)
				{
					for each (IMapLayer ^lyr in grp->Layers)
					{
						InitializeLabels(regions, args, lyr);
					}
					return;
				}



				IMapFeatureLayer ^mfl = dynamic_cast<IMapFeatureLayer^>(layer);
				if (mfl != nullptr)
				{
					if (mfl->ShowLabels && mfl->LabelLayer != nullptr)
					{
						if (mfl->LabelLayer->UseDynamicVisibility)
						{
							if (args->GeographicExtents->Width > mfl->LabelLayer->DynamicVisibilityWidth)
							{
								return;
							}
						}
						mfl->LabelLayer->DrawRegions(args, regions);
					}
				}
			}
		}

		void MapFrame::Initialize()
		{
			Initialize(gcnew List<IEnvelope^>(gcnew array<IEnvelope^> {Extents}));
			OnBufferChanged(this, gcnew ClipArgs(ClientRectangle));
		}

		void MapFrame::Pan(System::Drawing::Point ^shift)
		{

			_isPanning = true;
			_backBuffer = gcnew Bitmap(_width, _height);

			Graphics ^g = Graphics::FromImage(_backBuffer);

			g->DrawImageUnscaled(_buffer, -shift->X, -shift->Y);
			delete g;

			IEnvelope ^env = BufferToProj(View);
			if (_extendBuffer)
			{
				_view = gcnew Rectangle(_width / 3, _height / 3, _width / 3, _height / 3);
				env->ExpandBy(env->Width, env->Height);
			}
			else
			{
				_view = gcnew Rectangle(0, 0, _width, _height);
			}
			PreventExtentsChanged = true;
			LayerFrame::Extents = env;

			List<Rectangle^> ^clipRects = gcnew List<Rectangle^>();
			if (shift->X > 0)
			{
				clipRects->Add(gcnew Rectangle(Width - shift->X, 0, shift->X, Height));
				if (shift->Y > 0)
				{
					clipRects->Add(gcnew Rectangle(0, Height - shift->Y, Width - shift->X, shift->Y));
				}
				else
				{
					clipRects->Add(gcnew Rectangle(0, 0, Width - shift->X, Math::Abs(shift->Y)));
				}
			}
			else
			{
				clipRects->Add(gcnew Rectangle(0, 0, Math::Abs(shift->X), Height));
				int dx = Math::Abs(shift->X);
				if (shift->Y > 0)
				{
					clipRects->Add(gcnew Rectangle(dx, Height - shift->Y, Width - dx, shift->Y));
				}
				else
				{
					clipRects->Add(gcnew Rectangle(dx, 0, Width - dx, Math::Abs(shift->Y)));
				}
			}

			List<IEnvelope^> ^regions = this->PixelToProj(clipRects);
			Initialize(regions);
			_isPanning = false;


		}

		void MapFrame::Invalidate(Geometries::Envelope ^region)
		{
			for each (IMapLayer ^layer in Layers)
			{
				layer->Invalidate(region);
			}
		}

		void MapFrame::Print(Graphics ^device, System::Drawing::Rectangle ^targetRectangle)
		{
			Print(device, targetRectangle, Extents);
		}

		void MapFrame::Print(Graphics ^device, System::Drawing::Rectangle ^targetRectangle, Geometries::Envelope ^targetEnvelope)
		{
			MapArgs ^args = gcnew MapArgs(targetRectangle, targetEnvelope, device);
			System::Drawing::Drawing2D::Matrix ^oldMatrix = device->Transform;
			List<IEnvelope^> ^regions = gcnew List<IEnvelope^>();
			regions->Add(targetEnvelope);
			try
			{
				device->TranslateTransform(targetRectangle->X, targetRectangle->Y);

				for each (IMapLayer ^ml in Layers)
				{
					PrintLayer(ml, args);
				}

			}
			catch (Exception ^ex)
			{
				System::Diagnostics::Debug::WriteLine(ex->Message);
			}
			finally
			{
				device->Transform = oldMatrix;
			}
		}

		void MapFrame::PrintLayer(IMapLayer ^layer, MapArgs ^args)
		{
			MapLabelLayer::ExistingLabels->Clear();
			IMapGroup ^group = dynamic_cast<IMapGroup^>(layer);
			if (group != nullptr)
			{
				for each (IMapLayer ^subLayer in group->Layers)
				{
					PrintLayer(subLayer, args);
				}
			}

			IMapLayer ^geoLayer = layer;
			if (geoLayer != nullptr)
			{
				if (geoLayer->UseDynamicVisibility)
				{
					if (Extents->Width > geoLayer->DynamicVisibilityWidth)
					{
						return; // skip the geoLayer if we are zoomed out too far.
					}
				}

				if (geoLayer->IsVisible == false)
				{
					return;
				}

				geoLayer->DrawRegions(args, gcnew List<IEnvelope^>(gcnew array<IEnvelope^> {args->GeographicExtents}));


				IMapFeatureLayer ^mfl = dynamic_cast<IMapFeatureLayer^>(geoLayer);
				if (mfl != nullptr)
				{
					if (mfl->UseDynamicVisibility)
					{
						if (Extents->Width > mfl->DynamicVisibilityWidth)
						{
							return;
						}
					}
					if (mfl->ShowLabels && mfl->LabelLayer != nullptr)
					{
						if (mfl->LabelLayer->UseDynamicVisibility)
						{
							if (Extents->Width > mfl->LabelLayer->DynamicVisibilityWidth)
							{
								return;
							}
						}
						mfl->LabelLayer->DrawRegions(args, gcnew List<IEnvelope^>(gcnew array<IEnvelope^> {args->GeographicExtents}));
					}
				}
			}
		}

		void MapFrame::Invalidate()
		{
			Initialize();
		   // Draw_Layer_Stencils_To_Buffer(new List<Rectangle>() { new Rectangle(0, 0, _buffer.Width, _buffer.Height) });
		}

		System::Drawing::Rectangle ^MapFrame::ParentToView(System::Drawing::Rectangle ^clip)
		{
			System::Drawing::Rectangle ^result = gcnew System::Drawing::Rectangle();
			result->X = View->X + (clip->X * View->Width) / _parent->ClientRectangle.Width;
			result->Y = View->Y + (clip->Y * View->Height) / _parent->ClientRectangle.Height;
			result->Width = clip->Width * View->Width / _parent->ClientRectangle.Width;
			result->Height = clip->Height * View->Height / _parent->ClientRectangle.Height;
			return result;
		}

		void MapFrame::ZoomIn()
		{
			Rectangle ^r = View;
			r->Inflate(-r->Width / 4, -r->Height / 4);
			View = r;
			ResetExtents();
		}

		void MapFrame::ZoomOut()
		{
			Rectangle ^r = View;
			r->Inflate(r->Width / 2, r->Height / 2);
			View = r;
			ResetExtents();
		}

		int MapFrame::CurrentChunk::get()
		{
			return _currentChunk;
		}

		void MapFrame::CurrentChunk::set(int value)
		{
			_currentChunk = value;
		}

		System::Drawing::Rectangle ^MapFrame::ClipRectangle::get()
		{
			if (_clipRegions == nullptr)
			{
				_clipRegions = gcnew List<System::Drawing::Rectangle>();
				_clipRegions->Add(ClientRectangle);
			}
			return _clipRegions[0];
		}

		void MapFrame::ClipRectangle::set(System::Drawing::Rectangle ^value)
		{
			if (_clipRegions == nullptr)
			{
				_clipRegions = gcnew List<Rectangle^>();
			}
			_clipRegions->Clear();
			_clipRegions->Add(value);
		}

		List<System::Drawing::Rectangle> ^MapFrame::ClipRegions::get()
		{
			return _clipRegions;
		}

		void MapFrame::ClipRegions::set(List<System::Drawing::Rectangle> ^value)
		{
			_clipRegions = value;
		}

		Envelope ^MapFrame::Extents::get()
		{
			return LayerFrame::Extents;
		}

		void MapFrame::Extents::set(Geometries::Envelope ^value)
		{
			LayerFrame::Extents = value;
			ResetBuffer();
		}

		Envelope ^MapFrame::GeographicExtents::get()
		{
			return Extents;
		}

		bool MapFrame::ExtendBuffer::get()
		{
			return _extendBuffer;
		}

		void MapFrame::ExtendBuffer::set(bool value)
		{
			_extendBuffer = value;
		}

		int MapFrame::Height::get()
		{
			return _height;
		}

		void MapFrame::Height::set(int value)
		{
			_height = value;
		}

		bool MapFrame::IsPanning::get()
		{
			return _isPanning;
		}

		void MapFrame::IsPanning::set(bool value)
		{
			_isPanning = value;
		}

		void MapFrame::ResetAspectRatio()
		{

			// ---------- Aspect Ratio Handling
			if (LayerFrame::Extents == nullptr)
			{
				return;
			}
			double h = _height;
			double w = _width;
			if (h == 0 || w == 0)
			{
				return; // It isn't exactly an exception, but rather just an indication not to do anything here.
			}

			double controlAspect = w / h;
			double envelopeAspect = LayerFrame::Extents->Width / LayerFrame::Extents->Height;
			Coordinate ^center = LayerFrame::Extents->Center();


			if (controlAspect > envelopeAspect) // The Control is wider than it is tall
			{
				// If the envelope is proportionately wider than the control, "reveal" more width without changing height   
				// If the envelope is proportionately taller than the control, "hide" width without changing height
				LayerFrame::Extents->SetCenter(center, LayerFrame::Extents->Height * controlAspect, LayerFrame::Extents->Height);
			}
			else // The control is taller than it is wide
			{
				// If the envelope is proportionately wider than the control, "hide" the extra height without changing width   
				// If the envelope is proportionately taller than the control, "reveal" more height without changing width
				LayerFrame::Extents->SetCenter(center, LayerFrame::Extents->Width, LayerFrame::Extents->Width / controlAspect);

			}
			_resizing = false;

			return;
		}

		void MapFrame::ParentResize()
		{
			if (_resizing == false)
			{
				_originalView = _view;
				_resizing = true;
			}
			double w = Parent->ClientRectangle->Width;
			double h = Parent->ClientRectangle->Height;
			double vW = _originalView->Width;
			double vH = _originalView->Height;
			if (h == 0 || w == 0 || vW == 0 || vH == 0)
			{
				return;
			}
			double controlAspect = w / h;
			double viewAspect = vW / vH;
			if (controlAspect > viewAspect)
			{
				int dW = Convert::ToInt32(vH * controlAspect - vW);
				_view->X = _originalView->X - dW / 2;
				_view->Width = _originalView->Width + dW;
			}
			else
			{
				int dH = Convert::ToInt32(vW / controlAspect - vH);
				_view->Y = _originalView->Y - dH / 2;
				_view->Height = _originalView->Height + dH;
			}

		}

		IMapLayerCollection ^MapFrame::Layers::get()
		{
			return dynamic_cast<IMapLayerCollection^>(LayerFrame::Layers);
		}

		void MapFrame::Layers::set(IMapLayerCollection ^value)
		{
			LayerFrame::Layers = value;
		}

		System::Drawing::Rectangle ^MapFrame::View::get()
		{
			return _view;
		}

		void MapFrame::View::set(System::Drawing::Rectangle ^value)
		{
			_view = value;
		}

		Envelope ^MapFrame::ViewExtents::get()
		{
			if (Extents != nullptr)
			{
				Geometries::Envelope ^view = Extents->Copy();
				if (_extendBuffer)
				{
					view->ExpandBy(-Extents->Width / 3, -Extents->Height / 3);
				}
				return view;
			}
			return gcnew Geometries::Envelope();
		}

		int MapFrame::Width::get()
		{
			return _width;
		}

		void MapFrame::Width::set(int value)
		{
			_width = value;
		}

		void MapFrame::Draw(PaintEventArgs ^pe)
		{


			if (_buffer == nullptr)
			{
				return;
			}

			Rectangle ^clip = pe->ClipRectangle;
			if (clip->IsEmpty)
			{
				clip = _parent->ClientRectangle;
			}
			Rectangle ^clipView = ParentToView(clip);
			if (clip->Width == 0 || clip->Height == 0)
			{
				return;
			}
			if (clipView->Width == 0 || clipView->Height == 0)
			{
				return;
			}
			try
			{
				pe->Graphics.DrawImage(_buffer, clip, clipView, GraphicsUnit::Pixel);
			}
			catch (...)
			{
				// There was an exception (probably because of sizing issues) so don't bother with the chunk timer.
				return;
			}

			//base.OnPaint(pe);
		}

		void MapFrame::OnScreenUpdated()
		{
			if (ScreenUpdated == nullptr)
			{
				return;
			}
			ScreenUpdated(this, gcnew EventArgs());
		}

		void MapFrame::OnFinishedRefresh()
		{
			FinishedRefresh(this, gcnew EventArgs());
		}
		
		//.cpp file code:

		Envelope ^MapFrame::PixelToProj(Rectangle ^rect)
		{
			System::Drawing::Point tl = System::Drawing::Point(rect->X, rect->Y);
			System::Drawing::Point br = System::Drawing::Point(rect->Right, rect->Bottom);
			Coordinate ^topLeft = PixelToProj(tl);
			Coordinate ^bottomRight = PixelToProj(br);

			return gcnew Geometries::Envelope(topLeft->X, bottomRight->X, topLeft->Y, bottomRight->Y);
		}

		Coordinate ^MapFrame::PixelToProj(System::Drawing::Point position)
		{
			IEnvelope ^view = ViewExtents;
			if (__super::Extents == nullptr)
			{
				return gcnew Coordinate(0, 0);
			}
			double x = Convert::ToDouble(position.X);
			double y = Convert::ToDouble(position.Y);
			x = x * view->Width / (safe_cast<double>(_view->Width)) + view->Minimum->X;
			y = view->Maximum->Y - y * view->Height / (safe_cast<double>(_view->Height));
			return gcnew Coordinate(x, y, 0.0);
		}

		System::Drawing::Point ^MapFrame::ProjToPixel(Coordinate ^location)
		{
			IEnvelope ^view = ViewExtents;
			if (view->Width == 0 || view->Height == 0)
			{
				return System::Drawing::Point(0, 0);
			}
			int X = Convert::ToInt32((location->X - view->Minimum->X) * (safe_cast<double>(_view->Width) / view->Width));
			int Y = Convert::ToInt32((view->Maximum->Y - location->Y) * (safe_cast<double>(_view->Height) / view->Height));
			return System::Drawing::Point(X, Y);
		}

		Coordinate ^MapFrame::BufferToProj(System::Drawing::Point ^position)
		{
			IEnvelope ^view = Extents;
			if (LayerFrame::Extents == nullptr)
			{
				return gcnew Coordinate(0, 0);
			}
			double x = Convert::ToDouble(position->X);
			double y = Convert::ToDouble(position->Y);
			x = x * view->Width / _width + view->Minimum.X;
			y = view->Maximum.Y - y * view->Height / _height;
			return gcnew Coordinate(x, y, 0.0);
		}

		IEnvelope ^MapFrame::BufferToProj(Rectangle ^rect)
		{
			System::Drawing::Point ^tl = gcnew System::Drawing::Point(rect->X, rect->Y);
			System::Drawing::Point ^br = gcnew System::Drawing::Point(rect->Right, rect->Bottom);
			Coordinate ^topLeft = BufferToProj(tl);
			Coordinate ^bottomRight = BufferToProj(br);
			return gcnew Envelope(topLeft->X, bottomRight->X, topLeft->Y, bottomRight->Y);
		}

		System::Drawing::Point ^MapFrame::ProjToBuffer(Coordinate ^location)
		{
			IEnvelope ^view = Extents;
			if (_width == 0 || _height == 0)
			{
				return gcnew System::Drawing::Point(0, 0);
			}
			int x = Convert::ToInt32((location->X - view->Minimum.X) * (_width / view->Width));
			int y = Convert::ToInt32((view->Maximum.Y - location->Y) * (_height / view->Height));
			return gcnew System::Drawing::Point(x, y);
		}

		Rectangle ^MapFrame::ProjToBuffer(IEnvelope ^env)
		{
			Coordinate ^tl = gcnew Coordinate(env->Minimum.X, env->Maximum.Y);
			Coordinate ^br = gcnew Coordinate(env->Maximum.X, env->Minimum.Y);
			System::Drawing::Point ^topLeft = ProjToBuffer(tl);
			System::Drawing::Point ^bottomRight = ProjToBuffer(br);
			return gcnew Rectangle(topLeft->X, topLeft->Y, bottomRight->X - topLeft->X, bottomRight->Y - topLeft->Y);
		}

		void MapFrame::InvalidateLayers()
		{
			if (Layers == nullptr)
			{
				return;
			}
			for each (ILayer ^layer in LayerFrame::Layers)
			{
				layer->Invalidate();
			}
		}

		Image ^MapFrame::BufferImage::get()
		{
			return _buffer;
		}

		void MapFrame::BufferImage::set(Image ^value)
		{
			_buffer = value;
		}

		Rectangle ^MapFrame::ClientRectangle::get()
		{
			return gcnew Rectangle(0, 0, _width, _height);
		}

		Rectangle ^MapFrame::ImageRectangle::get()
		{
			return gcnew Rectangle(0, 0, _width, _height);
		}

		Control ^MapFrame::Parent::get()
		{
			return _parent;
		}

		void MapFrame::Parent::set(Control ^value)
		{
			_parent = value;
			CreateBuffer();
		}

		int MapFrame::Right::get()
		{
			return ClientRectangle->Right;
		}

		int MapFrame::Bottom::get()
		{
			return ClientRectangle->Bottom;
		}

		void MapFrame::Handle_Layer_Events(ILayerCollection ^collection)
		{
			if (collection == nullptr)
			{
				return;
			}
			IMapLayerCollection ^glc = dynamic_cast<IMapLayerCollection^>(collection);
			if (glc == nullptr)
			{
				return;
			}
			glc->BufferChanged += GeoLayerBufferChanged;
			glc->LayerAdded += GlcLayerAdded;
			glc->LayerVisibleChanged += GlcLayerVisibleChanged;
			glc->ItemChanged += GlcLayerMembersChanged;
			LayerFrame::Handle_Layer_Events(collection);
		}

		void MapFrame::Layer_ZoomToLayer(Object ^sender, EnvelopeArgs ^e)
		{

			if (_extendBuffer)
			{
				e->Envelope.ExpandBy(e->Envelope->Width, e->Envelope->Height);
			}
			Extents = e->Envelope;

		}

		void MapFrame::GlcLayerVisibleChanged(Object ^sender, EventArgs ^e)
		{
			Initialize();
			OnUpdateMap();
			//OnBufferChanged(this, new ClipArgs(ClientRectangle));
		}

		void MapFrame::GlcLayerMembersChanged(Object ^sender, EventArgs ^e)
		{
			Initialize();
			//OnBufferChanged(this, new ClipArgs(ClientRectangle));
			OnUpdateMap();
		}

		void MapFrame::GlcLayerAdded(Object ^sender, Main::LayerEventArgs ^e)
		{
			IMapLayer ^gl = dynamic_cast<IMapLayer^>(e->Layer);
			if (gl == nullptr)
			{
				return;
			}
			if (Layers->Count == 1 || Extents == nullptr || Extents->IsNull || Extents->Width == 0 || Extents->Height == 0)
			{
				if (_extendBuffer)
				{
					IEnvelope ^env = e->Layer.Envelope.Copy();
					env->ExpandBy(env->Width, env->Height);
					Extents = env;
				}
				else
				{
					Extents = e->Layer.Envelope;
				}
			}
			else
			{
				Initialize();
			}

		}

		void MapFrame::Ignore_Layer_Events(ILayerCollection ^collection)
		{
			if (collection == nullptr)
			{
				return;
			}
			IMapLayerCollection ^glc = dynamic_cast<IMapLayerCollection^>(collection);
			if (glc == nullptr)
			{
				return;
			}
			glc->BufferChanged -= GeoLayerBufferChanged;
			glc->LayerAdded -= GlcLayerAdded;
			glc->LayerVisibleChanged -= GlcLayerVisibleChanged;
			LayerFrame::Ignore_Layer_Events(collection);
		}

		void MapFrame::GeoLayerBufferChanged(Object ^sender, ClipArgs ^e)
		{
			OnBufferChanged(this, e);
		}

		void MapFrame::OnBufferChanged(Object ^sender, ClipArgs ^e)
		{

			BufferChanged(this, e);
		}
	}
}
