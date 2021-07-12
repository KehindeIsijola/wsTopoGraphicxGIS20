using namespace System;

#include "SelectionEM.h"
#include "ISelection.h"

using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		bool SelectionEM::InvertSelection(ISelection ^self, IEnvelope ^region)
		{
			IEnvelope ^ignoreMe;
			return self->InvertSelection(region, ignoreMe);
		}
	}
}
