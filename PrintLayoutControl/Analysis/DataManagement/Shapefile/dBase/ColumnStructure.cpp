#include "ColumnStructure.h"
#include "FieldDescriptor.h"
#include "RowStructure.h"

using namespace System;
using namespace System::ComponentModel;
namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{
			namespace Shapefile
			{
				namespace dBase
				{

					ColumnStructure::ColumnStructure(FieldDescriptor ^dbaseField, int index) : PropertyDescriptor(dbaseField->Name, nullptr)
					{
						_dbaseField = dbaseField;
						_index = index;
					}

					System::Type ^ColumnStructure::ComponentType::get()
					{
						return RowStructure::typeid;
					}

					System::Type ^ColumnStructure::PropertyType::get()
					{
						// return the type of the dbase field.
						return _dbaseField->Type;
					}

					bool ColumnStructure::IsReadOnly::get()
					{
						return true;
					}

					bool ColumnStructure::CanResetValue(Object ^component)
					{
						return false;
					}

					void ColumnStructure::ResetValue(Object ^component)
					{
					}

					bool ColumnStructure::ShouldSerializeValue(Object ^component)
					{
						return false;
					}

					void ColumnStructure::SetValue(Object ^component, Object ^value)
					{
					}

					Object ^ColumnStructure::GetValue(Object ^component)
					{
						// gets the 'parent' and gets a value of out of the ColumnValues property.
						return (safe_cast<RowStructure>(component)).ColumnValues[_index];
					}

					int ColumnStructure::Length::get()
					{
						return _dbaseField->Length;
					}
				}
			}
		}
	}
}
