#include "PointCategoryCollection.h"
#include "IPointCategory.h"
#include "../ExpressionEventArgs.h"
#include "IPointScheme.h"

using namespace System;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		void PointCategoryCollection::OnSelectFeatures(Object ^sender, ExpressionEventArgs ^e)
		{
			SelectFeatures(sender, e);
		}

		void PointCategoryCollection::OnInclude(IPointCategory ^item)
		{

			if (_scheme == nullptr)
			{
				return;
			}
			item->SelectFeatures += OnSelectFeatures;
			item->SetParentItem(_scheme->AppearsInLegend ? _scheme : _scheme->GetParentItem());
			ChangeEventList<IPointCategory>::OnInclude(item);
		}

		void PointCategoryCollection::OnExclude(IPointCategory ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			item->SelectFeatures -= OnSelectFeatures;
			item->SetParentItem(nullptr);
			ChangeEventList<IPointCategory>::OnExclude(item);
		}

		void PointCategoryCollection::OnCopy(CopyList<IPointCategory^> ^copy)
		{
			PointCategoryCollection ^pcc = dynamic_cast<PointCategoryCollection^>(copy);
			if (pcc != nullptr && pcc->SelectFeatures != nullptr)
			{
				for each (auto handler in pcc->SelectFeatures.GetInvocationList())
				{
					pcc->SelectFeatures -= safe_cast<EventHandler<ExpressionEventArgs^>^>(handler);
				}
			}
			ChangeEventList<IPointCategory>::OnCopy(copy);
		}

		IPointScheme ^PointCategoryCollection::Scheme::get()
		{
			return _scheme;
		}

		void PointCategoryCollection::Scheme::set(IPointScheme ^value)
		{
			_scheme = value;
			UpdateItemParentPointers();
		}

		void PointCategoryCollection::UpdateItemParentPointers()
		{

			for each (IPointCategory ^item in InnerList)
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
