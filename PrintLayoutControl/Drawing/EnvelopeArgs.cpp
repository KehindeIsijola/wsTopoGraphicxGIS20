#include "EnvelopeArgs.h"

using namespace System;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		EnvelopeArgs::EnvelopeArgs(IEnvelope ^inEnvelope)
		{
			_envelope = inEnvelope;
		}

		IEnvelope ^EnvelopeArgs::Envelope::get()
		{
			return _envelope;
		}

		void EnvelopeArgs::Envelope::set(IEnvelope ^value)
		{
			_envelope = value;
		}
	}
}
