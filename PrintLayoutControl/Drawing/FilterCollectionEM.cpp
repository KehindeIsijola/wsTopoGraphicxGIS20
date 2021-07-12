using namespace System;

#include "FilterCollectionEM.h"
#include "Vectors/IFilterCollection.h"

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		void FilterCollectionEM::AddRange(IFilterCollection ^self, IEnumerable<IFeature^> ^features)
		{
			self->SuspendChanges();
			for each (IFeature ^f in features)
			{
				self->Add(f);
			}
			self->ResumeChanges();

		}

		bool FilterCollectionEM::AddRegion(IFilterCollection ^self, IEnvelope ^region)
		{
			IEnvelope ^ignoreMe;
			return self->AddRegion(region, ignoreMe);
		}

		void FilterCollectionEM::RemoveRange(IFilterCollection ^self, IEnumerable<IFeature^> ^features)
		{
			self->SuspendChanges();
			for each (IFeature ^f in features)
			{
				self->Remove(f);
			}
			self->ResumeChanges();
		}

		bool FilterCollectionEM::RemoveRegion(IFilterCollection ^self, IEnvelope ^region)
		{
			IEnvelope ^ignoreMe;
			return self->RemoveRegion(region, ignoreMe);
		}
	}
}
