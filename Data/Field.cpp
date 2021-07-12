#include "Field.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::Data;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		Field::Field(DataColumn ^inColumn) : DataColumn(inColumn->ColumnName, inColumn->DataType, inColumn->Expression, inColumn->ColumnMapping)
		{
			Setup_decimalCount();
			if (inColumn->DataType == String::typeid)
			{
				_length = 255;
			}

		}

		Field::Field(String ^inColumnName) : DataColumn(inColumnName)
		{
		   // can't setup decimal count without a data type
		}

		Field::Field(String ^inColumnName, Type ^inDataType) : DataColumn(inColumnName, inDataType)
		{
			Setup_decimalCount();
		}

		Field::Field(String ^inColumnName, FieldDataTypes type) : DataColumn(inColumnName)
		{
			if (type == FieldDataTypes::Double)
			{
				DataColumn::DataType = double::typeid;
			}
			if (type == FieldDataTypes::Integer)
			{
				DataColumn::DataType = int::typeid;
			}
			if (type == FieldDataTypes::String)
			{
				DataColumn::DataType = String::typeid;
			}
		}

		Field::Field(String ^columnName, Char typeCode, Byte length, Byte decimalCount) : DataColumn(columnName)
		{

			this->Length = length;
			this->ColumnName = columnName;
			this->DecimalCount = decimalCount;
			// Date
			if (typeCode == 'D') // date
			{
				this->DataType = DateTime::typeid;
				return;
			}
			if (typeCode == 'T') // date time
			{
				this->DataType = DateTime::typeid;
				return;
			}
			if (typeCode == 'L')
			{
				this->DataType = bool::typeid;
				return;
			}
			if (typeCode == 'B')
			{
				this->DataType = array<Byte>::typeid;
				return;
			}
			if (typeCode == 'F')
			{
				this->DataType = float::typeid;
				return;
			}
			if (typeCode == 'N')
			{
				// The strategy here is to assign the smallest type that we KNOW will be large enough
				// to hold any value with the length (in digits) and characters.
				// even though double can hold as high a value as a "Number" can go, it can't
				// preserve the extraordinary 255 digit precision that a Number has.  The strategy
				// is to assess the length in characters and assign a numeric type where no
				// value may exist outside the range.  (They can always change the datatype later.)

				// The basic encoding we are using here
				if (decimalCount == 0)
				{
					if (length <= 3) // 0 to 255
					{
						this->DataType = Byte::typeid;
						return;
					}
					if (length <= 6) // -32768 to 32767
					{
						this->DataType = short::typeid; // Int16
						return;
					}
					if (length <= 11) // -2147483648 to 2147483647
					{
						this->DataType = int::typeid; // Int32
						return;
					}
					if (length <= 20) // -9223372036854775808 to -9223372036854775807
					{
						this->DataType = Int64::typeid; // Int64
						return;
					}
				}

				if (decimalCount > 14)
				{
					// we know this has too many significant digits to fit in a double.  
					this->DataType = String::typeid;
				}

				// Singles  -3.402823E+38 to 3.402823E+38
				// Doubles -1.79769313486232E+308 to 1.79769313486232E+308 
				// Decimals -79228162514264337593543950335 to 79228162514264337593543950335

				// Doubles have the range to handle any number with the 255 character size,
				// but won't preserve the precision that is possible.  It is still
				// preferable to have a numeric type in 99% of cases, and double is the easiest.

				this->DataType = double::typeid;
				this->Length = length;

				return;
			}
			// Type code is either C or not recognized, in which case we will just end up with a string
			// representation of whatever the characters are.


			this->DataType = String::typeid;
			this->MaxLength = safe_cast<int>(length);




		}

		void Field::Setup_decimalCount()
		{
			// Going this way, we want a large enough decimal count to hold any of the possible numeric values.
			// We will try to make the length large enough to hold any values, but some doubles simply will be 
			// too large to be stored in this format, so we will throw exceptions if that happens later.

			// These sizes represent the "maximized" length and decimal counts that will be shrunk in order
			// to fit the data before saving.

			if (this->DataType == float::typeid)
			{
				//_decimalCount = (byte)40;  // Singles  -3.402823E+38 to 3.402823E+38
				//_length = (byte)40;
				_length = safe_cast<Byte>(18);
				_decimalCount = 6;
				return;
			}
			if (this->DataType == double::typeid)
			{
				//_decimalCount = (byte)255; // Doubles -1.79769313486232E+308 to 1.79769313486232E+308
				//_length = (byte)255;
				_length = safe_cast<Byte>(18);
				_decimalCount = 9;
				return;
			}
			if (this->DataType == Decimal::typeid)
			{
				_decimalCount = safe_cast<Byte>(9); // Decimals -79228162514264337593543950335 to 79228162514264337593543950335
				_length = 18;
				return;
			}
			if (this->DataType == Byte::typeid) // 0 to 255
			{
				_decimalCount = safe_cast<Byte>(0);
				_length = 3;
				return;
			}
			if (this->DataType == short::typeid) // -32768 to 32767
			{
				_decimalCount = safe_cast<Byte>(0);
				_length = 6;
				return;
			}
			if (this->DataType == int::typeid) // -2147483648 to 2147483647
			{
				_decimalCount = safe_cast<Byte>(0);
				_length = 11;
				return;
			}
			if (this->DataType == Int64::typeid) // -9223372036854775808 to -9223372036854775807
			{
				_decimalCount = safe_cast<Byte>(0);
				_length = 20;
				return;
			}

		}

		Char Field::TypeCharacter::get()
		{
			if (this->DataType == bool::typeid)
			{
				return 'L';
			}
			if (this->DataType == DateTime::typeid)
			{
				return 'D';
			}
			if (this->DataType == float::typeid)
			{
				return 'F';
			}
			if (this->DataType == double::typeid)
			{
				return 'N';
			}
			if (this->DataType == Decimal::typeid)
			{
				return 'N';
			}

			if (this->DataType == Byte::typeid)
			{
				return 'N';
			}
			if (this->DataType == short::typeid)
			{
				return 'N';
			}
			if (this->DataType == int::typeid)
			{
				return 'N';
			}
			if (this->DataType == Int64::typeid)
			{
				return 'N';
			}

			// The default is to store it as a string type
			return 'C';
		}

		Byte Field::DecimalCount::get()
		{
			return _decimalCount;
		}

		void Field::DecimalCount::set(Byte value)
		{
			_decimalCount = value;
		}

		Byte Field::Length::get()
		{
			return _length;
		}

		void Field::Length::set(Byte value)
		{
			_length = value;
		}

		int Field::DataAddress::get()
		{
			return _dataAddress;
		}

		void Field::DataAddress::set(int value)
		{
			_dataAddress = value;
		}
	}
}
