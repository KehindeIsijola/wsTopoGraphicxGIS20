#include "BigEndianBinaryWriter.h"

using namespace System;
using namespace System::Diagnostics;
using namespace System::IO;
using namespace System::Text;
using namespace MapWindow::Data::IO;
namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{

			BigEndianBinaryWriter::BigEndianBinaryWriter() : BinaryWriter()
			{
			}

			BigEndianBinaryWriter::BigEndianBinaryWriter(Stream ^output) : BinaryWriter(output)
			{
			}

			BigEndianBinaryWriter::BigEndianBinaryWriter(Stream ^output, Encoding ^encoding) : BinaryWriter(output,encoding)
			{
			}

			void BigEndianBinaryWriter::WriteIntBE(int value)
			{
				array<Byte> ^bytes = BitConverter::GetBytes(value);
				Debug::Assert(bytes->Length == 4);

				Array::Reverse(bytes, 0, 4);
				Write(bytes);
			}

			void BigEndianBinaryWriter::WriteDoubleBE(double value)
			{
				array<Byte> ^bytes = BitConverter::GetBytes(value);
				Debug::Assert(bytes->Length == 8);

				Array::Reverse(bytes, 0, 8);
				Write(bytes);
			}
		}
	}
}
