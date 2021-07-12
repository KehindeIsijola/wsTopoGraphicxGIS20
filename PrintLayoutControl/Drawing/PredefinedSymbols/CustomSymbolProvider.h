#pragma once

using namespace System;

#include "SymbolizerTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class CustomSymbolizer; } }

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
		/// This class returns a list of predefined symbolizers.
		/// In the current implementation the symbolizers are 'hard-coded'.
		/// In other implementations they will be loaded from a xml resource file.
		/// </summary>
		public ref class CustomSymbolProvider
		{

			#pragma region Private Variables

			//the list where the custom symbolizers are stored
		private:
			initonly List<CustomSymbolizer^> ^_list;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PredefinedLineSymbolProvider
			/// </summary>
		public:
			CustomSymbolProvider();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets a string array of all available categories (groups) of custom predefined symbols
			/// </summary>
			array<String^> ^GetAvailableCategories(SymbolizerTypes symbolType);

			#pragma endregion

			#pragma region Properties



			#pragma endregion


			#pragma region Private Methods


		private:
			static List<CustomSymbolizer^> ^getBasicPointSymbols();

			static List<CustomSymbolizer^> ^getBasicLineSymbols();

			static List<CustomSymbolizer^> ^getBasicPolygonSymbols();

			#pragma endregion
		};
	}
}
