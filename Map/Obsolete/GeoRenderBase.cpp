#include "GeoRenderBase.h"
#include "GeoDrawVerifyArgs.h"
#include "GeoDrawCompletedArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeoMap
	{

		GeoRenderBase::GeoRenderBase()
		{
			_isVisible = true;
			_envelope = gcnew Envelope();
		}

		void GeoRenderBase::Clear(Rectangle ^rect)
		{
			for each (Image ^stencil in _stencils)
			{
				Graphics ^g = Graphics::FromImage(stencil);
				g->FillRectangle(Brushes::Transparent, rect);
				delete g;
			}
		}

		void GeoRenderBase::Draw2D(MapDrawArgs ^args)
		{
			try
			{

				if (_isVisible == false)
				{
					OnDrawingCompleted(gcnew GeoDrawCompletedArgs(args, false));
					return;
				}
				if (OnBeforeDrawing(gcnew GeoDrawVerifyArgs(args)) == true)
				{
					OnDrawingCompleted(gcnew GeoDrawCompletedArgs(args, true));
					return;
				}

				for (int stage = 0; stage < _numStages; stage++)
				{
					args->GeoGraphics->Stage = stage;
					if (IsInitialized == false)
					{
						Initialize(args); // keep building if we haven't finished drawing to the stencil
					}
					OnDraw(args); // Draw whatever we have on the stencil
				}
				args->GeoGraphics->Stage = 0;
				OnDrawingCompleted(gcnew GeoDrawCompletedArgs(args, false));

			}
			catch (Exception ^ex)
			{
				OnDrawingCompleted(gcnew GeoDrawCompletedArgs(args, ex));
			}


		}

		void GeoRenderBase::Pan(int dX, int dY)
		{

			for (int I = 0; I < _stencils->Count; I++)
			{
				Image ^stencil = _stencils[I];
				Bitmap ^bmp = gcnew Bitmap(stencil->Width, stencil->Height);

				Rectangle ^dest = gcnew Rectangle(0, 0, bmp->Width, bmp->Height);
				dest->X += dX;
				if (dest->X < 0)
				{
					dest->X = 0;
				}
				dest->Y += dY;
				if (dest->Y < 0)
				{
					dest->Y = 0;
				}
				dest->Width = dest->Width - Math::Abs(dX);
				dest->Height = dest->Height - Math::Abs(dY);

				Rectangle ^source = gcnew Rectangle(0, 0, bmp->Width, bmp->Height);
				source->X -= dX;
				if (source->X < 0)
				{
					source->X = 0;
				}
				source->Y -= dY;
				if (source->Y < 0)
				{
					source->Y = 0;
				}
				source->Width = source->Width - Math::Abs(dX);
				source->Height = source->Height - Math::Abs(dY);


				Graphics ^g = Graphics::FromImage(bmp);
				g->DrawImage(stencil, dest, source, GraphicsUnit::Pixel);
				delete g;
				delete stencil;
				_stencils[I] = bmp;
			}
		}

		TimeSpan GeoRenderBase::GeometryTime::get()
		{
			return _geometryTime;
		}

		void GeoRenderBase::GeometryTime::set(TimeSpan value)
		{
			_geometryTime = value;
		}

		TimeSpan GeoRenderBase::DrawingTime::get()
		{
			return _drawingTime;
		}

		void GeoRenderBase::DrawingTime::set(TimeSpan value)
		{
			_drawingTime = value;
		}

		TimeSpan GeoRenderBase::ConversionTime::get()
		{
			return _conversionTime;
		}

		void GeoRenderBase::ConversionTime::set(TimeSpan value)
		{
			_conversionTime = value;
		}

		void GeoRenderBase::Initialize(MapDrawArgs ^args)
		{

			Graphics ^stencilDevice;
			if (_stencils == nullptr)
			{
				_stencils = gcnew List<Image^>();
			}
			if (_stencils->Count > 0)
			{
				if (_stencils[0]->Width != args->GeoGraphics.ClientRectangle->Width || _stencils[0]->Height != args->GeoGraphics.ClientRectangle->Height)
				{
					_stencils = gcnew List<Image^>();
				}
			}
			if (_stencils->Count == args->GeoGraphics.Stage)
			{
				Image ^bmp = gcnew Bitmap(args->GeoGraphics.ClientRectangle->Width, args->GeoGraphics.ClientRectangle->Height);
				_stencils->Add(bmp);
			}

			stencilDevice = Graphics::FromImage(_stencils[args->GeoGraphics.Stage]);
			if (args->GeoGraphics->Chunk == 0)
			{
				stencilDevice->FillRectangle(Brushes::White, args->ClipRectangle);
			}

			// Any customize initialization that is layer specific will be drawn on the stencil.

			MapDrawArgs ^newArgs = gcnew MapDrawArgs(stencilDevice, args->ClipRectangle, args->GeoGraphics);
			OnInitialize(newArgs);
			//_stencils[args.GeoGraphics.Stage].Save("C:\\stencil" + args.GeoGraphics.Stage.ToString() + ".bmp");
			delete stencilDevice;

		}

		void GeoRenderBase::Invalidate()
		{
			_isInitialized = false;
			OnInvalidate(gcnew EventArgs());
		}

		int GeoRenderBase::CurrentStage::get()
		{
			return _currentStage;
		}

		void GeoRenderBase::CurrentStage::set(int value)
		{
			_currentStage = value;
		}

		IEnvelope ^GeoRenderBase::Envelope::get()
		{
			return _envelope;
		}

		void GeoRenderBase::Envelope::set(IEnvelope ^value)
		{
			if (_envelope == nullptr && value == nullptr)
			{
				return;
			}
			if (_envelope->Equals(value) == false)
			{
				OnEnvelopeChanged(gcnew EnvelopeArgs(_envelope));
			}
			_envelope = value;

		}

		bool GeoRenderBase::IsInitialized::get()
		{
			return _isInitialized;
		}

		void GeoRenderBase::IsInitialized::set(bool value)
		{
			_isInitialized = value;
		}

		bool GeoRenderBase::IsVisible::get()
		{
			return _isVisible;
		}

		void GeoRenderBase::IsVisible::set(bool value)
		{
			if (_isVisible != value)
			{
				_isVisible = value;
				OnVisibleChanged(gcnew EventArgs());
			}
		}

		int GeoRenderBase::NumStages::get()
		{
			return _numStages;
		}

		void GeoRenderBase::NumStages::set(int value)
		{
			_numStages = value;
		}

		int GeoRenderBase::NumChunks::get()
		{
			return _numChuncks;
		}

		void GeoRenderBase::NumChunks::set(int value)
		{
			_numChuncks = value;
		}

		void GeoRenderBase::DisposeObject(bool disposing)
		{
			// The Subtypes of layers will simply override this one since they have to control the special instance of unmanaged variables
			if (disposing && (components != nullptr))
			{
				delete components;
			}
		}

		bool GeoRenderBase::OnBeforeDrawing(GeoDrawVerifyArgs ^e)
		{
			// Regardless of what it is we are drawing, we can support the identical short-circuit code here.
			if (e->GeoGraphics.Envelope.Intersects(this->Envelope) == false)
			{
				e->Handled = true;
				return true;
			}

			if (BeforeDrawing == nullptr)
			{
				return false;
			}
			BeforeDrawing(this, e);
			return e->Handled;
		}

		void GeoRenderBase::OnEnvelopeChanged(EnvelopeArgs ^e)
		{
			EnvelopeChanged(this, e);
		}

		void GeoRenderBase::OnDraw(MapDrawArgs ^e)
		{
			e->Graphics.DrawImage(_stencils[e->GeoGraphics.Stage], e->ClipRectangle, e->ClipRectangle, GraphicsUnit::Pixel);
		}

		void GeoRenderBase::OnDrawingCompleted(GeoDrawCompletedArgs ^e)
		{
			if (DrawingCompleted == nullptr)
			{
				return;
			}
			DrawingCompleted(this, e);
		}

		void GeoRenderBase::OnInitialize(MapDrawArgs ^e)
		{
			Inititialized(this, e);

		}

		void GeoRenderBase::OnInvalidate(EventArgs ^e)
		{
			Invalidated(this, e);
		}

		void GeoRenderBase::OnVisibleChanged(EventArgs ^e)
		{
			VisibleChanged(this, e);
		}
	}
}
