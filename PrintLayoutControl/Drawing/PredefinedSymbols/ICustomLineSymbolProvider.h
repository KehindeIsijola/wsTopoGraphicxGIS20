#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class CustomLineSymbolizer; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Drawing.PredefinedSymbols.dll Alpha
// Description:  The basic module for TopoGraphicxGIS.Drawing version 6.0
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
		/// The interface IPredefinedLineSymbolProvider defines methods to save and load predefined 
		/// line symbolizers from a xml file or from another source.
		/// </summary>
		public interface class ICustomLineSymbolProvider
		{

			#pragma region Methods

			/// <summary>
			/// Loads a list of custom line symbolizers from a data file
			/// </summary>
			/// <param name="fileName">The file name</param>
			/// <returns>The list of custom line symbolizers</returns>
			IEnumerable<CustomLineSymbolizer^> ^Load(String ^fileName);

			/// <summary>
			/// Saves a list of custom line symbolizers to a data file
			/// </summary>
			/// <param name="fileName"></param>
			void Save(String ^fileName);

			#pragma endregion

			#pragma region Properties



			#pragma endregion

		};
	}
}
