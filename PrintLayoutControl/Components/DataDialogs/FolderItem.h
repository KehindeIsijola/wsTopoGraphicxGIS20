#pragma once

#include "DirectoryItem.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/14/2008 2:23:31 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::IO;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// FolderItem
		/// </summary>
		public ref class FolderItem : DirectoryItem
		{
			#pragma region Private Variables

		private:
			DirectoryInfo ^_info;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of FolderItem
			/// </summary>
		public:
			FolderItem();

			/// <summary>
			/// Creates a new instance of FolderItem, but already pointing to the specified path
			/// </summary>
			/// <param name="path">The string path that this FolderItem should be identified with</param>
			FolderItem(String ^path);


			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets the directory info
			/// </summary>
			property DirectoryInfo ^Info
			{
				DirectoryInfo ^get();
				void set(DirectoryInfo ^value);
			}


			#pragma endregion



		};
	}
}
