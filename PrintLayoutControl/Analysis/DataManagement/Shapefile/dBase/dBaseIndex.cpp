#include "dBaseIndex.h"
#include "dBaseHeader.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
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

					List<Int64> ^dBaseIndex::GetIndex(String ^filename)
					{
						List<Int64> ^OffsetsCopy = gcnew List<Int64>();
						_offsets = gcnew List<Int64>();
						if (filename == nullptr)
						{
							throw gcnew ArgumentNullException(filename);
						}
						// check for the file existing here, otherwise we will not get an error
						//until we read the first record or read the header.
						if (!System::IO::File::Exists(filename))
						{
							throw gcnew System::IO::FileNotFoundException(String::Format("Could not find file \"{0}\"", filename));
						}
						_filename = filename;

						_header = gcnew dBaseHeader();
						// read the header
						System::IO::FileStream ^stream = gcnew System::IO::FileStream(filename, System::IO::FileMode::Open, System::IO::FileAccess::Read);
						System::IO::BinaryReader ^binaryreader = gcnew System::IO::BinaryReader(stream);
						_header->ReadHeader(binaryreader);

						int iCurrentRecord = 0;
						Int64 CurrentOffset = _header->HeaderLength;
						Byte DeleteChar = Convert::ToByte('*');
						int RowLength = _header->RecordLength;
						while (iCurrentRecord < _header->NumRecords)
						{
							int Val = stream->ReadByte();
							if (stream->ReadByte() != DeleteChar)
							{
								_offsets->Add(CurrentOffset);
								OffsetsCopy->Add(CurrentOffset);
								iCurrentRecord++;
							}
							stream->Seek(RowLength - 1, System::IO::SeekOrigin::Current);
							CurrentOffset += RowLength;
						}
						binaryreader->Close();
						stream->Close();
						binaryreader->Close();
						return OffsetsCopy;




					}

					Int64 dBaseIndex::default::get(int index)
					{
						return _offsets[index];
					}
				}
			}
		}
	}
}
