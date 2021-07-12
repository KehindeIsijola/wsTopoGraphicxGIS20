#include "AttributeTable.h"
#include "../../../Field.h"
#include "NumberConverter.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Diagnostics;
using namespace System::IO;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		AttributeTable::AttributeTable()
		{
			Configure();
		}

		AttributeTable::AttributeTable(String ^filename)
		{
			_dataRowWatch = gcnew Stopwatch();
			_filename = filename;
			Configure();
			if (File::Exists(filename))
			{
				Open(filename);
			}
		}

		void AttributeTable::Configure()
		{
			_fileType = 0x03;
			_progressHandler = DataManager::DefaultDataManager::ProgressHandler;
			_progressMeter = gcnew ProgressMeter(_progressHandler);
			_dataTable = gcnew DataTable();
			_columns = gcnew List<Field^>();
			_attributesPopulated = true; // only turn this false during an "open" method
		}

		void AttributeTable::Open(String ^filename)
		{
			_attributesPopulated = false; // we had a file, but have not read the dbf content into memory yet.
			_filename = Path::ChangeExtension(filename, ".dbf");
			_dataTable = gcnew DataTable();
			if (File::Exists(_filename) == false)
			{
				MessageBox::Show("The dbf file for this shapefile was not found.");
				return;
			}
			FileStream ^myStream = gcnew FileStream(_filename, FileMode::Open, FileAccess::Read, FileShare::Read, 100000);
			BinaryReader ^myReader = gcnew BinaryReader(myStream);
			ReadTableHeader(myReader); // based on the header, set up the fields information etc.
			FileInfo ^fi = gcnew FileInfo(_filename);

			// Encoding appears to be ASCII, not Unicode
			myStream->Seek(_headerLength + 1, SeekOrigin::Begin);
			if (safe_cast<int>(fi->Length) == _headerLength)
			{
				// The file is empty, so we are done here
				return;
			}
			int length = safe_cast<int>(fi->Length) - (_headerLength + 1);
			if (length > _numRecords * _recordLength)
			{
				_hasDeletedRecords = true;
			}
			array<Byte> ^byteContent = myReader->ReadBytes(length);
			myReader->Close();
			_characterContent = gcnew array<Char>(length);
			Encoding::Default->GetChars(byteContent, 0, length, _characterContent, 0);
			if (_hasDeletedRecords)
			{
				int recordCount = length / _recordLength;
				_offsets = gcnew array<Int64>(_numRecords);
				int j = 0; // undeleted index
				for (int i = 0; i < recordCount; i++)
				{
					if (_characterContent[i * _recordLength] != '*')
					{
						_offsets[j] = i * _recordLength;
					}
					j++;
					if (j == _numRecords)
					{
						break;
					}
				}
			}
		}

		void AttributeTable::Fill(int numRows)
		{
			_dataRowWatch = gcnew Stopwatch();

			_dataTable->Rows->Clear(); // if we have already loaded data, clear the data.

			if (File::Exists(_filename) == false)
			{
				_numRecords = numRows;
				_dataTable->BeginLoadData();
				_dataTable->Columns->Add("FID", int::typeid);
				for (int row = 0; row < numRows; row++)
				{
					DataRow ^dr = _dataTable->NewRow();
					dr["FID"] = row;
					_dataTable->Rows->Add(dr);
				}
				_dataTable->EndLoadData();
				return;
			}
			Stopwatch ^sw = gcnew Stopwatch();
			sw->Start();
			ProgressMeter = gcnew ProgressMeter(ProgressHandler, "Reading from DBF Table...", _numRecords);
			if (_numRecords < 10000000)
			{
				ProgressMeter->StepPercent = 5;
			}
			if (_numRecords < 5000000)
			{
				ProgressMeter->StepPercent = 10;
			}
			if (_numRecords < 100000)
			{
				ProgressMeter->StepPercent = 50;
			}
			if (_numRecords < 10000)
			{
				ProgressMeter->StepPercent = 100;
			}
			_dataTable->BeginLoadData();
			// Reading the table elements as well as the shapes in a single progress loop.
			for (int row = 0; row < _numRecords; row++)
			{
				// --------- DATABASE --------- CurrentFeature = ReadTableRow(myReader);
				try
				{
					_dataTable->Rows->Add(ReadTableRowFromChars(row));
				}
				catch (Exception ^ex)
				{
					Debug::WriteLine(ex->ToString());
					_dataTable->Rows->Add(_dataTable->NewRow());
				}

				// If a progress message needs to be updated, this will handle that.
				ProgressMeter->CurrentValue = row;
			}
			ProgressMeter->Reset();
			_dataTable->EndLoadData();
			sw->Stop();

			Debug::WriteLine("Load Time:" + sw->ElapsedMilliseconds + " Milliseconds");
			Debug::WriteLine("Conversion:" + _dataRowWatch->ElapsedMilliseconds + " Milliseconds");
			_attributesPopulated = true;
			OnAttributesFilled();
		}

		void AttributeTable::Save()
		{
			if (File::Exists(Filename))
			{
				File::Delete(Filename);
			}
			UpdateSchema();
			String ^dbfFile = Path::ChangeExtension(Filename, ".dbf");
			_writer = gcnew BinaryWriter(File::Open(dbfFile, FileMode::Create, FileAccess::Write, FileShare::None));
			WriteHeader(_writer);
			WriteTable();
			_writer->Close();
		}

		void AttributeTable::SaveAs(String ^filename, bool overwrite)
		{
			if (Filename == filename)
			{
				Save();
				return;
			}
			if (File::Exists(filename))
			{
				if (overwrite == false)
				{
					if (MessageBox::Show("The file " + filename + " already exists.  Do you wish to overwrite it?", "File Exists", MessageBoxButtons::YesNo, MessageBoxIcon::Warning) == DialogResult::No)
					{
						return;
					}
				}
			}
			Filename = filename;
			Save();
		}

		void AttributeTable::UpdateSchema()
		{
			List<Field^> ^tempColumns = gcnew List<Field^>();
			_recordLength = 1; // delete character
			_numRecords = Table->Rows->Count;
			_updateDate = DateTime::Now;
			_headerLength = FileDescriptorSize + FileDescriptorSize * Table->Columns->Count + 1;
			if (_columns == nullptr)
			{
				_columns = gcnew List<Field^>();
			}
			// Delete any fields from the columns list that are no 
			// longer in the data table.
			List<Field^> ^removeFields = gcnew List<Field^>();
			for each (Field ^fld in _columns)
			{
				if (Table->Columns->Contains(fld->ColumnName) == false)
				{
					removeFields->Add(fld);
				}
				else
				{
					tempColumns->Add(fld);
				}
			}
			for each (Field ^field in removeFields)
			{
				_columns->Remove(field);
			}

			// Add new columns that exist in the data table, but don't have a matching field yet.
			if (Table->Columns != nullptr)
			{
				for each (DataColumn ^dc in Table->Columns)
				{
					if (ColumnNameExists(dc->ColumnName))
					{
						continue;
					}
					Field ^fld = dynamic_cast<Field^>(dc);
					if (fld == nullptr)
					{
						fld = gcnew Field(dc);
					}

					tempColumns->Add(fld);
				}
			}

			_columns = tempColumns;

			// Recalculate the recordlength
			for each (Field ^fld in Columns)
			{
				_recordLength = _recordLength + fld->Length + 1;
			}
		}

		bool AttributeTable::ColumnNameExists(String ^name)
		{
			for each (Field ^fld in _columns)
			{
				if (fld->ColumnName == name)
				{
					return true;
				}
			}
			return false;
		}

		void AttributeTable::WriteTable()
		{
			if (_dataTable == nullptr)
			{
				return;
			}

			// _writer.Write((byte)0x20); // the deleted flag
			array<NumberConverter^> ^ncs = gcnew array<NumberConverter^>(_columns->Count);
			for (int i = 0; i < _columns->Count; i++)
			{
				Field ^fld = _columns[i];
				ncs[i] = gcnew NumberConverter(fld->Length, fld->DecimalCount);
			}
			for (int row = 0; row < _dataTable->Rows->Count; row++)
			{
				_writer->Write(safe_cast<Byte>(0x20)); // the deleted flag
				int len = _recordLength - 1;
				for (int fld = 0; fld < _columns->Count; fld++)
				{
					String ^name = _columns[fld]->ColumnName;
					Object ^columnValue = _dataTable->Rows[row][name];
					if (columnValue == nullptr || dynamic_cast<DBNull^>(columnValue) != nullptr)
					{
						WriteSpaces(_columns[fld]->Length);
					}
					else if (dynamic_cast<Decimal>(columnValue) != nullptr)
					{
						_writer->Write(ncs[fld]->ToChar(safe_cast<Decimal>(columnValue)));
					}
					else if (dynamic_cast<double>(columnValue) != nullptr)
					{
						//Write((double)columnValue, _columns[fld].Length, _columns[fld].DecimalCount);
						array<Char> ^test = ncs[fld]->ToChar(safe_cast<double>(columnValue));
						_writer->Write(test);
					}
					else if (dynamic_cast<float>(columnValue) != nullptr)
					{
						//Write((float)columnValue, _columns[fld].Length, _columns[fld].DecimalCount);
						Field ^currentField = _columns[fld];
						if (currentField->TypeCharacter == 'F')
						{
							String ^val = (safe_cast<float>(columnValue)).ToString();
							Write(val, currentField->Length);
						}
						else
						{
							array<Char> ^test = ncs[fld]->ToChar(safe_cast<float>(columnValue));
							_writer->Write(test);
						}
					}
					else if (dynamic_cast<int>(columnValue) != nullptr || dynamic_cast<short>(columnValue) != nullptr || dynamic_cast<Int64>(columnValue) != nullptr || dynamic_cast<Byte>(columnValue) != nullptr)
					{
						Write(Convert::ToInt64(columnValue), _columns[fld]->Length, _columns[fld]->DecimalCount);
					}
					else if (dynamic_cast<bool>(columnValue) != nullptr)
					{
						Write(safe_cast<bool>(columnValue));
					}
					else if (dynamic_cast<String^>(columnValue) != nullptr)
					{
						int length = _columns[fld]->Length;
						Write(safe_cast<String^>(columnValue), length);
					}
					else if (dynamic_cast<DateTime>(columnValue) != nullptr)
					{
						WriteDate(safe_cast<DateTime>(columnValue));
					}
					else
					{
						Write(safe_cast<String^>(columnValue), _columns[fld]->Length);
					}
					len -= _columns[fld]->Length;
				}
				// If, for some reason the column lengths don't add up to the total record length, fill with spaces.
				if (len > 0)
				{
					WriteSpaces(len);
				}
			}
		}

		void AttributeTable::WriteSpaces(int numspaces)
		{
			for (int I = 0; I < numspaces; I++)
			{
				_writer->Write(' ');
			}
		}

		void AttributeTable::Write(double number, int length, int decimalCount)
		{
			// write with 19 chars.
			String ^format = "{0:";
			for (int i = 0; i < decimalCount; i++)
			{
				if (i == 0)
				{
					format = format + "0.";
				}
				format = format + "0";
			}
			format = format + "}";
			String ^str = String::Format(format, number);
			for (int i = 0; i < length - str->Length; i++)
			{
				_writer->Write(safe_cast<Byte>(0x20));
			}
			for each (Char c in str)
			{
				_writer->Write(c);
			}

			// Attempting to store double as binary
			//_writer.Write(number);
		}

		void AttributeTable::Write(Int64 number, int length, int decimalCount)
		{
			String ^str = number.ToString();
			if (str->Length > length)
			{
				str = str->Substring(str->Length - length, length);
			}
			for (int i = 0; i < length - str->Length; i++)
			{
				_writer->Write(safe_cast<Byte>(0x20));
			}
			for each (Char c in str)
			{
				_writer->Write(c);
			}
		}

		void AttributeTable::Write(float number, int length, int decimalCount)
		{
			//string test = number.ToString(String.Format("{0:000000000.000000000}"));
			_writer->Write(String::Format("{0:000000000.000000000}", number));
			//_writer.Write(number);
		}

		void AttributeTable::Write(String ^text, int length)
		{
			// ensure string is not too big
			text = text->PadRight(length, ' ');
			String ^dbaseString = text->Substring(0, length);

			// will extra chars get written??
			_writer->Write(Encoding::Default->GetBytes(text->ToCharArray()));
			//foreach (char c in dbaseString)
			//{
			//    Encoding.UTF8.
			//    _writer.Write(c);
			//}

			int extraPadding = length - dbaseString->Length;
			for (int i = 0; i < extraPadding; i++)
			{
				_writer->Write(safe_cast<Byte>(0x20));
			}
		}

		void AttributeTable::WriteDate(DateTime date)
		{
			// YYYYMMDD format
			String ^test = date.ToString("yyyyMMdd");
			Write(test, 8);
			//_writer.Write(date.Year - 1900);
			//_writer.Write(date.Month);
			//_writer.Write(date.Day);
		}

		void AttributeTable::Write(bool flag)
		{
			if (flag)
			{
				_writer->Write("T");
			}
			else
			{
				_writer->Write("F");
			}
		}

		void AttributeTable::WriteHeader(BinaryWriter ^writer)
		{
			// write the output file type.
			writer->Write(_fileType);

			writer->Write(safe_cast<Byte>(_updateDate.Year - 1900));
			writer->Write(safe_cast<Byte>(_updateDate.Month));
			writer->Write(safe_cast<Byte>(_updateDate.Day));

			// write the number of records in the datafile.
			writer->Write(_numRecords);

			// write the length of the header structure.
			writer->Write(safe_cast<short>(_headerLength)); // 32 + 30 * numColumns

			// write the length of a record
			writer->Write(safe_cast<short>(_recordLength));

			// write the reserved bytes in the header
			for (int i = 0; i < 20; i++)
			{
				writer->Write(safe_cast<Byte>(0));
			}

			// write all of the header records
			Field ^CurrentField;
			for (int i = 0; i < _columns->Count; i++)
			{
				CurrentField = _columns[i];
				// write the field name
				for (int j = 0; j < 11; j++)
				{
					if (CurrentField->ColumnName->Length > j)
					{
						writer->Write(safe_cast<Byte>(CurrentField->ColumnName[j]));
					}
					else
					{
						writer->Write(safe_cast<Byte>(0));
					}
				}

				// write the field type
				writer->Write(CurrentField->TypeCharacter);

				// write the field data address, offset from the start of the record.
				writer->Write(0);

				// write the length of the field.
				writer->Write(CurrentField->Length);

				// write the decimal count.
				writer->Write(CurrentField->DecimalCount);

				// write the reserved bytes.
				for (int j = 0; j < 14; j++)
				{
					writer->Write(safe_cast<Byte>(0));
				}
			}
			// write the end of the field definitions marker
			writer->Write(safe_cast<Byte>(0x0D));
		}

		bool AttributeTable::IsNull(array<Char> ^CharArray)
		{
			for (int I = 0; I < CharArray->Length; I++)
			{
				if (CharArray[I] != ' ' && CharArray[I] != '\0')
				{
					return false;
				}
			}
			return true;
		}

		DataRow ^AttributeTable::ReadTableRowFromChars(int currentRow)
		{
			DataRow ^result = _dataTable->NewRow();

			Int64 start;
			if (_hasDeletedRecords == false)
			{
				start = currentRow * _recordLength;
			}
			else
			{
				start = _offsets[currentRow];
			}

			for (int col = 0; col < _dataTable->Columns->Count; col++)
			{
				// find the length of the field.
				Field ^CurrentField = _columns[col];


				// find the field type
				Char tempFieldType = CurrentField->TypeCharacter;

				// read the data.

				array<Char> ^cBuffer = gcnew array<Char>(CurrentField->Length);
				Array::Copy(_characterContent, start, cBuffer, 0, CurrentField->Length);
				start += CurrentField->Length;

				Object ^tempObject = DBNull::Value;
				if (IsNull(cBuffer))
				{
					continue;
				}


				switch (tempFieldType)
				{
					case 'L': // logical data type, one character (T,t,F,f,Y,y,N,n)
					{

						Char tempChar = cBuffer[0];
						if ((tempChar == 'T') || (tempChar == 't') || (tempChar == 'Y') || (tempChar == 'y'))
						{
							tempObject = true;
						}
						else
						{
							tempObject = false;
						}
						break;

					}
					case 'C': // character record.

						tempObject = (gcnew String(cBuffer))->Trim()->Replace("\0", ""); //.ToCharArray();
						break;
					case 'T':
						throw gcnew NotSupportedException();

					case 'D': // date data type.
					{

						//char[] ebuffer = new char[8];
						//ebuffer = _reader.ReadChars(8);

						//else
						//{

						String ^tempString = gcnew String(cBuffer, 0, 4);
						int year;
						if (int::TryParse(tempString, year) == false)
						{
							break;
						}
						int month;
						tempString = gcnew String(cBuffer, 4, 2);
						if (int::TryParse(tempString, month) == false)
						{
							break;
						}
						int day;
						tempString = gcnew String(cBuffer, 6, 2);
						if (int::TryParse(tempString, day) == false)
						{
							break;
						}


						tempObject = DateTime(year, month, day);

						// }
						break;
					}
					case 'F':
					case 'B':
					case 'N': // number - ESRI uses N for doubles and floats
					{

						String ^tempStr = gcnew String(cBuffer);
						tempObject = DBNull::Value;
						Type ^t = CurrentField->DataType;
						if (t == Byte::typeid)
						{
							Byte temp;
							if (Byte::TryParse(tempStr->Trim(), temp))
							{
								tempObject = temp;
							}
							else
							{
								// It is possible to store values larger than 255 with
								// three characters.  Therefore, we may have to upgrade the 
								// numeric type for the entire field to short.
								short upTest;
								if (short::TryParse(tempStr->Trim(), upTest))
								{
									// Since we were successful, we should upgrade the field to storing short values instead of byte values.
									UpgradeColumn(CurrentField, short::typeid, currentRow, col);
									tempObject = upTest;
								}
								else
								{
									UpgradeColumn(CurrentField, String::typeid, currentRow, col);
									tempObject = tempStr;
								}
							}
						}
						else if (t == short::typeid)
						{
							short temp;
							if (short::TryParse(tempStr->Trim(), temp))
							{
								tempObject = temp;
							}
							else
							{
								int upTest;
								if (int::TryParse(tempStr->Trim(), upTest))
								{
									UpgradeColumn(CurrentField, int::typeid, currentRow, col);
									tempObject = upTest;
								}
								else
								{
									UpgradeColumn(CurrentField, String::typeid, currentRow, col);
									tempObject = tempStr;
								}
							}
						}
						else if (t == int::typeid)
						{
							int temp;
							if (int::TryParse(tempStr->Trim(), temp))
							{
								tempObject = temp;
							}
							else
							{
								Int64 upTest;
								if (Int64::TryParse(tempStr->Trim(), upTest))
								{
									UpgradeColumn(CurrentField, Int64::typeid, currentRow, col);
									tempObject = upTest;
								}
								else
								{
									UpgradeColumn(CurrentField, String::typeid, currentRow, col);
									tempObject = tempStr;
								}
							}
						}
						else if (t == Int64::typeid)
						{
							Int64 temp;
							if (Int64::TryParse(tempStr->Trim(), temp))
							{
								tempObject = temp;
							}
							else
							{
								UpgradeColumn(CurrentField, String::typeid, currentRow, col);
								tempObject = tempStr;
							}
						}
						else if (t == float::typeid)
						{
							float temp;
							if (float::TryParse(tempStr->Trim(), temp))
							{
								tempObject = temp;
							}
							else
							{
								double upTest;
								if (double::TryParse(tempStr->Trim(), upTest))
								{
									UpgradeColumn(CurrentField, double::typeid, currentRow, col);
									tempObject = upTest;
								}
								else
								{
									UpgradeColumn(CurrentField, String::typeid, currentRow, col);
									tempObject = tempStr;
								}
							}
						}
						else if (t == double::typeid)
						{
							double temp;
							if (double::TryParse(tempStr->Trim(), temp))
							{
								tempObject = temp;
							}
							else
							{
								Decimal upTest;
								if (Decimal::TryParse(tempStr->Trim(), upTest))
								{
									UpgradeColumn(CurrentField, Decimal::typeid, currentRow, col);
									tempObject = upTest;
								}
								else
								{
									UpgradeColumn(CurrentField, String::typeid, currentRow, col);
									tempObject = tempStr;
								}
							}
						}
						else if (t == Decimal::typeid)
						{
							Decimal temp;
							if (Decimal::TryParse(tempStr->Trim(), temp))
							{
								tempObject = temp;
							}
							else
							{
								UpgradeColumn(CurrentField, String::typeid, currentRow, col);
								tempObject = tempStr;
							}
						}


						break;

					}
					default:
						throw gcnew NotSupportedException("Do not know how to parse Field type " + tempFieldType);
				}
				// j++;

				result[CurrentField->ColumnName] = tempObject;
			}

			return result;
		}

		void AttributeTable::ReadTableHeader(BinaryReader ^reader)
		{
			// type of reader.
			_fileType = reader->ReadByte();
			if (_fileType != 0x03)
			{
				throw gcnew NotSupportedException("Unsupported DBF reader Type " + _fileType);
			}

			// parse the update date information.
			int year = reader->ReadByte();
			int month = reader->ReadByte();
			int day = reader->ReadByte();
			_updateDate = DateTime(year + 1900, month, day);

			// read the number of records.
			_numRecords = reader->ReadInt32();

			// read the length of the header structure.
			_headerLength = reader->ReadInt16();

			// read the length of a record
			_recordLength = reader->ReadInt16();

			// skip the reserved bytes in the header.
			//in.skipBytes(20);
			reader->ReadBytes(20);
			// calculate the number of Fields in the header

			_numFields = (_headerLength - FileDescriptorSize - 1) / FileDescriptorSize;

			// _numFields = (_headerLength - FileDescriptorSize) / FileDescriptorSize;

			_columns = gcnew List<Field^>();

			for (int i = 0; i < _numFields; i++)
			{
				// read the field name				
				array<Char> ^buffer = reader->ReadChars(11);
				String ^name = gcnew String(buffer);
				int nullPoint = name->IndexOf(safe_cast<Char>(0));
				if (nullPoint != -1)
				{
					name = name->Substring(0, nullPoint);
				}


				// read the field type
				Char Code = safe_cast<Char>(reader->ReadByte());

				// read the field data address, offset from the start of the record.
				int dataAddress = reader->ReadInt32();

				// read the field length in bytes
				Byte tempLength = reader->ReadByte();


				// read the field decimal count in bytes
				Byte decimalcount = reader->ReadByte();

				// read the reserved bytes.
				//reader.skipBytes(14);
				reader->ReadBytes(14);
				int j = 1;
				String ^tempName = name;
				while (_dataTable->Columns->Contains(tempName))
				{
					tempName = name + j;
					j++;
				}
				name = tempName;
				Field ^myField = gcnew Field(name, Code, tempLength, decimalcount);
				myField->DataAddress = dataAddress; // not sure what this does yet

				_columns->Add(myField); // Store fields accessible by an index
				_dataTable->Columns->Add(myField);
			}

			// Last byte is a marker for the end of the field definitions.
			reader->ReadBytes(1);
		}

		List<int> ^AttributeTable::UpgradeColumn(Field ^oldDataColumn, Type ^newDataType, int currentRow, int columnIndex)
		{
			List<int> ^failureList = gcnew List<int>();
			array<Object^> ^newValues = gcnew array<Object^>(_dataTable->Rows->Count);
			String ^name = oldDataColumn->ColumnName;
			Field ^dc = gcnew Field(oldDataColumn->ColumnName, newDataType);
			dc->Length = oldDataColumn->Length;
			dc->DecimalCount = oldDataColumn->DecimalCount;
			for (int row = 0; row < currentRow; row++)
			{
				try
				{
					if (dynamic_cast<DBNull^>(_dataTable->Rows[row][name]) != nullptr)
					{
						newValues[row] = nullptr;
					}
					else
					{
						Object ^obj = _dataTable->Rows[row][name];

						Object ^newObj = Convert::ChangeType(obj, newDataType);
						newValues[row] = newObj;
					}
				}
				catch (...)
				{
					failureList->Add(row);
				}
			}
			_dataTable->Columns->Remove(oldDataColumn);
			_dataTable->Columns->Add(dc);
			_columns[columnIndex] = dc;
			for (int row = 0; row < currentRow; row++)
			{
				if (newValues[row] == nullptr)
				{
					_dataTable->Rows[row][name] = DBNull::Value;
				}
				else
				{
					_dataTable->Rows[row][name] = newValues[row];
				}
			}
			return failureList;
		}

		bool AttributeTable::AttributesPopulated::get()
		{
			return _attributesPopulated;
		}

		void AttributeTable::AttributesPopulated::set(bool value)
		{
			_attributesPopulated = value;
		}

		int AttributeTable::HeaderLength::get()
		{
			return _headerLength;
		}

		List<Field^> ^AttributeTable::Columns::get()
		{
			return _columns;
		}

		void AttributeTable::Columns::set(List<Field^> ^value)
		{
			_columns = value;
		}

		Byte AttributeTable::FileType::get()
		{
			return _fileType;
		}

		String ^AttributeTable::Filename::get()
		{
			return _filename;
		}

		void AttributeTable::Filename::set(String ^value)
		{
			_filename = value;
		}

		int AttributeTable::NumRecords::get()
		{
			return _numRecords;
		}

		IProgressHandler ^AttributeTable::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void AttributeTable::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
			_progressMeter = gcnew ProgressMeter(_progressHandler);
		}

		ProgressMeter ^AttributeTable::ProgressMeter::get()
		{
			return _progressMeter;
		}

		void AttributeTable::ProgressMeter::set(ProgressMeter ^value)
		{
			_progressMeter = value;
		}

		int AttributeTable::RecordLength::get()
		{
			return _recordLength;
		}

		DataTable ^AttributeTable::Table::get()
		{
			if (_attributesPopulated == false)
			{
				Fill(_numRecords);
			}
			return _dataTable;
		}

		void AttributeTable::Table::set(DataTable ^value)
		{
			_dataTable = value;
		}

		DateTime AttributeTable::UpdateDate::get()
		{
			return _updateDate;
		}

		void AttributeTable::OnAttributesFilled()
		{
			AttributesFilled(this, gcnew EventArgs());
		}
	}
}
