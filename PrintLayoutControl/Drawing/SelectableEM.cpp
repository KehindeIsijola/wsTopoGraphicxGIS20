using namespace System;

#include "SelectableEM.h"
#include "ISelectable.h"
#include "Vectors/SelectionModes.h"
#include "Vectors/IFeatureLayer.h"

using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		bool SelectableEM::ClearSelection(ISelectable ^self)
		{
			IEnvelope ^ignoreMe;
			return self->ClearSelection(ignoreMe);
		}

		bool SelectableEM::InvertSelection(ISelectable ^self, IEnvelope ^tolerant, IEnvelope ^strict)
		{
			IEnvelope ^ignoreMe;
			return self->InvertSelection(tolerant, strict, SelectionModes::Intersects, ignoreMe);
		}

		bool SelectableEM::InvertSelection(IFeatureLayer ^self, IEnvelope ^tolerant, IEnvelope ^strict, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			return self->InvertSelection(tolerant,strict, SelectionModes::Intersects, affectedArea);
		}

		bool SelectableEM::Select(ISelectable ^self, IEnvelope ^tolerant, IEnvelope ^strict)
		{
			IEnvelope ^ignoreMe;
			return self->Select(tolerant, strict, SelectionModes::Intersects, ignoreMe);
		}

		bool SelectableEM::Select(IFeatureLayer ^self, IEnvelope ^tolerant, IEnvelope ^strict, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			return self->Select(tolerant, strict, SelectionModes::Intersects, affectedArea);

		}

		bool SelectableEM::UnSelect(ISelectable ^self, IEnvelope ^tolerant, IEnvelope ^strict)
		{
			IEnvelope ^ignoreMe;
			return self->UnSelect(tolerant, strict, SelectionModes::Intersects, ignoreMe);
		}

		bool SelectableEM::UnSelect(IFeatureLayer ^self, IEnvelope ^tolerant, IEnvelope ^strict, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			return self->UnSelect(tolerant, strict, SelectionModes::Intersects, affectedArea);
		}
	}
}
