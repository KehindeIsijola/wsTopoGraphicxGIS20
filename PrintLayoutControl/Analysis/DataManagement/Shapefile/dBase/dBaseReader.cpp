#include "dBaseReader.h"
#include "dBaseHeader.h"
#include "DbaseFileEnumerator.h"

using namespace System;
using namespace System::Collections;
using namespace System::Diagnostics;
using namespace System::Globalization;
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

					dBaseReader::dBaseReader(String ^filename)
					{
						if (filename == nullptr)
						{
							throw gcnew ArgumentNullException(filename);
						}
						// check for the file existing here, otherwise we will not get an error
						//until we read the first record or read the header.
						if (!File::Exists(filename))
						{
							throw gcnew FileNotFoundException(String::Format("Could not find file \"{0}\"",filename));
						}
						_filename = filename;

					}

					dBaseHeader ^dBaseReader::GetHeader()
					{
						if (_header == nullptr)
						{
							FileStream ^stream = gcnew FileStream(_filename, System::IO::FileMode::Open);
							BinaryReader ^dbfStream = gcnew BinaryReader(stream);

							_header = gcnew dBaseHeader();
							// read the header
							_header->ReadHeader(dbfStream);

							dbfStream->Close();
							stream->Close();

						}
						return _header;
					}

					String ^dBaseReader::Filename::get()
					{
						return _filename;
					}

					void dBaseReader::Filename::set(String ^value)
					{
						_filename = value;
					}

					System::Collections::IEnumerator ^dBaseReader::GetEnumerator()
					{
						return gcnew DbaseFileEnumerator(this);
					}
				}
			}
		}
	}
}
