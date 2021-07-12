#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { namespace dBase { ref class FieldDescriptor; } } } } }

using namespace System;
using namespace System::Collections;
using namespace System::Diagnostics;
using namespace System::IO;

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
					/// Class for holding the information assicated with a dbase header.
					/// </summary>
					public ref class dBaseHeader
					{
						// Constant for the size of a record
					private:
						int FileDescriptorSize = 32;

						// type of the file, must be 03h
						int _fileType = 0x03;

						// Date the file was last updated.
						DateTime _updateDate;

						// Number of records in the datafile
						int _numRecords = 0;

						// Length of the header structure
						int _headerLength = 0;

						// Length of the records
						int _recordLength = 0;

						// Number of fields in the record.
						int _numFields = 0;

						// collection of header records.
						array<FieldDescriptor^> ^_fieldDescriptions;

						/// <summary>
						/// Initializes a new instance of the DbaseFileHeader class.
						/// </summary>
					public:
						dBaseHeader();

						/// <summary>
						/// Return the date this file was last updated.
						/// </summary>
						/// <returns></returns>
						property DateTime LastUpdateDate
						{
							DateTime get();
						}

						/// <summary>
						/// Return the number of fields in the records.
						/// </summary>
						/// <returns></returns>
						property int NumFields
						{
							int get();
							void set(int value);
						}

						/// <summary>
						/// Return the number of records in the file.
						/// </summary>
						/// <returns></returns>
						property int NumRecords
						{
							int get();
							void set(int value);
						}

						/// <summary>
						/// Return the length of the records in bytes.
						/// </summary>
						/// <returns></returns>
						property int RecordLength
						{
							int get();
						}

						/// <summary>
						/// Return the length of the header.
						/// </summary>
						/// <returns></returns>
						property int HeaderLength
						{
							int get();
						}

						/// <summary>
						///  Add a column to this DbaseFileHeader.
						/// </summary>
						/// <param name="fieldName">The name of the field to add.</param>
						/// <param name="fieldType">The type is one of (C N L or D) character, number, logical(true/false), or date.</param>
						/// <param name="fieldLength"> The Field length is the total length in bytes reserved for this column.</param>
						/// <param name="decimalCount">The decimal count only applies to numbers(N), and floating point values (F), and refers to the number of characters to reserve after the decimal point.</param>
						void AddColumn(String ^fieldName, Char fieldType, int fieldLength, int decimalCount);




						/// <summary>
						/// Remove a column from this DbaseFileHeader.
						/// </summary>
						/// <param name="fieldName"></param>
						/// <returns>return index of the removed column, -1 if no found.</returns>
						int RemoveColumn(String ^fieldName);

						/// <summary>
						/// Read the header data from the DBF file.
						/// </summary>
						/// <param name="reader">BinaryReader containing the header.</param>
						void ReadHeader(BinaryReader ^reader);

						/// <summary>
						/// Set the number of records in the file
						/// </summary>
						/// <param name="inNumRecords"></param>
					protected:
						void SetNumRecords(int inNumRecords);

						/// <summary>
						/// Write the header data to the DBF file.
						/// </summary>
						/// <param name="writer"></param>
					public:
						void WriteHeader(BinaryWriter ^writer);

						/// <summary>
						/// Returns the fields in the dbase file.
						/// </summary>
						property array<FieldDescriptor^> ^Fields
						{
							array<FieldDescriptor^> ^get();
						}
					};
				}
			}
		}
	}
}
