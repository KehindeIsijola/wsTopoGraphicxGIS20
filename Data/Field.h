#pragma once

#include "FieldDataTypes.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::Data;
namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// This represents the column information for one column of a shapefile.
		/// This specifies precision as well as the typical column information.
		/// </summary>
		public ref class Field : DataColumn
		{

			/// <summary>
			/// Represents the number of decimals to preserve after a 0.
			/// </summary>
		private:
			Byte _decimalCount = 0;

			/// <summary>
			/// The length of a field in bytes
			/// </summary>
			Byte _length = 0;

			/// <summary>
			/// The data address for the field
			/// </summary>
			int _dataAddress = 0;

			#pragma region Properties

			/// <summary>
			/// Creates a new default field given the specified DataColumn.  Numeric types
			/// default to a size of 255, but will be shortened during the save opperation.
			/// The default decimal count for double and long is 0, for Currency is 2, for float is
			/// 3, and for double is 8.  These can be changed by changing the DecimalCount property.
			/// </summary>
			/// <param name="inColumn">A System.Data.DataColumn to create a Field from</param>
		public:
			Field(DataColumn ^inColumn);

			/// <summary>
			/// Creates a new instance of a field given only a column name
			/// </summary>
			/// <param name="inColumnName">The string Column Name for the new field</param>
			Field(String ^inColumnName);

			/// <summary>
			/// Creates a new Field with a specific name for a specified data type
			/// </summary>
			/// <param name="inColumnName">The string name of the column</param>
			/// <param name="inDataType">The System.Type describing the datatype of the field</param>
			Field(String ^inColumnName, Type ^inDataType);

			/// <summary>
			/// Creates a new field with a specific name and using a simplified enumeration of possible types.
			/// </summary>
			/// <param name="inColumnName">the string column name.</param>
			/// <param name="type">The type enumeration that clarifies which basic data type to use.</param>
			Field(String ^inColumnName, FieldDataTypes type);

			/*
			 * Field type:
			    C   �   Character
			    Y   �   Currency
			    N   �   Numeric
			    F   �   Float
			    D   �   Date
			    T   �   DateTime
			    B   �   Double
			    I   �   Integer
			    L   �   Logical
			    M   �   Memo
			    G   �   General
			    C   �   Character (binary)
			    M   �   Memo (binary)
			    P   �   Picture
			 */

			/// <summary>
			/// This creates a new instance.  Since the data type is 
			/// </summary>
			/// <param name="columnName"></param>
			/// <param name="typeCode"></param>
			/// <param name="length"></param>
			/// <param name="decimalCount"></param>
			Field(String ^columnName, Char typeCode, Byte length, Byte decimalCount);

			/// <summary>
			/// Internal method that decides an appropriate decimal count, given a data column
			/// </summary>
		private:
			void Setup_decimalCount();

			/// <summary>
			/// This is the single character dBase code.  Only some of these are supported with ESRI.
			/// C - Character (Chars, Strings, objects - as ToString(), and structs - as  )
			/// D - Date (DateTime)
			/// T - Time (DateTime)
			/// N - Number (Short, Integer, Long, Float, Double, byte)
			/// L - Logic (True-False, Yes-No)
			/// F - Float
			/// B - Double
			/// </summary>
		public:
			property Char TypeCharacter
			{

				Char get();

			}

			/// <summary>
			/// Gets or sets the number of places to keep after the 0 in number formats.
			/// As far as dbf fields are concerned, all numeric datatypes use the same
			/// database number format.
			/// </summary>
			property Byte DecimalCount
			{
				Byte get();
				void set(Byte value);
			}

			/// <summary>
			/// The character length of the field
			/// </summary>
			property Byte Length
			{
				Byte get();
				void set(Byte value);
			}

			/// <summary>
			/// The offset of the field on a row in the file
			/// </summary>
			property int DataAddress
			{
				int get();
				void set(int value);
			}


			#pragma endregion
		};
	}
}
