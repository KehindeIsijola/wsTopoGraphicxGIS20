#include "PolygonCategoryCollection.h"
#include "IPolygonCategory.h"
#include "../ExpressionEventArgs.h"
#include "IPolygonScheme.h"

using namespace System;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		void PolygonCategoryCollection::OnSelectFeatures(Object ^sender, ExpressionEventArgs ^e)
		{
			SelectFeatures(sender, e);
		}

		PolygonCategoryCollection::PolygonCategoryCollection()
		{
		}

		PolygonCategoryCollection::PolygonCategoryCollection(IPolygonScheme ^scheme) : PolygonCategoryCollection()
		{
			_scheme = scheme;
		}

		void PolygonCategoryCollection::OnInclude(IPolygonCategory ^item)
		{
			if (item != nullptr)
			{
				item->SelectFeatures += OnSelectFeatures;
				if (_scheme != nullptr)
				{
					item->SetParentItem(_scheme->AppearsInLegend ? _scheme : _scheme->GetParentItem());
				}
			}

			ChangeEventList<IPolygonCategory>::OnInclude(item);
		}

		void PolygonCategoryCollection::OnCopy(CopyList<IPolygonCategory^> ^copy)
		{
			PolygonCategoryCollection ^pcc = dynamic_cast<PolygonCategoryCollection^>(copy);
			if (pcc != nullptr && pcc->SelectFeatures != nullptr)
			{
				for each (auto handler in pcc->SelectFeatures.GetInvocationList())
				{
					pcc->SelectFeatures -= safe_cast<EventHandler<ExpressionEventArgs^>^>(handler);
				}
			}
			ChangeEventList<IPolygonCategory>::OnCopy(copy);
		}

		void PolygonCategoryCollection::OnExclude(IPolygonCategory ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			item->SelectFeatures -= OnSelectFeatures;
			item->SetParentItem(nullptr);
			ChangeEventList<IPolygonCategory>::OnExclude(item);
		}

		IPolygonScheme ^PolygonCategoryCollection::Scheme::get()
		{
			return _scheme;
		}

		void PolygonCategoryCollection::Scheme::set(IPolygonScheme ^value)
		{
			_scheme = value;
			UpdateItemParentPointers();
		}

		void PolygonCategoryCollection::UpdateItemParentPointers()
		{
			for each (IPolygonCategory ^item in InnerList)
			{
				if (_scheme == nullptr)
				{
					item->SetParentItem(nullptr);
				}
				else
				{
					item->SetParentItem(_scheme->AppearsInLegend ? _scheme : _scheme->GetParentItem());
				}
			}
		}
	}
}
