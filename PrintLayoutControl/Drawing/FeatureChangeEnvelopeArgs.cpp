using namespace System;

#include "FeatureChangeEnvelopeArgs.h"

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureChangeEnvelopeArgs::FeatureChangeEnvelopeArgs(List<int> ^inChangedFeatures, IEnvelope ^inEnvelope) : FeatureChangeArgs(inChangedFeatures)
		{
			_envelope = inEnvelope;
		}

		IEnvelope ^FeatureChangeEnvelopeArgs::Envelope::get()
		{
			return _envelope;
		}

		void FeatureChangeEnvelopeArgs::Envelope::set(IEnvelope ^value)
		{
			_envelope = value;
		}
	}
}
