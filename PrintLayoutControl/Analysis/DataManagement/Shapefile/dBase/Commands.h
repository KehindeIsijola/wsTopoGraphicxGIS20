#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { namespace dBase { ref class dBaseHeader; } } } } }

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
					/// <summary>
					/// The original read write for the NTS topology suite features only the basic opperations of 
					/// reading or writing an entire file.  This is perfectly acceptable in the case of small shapefiles,
					/// but for huge shapefiles it would be nice to support extended functionality to include commands.
					/// 
					/// </summary>
					public ref class Commands
					{
					private:
						static dBaseHeader ^_Header;
						static String ^_Filename;
						BinaryReader ^_dbfStream;


						/// <summary>
						/// Creates a new instance of the commmand server from a file
						/// </summary>
						/// <param name="Filename">The filename of the dbf to read, edit or append to</param>
					public:
						Commands(String ^Filename);

						/// <summary>
						/// If the precise location in the file is known, this will read the values from one and
						/// only one row at the specified offset.  Since the precise offset generally can't be
						/// determined without reading the entire file using a Reader, this is mostly useful
						/// in the case where edits from a specific row need to be abandoned and reloaded.
						/// </summary>
						/// <param name="Offset">The byte offset within the dbf file where this row is located.</param>
						/// <param name="Filename"></param>
						/// <returns>An Arraylist containing the column information</returns>
						/// 
						ArrayList ^Read(Int64 Offset, String ^Filename);

						/// <summary>
						/// Reading a row index is a challenge because there can be any number of deleted rows in the file
						/// that have '*' representing the deleted files.
						/// </summary>
						/// <param name="FID">The integer RowIndex where the data is stored</param>
						/// <returns>An ArrayList with the values from the specified row.</returns>
						ArrayList ^Read(int FID);

						/// <summary>
						/// Read a single dbase record
						/// </summary>
						/// <returns>return the read shapefile record or null if there are no more records</returns>
					private:
						ArrayList ^Read();



						/// <summary>
						/// Gets the header information for the dbase file.
						/// </summary>
						/// <returns>DbaseFileHeader contain header and field information.</returns>
					public:
						dBaseHeader ^GetHeader();


					};
				}
			}
		}
	}
}
