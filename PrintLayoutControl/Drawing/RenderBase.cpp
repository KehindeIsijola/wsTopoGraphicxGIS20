#include "RenderBase.h"
#include "EnvelopeArgs.h"

using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		RenderBase::RenderBase()
		{
			_isVisible = true;
			_envelope = gcnew Envelope();
		}

		void RenderBase::Invalidate()
		{
			_isInitialized = false;
			OnInvalidate(this, gcnew EventArgs());
		}

		IEnvelope ^RenderBase::Envelope::get()
		{
			return _envelope;
		}

		void RenderBase::Envelope::set(IEnvelope ^value)
		{
			if (_envelope == nullptr && value == nullptr)
			{
				return;
			}
			if (_envelope != nullptr)
			{
				if (_envelope->Equals(value) == false)
				{
					OnEnvelopeChanged(this, gcnew EnvelopeArgs(_envelope));
				}
			}
			_envelope = value;

		}

		bool RenderBase::IsInitialized::get()
		{
			return _isInitialized;
		}

		void RenderBase::IsInitialized::set(bool value)
		{
			_isInitialized = value;
		}

		bool RenderBase::IsVisible::get()
		{
			return _isVisible;
		}

		void RenderBase::IsVisible::set(bool value)
		{
			if (_isVisible != value)
			{
				_isVisible = value;
				OnVisibleChanged(this, gcnew EventArgs());
			}
		}

		void RenderBase::DisposeObject(bool disposing)
		{
			// The Subtypes of layers will simply override this one since they have to control the special instance of unmanaged variables
			if (disposing && (components != nullptr))
			{
				delete components;
			}
		}

		void RenderBase::OnEnvelopeChanged(Object ^sender, EnvelopeArgs ^e)
		{
			EnvelopeChanged(sender, e);
		}

		void RenderBase::OnInvalidate(Object ^sender, EventArgs ^e)
		{
			Invalidated(sender, e);
		}

		void RenderBase::OnVisibleChanged(Object ^sender, EventArgs ^e)
		{
			VisibleChanged(sender, e);
		}
	}
}
