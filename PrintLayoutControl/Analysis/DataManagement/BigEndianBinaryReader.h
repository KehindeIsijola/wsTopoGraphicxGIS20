#pragma once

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
			/// <summary>
			/// Extends the <see cref="System.IO.BinaryReader" /> class to allow reading of integers and doubles 
			/// in the Big Endian format.
			/// </summary>
			/// <remarks>
			/// The BinaryReader uses Little Endian format when reading binary streams.
			/// </remarks>
			public ref class BigEndianBinaryReader : System::IO::BinaryReader
			{
				/// <summary>
				/// Initializes a new instance of the BigEndianBinaryReader class 
				/// based on the supplied stream and using UTF8Encoding.
				/// </summary>
				/// <param name="stream"></param>
			public:
				BigEndianBinaryReader(System::IO::Stream ^stream);

				/// <summary>
				/// Initializes a new instance of the BigEndianBinaryReader class 
				/// based on the supplied stream and a specific character encoding.
				/// </summary>
				/// <param name="input"></param>
				/// <param name="encoding"></param>
				BigEndianBinaryReader(System::IO::Stream ^input, Encoding ^encoding);

				/// <summary>
				/// Reads a 4-byte signed integer using the big-endian layout 
				/// from the current stream and advances the current position of the stream by four bytes.
				/// </summary>
				/// <returns></returns>
				int ReadInt32BE();

				/// <summary>
				/// Reads a 8-byte signed double using the big-endian layout 
				/// from the current stream and advances the current position of the stream by eight bytes.
				/// </summary>
				/// <returns></returns>        
				double ReadDoubleBE();
			};
		}
	}
}
