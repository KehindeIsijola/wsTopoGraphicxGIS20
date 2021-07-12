#include "Descriptor.h"
#include "IMatchable.h"
#include "ShallowCopy.h"
#include "IRandomizable.h"
#include "C:/TopoGraphicxGIS20/Reflection/PropertyInfoEM.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Reflection;
using namespace TopoGraphicxGIS::Reflection;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Descriptor::Descriptor()
		{

		}

		void Descriptor::CopyProperties(Object ^source)
		{
			OnCopyProperties(source);
		}

		bool Descriptor::Matches(IMatchable ^other, /*[System::Runtime::InteropServices::Out]*/ List<String^> ^mismatchedProperties)
		{
			mismatchedProperties = gcnew List<String^>();
			return OnMatch(other, mismatchedProperties);
		}

		void Descriptor::Randomize(Random ^generator)
		{
			OnRandomize(generator);
		}

		void Descriptor::OnCopyProperties(Object ^source)
		{

			Type ^original = GetType();
			Type ^copy = source->GetType();
			array<PropertyInfo^> ^originalProperties = DistinctNames(original->GetProperties(BindingFlags::Public | BindingFlags::Instance));
			array<PropertyInfo^> ^copyProperties = DistinctNames(copy->GetProperties(BindingFlags::Public | BindingFlags::Instance));
			for each (PropertyInfo ^originalProperty in originalProperties)
			{
				if (originalProperty->CanWrite == false)
				{
					continue;
				}
				if (copyProperties->Contains(originalProperty->Name) == false)
				{
					continue;
				}
				PropertyInfo ^copyProperty = copyProperties->GetFirst(originalProperty->Name);
				if (copyProperty == nullptr)
				{
					// The name of the property was not found on the other object
					continue;
				}
				Object ^copyValue = copyProperty->GetValue(source, nullptr);
				if (copyProperty->GetCustomAttributes(ShallowCopy::typeid, true)->Length == 0)
				{
					ICloneable ^cloneable = dynamic_cast<ICloneable^>(copyValue);
					if (cloneable != nullptr)
					{
						originalProperty->SetValue(this, cloneable->Clone(), nullptr);
						continue;
					}
				}
				// Use a shallow copy where ICloneable is not specifically defined.
				originalProperty->SetValue(this, copyValue, nullptr);
			}

			// Public Fields ---------------------------------------------------------
			array<FieldInfo^> ^originalFields = original->GetFields(BindingFlags::Public | BindingFlags::Instance);
			array<FieldInfo^> ^copyFields = copy->GetFields(BindingFlags::Public | BindingFlags::Instance);
			for each (FieldInfo ^originalField in originalFields)
			{
				FieldInfo ^copyField = copyFields->GetFirst(originalField->Name);
				if (copyFields->Contains(originalField->Name) == false)
				{
					continue;
				}
				if (copyField == nullptr)
				{
					continue;
				}

				// If it can be cloned, clone it instead of using a reference copy
				Object ^copyValue = copyField->GetValue(source);
				if (copyField->GetCustomAttributes(ShallowCopy::typeid, true)->Length == 0)
				{
					ICloneable ^cloneable = dynamic_cast<ICloneable^>(copyValue);
					if (cloneable != nullptr)
					{
						originalField->SetValue(this, cloneable->Clone());
						continue;
					}
				}

				// Use a reference copy only when there is no other alternative.
				originalField->SetValue(this, copyValue);
			}


		}

		bool Descriptor::OnMatch(IMatchable ^other, List<String^> ^mismatchedProperties)
		{
			Type ^original = GetType();
			Type ^copy = other->GetType();

			// Public Properties ------------------------------------------------------
			array<PropertyInfo^> ^originalProperties = original->GetProperties(BindingFlags::Public | BindingFlags::Instance);
			array<PropertyInfo^> ^copyProperties = copy->GetProperties(BindingFlags::Public | BindingFlags::Instance);
			for each (PropertyInfo ^originalProperty in originalProperties)
			{    
				//if (copyProperties->Contains(originalProperty->Name) == false)
				if (copyProperties->Equals(originalProperty) == false)
					{
					mismatchedProperties->Add(originalProperty->Name);
					continue;
				}
				PropertyInfo ^copyProperty = copyProperties->GetFirst(originalProperty->Name);
				if (copyProperty == nullptr)
				{
					// The name of the property was not found on the other object
					mismatchedProperties->Add(originalProperty->Name);
					continue;
				}

				Object ^originalValue = originalProperty->GetValue(this, nullptr);
				Object ^copyValue = copyProperty->GetValue(other, nullptr);
				if (Match(originalValue, copyValue) == false)
				{
					mismatchedProperties->Add(originalProperty->Name);
				}
			}

			// Public Fields ---------------------------------------------------------
			array<FieldInfo^> ^originalFields = original->GetFields(BindingFlags::Public | BindingFlags::Instance);
			array<FieldInfo^> ^copyFields = copy->GetFields(BindingFlags::Public | BindingFlags::Instance);
			for each (FieldInfo ^originalField in originalFields)
			{
				if (copyFields->Contains(originalField->Name) == false)
				{
					mismatchedProperties->Add(originalField->Name);
					continue;
				}

				FieldInfo ^copyField = copyFields->GetFirst(originalField->Name);
				if (copyField == nullptr)
				{
					mismatchedProperties->Add(originalField->Name);
					continue;
				}

				Object ^originalValue = originalField->GetValue(this);
				Object ^copyValue = copyField->GetValue(other);
				if (Match(originalValue, copyValue) == false)
				{
					mismatchedProperties->Add(originalField->Name);
				}
			}
			if (mismatchedProperties->Count > 0)
			{
				return false;
			}
			return true;
		}

		void Descriptor::OnRandomize(Random ^generator)
		{
			Type ^original = GetType();
			array<PropertyInfo^> ^originalProperties = original->GetProperties(BindingFlags::Public | BindingFlags::Instance);

			for each (PropertyInfo ^originalProperty in originalProperties)
			{
				Object ^prop = originalProperty->GetValue(this, nullptr);
				IRandomizable ^rnd = dynamic_cast<IRandomizable^>(prop);
				if (rnd != nullptr)
				{
					rnd->Randomize(generator);
				}
			}
		}

		bool Descriptor::Match(Object ^originalValue, Object ^copyValue)
		{
			// If a custom IMatchable description exists use it to determine if there is a match
			IMatchable ^originalMatch = dynamic_cast<IMatchable^>(originalValue);
			IMatchable ^copyMatch = dynamic_cast<IMatchable^>(copyValue);
			if (originalMatch != nullptr && copyMatch != nullptr)
			{
				bool res = originalMatch->Matches(copyMatch);
				return res;
			}

			// Strings are enumerable, so test them first, since string.Equals should be faster than 
			// cycling through each character.
			String ^origString = dynamic_cast<String^>(originalValue);
			if (origString != nullptr)
			{
				String ^mString = dynamic_cast<String^>(copyValue);
				if (mString == nullptr)
				{
					return false;
				}
				return origString->Equals(mString);
			}

			// If the object is an enumeration, test the members of the enumeration.
			// If any members fail the match test, then the whole collection fails the match.
			IEnumerable ^originalList = dynamic_cast<IEnumerable^>(originalValue);
			if (originalList != nullptr)
			{
				IEnumerable ^copyList = dynamic_cast<IEnumerable^>(copyValue);
				if (copyList != nullptr)
				{
					IEnumerator ^e = copyList->GetEnumerator();
					e->MoveNext();
					for each (Object ^originalItem in originalList)
					{
						if (Match(originalItem, e->Current) == false)
						{
							return false;
						}
						e->MoveNext();
					}
				}
				return true;
			}
			if (originalValue == nullptr && copyValue == nullptr)
			{
				return true;
			}
			// If the objects are not collections and are not IMatchable, the only remaining thing we can
			// realistically test is simple equality.
			// Don't use == here!  It will always be false for boxed value types. 
			return originalValue != nullptr && (originalValue->Equals(copyValue));
		}
	}
}
