#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { namespace dBase { ref class dBaseHeader; } } } } }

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
					/// <summary>
					/// This class aids in the writing of Dbase IV files. 
					/// </summary>
					/// <remarks>
					/// Attribute information of an ESRI Shapefile is written using Dbase IV files.
					/// </remarks>
					public ref class dBaseWriter
					{
					private:
						String ^_filename;
						BinaryWriter ^_writer;
						bool headerWritten = false;
						bool recordsWritten = false;
						dBaseHeader ^_header;

						/// <summary>
						/// Initializes a new instance of the DbaseFileWriter class.
						/// </summary>
						/// <param name="filename"></param>
					public:
						dBaseWriter(String ^filename);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="header"></param>
						void Write(dBaseHeader ^header);

						/// <summary>
						/// This appends the content of one datarow to a dBase file.
						/// </summary>
						/// <param name="columnValues">A DataRow to append to the dBase file</param>
						/// <param name="Table">A DataTable that gives some column information</param>
						/// <exception cref="ArgumentNullException">The columnValues parameter was null</exception>
						/// <exception cref="InvalidOperationException">Header records need to be written first.</exception>
						/// <exception cref="InvalidDataException">Table property of columnValues parameter cannot be null.</exception>
						void Write(System::Data::DataRow ^columnValues, System::Data::DataTable ^Table);

						/// <summary>
						/// Writes a set number of spaces
						/// </summary>
						/// <param name="numspaces"></param>
						void WriteSpaces(int numspaces);
						/// <summary>
						/// Writes the entire contents of a data table to the file.
						/// This will create a header from the Table information.
						/// </summary>
						/// <param name="Table">The Data Table to write.</param>
						void Write(System::Data::DataTable ^Table);

						/// <summary>
						/// This appends an array of values as a new row.  Care should be taken to 
						/// ensure that the list has the correct number of columns and that the
						/// datatype from each column matches the header.
						/// </summary>
						/// <param name="columnValues">A System.ArrayList of values for one row to append to the dBase file</param>
						/// <exception cref="ArgumentNullException">The columnValues parameter was null</exception>
						/// <exception cref="InvalidOperationException">Header records need to be written first.</exception>
						/// <exception cref="InvalidDataException">The number of values does not match the number of columns for this dbf.</exception>
						void Write(ArrayList ^columnValues);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="number"></param>
						/// <param name="length"></param>
						/// <param name="decimalCount"></param>
						void Write(double number, int length, int decimalCount);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="number"></param>
						/// <param name="length"></param>
						/// <param name="decimalCount"></param>
						void Write(float number, int length, int decimalCount);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="text"></param>
						/// <param name="length"></param>
						void Write(String ^text, int length);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="date"></param>
						void Write(DateTime date);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="flag"></param>
						void Write(bool flag);

						/// <summary>
						/// 
						/// </summary>
						void Close();
					};
				}
			}
		}
	}
}
