#include "RowStructure.h"
#include "FieldDescriptor.h"
#include "ColumnStructure.h"

using namespace System;
using namespace System::Collections;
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

					RowStructure::RowStructure(array<FieldDescriptor^> ^dbaseFields, ArrayList ^columnValues)
					{
						_dbaseFields = dbaseFields;
						_columnValues = columnValues;
					}

					ArrayList ^RowStructure::ColumnValues::get()
					{
						return _columnValues;
					}

					AttributeCollection ^RowStructure::GetAttributes()
					{
						return AttributeCollection::Empty;
					}

					String ^RowStructure::GetClassName()
					{
						return nullptr;
					}

					String ^RowStructure::GetComponentName()
					{
						return nullptr;
					}

					TypeConverter ^RowStructure::GetConverter()
					{
						return nullptr;
					}

					Object ^RowStructure::GetEditor(Type ^t)
					{
						return nullptr;
					}

					EventDescriptor ^RowStructure::GetDefaultEvent()
					{
						return nullptr;
					}

					EventDescriptorCollection ^RowStructure::GetEvents(array<Attribute^> ^a)
					{
						return GetEvents();
					}

					EventDescriptorCollection ^RowStructure::GetEvents()
					{
						return EventDescriptorCollection::Empty;
					}

					Object ^RowStructure::GetPropertyOwner(PropertyDescriptor ^pd)
					{
						return nullptr;
					}

					PropertyDescriptor ^RowStructure::GetDefaultProperty()
					{
						return nullptr;
					}

					PropertyDescriptorCollection ^RowStructure::GetProperties(array<Attribute^> ^a)
					{
						return GetProperties();
					}

					PropertyDescriptorCollection ^RowStructure::GetProperties()
					{
						// add an extra field at the beginning - this will hold the WKT for the Geometry object.
						array<PropertyDescriptor^> ^pd = gcnew array<PropertyDescriptor^>(_dbaseFields->Length);

						// the regular fields
						for (int i = 0; i < _dbaseFields->Length; i++)
						{
							pd[i] = gcnew ColumnStructure(_dbaseFields[i], i);
						}
						return gcnew PropertyDescriptorCollection(pd);
					}
				}
			}
		}
	}
}
