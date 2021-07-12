#pragma once

using namespace System;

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
					/// Class for holding the information assicated with a dbase field.
					/// </summary>
					public ref class FieldDescriptor
					{
						// Field Name
					private:
						String ^_name;

						// Field Type (C N L D or M)
						Char _type;

						// Field Data Address offset from the start of the record.
						int _dataAddress = 0;

						// Length of the data in bytes
						int _length = 0;

						// Field decimal count in Binary, indicating where the decimal is
						int _decimalCount = 0;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="type"></param>
						/// <returns></returns>
					public:
						static Char GetDbaseType(System::Type ^type);

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						static FieldDescriptor ^ShapeField();

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						static FieldDescriptor ^IdField();

						/// <summary>
						/// Field Name.
						/// </summary>
						property String ^Name
						{
							String ^get();
							void set(String ^value);
						}

						/// <summary>
						/// Field Type (C N L D or M).
						/// </summary>
						property Char DbaseType
						{
							Char get();
							void set(Char value);
						}

						/// <summary>
						/// Field Data Address offset from the start of the record.
						/// </summary>
						property int DataAddress
						{
							int get();
							void set(int value);
						}

						/// <summary>
						/// Length of the data in bytes.
						/// </summary>
						property int Length
						{
							int get();
							void set(int value);
						}

						/// <summary>
						/// Field decimal count in Binary, indicating where the decimal is.
						/// </summary>
						property int DecimalCount
						{
							int get();
							void set(int value);
						}

						/// <summary>
						/// Returns the equivalent CLR type for this field.
						/// </summary>
						property System::Type ^Type
						{
							System::Type ^get();
						}
					};
				}
			}
		}
	}
}
