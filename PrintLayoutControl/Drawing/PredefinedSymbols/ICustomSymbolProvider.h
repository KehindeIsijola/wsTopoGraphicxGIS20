#pragma once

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
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/15/2009 9:56:44 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;

using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		/// <summary>
		/// The interface IPredefinedSymbolProvider defines methods to save and load predefined 
		/// line, point or polygon symbolizers from an xml file or from another source.
		/// </summary>
		public interface class ICustomSymbolProvider
		{

			#pragma region Methods

			/// <summary>
			/// Loads all available predefined feature symbolizers
			/// </summary>
			/// <param name="symbolType">The type of symbolizer to be loaded (point, line, polygon)</param>
			/// <returns>The list of all available symbolizers</returns>
			List<CustomSymbolizer^> ^LoadAllSymbols(SymbolizerTypes symbolType);

			/// <summary>
			/// Loads all predefined symbolizers which belong to the specific group (map type name)
			/// </summary>
			/// <param name="groupName">The group name describes the style of map where the symbolizers are used</param>
			/// <param name="symbolType">The type of symbolizer to be loaded (point, line, polygon)</param>
			/// <returns>The list of available symbolizers</returns>
			List<CustomSymbolizer^> ^LoadSymbolsByCategory(String ^groupName, SymbolizerTypes symbolType);

			#pragma endregion

			#pragma region Properties



			#pragma endregion

		};
	}
}
