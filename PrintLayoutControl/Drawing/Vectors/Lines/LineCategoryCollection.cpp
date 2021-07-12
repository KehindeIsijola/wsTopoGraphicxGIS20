#include "LineCategoryCollection.h"
#include "ILineCategory.h"
#include "ILineScheme.h"
#include "../ExpressionEventArgs.h"

using namespace System;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		void LineCategoryCollection::OnSelectFeatures(Object ^sender, ExpressionEventArgs ^e)
		{
			SelectFeatures(sender, e);
		}

		void LineCategoryCollection::OnInclude(ILineCategory ^item)
		{
			if (_scheme == nullptr)
			{
				return;
			}
			item->SelectFeatures += OnSelectFeatures;
			item->SetParentItem(_scheme->AppearsInLegend ? _scheme : _scheme->GetParentItem());
			ChangeEventList<ILineCategory>::OnInclude(item);
		}

		void LineCategoryCollection::OnCopy(CopyList<ILineCategory^> ^copy)
		{
			LineCategoryCollection ^lcc = dynamic_cast<LineCategoryCollection^>(copy);
			if (lcc != nullptr && lcc->SelectFeatures != nullptr)
			{
				for each (auto handler in lcc->SelectFeatures.GetInvocationList())
				{
					lcc->SelectFeatures -= safe_cast<EventHandler<ExpressionEventArgs^>^>(handler);
				}
			}
			ChangeEventList<ILineCategory>::OnCopy(copy);
		}

		void LineCategoryCollection::OnExclude(ILineCategory ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			item->SelectFeatures -= OnSelectFeatures;
			item->SetParentItem(nullptr);
			ChangeEventList<ILineCategory>::OnExclude(item);
		}

		ILineScheme ^LineCategoryCollection::Scheme::get()
		{
			return _scheme;
		}

		void LineCategoryCollection::Scheme::set(ILineScheme ^value)
		{
			_scheme = value;
			UpdateItemParentPointers();
		}

		void LineCategoryCollection::UpdateItemParentPointers()
		{
			for each (ILineCategory ^item in InnerList)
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
