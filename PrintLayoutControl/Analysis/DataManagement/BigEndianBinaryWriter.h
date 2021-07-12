#pragma once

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
			/// <summary>
			/// Extends the <see cref="BinaryWriter" /> class to allow the writing of integers 
			/// and double values in the Big Endian format.
			/// </summary>
			public ref class BigEndianBinaryWriter : BinaryWriter
			{
				/// <summary>
				/// Initializes a new instance of the BigEndianBinaryWriter class.
				/// </summary>
			public:
				BigEndianBinaryWriter();

				/// <summary>
				/// Initializes a new instance of the BigEndianBinaryWriter class 
				/// based on the supplied stream and using UTF-8 as the encoding for strings.
				/// </summary>
				/// <param name="output">The supplied stream.</param>
				BigEndianBinaryWriter(Stream ^output);

				/// <summary>
				/// Initializes a new instance of the BigEndianBinaryWriter class 
				/// based on the supplied stream and a specific character encoding.
				/// </summary>
				/// <param name="output">The supplied stream.</param>
				/// <param name="encoding">The character encoding.</param>
				BigEndianBinaryWriter(Stream ^output, Encoding ^encoding);

				/// <summary>
				/// Reads a 4-byte signed integer using the big-endian layout from the current stream 
				/// and advances the current position of the stream by two bytes.
				/// </summary>
				/// <param name="value">The four-byte signed integer to write.</param>
				void WriteIntBE(int value);

				/// <summary>
				/// Reads a 8-byte signed integer using the big-endian layout from the current stream 
				/// and advances the current position of the stream by two bytes.
				/// </summary>
				/// <param name="value">The four-byte signed integer to write.</param>
				void WriteDoubleBE(double value);
			};
		}
	}
}
