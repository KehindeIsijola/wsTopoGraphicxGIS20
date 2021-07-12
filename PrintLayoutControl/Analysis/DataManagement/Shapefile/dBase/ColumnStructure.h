#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { namespace dBase { ref class FieldDescriptor; } } } } }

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
					/// <summary>
					/// This class is used in conjunction with RowStructure. 
					/// </summary>
					/// <remarks>
					/// For an explaination of PropertyDescriptor see http://www.devx.com/dotnet/Article/7874
					/// and the remarks for RowStructure. This class inherits from PropertyDescriptor. 
					/// The PropertyDescriptor describes a property - in this case a dynamically generated property.
					/// </remarks>
					private ref class ColumnStructure : PropertyDescriptor
					{
					private:
						FieldDescriptor ^_dbaseField;
						int _index = 0;

						/// <summary>
						/// Initializes a new instance of the ColumnStructure class.
						/// </summary>
						/// <param name="dbaseField"></param>
						/// <param name="index"></param>
					public:
						ColumnStructure(FieldDescriptor ^dbaseField, int index);

						/// <summary>
						/// 
						/// </summary>
						property System::Type ^ComponentType
						{
							virtual System::Type ^get() override;
						}

						/// <summary>
						/// 
						/// </summary>
						property System::Type ^PropertyType
						{
							virtual System::Type ^get() override;
						}

						/// <summary>
						/// 
						/// </summary>
						property bool IsReadOnly
						{
							virtual bool get() override;
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="component"></param>
						/// <returns></returns>
						virtual bool CanResetValue(Object ^component) override;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="component"></param>
						virtual void ResetValue(Object ^component) override;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="component"></param>
						/// <returns></returns>
						virtual bool ShouldSerializeValue(Object ^component) override;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="component"></param>
						/// <param name="value"></param>
						virtual void SetValue(Object ^component, Object ^value) override;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="component"></param>
						/// <returns></returns>
						virtual Object ^GetValue(Object ^component) override;


						// awc: Added this propety, because when creating a DataSet from the DataReader, we need
						// to know how long the field length is in the dbase file so we can create a column
						// of the appropriate length in the database.
						/// <summary>
						/// 
						/// </summary>
						property int Length
						{
							int get();
						}
					};
				}
			}
		}
	}
}
