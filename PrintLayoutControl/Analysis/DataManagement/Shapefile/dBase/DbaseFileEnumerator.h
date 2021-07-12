#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { namespace dBase { ref class dBaseReader; } } } } }
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { namespace dBase { ref class dBaseHeader; } } } } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/6/2008 10:49:41 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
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
					/// 
					/// </summary>
					public ref class DbaseFileEnumerator : IEnumerator
					{
					private:
						dBaseReader ^_parent;
						ArrayList ^_arrayList;
						int _iCurrentRecord = 0;
						BinaryReader ^_dbfStream = nullptr;
						int _readPosition = 0;
						dBaseHeader ^_header = nullptr;
						//private string[] _fieldNames = null;
						Int64 _currentOffset = 0;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="parent"></param>
					public:
						DbaseFileEnumerator(dBaseReader ^parent);

						#pragma region Implementation of IEnumerator

						/// <summary>
						/// 
						/// </summary>
						virtual void Reset() sealed;

						/// <summary>
						/// The current offset in the file
						/// </summary>
						property Int64 CurrentOffset
						{
							Int64 get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual bool MoveNext() sealed;

						/// <summary>
						/// 
						/// </summary>
						property Object ^Current
						{
							virtual Object ^get() sealed;
						}

						/// <summary>
						/// 
						/// </summary>
					protected:
						void ReadHeader();


						/// <summary>
						/// Read a single dbase record
						/// </summary>
						/// <returns>return the read shapefile record or null if there are no more records</returns>
					private:
						ArrayList ^Read();

						#pragma endregion

						bool IsNull(array<Char> ^CharArray);
					};
				}
			}
		}
	}
}
