#include "CoordinateSystemCategory.h"
#include "ProjectionInfo.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		CoordinateSystemCategory::CoordinateSystemCategory()
		{

			Type ^t = GetType();
			array<FieldInfo^> ^fields = t->GetFields();
			_names = gcnew array<String^>(fields->Length);
			for (int i = 0; i < fields->Length; i++)
			{
				_names[i] = fields[i]->Name;
			}
		}

		ProjectionInfo ^CoordinateSystemCategory::GetProjection(String ^name)
		{
			Type ^t = GetType();
			array<FieldInfo^> ^fields = t->GetFields();
			for each (FieldInfo ^info in fields)
			{
				if (info->Name == name)
				{
					return dynamic_cast<ProjectionInfo^>(info->GetValue(this));
				}
			}
			return nullptr;
		}

		array<String^> ^CoordinateSystemCategory::Names::get()
		{
			return _names;
		}

		array<ProjectionInfo^> ^CoordinateSystemCategory::ToArray()
		{
			Type ^t = GetType();
			array<FieldInfo^> ^fields = t->GetFields();
			array<ProjectionInfo^> ^result = gcnew array<ProjectionInfo^>(fields->Length);
			for (int i = 0; i < fields->Length; i++)
			{
				result[i] = dynamic_cast<ProjectionInfo^>(fields[i]->GetValue(this));
			}
			return nullptr;
		}
	}
}
