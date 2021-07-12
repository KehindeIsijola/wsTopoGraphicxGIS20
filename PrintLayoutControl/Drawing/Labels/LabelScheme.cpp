using namespace System;

#include "LabelScheme.h"
#include "ILabelCategory.h"
#include "LabelCategory.h"

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LabelScheme::LabelScheme()
		{
			_categories = gcnew BaseList<ILabelCategory^>();
			AddCategory();
		}

		ILabelCategory ^LabelScheme::AddCategory()
		{
			String ^name = "Category 0";
			bool unused = false;
			int i = 0;
			while (unused == false)
			{
				unused = true;
				for each (ILabelCategory ^cat in Categories)
				{
					if (cat->Name == name)
					{
						unused = false;
						i++;
						name = "Category " + i;
						break;
					}
				}
			}
			ILabelCategory ^catnew = gcnew LabelCategory();
			catnew->Name = name;
			Categories->Add(catnew);
			return catnew;
		}

		Object ^LabelScheme::Clone()
		{
			return Copy();
		}

		LabelScheme ^LabelScheme::Copy()
		{
			LabelScheme ^result = dynamic_cast<LabelScheme^>(MemberwiseClone());
			if (result == nullptr)
			{
				return nullptr;
			}
			result->Categories = gcnew BaseList<ILabelCategory^>();
			for each (ILabelCategory ^cat in Categories)
			{
				result->Categories->Add(cat->Copy());
			}
			return result;

		}

		ILabelScheme ^LabelScheme::ILabelScheme_Copy()
		{
			return Copy();
		}

		bool LabelScheme::Demote(ILabelCategory ^category)
		{
			if (category == nullptr)
			{
				return false;
			}
			if (Categories == nullptr)
			{
				return false;
			}
			if (Categories->Count == 0)
			{
				return false;
			}
			if (Categories->Contains(category) == false)
			{
				return false;
			}
			int index = Categories->IndexOf(category);
			if (index == 0)
			{
				return false;
			}
			index -= 1;
			Categories->Remove(category);
			Categories->Insert(index, category);
			return true;
		}

		bool LabelScheme::Promote(ILabelCategory ^category)
		{
			if (category == nullptr)
			{
				return false;
			}
			if (Categories == nullptr)
			{
				return false;
			}
			if (Categories->Count == 0)
			{
				return false;
			}
			if (Categories->Contains(category) == false)
			{
				return false;
			}
			int index = Categories->IndexOf(category);
			if (index == Categories->Count - 1)
			{
				return false;
			}
			index += 1;
			Categories->Remove(category);
			Categories->Insert(index, category);
			return true;
		}

		IList<ILabelCategory^> ^LabelScheme::Categories::get()
		{
			return _categories;
		}

		void LabelScheme::Categories::set(IList<ILabelCategory^> ^value)
		{
			_categories = value;
		}
	}
}
