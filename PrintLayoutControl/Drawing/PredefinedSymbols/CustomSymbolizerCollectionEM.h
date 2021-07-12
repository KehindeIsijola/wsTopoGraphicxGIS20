#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class CustomLineSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class CustomPointSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class CustomPolygonSymbolizer; } }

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
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/27/2009 12:33:20 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::IO;
using namespace System::Runtime::Serialization;
using namespace System::Runtime::Serialization::Formatters::Binary;


namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Extension methods for a collection of custom symbolizers
		/// </summary>
		public ref class CustomSymbolizerCollectionEM sealed abstract
		{

			#pragma region Methods

			/// <summary>
			/// Saves a list of custom line symbolizers to a file.
			/// </summary>
			/// <param name="self">The list of custom line symbolizers</param>
			/// <param name="fileName">the file name</param>
		public:
			static void Save(IEnumerable<CustomLineSymbolizer^> ^self, String ^fileName);

			/// <summary>
			/// Saves a list of custom point symbolizers to a file
			/// </summary>
			/// <param name="self"></param>
			/// <param name="fileName"></param>
			static void Save(IEnumerable<CustomPointSymbolizer^> ^self, String ^fileName);

			/// <summary>
			/// Saves a list of custom polygon symbolizers to a file
			/// </summary>
			/// <param name="self"></param>
			/// <param name="fileName"></param>
			static void Save(IEnumerable<CustomPolygonSymbolizer^> ^self, String ^fileName);

			/// <summary>
			/// Loads the list of custom line symbolizers from a file
			/// </summary>
			/// <param name="self">The list of custom line symbolizers</param>
			/// <param name="fileName">the file name</param>
			static void Load(IEnumerable<CustomLineSymbolizer^> ^self, String ^fileName);

			#pragma endregion

		};
	}
}
