#include "AttributesTable.h"

using namespace System;
using namespace System::Collections;
using namespace System::Data;
using namespace System::Diagnostics;
using namespace System::Text;
namespace MapWindow
{
	namespace GoingOut
	{

		AttributesTable::AttributesTable()
		{
			// Add ID with fixed value of 0
			// AddAttribute(IndexField, typeof(Int32));
			// this[IndexField] = IndexValue;
		}

		int AttributesTable::Count::get()
		{
			return attributes->Count;
		}

		array<String^> ^AttributesTable::GetNames()
		{
			int index = 0;
			array<String^> ^names = gcnew array<String^>(attributes->Count);
			for each (String ^name in attributes->Keys)
			{
				names[index++] = name;
			}
			return names;

		}

		array<Object^> ^AttributesTable::GetValues()
		{
			int index = 0;
			array<Object^> ^values = gcnew array<Object^>(attributes->Count);
			for each (Object ^val in attributes->Values)
			{
				values[index++] = val;
			}
			return values;
		}

		bool AttributesTable::Exists(String ^attributeName)
		{
			return attributes->ContainsKey(attributeName);
		}

		void AttributesTable::AddAttribute(String ^attributeName, Object ^attributeValue)
		{
			if (Exists(attributeName))
			{
				throw gcnew ArgumentException("Attribute " + attributeName + " already exists!");
			}
			attributes->Add(attributeName, attributeValue);
		}

		void AttributesTable::DeleteAttribute(String ^attributeName)
		{
			if (!Exists(attributeName))
			{
				throw gcnew ArgumentException("Attribute " + attributeName + " not exists!");
			}
			attributes->Remove(attributeName);
		}

		Type ^AttributesTable::GetType(String ^attributeName)
		{
			if (!Exists(attributeName))
			{
				throw gcnew ArgumentException("Attribute " + attributeName + " not exists!");
			}
			return attributes[attributeName]->GetType();
		}

		Object ^AttributesTable::GetValue(String ^attributeName)
		{
			if (!Exists(attributeName))
			{
				throw gcnew ArgumentException("Attribute " + attributeName + " not exists!");
			}
			return attributes[attributeName];
		}

		void AttributesTable::SetValue(String ^attributeName, Object ^attributeValue)
		{
			if (!Exists(attributeName))
			{
				throw gcnew ArgumentException("Attribute " + attributeName + " not exists!");
			}
			attributes[attributeName] = attributeValue;
		}

		Object ^AttributesTable::default::get(String ^attributeName)
		{
			return GetValue(attributeName);
		}

		void AttributesTable::default::set(String ^attributeName, Object ^value)
		{
			SetValue(attributeName, value);
		}
	}
}
