#include "CopyBase.h"
#include "Descriptor.h"
#include "ShallowCopy.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Reflection;
using namespace TopoGraphicxGIS::Reflection;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		CopyBase::CopyBase()
		{

		}

		Object ^CopyBase::Clone()
		{
			Descriptor ^copy = dynamic_cast<Descriptor^>(MemberwiseClone());

			OnCopy(copy);
			return copy;
		}

		array<PropertyInfo^> ^CopyBase::DistinctNames(IEnumerable<PropertyInfo^> ^allProperties)
		{
			List<String^> ^names = gcnew List<String^>();
			List<PropertyInfo^> ^result = gcnew List<PropertyInfo^>();
			for each (PropertyInfo ^property_Renamed in allProperties)
			{
				if (names->Contains(property_Renamed->Name))
				{
					continue;
				}
				result->Add(property_Renamed);
				names->Add(property_Renamed->Name);
			}
			return result->ToArray();
		}

		void CopyBase::OnCopy(Descriptor ^copy)
		{
			// This checks any property on copy, and if it is cloneable, it 
			// creates a clone instead
			Type ^copyType = copy->GetType();

			array<PropertyInfo^> ^copyProperties = DistinctNames(copyType->GetProperties(BindingFlags::Public | BindingFlags::Instance));
			array<PropertyInfo^> ^myProperties = DistinctNames(GetType()->GetProperties(BindingFlags::Public | BindingFlags::Instance));
			for each (PropertyInfo ^p in copyProperties)
			{
				if (p->CanWrite == false)
				{
					continue;
				}
				if (myProperties->Contains(p->Name) == false)
				{
					continue;
				}
				PropertyInfo ^myProperty = myProperties->GetFirst(p->Name);
				Object ^myValue = myProperty->GetValue(this, nullptr);
				if (myProperty->GetCustomAttributes(ShallowCopy::typeid, true)->Length > 0)
				{
					// This property is marked as shallow, so skip cloning it
					continue;
				}

				ICloneable ^cloneable = dynamic_cast<ICloneable^>(myValue);
				if (cloneable == nullptr)
				{
					continue;
				}
				p->SetValue(copy, cloneable->Clone(), nullptr);
			}

			array<FieldInfo^> ^copyFields = copyType->GetFields(BindingFlags::Public | BindingFlags::Instance);
			array<FieldInfo^> ^myFields = GetType()->GetFields(BindingFlags::Public | BindingFlags::Instance);
			for each (FieldInfo ^f in copyFields)
			{
				if (myFields->Contains(f->Name) == false)
				{
					continue;
				}
				FieldInfo ^myField = myFields->GetFirst(f->Name);
				Object ^myValue = myField->GetValue(copy);

				if (myField->GetCustomAttributes(ShallowCopy::typeid, true)->Length > 0)
				{
					// This field is marked as shallow, so skip cloning it
					continue;
				}

				ICloneable ^cloneable = dynamic_cast<ICloneable^>(myValue);
				if (cloneable == nullptr)
				{
					continue;
				}
				f->SetValue(copy, cloneable->Clone());
			}
		}
	}
}
