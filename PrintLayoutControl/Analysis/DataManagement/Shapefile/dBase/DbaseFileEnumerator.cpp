#include "DbaseFileEnumerator.h"
#include "dBaseReader.h"
#include "dBaseHeader.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
using namespace System::Collections;
using namespace System::IO;
using namespace System::Globalization;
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

					DbaseFileEnumerator::DbaseFileEnumerator(dBaseReader ^parent)
					{
						_parent = parent;
						FileStream ^stream = gcnew FileStream(parent->Filename, FileMode::Open, FileAccess::Read, FileShare::Read);
						_dbfStream = gcnew BinaryReader(stream);
						ReadHeader();
					}

					void DbaseFileEnumerator::Reset()
					{
						throw gcnew InvalidOperationException();
					}

					Int64 DbaseFileEnumerator::CurrentOffset::get()
					{
						return _currentOffset;
					}

					bool DbaseFileEnumerator::MoveNext()
					{
						_iCurrentRecord++;
						if (_iCurrentRecord <= _header->NumRecords)
						{
							_currentOffset = _dbfStream->BaseStream->Position;
							_arrayList = this->Read();

						}
						bool more = true;
						if (_iCurrentRecord > _header->NumRecords)
						{
							this->_dbfStream->Close();
							more = false;
						}
						return more;
					}

					Object ^DbaseFileEnumerator::Current::get()
					{
						return _arrayList;
					}

					void DbaseFileEnumerator::ReadHeader()
					{
						_header = gcnew dBaseHeader();
						// read the header
						_header->ReadHeader(_dbfStream);

						// how many records remain
						_readPosition = _header->HeaderLength;
					}

					ArrayList ^DbaseFileEnumerator::Read()
					{
						ArrayList ^attrs = nullptr;

						bool foundRecord = false;

						// Scan through deleted records until we reach the next record
						while (!foundRecord)
						{
							// read the deleted flag
							Char tempDeleted = safe_cast<Char>(_dbfStream->ReadChar());
							if (tempDeleted != '*')
							{
								foundRecord = true;
								break;
							}
							_dbfStream->BaseStream->Seek(_header->RecordLength - 1, SeekOrigin::Current);

						}

						// retrieve the record length
						int tempNumFields = _header->NumFields;

						// storage for the actual values
						attrs = gcnew ArrayList(tempNumFields);

						// read the record length
						int tempRecordLength = 1; // for the deleted character just read.

						// read the Fields
						for (int j = 0; j < tempNumFields; j++)
						{

							// find the length of the field.
							int tempFieldLength = _header->Fields[j]->Length;
							tempRecordLength = tempRecordLength + tempFieldLength;

							// find the field type
							Char tempFieldType = _header->Fields[j]->DbaseType;

							// read the data.
							Object ^tempObject = nullptr;

							switch (tempFieldType)
							{
								case 'L': // logical data type, one character (T,t,F,f,Y,y,N,n)
								{
									Char tempChar = safe_cast<Char>(_dbfStream->ReadByte());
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
								{
									array<Char> ^sbuffer = gcnew array<Char>(tempFieldLength);
									sbuffer = _dbfStream->ReadChars(tempFieldLength);
									// use an encoding to ensure all 8 bits are loaded
									// tempObject = new string(sbuffer, "ISO-8859-1").Trim();								

									//HACK: this can be made more efficient
									tempObject = (gcnew String(sbuffer))->Trim()->Replace("\0", String::Empty); //.ToCharArray();
									break;

								}
								case 'D': // date data type.
								{
									array<Char> ^ebuffer = gcnew array<Char>(8);
									ebuffer = _dbfStream->ReadChars(8);
									if (IsNull(ebuffer))
									{
										tempObject = DBNull::Value;
									}
									else
									{

										String ^tempString = gcnew String(ebuffer, 0, 4);
										int year = Int32::Parse(tempString, CultureInfo::InvariantCulture);
										tempString = gcnew String(ebuffer, 4, 2);
										int month = Int32::Parse(tempString, CultureInfo::InvariantCulture);
										tempString = gcnew String(ebuffer, 6, 2);
										int day = Int32::Parse(tempString, CultureInfo::InvariantCulture);
										tempObject = DateTime(year, month, day);

									}
									break;

								}
								case 'N': // number - ESRI uses N for doubles and floats
								case 'F': // floating point number - reading non-esri floats
								{
									array<Char> ^fbuffer = gcnew array<Char>(tempFieldLength);
									fbuffer = _dbfStream->ReadChars(tempFieldLength);
									String ^tempStr = gcnew String(fbuffer);
									// Check for DBNULL
									if (IsNull(fbuffer))
									{
										tempObject = DBNull::Value;
									}
									else
									{
										try
										{
											tempObject = Double::Parse(tempStr->Trim(), CultureInfo::InvariantCulture);
										}
										catch (FormatException ^e1)
										{

											// Returning string here will create trouble with specific types.
											// return null.
											// if we can't format the number, just save it as a string
											// instead of saving as string, check for null
											// tempObject = tempString;
											tempObject = DBNull::Value;


										}
									}
									break;

								}
								default:
									throw gcnew NotSupportedException("Do not know how to parse Field type " + tempFieldType);
							}
							attrs->Add(tempObject);
						}


						// ensure that the full record has been read.

						if (tempRecordLength < _header->RecordLength)
						{
							_dbfStream->BaseStream->Seek(_header->RecordLength - tempRecordLength, SeekOrigin::Current);
						}


						return attrs;
					}

					bool DbaseFileEnumerator::IsNull(array<Char> ^CharArray)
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
				}
			}
		}
	}
}
