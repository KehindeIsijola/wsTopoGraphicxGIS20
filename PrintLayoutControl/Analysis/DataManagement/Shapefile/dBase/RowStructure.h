#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { namespace dBase { ref class FieldDescriptor; } } } } }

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
					/// <summary>
					/// Implements ICustomTypeDescriptor so we can simulate a row object having a property for every field.
					/// </summary>
					/// <remarks>
					/// For an explaination of ICustomTypeDescriptor see http://www.devx.com/dotnet/Article/7874
					/// By implementing this interface, we are able to simulate that an object has lots of properties.
					/// These properties are determined dynamically at run-time. When enumerating throught the 
					/// ShapefileDataReader, RowStructure is the object that gets returned. 
					/// <code>
					/// foreach(object obj in shpDataReader)
					/// {
					///		if (obj.GetType().Name!="RowStructure")
					///		{
					///			// this proves the type returned by shpDataReader
					///		} 
					/// }
					/// </code>
					/// </remarks>
					private value class RowStructure : ICustomTypeDescriptor
					{
					private:
						array<FieldDescriptor^> ^_dbaseFields;
						ArrayList ^_columnValues;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="dbaseFields"></param>
						/// <param name="columnValues"></param>
					public:
						RowStructure(array<FieldDescriptor^> ^dbaseFields, ArrayList ^columnValues);

						/// <summary>
						/// 
						/// </summary>
						property ArrayList ^ColumnValues
						{
							ArrayList ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual AttributeCollection ^GetAttributes() sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual String ^GetClassName() sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual String ^GetComponentName() sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual TypeConverter ^GetConverter() sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="t"></param>
						/// <returns></returns>
						virtual Object ^GetEditor(Type ^t) sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual EventDescriptor ^GetDefaultEvent() sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="a"></param>
						/// <returns></returns>
						virtual EventDescriptorCollection ^GetEvents(array<Attribute^> ^a) sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual EventDescriptorCollection ^GetEvents() sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="pd"></param>
						/// <returns></returns>
						virtual Object ^GetPropertyOwner(PropertyDescriptor ^pd) sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual PropertyDescriptor ^GetDefaultProperty() sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="a"></param>
						/// <returns></returns>
						virtual PropertyDescriptorCollection ^GetProperties(array<Attribute^> ^a) sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual PropertyDescriptorCollection ^GetProperties() sealed;
					};
				}
			}
		}
	}
}
