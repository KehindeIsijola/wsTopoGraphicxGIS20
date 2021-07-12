#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { namespace dBase { ref class dBaseHeader; } } } } }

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
					/// <summary>
					/// Class that allows records in a dbase file to be enumerated.
					/// </summary>
					public ref class dBaseReader : IEnumerable
					{

					private:
						dBaseHeader ^_header = nullptr;
						String ^_filename;

						#pragma region Constructors

						/// <summary>
						/// Initializes a new instance of the DbaseFileReader class.
						/// </summary>
					public:
						dBaseReader(String ^filename);

						#pragma endregion

						#pragma region Methods

						/// <summary>
						/// Gets the header information for the dbase file.
						/// </summary>
						/// <returns>DbaseFileHeader contain header and field information.</returns>
						dBaseHeader ^GetHeader();

						#pragma endregion

						#pragma region Properties

						/// <summary>
						/// Gets the filename being used by this reader
						/// </summary>
						property String ^Filename
						{
							String ^get();
						protected:
							void set(String ^value);
						}

						#pragma endregion

						#pragma region Implementation of IEnumerable

						/// <summary>
						/// Gets the object that allows iterating through the members of the collection.
						/// </summary>
						/// <returns>An object that implements the IEnumerator interface.</returns>
						virtual System::Collections::IEnumerator ^GetEnumerator() sealed;

						#pragma endregion        
					};
				}
			}
		}
	}
}
