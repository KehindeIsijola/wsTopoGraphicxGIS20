#include "RenderableLegendItem.h"
#include "EnvelopeArgs.h"

using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		RenderableLegendItem::RenderableLegendItem()
		{
			LegendItem::Checked = true;
			_envelope = gcnew Envelope();
		}

		void RenderableLegendItem::Invalidate()
		{
			_isInitialized = false;
			OnInvalidate(this, gcnew EventArgs());
		}

		IEnvelope ^RenderableLegendItem::Envelope::get()
		{
			return _envelope;
		}

		void RenderableLegendItem::Envelope::set(IEnvelope ^value)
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

		bool RenderableLegendItem::IsInitialized::get()
		{
			return _isInitialized;
		}

		void RenderableLegendItem::IsInitialized::set(bool value)
		{
			_isInitialized = value;
		}

		bool RenderableLegendItem::IsVisible::get()
		{
			return LegendItem::Checked;
		}

		void RenderableLegendItem::IsVisible::set(bool value)
		{
			if (LegendItem::Checked != value)
			{
				LegendItem::Checked = value;
				OnVisibleChanged(this, gcnew EventArgs());
			}
		}

		void RenderableLegendItem::DisposeObject(bool disposing)
		{
			//// The Subtypes of layers will simply override this one since they have to control the special instance of unmanaged variables
			//if (disposing && (components != null))
			//{
			//    components.Dispose();
			//}
		}

		void RenderableLegendItem::OnEnvelopeChanged(Object ^sender, EnvelopeArgs ^e)
		{
			EnvelopeChanged(sender, e);
		}

		void RenderableLegendItem::OnInvalidate(Object ^sender, EventArgs ^e)
		{
			Invalidated(sender, e);
		}

		void RenderableLegendItem::OnVisibleChanged(Object ^sender, EventArgs ^e)
		{
			VisibleChanged(sender, e);
		}
	}
}
