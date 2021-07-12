using namespace System;

#include "ColorCategoryCollection.h"
#include "IColorCategory.h"
#include "IColorScheme.h"

using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		ColorCategoryCollection::ColorCategoryCollection()
		{
		}

		ColorCategoryCollection::ColorCategoryCollection(IColorScheme ^scheme) : ColorCategoryCollection()
		{
			_scheme = scheme;
		}

		void ColorCategoryCollection::OnInclude(IColorCategory ^item)
		{
			if (item != nullptr)
			{
				if (_scheme != nullptr)
				{
					item->SetParentItem(_scheme->GetParentItem());
				}
			}

			ChangeEventList<IColorCategory>::OnInclude(item);
		}

		void ColorCategoryCollection::OnExclude(IColorCategory ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			item->SetParentItem(nullptr);
			ChangeEventList<IColorCategory>::OnExclude(item);
		}

		IColorScheme ^ColorCategoryCollection::Scheme::get()
		{
			return _scheme;
		}

		void ColorCategoryCollection::Scheme::set(IColorScheme ^value)
		{
			_scheme = value;
			UpdateItemParentPointers();
		}

		void ColorCategoryCollection::UpdateItemParentPointers()
		{
			for each (IColorCategory ^item in InnerList)
			{
				if (_scheme == nullptr)
				{
					item->SetParentItem(nullptr);
				}
				else
				{
					item->SetParentItem(_scheme->GetParentItem());
				}
			}
		}
	}
}
