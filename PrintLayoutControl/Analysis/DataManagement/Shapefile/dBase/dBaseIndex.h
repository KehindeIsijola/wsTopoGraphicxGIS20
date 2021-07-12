#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { namespace dBase { ref class dBaseHeader; } } } } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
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
					/// <summary>
					/// Scans through a dbf file and peaks at each row to see if it has been deleted.
					/// If not, then it reads the index value.
					/// </summary>
					public ref class dBaseIndex : Object
					{

						#pragma region Private Variables

					private:
						List<Int64> ^_offsets;
						String ^_filename;
						dBaseHeader ^_header;

						#pragma endregion

						#pragma region Methods

						/// <summary>
						/// This will return a copy of the index, but also preserve
						/// a master copy in this object that is read-only.
						/// </summary>
						/// <param name="filename">The filename of the dbf file to index</param>
						/// <returns>returns a List of long offsets.  The index in the list is the row value.</returns>
					public:
						List<Int64> ^GetIndex(String ^filename);


						#pragma endregion

						#pragma region Properties

						/// <summary>
						/// Returns the Long offset of the specified row in the database
						/// </summary>
						/// <param name="index">The index to edit</param>
						/// <returns></returns>
						property Int64 default[int]
						{
							Int64 get(int index);
						}

						#pragma endregion



					};
				}
			}
		}
	}
}
