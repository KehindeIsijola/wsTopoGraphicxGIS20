#include "dBaseWriter.h"
#include "dBaseHeader.h"

using namespace System;
using namespace System::Collections;
using namespace System::Diagnostics;
using namespace System::IO;
using namespace MapWindow::Analysis::Logging;
using namespace MapWindow::Components;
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

					dBaseWriter::dBaseWriter(String ^filename)
					{
						if (filename == nullptr)
						{
							throw gcnew ArgumentNullException("filename");
						}
						_filename = filename;
						FileStream ^filestream = gcnew FileStream(filename, FileMode::Create, FileAccess::Write, FileShare::Write);
						_writer = gcnew BinaryWriter(filestream);
					}

					void dBaseWriter::Write(dBaseHeader ^header)
					{
						if (header == nullptr)
						{
							throw gcnew ArgumentNullException("header");
						}
						if (recordsWritten)
						{
							throw gcnew InvalidOperationException("Records have already been written. Header file needs to be written first.");
						}
						headerWritten = true;
						header->WriteHeader(_writer);
						_header = header;
					}

					void dBaseWriter::Write(System::Data::DataRow ^columnValues, System::Data::DataTable ^Table)
					{

						if (columnValues == nullptr)
						{
							ArgumentNullException ^ex = gcnew ArgumentNullException("The columnValues parameter was null");
							LogManager::DefaultLogManager::Exception(ex);
							throw ex;
						}
						if (!headerWritten)
						{
							InvalidOperationException ^ex = gcnew InvalidOperationException("Header records need to be written first.");
							LogManager::DefaultLogManager::Exception(ex);
							throw ex;
						}
						if (columnValues->Table == nullptr)
						{
							InvalidDataException ^ex = gcnew InvalidDataException("Table property of columnValues parameter cannot be null.");
							LogManager::DefaultLogManager::Exception(ex);
							throw ex;
						}

						_writer->Write(safe_cast<Byte>(0x20)); // the deleted flag

						for (int i = 0; i < _header->NumFields; i++)
						{

							Object ^columnValue = columnValues[_header->Fields[i]->Name];
							if (columnValue == nullptr || dynamic_cast<DBNull^>(columnValue) != nullptr)
							{
								WriteSpaces(_header->Fields[i]->Length);
							}
							if (dynamic_cast<double>(columnValue) != nullptr)
							{
								Write(safe_cast<double>(columnValue), _header->Fields[i]->Length, _header->Fields[i]->DecimalCount);
							}
							else if (dynamic_cast<float>(columnValue) != nullptr)
							{
								Write(safe_cast<float>(columnValue), _header->Fields[i]->Length, _header->Fields[i]->DecimalCount);
							}
							else if (dynamic_cast<bool>(columnValue) != nullptr)
							{
								Write(safe_cast<bool>(columnValue));
							}
							else if (dynamic_cast<String^>(columnValue) != nullptr)
							{
								int length = _header->Fields[i]->Length;
								Write(safe_cast<String^>(columnValue), length);
							}
							else if (dynamic_cast<DateTime>(columnValue) != nullptr)
							{
								Write(safe_cast<DateTime>(columnValue));
							}
						}

					}

					void dBaseWriter::WriteSpaces(int numspaces)
					{
						for (int I = 0; I < numspaces; I++)
						{
							_writer->Write(' ');
						}
					}

					void dBaseWriter::Write(System::Data::DataTable ^Table)
					{
						_header = gcnew dBaseHeader();

						for each (System::Data->DataRow ^dr in Table->Rows)
						{
							Write(dr, Table);
						}
					}

					void dBaseWriter::Write(ArrayList ^columnValues)
					{
						if (columnValues == nullptr)
						{
							ArgumentNullException ^ex = gcnew ArgumentNullException("The columnValues parameter was null");
							LogManager::DefaultLogManager::Exception(ex);
							throw ex;
						}
						if (!headerWritten)
						{
							InvalidOperationException ^ex = gcnew InvalidOperationException("Header records need to be written first.");
							LogManager::DefaultLogManager::Exception(ex);
							throw ex;
						}
						if (columnValues->Count != this->_header->NumFields)
						{
							InvalidDataException ^ex = gcnew InvalidDataException("The number of values does not match the number of columns for this dbf.");
							LogManager::DefaultLogManager::Exception(ex);
							throw ex;
						}

						_writer->Write(safe_cast<Byte>(0x20)); // the deleted flag
						int i = 0;
						for each (Object ^columnValue in columnValues)
						{
							if (dynamic_cast<double>(columnValue) != nullptr)
							{
								Write(safe_cast<double>(columnValue), _header->Fields[i]->Length, _header->Fields[i]->DecimalCount);
							}
							else if (dynamic_cast<float>(columnValue) != nullptr)
							{
								Write(safe_cast<float>(columnValue), _header->Fields[i]->Length, _header->Fields[i]->DecimalCount);
							}
							else if (dynamic_cast<bool>(columnValue) != nullptr)
							{
								Write(safe_cast<bool>(columnValue));
							}
							else if (dynamic_cast<String^>(columnValue) != nullptr)
							{
								int length = _header->Fields[i]->Length;
								Write(safe_cast<String^>(columnValue), length);
							}
							else if (dynamic_cast<DateTime>(columnValue) != nullptr)
							{
								Write(safe_cast<DateTime>(columnValue));
							}
							i++;
						}

					}

					void dBaseWriter::Write(double number, int length, int decimalCount)
					{
						// write with 19 chars.
						String ^format = "{0:";
						for (int i = 0; i < decimalCount;i++)
						{
							if (i == 0)
							{
								format = format + "0.";
							}
							format = format + "0";
						}
						format = format + "}";
						String ^str = String::Format(format,number);
						for (int i = 0; i < length - str->Length; i++)
						{
							_writer->Write(safe_cast<Byte>(0x20));
						}
						for each (Char c in str)
						{
							_writer->Write(c);
						}
					}

					void dBaseWriter::Write(float number, int length, int decimalCount)
					{
						_writer->Write(String::Format("{0:000000000.000000000}",number));
					}

					void dBaseWriter::Write(String ^text, int length)
					{
						// ensure string is not too big
						text = text->PadRight(length,' ');
						String ^dbaseString = text->Substring(0,length);

						// will extra chars get written??
						for each (Char c in dbaseString)
						{
							_writer->Write(c);
						}

						int extraPadding = length - dbaseString->Length;
						for (int i = 0; i < extraPadding; i++)
						{
							_writer->Write(safe_cast<Byte>(0x20));
						}
					}

					void dBaseWriter::Write(DateTime date)
					{
						_writer->Write(date.Year - 1900);
						_writer->Write(date.Month);
						_writer->Write(date.Day);
					}

					void dBaseWriter::Write(bool flag)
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

					void dBaseWriter::Close()
					{
						_writer->Close();
					}
				}
			}
		}
	}
}
