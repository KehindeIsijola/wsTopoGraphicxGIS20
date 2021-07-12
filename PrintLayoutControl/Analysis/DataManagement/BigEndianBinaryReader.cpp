#include "BigEndianBinaryReader.h"

using namespace System;
using namespace System::Text;
using namespace System::Diagnostics;
using namespace MapWindow::Data::IO;
namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{

			BigEndianBinaryReader::BigEndianBinaryReader(System::IO::Stream ^stream) : System::IO::BinaryReader(stream)
			{
			}

			BigEndianBinaryReader::BigEndianBinaryReader(System::IO::Stream ^input, Encoding ^encoding) : System::IO::BinaryReader(input, encoding)
			{
			}

			int BigEndianBinaryReader::ReadInt32BE()
			{
				// big endian
				array<Byte> ^byteArray = gcnew array<Byte>(4);
				int iBytesRead = Read(byteArray, 0, 4);
				Debug::Assert(iBytesRead == 4);

				Array::Reverse(byteArray);
				return BitConverter::ToInt32(byteArray, 0);
			}

			double BigEndianBinaryReader::ReadDoubleBE()
			{
				// big endian
				array<Byte> ^byteArray = gcnew array<Byte>(8);
				int iBytesRead = Read(byteArray, 0, 8);
				Debug::Assert(iBytesRead == 8);

				Array::Reverse(byteArray);
				return BitConverter::ToDouble(byteArray, 0);
			}
		}
	}
}
