#include "PointCategoryCollectionEditor.h"
#include "Points/PointCategory.h"

using namespace System;
using namespace System::ComponentModel::Design;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PointCategoryCollectionEditor::PointCategoryCollectionEditor(Type ^inType) : CollectionEditor(inType)
		{

		}

		Object ^PointCategoryCollectionEditor::CreateInstance(Type ^itemType)
		{
			return gcnew PointCategory();

		}

		array<Type^> ^PointCategoryCollectionEditor::CreateNewItemTypes()
		{
			return gcnew array<Object^> {PointCategory::typeid};
		}
	}
}
