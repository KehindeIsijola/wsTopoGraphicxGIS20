using namespace System;

#include "FeatureCategoryCollection.h"
#include "IFeatureCategory.h"
#include "IFeatureScheme.h"
#include "FeatureCategory.h"

using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureCategoryCollection::FeatureCategoryCollection()
		{
			Add(gcnew FeatureCategory()); // default grouping
		}

		void FeatureCategoryCollection::OnInclude(IFeatureCategory ^item)
		{

			item->SetParentItem(_scheme->AppearsInLegend ? _scheme : _scheme->GetParentItem());
			ChangeEventList<IFeatureCategory>::OnInclude(item);
		}

		void FeatureCategoryCollection::OnExclude(IFeatureCategory ^item)
		{
			item->SetParentItem(nullptr);
		}

		IFeatureScheme ^FeatureCategoryCollection::Scheme::get()
		{
			return _scheme;
		}

		void FeatureCategoryCollection::Scheme::set(IFeatureScheme ^value)
		{
			_scheme = value;
		}
	}
}
