#include "dBaseHeader.h"
#include "FieldDescriptor.h"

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

					dBaseHeader::dBaseHeader()
					{
					}

					DateTime dBaseHeader::LastUpdateDate::get()
					{
						return _updateDate;
					}

					int dBaseHeader::NumFields::get()
					{
						return _numFields;
					}

					void dBaseHeader::NumFields::set(int value)
					{
						_numFields = value;
					}

					int dBaseHeader::NumRecords::get()
					{
						return _numRecords;
					}

					void dBaseHeader::NumRecords::set(int value)
					{
						_numRecords = value;
					}

					int dBaseHeader::RecordLength::get()
					{
						return _recordLength;
					}

					int dBaseHeader::HeaderLength::get()
					{
						return _headerLength;
					}

					void dBaseHeader::AddColumn(String ^fieldName, Char fieldType, int fieldLength, int decimalCount)
					{
						if (fieldLength <= 0)
						{
							fieldLength = 1;
						}
						if (_fieldDescriptions == nullptr)
						{
							_fieldDescriptions = gcnew array<FieldDescriptor^>(0);
						}
						int tempLength = 1; // the length is used for the offset, and there is a * for deleted as the first byte
						array<FieldDescriptor^> ^tempFieldDescriptors = gcnew array<FieldDescriptor^>(_fieldDescriptions->Length + 1);
						for (int i = 0; i < _fieldDescriptions->Length; i++)
						{
							_fieldDescriptions[i]->DataAddress = tempLength;
							tempLength = tempLength + _fieldDescriptions[i]->Length;
							tempFieldDescriptors[i] = _fieldDescriptions[i];
						}
						tempFieldDescriptors[_fieldDescriptions->Length] = gcnew FieldDescriptor();
						tempFieldDescriptors[_fieldDescriptions->Length]->Length = fieldLength;
						tempFieldDescriptors[_fieldDescriptions->Length]->DecimalCount = decimalCount;
						tempFieldDescriptors[_fieldDescriptions->Length]->DataAddress = tempLength;

						// set the field name
						String ^tempFieldName = fieldName;
						if (tempFieldName == nullptr)
						{
							tempFieldName = "NoName";
						}
						if (tempFieldName->Length > 11)
						{
							tempFieldName = tempFieldName->Substring(0,11);
							Trace::Write("FieldName " + fieldName + " is longer than 11 characters, truncating to " + tempFieldName);
						}
						tempFieldDescriptors[_fieldDescriptions->Length]->Name = tempFieldName;

						// the field type
						if ((fieldType == 'C') || (fieldType == 'c'))
						{
							tempFieldDescriptors[_fieldDescriptions->Length]->DbaseType = 'C';
							if (fieldLength > 254)
							{
								Trace::WriteLine("Field Length for " + fieldName + " set to " + fieldLength + " Which is longer than 254, not consistent with dbase III");
							}
						}
						else if ((fieldType == 'S') || (fieldType == 's'))
						{
							tempFieldDescriptors[_fieldDescriptions->Length]->DbaseType = 'C';
							Trace::WriteLine("Field type for " + fieldName + " set to S which is flat out wrong people!, I am setting this to C, in the hopes you meant character.");
							if (fieldLength > 254)
							{
								Trace::WriteLine("Field Length for " + fieldName + " set to " + fieldLength + " Which is longer than 254, not consistent with dbase III");
							}
							tempFieldDescriptors[_fieldDescriptions->Length]->Length = 8;
						}
						else if ((fieldType == 'D') || (fieldType == 'd'))
						{
							tempFieldDescriptors[_fieldDescriptions->Length]->DbaseType = 'D';
							if (fieldLength != 8)
							{
								Trace::WriteLine("Field Length for " + fieldName + " set to " + fieldLength + " Setting to 8 digets YYYYMMDD");
							}
							tempFieldDescriptors[_fieldDescriptions->Length]->Length = 8;
						}
						else if ((fieldType == 'F') || (fieldType == 'f'))
						{
							tempFieldDescriptors[_fieldDescriptions->Length]->DbaseType = 'F';
							if (fieldLength > 20)
							{
								Trace::WriteLine("Field Length for " + fieldName + " set to " + fieldLength + " Preserving length, but should be set to Max of 20 not valid for dbase IV, and UP specification, not present in dbaseIII.");
							}
						}
						else if ((fieldType == 'N') || (fieldType == 'n'))
						{
							tempFieldDescriptors[_fieldDescriptions->Length]->DbaseType = 'N';
							if (fieldLength > 18)
							{
								Trace::WriteLine("Field Length for " + fieldName + " set to " + fieldLength + " Preserving length, but should be set to Max of 18 for dbase III specification.");
							}
							if (decimalCount < 0)
							{
								Trace::WriteLine("Field Decimal Position for " + fieldName + " set to " + decimalCount + " Setting to 0 no decimal data will be saved.");
								tempFieldDescriptors[_fieldDescriptions->Length]->DecimalCount = 0;
							}
							if (decimalCount > fieldLength - 1)
							{
								Trace::WriteLine("Field Decimal Position for " + fieldName + " set to " + decimalCount + " Setting to " + (fieldLength - 1) + " no non decimal data will be saved.");
								tempFieldDescriptors[_fieldDescriptions->Length]->DecimalCount = fieldLength - 1;
							}
						}
						else if ((fieldType == 'L') || (fieldType == 'l'))
						{
							tempFieldDescriptors[_fieldDescriptions->Length]->DbaseType = 'L';
							if (fieldLength != 1)
							{
								Trace::WriteLine("Field Length for " + fieldName + " set to " + fieldLength + " Setting to length of 1 for logical fields.");
							}
							tempFieldDescriptors[_fieldDescriptions->Length]->Length = 1;
						}
						else
						{
							throw gcnew NotSupportedException("Unsupported field type " + fieldType + " For column " + fieldName);
						}
						// the length of a record
						tempLength = tempLength + tempFieldDescriptors[_fieldDescriptions->Length]->Length;

						// set the new fields.
						_fieldDescriptions = tempFieldDescriptors;
						_headerLength = 33 + 32 * _fieldDescriptions->Length;
						_numFields = _fieldDescriptions->Length;
						_recordLength = tempLength;
					}

					int dBaseHeader::RemoveColumn(String ^fieldName)
					{
						int retCol = -1;
						int tempLength = 1;
						array<FieldDescriptor^> ^tempFieldDescriptors = gcnew array<FieldDescriptor^>(_fieldDescriptions->Length - 1);
						for (int i = 0, j = 0; i < _fieldDescriptions->Length; i++)
						{
							if (fieldName->ToLower() != (_fieldDescriptions[i]->Name->Trim()->ToLower()))
							{
								// if this is the last field and we still haven't found the
								// named field
								if (i == j && i == _fieldDescriptions->Length - 1)
								{
									return retCol;
								}
								tempFieldDescriptors[j] = _fieldDescriptions[i];
								tempFieldDescriptors[j]->DataAddress = tempLength;
								tempLength += tempFieldDescriptors[j]->Length;
								// only increment j on non-matching fields
								j++;
							}
							else
							{
								retCol = i;
							}
						}

						// set the new fields.
						_fieldDescriptions = tempFieldDescriptors;
						_headerLength = 33 + 32 * _fieldDescriptions->Length;
						_numFields = _fieldDescriptions->Length;
						_recordLength = tempLength;

						return retCol;
					}

					void dBaseHeader::ReadHeader(BinaryReader ^reader)
					{
						// type of reader.
						_fileType = reader->ReadByte();
						if (_fileType != 0x03)
						{
							throw gcnew NotSupportedException("Unsupported DBF reader Type " + _fileType);
						}

						// parse the update date information.
						int year = safe_cast<int>(reader->ReadByte());
						int month = safe_cast<int>(reader->ReadByte());
						int day = safe_cast<int>(reader->ReadByte());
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
						_numFields = (_headerLength - FileDescriptorSize -1) / FileDescriptorSize;

						// read all of the header records
						_fieldDescriptions = gcnew array<FieldDescriptor^>(_numFields);
						for (int i = 0; i < _numFields; i++)
						{
							_fieldDescriptions[i] = gcnew FieldDescriptor();

							// read the field name				
							array<Char> ^buffer = gcnew array<Char>(11);
							buffer = reader->ReadChars(11);
							String ^name = gcnew String(buffer);
							int nullPoint = name->IndexOf(safe_cast<Char>(0));
							if (nullPoint != -1)
							{
								name = name->Substring(0,nullPoint);
							}
							_fieldDescriptions[i]->Name = name;

							// read the field type
							_fieldDescriptions[i]->DbaseType = safe_cast<Char>(reader->ReadByte());

							// read the field data address, offset from the start of the record.
							_fieldDescriptions[i]->DataAddress = reader->ReadInt32();

							// read the field length in bytes
							int tempLength = safe_cast<int>(reader->ReadByte());
							if (tempLength < 0)
							{
								tempLength = tempLength + 256;
							}
							_fieldDescriptions[i]->Length = tempLength;

							// read the field decimal count in bytes
							_fieldDescriptions[i]->DecimalCount = safe_cast<int>(reader->ReadByte());

							// read the reserved bytes.
							//reader.skipBytes(14);
							reader->ReadBytes(14);
						}

						// Last byte is a marker for the end of the field definitions.
						reader->ReadBytes(1);
					}

					void dBaseHeader::SetNumRecords(int inNumRecords)
					{
						_numRecords = inNumRecords;
					}

					void dBaseHeader::WriteHeader(BinaryWriter ^writer)
					{
						// write the output file type.
						writer->Write(safe_cast<Byte>(_fileType));

						writer->Write(safe_cast<Byte>(_updateDate.Year - 1900));
						writer->Write(safe_cast<Byte>(_updateDate.Month));
						writer->Write(safe_cast<Byte>(_updateDate.Day));

						// write the number of records in the datafile.
						writer->Write(_numRecords);

						// write the length of the header structure.
						writer->Write(safe_cast<short>(_headerLength));

						// write the length of a record
						writer->Write(safe_cast<short>(_recordLength));

						// write the reserved bytes in the header
						for (int i = 0; i < 20; i++)
						{
							writer->Write(safe_cast<Byte>(0));
						}

						// write all of the header records
						int tempOffset = 0;
						for (int i = 0; i < _fieldDescriptions->Length; i++)
						{
							// write the field name
							for (int j = 0; j < 11; j++)
							{
								if (_fieldDescriptions[i]->Name->Length > j)
								{
									 writer->Write(safe_cast<Byte>(_fieldDescriptions[i]->Name[j]));
								}
								else
								{
									writer->Write(safe_cast<Byte>(0));
								}
							}

							// write the field type
							writer->Write(safe_cast<Char>(_fieldDescriptions[i]->DbaseType));

							// write the field data address, offset from the start of the record.
							writer->Write(0);
							tempOffset += _fieldDescriptions[i]->Length;

							// write the length of the field.
							writer->Write(safe_cast<Byte>(_fieldDescriptions[i]->Length));

							// write the decimal count.
							writer->Write(safe_cast<Byte>(_fieldDescriptions[i]->DecimalCount));

							// write the reserved bytes.
							for (int j = 0; j < 14; j++)
							{
								writer->Write(safe_cast<Byte>(0));
							}
						}

						// write the end of the field definitions marker
						writer->Write(safe_cast<Byte>(0x0D));
					}

					array<FieldDescriptor^> ^dBaseHeader::Fields::get()
					{
						return _fieldDescriptions;
					}
				}
			}
		}
	}
}
