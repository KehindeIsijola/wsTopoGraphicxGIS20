#include "Commands.h"
#include "dBaseHeader.h"
#include "dBaseReader.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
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

					Commands::Commands(String ^Filename)
					{
						if (Filename == nullptr)
						{
							throw gcnew ArgumentNullException(Filename);
						}
						// check for the file existing here, otherwise we will not get an error
						//until we read the first record or read the header.
						if (!File::Exists(Filename))
						{
							throw gcnew FileNotFoundException(String::Format("Could not find file \"{0}\"", Filename));
						}
						_Filename = Filename;

						dBaseReader ^dr = gcnew dBaseReader(Filename);
						_Header = dr->GetHeader();
					}

					ArrayList ^Commands::Read(Int64 Offset, String ^Filename)
					{
						if (_Header == nullptr)
						{
							throw gcnew InvalidOperationException("The Header for the file specified was null.");
						}
						FileStream ^stream = gcnew FileStream(_Filename, System::IO::FileMode::Open);
						stream->Seek(Offset, SeekOrigin::Begin);
						_dbfStream = gcnew BinaryReader(stream);
						ArrayList ^result = Read();
						_dbfStream->Close();
						stream->Close();
						return result;
					}

					ArrayList ^Commands::Read(int FID)
					{
						Int64 Offset = 0;
						int I = -1;
						if (_Header == nullptr)
						{
							throw gcnew InvalidOperationException("The Header for the file specified was null.");
						}
						FileStream ^stream = gcnew FileStream(_Filename, System::IO::FileMode::Open);
						// It might seem like you could guess that the minimum would be the row length times the offset,
						// but the potential for deleted rows means we need to count the existing rows along the way.
						Offset = _Header->HeaderLength;
						stream->Seek(Offset, SeekOrigin::Begin);
						_dbfStream = gcnew BinaryReader(stream);
						while (I < FID)
						{
							if (_dbfStream->PeekChar() != '*')
							{
								I++;
							}
							stream->Seek(_Header->RecordLength, SeekOrigin::Current);
						}


						ArrayList ^result = Read();
						_dbfStream->Close();
						stream->Close();
						return result;
					}

					ArrayList ^Commands::Read()
					{
						ArrayList ^attrs = nullptr;

						bool foundRecord = false;
						while (!foundRecord)
						{
							// retrieve the record length
							int tempNumFields = _Header->NumFields;

							// storage for the actual values
							attrs = gcnew ArrayList(tempNumFields);

							// read the deleted flag
							Char tempDeleted = safe_cast<Char>(_dbfStream->ReadChar());

							// read the record length
							int tempRecordLength = 1; // for the deleted character just read.

							// read the Fields
							for (int j = 0; j < tempNumFields; j++)
							{
								// find the length of the field.
								int tempFieldLength = _Header->Fields[j]->Length;
								tempRecordLength = tempRecordLength + tempFieldLength;

								// find the field type
								Char tempFieldType = _Header->Fields[j]->DbaseType;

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
										tempObject = (gcnew String(sbuffer))->Trim()->Replace("\0",String::Empty); //.ToCharArray();
										break;

									}
									case 'D': // date data type.
									{
										array<Char> ^ebuffer = gcnew array<Char>(8);
										ebuffer = _dbfStream->ReadChars(8);
										String ^tempString = gcnew String(ebuffer, 0, 4);
										int year = Int32::Parse(tempString, CultureInfo::InvariantCulture);
										tempString = gcnew String(ebuffer, 4, 2);
										int month = Int32::Parse(tempString, CultureInfo::InvariantCulture);
										tempString = gcnew String(ebuffer, 6, 2);
										int day = Int32::Parse(tempString, CultureInfo::InvariantCulture);
										tempObject = DateTime(year, month, day);
										break;

									}
									case 'N': // number
									case 'F': // floating point number
									{
										array<Char> ^fbuffer = gcnew array<Char>(tempFieldLength);
										fbuffer = _dbfStream->ReadChars(tempFieldLength);
										tempString = gcnew String(fbuffer);
										try
										{
											tempObject = Double::Parse(tempString->Trim(), CultureInfo::InvariantCulture);
										}
										catch (FormatException ^e1)
										{
											// if we can't format the number, just save it as a string
											tempObject = tempString;
										}
										break;

									}
									default:
										throw gcnew NotSupportedException("Do not know how to parse Field type " + tempFieldType);
								}
								attrs->Add(tempObject);
							}

							// ensure that the full record has been read.
							if (tempRecordLength < _Header->RecordLength)
							{
								array<Byte> ^tempbuff = gcnew array<Byte>(_Header->RecordLength - tempRecordLength);
								tempbuff = _dbfStream->ReadBytes(_Header->RecordLength - tempRecordLength);
							}

							// add the row if it is not deleted.
							if (tempDeleted != '*')
							{
								foundRecord = true;
							}
						}
						return attrs;
					}

					dBaseHeader ^Commands::GetHeader()
					{
						if (_Header == nullptr)
						{
							FileStream ^stream = gcnew FileStream(_Filename, System::IO::FileMode::Open);
							_dbfStream = gcnew BinaryReader(stream);

							_Header = gcnew dBaseHeader();
							// read the header
							_Header->ReadHeader(_dbfStream);

							_dbfStream->Close();
							stream->Close();

						}
						return _Header;
					}
				}
			}
		}
	}
}
