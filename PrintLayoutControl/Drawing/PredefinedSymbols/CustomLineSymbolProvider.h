#pragma once

using namespace System;

#include "ICustomLineSymbolProvider.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class CustomLineSymbolizer; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Drawing.PredefinedSymbols.dll Alpha
// Description:  The basic module for TopoGraphicxGIS.Drawing.PredefinedSymbols version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.Drawing.PredefinedSymbols.dll version 6.0
//
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/15/2009 10:26:52 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// This class provides a list of predefined symbolizers.
		/// In the current implementation the symbolizers are 'hard-coded'.
		/// In other implementations they will be loaded from a xml resource file.
		/// </summary>
		public ref class CustomLineSymbolProvider : ICustomLineSymbolProvider
		{

			#pragma region Private Variables

			//the list where the custom symbolizers are stored
		private:
			initonly List<CustomLineSymbolizer^> ^_list;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PredefinedLineSymbolProvider
			/// </summary>
		public:
			CustomLineSymbolProvider();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets a string array of all available categories (groups) of custom predefined symbols
			/// </summary>
			List<String^> ^GetAvailableCategories();

			/// <summary>
			/// Returns all available predefined custom line symbols
			/// </summary>
			/// <returns>A list of vailable custom line symbols</returns>
			List<CustomLineSymbolizer^> ^GetAllSymbols();

			/// <summary>
			/// Gets a list of all predefined custom symbols that belong to the specific category
			/// </summary>
			/// <param name="categoryName">The name of the category group</param>
			/// <returns>The list of custom symbols</returns>
			List<CustomLineSymbolizer^> ^GetSymbolsByCategory(String ^categoryName);

			#pragma endregion

			#pragma region Properties



			#pragma endregion




			#pragma region Private Methods

		private:
			static List<CustomLineSymbolizer^> ^GetLineSymbols();


			#pragma endregion

			#pragma region ICustomLineSymbolProvider Members

			/// <summary>
			/// Loads a list of custom line symbolizers from a binary serialized file
			/// </summary>
			/// <param name="fileName">The serialized binary file</param>
			/// <returns>The list of custom line symbolizers</returns>
		public:
			virtual IEnumerable<CustomLineSymbolizer^> ^Load(String ^fileName) sealed;

			/// <summary>
			/// Saves 
			/// </summary>
			/// <param name="fileName"></param>
			virtual void Save(String ^fileName) sealed;

			#pragma endregion
		};
	}
}
