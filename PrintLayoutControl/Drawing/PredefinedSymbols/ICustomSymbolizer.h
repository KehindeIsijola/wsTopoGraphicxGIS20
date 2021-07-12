#pragma once

#include "../Category.h"
#include "SymbolizerTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureSymbolizer; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Drawing.Vectors.dll Alpha
// Description:  The basic module for ICustomSymbolizer version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.Drawing.Vectors.dll version 6.0
//
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/14/2009 3:17:57 PM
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
		/// Interface for a predefined symbolizer which can be stored in a xml symbolizer file.
		/// </summary>
		public interface class ICustomSymbolizer
		{
			#pragma region Methods

			/// <summary>
			/// Jiri's code to save to XML
			/// </summary>
			/// <param name="xmlDataSource">The xml data source to load the symbology from</param>
			void SaveToXml(String ^xmlDataSource);

			/// <summary>
			/// Jiri's code to load from XML
			/// </summary>
			/// <param name="xmlDataSource">The xml Data source to load the symbology from</param>
			/// <param name="uniqueName">A Unique name for the symbology item</param>
			void LoadFromXml(String ^xmlDataSource, String ^uniqueName);

			/// <summary>
			/// Jiri's code to load from XML
			/// </summary>
			/// <param name="xmlDataSource">The xml Data source to load the symbology from</param>
			/// <param name="group">The organizational group or category</param>
			/// <param name="name">The string name within the specified group or category</param>
			void LoadFromXml(String ^xmlDataSource, String ^group, String ^name);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the symbolizer for this predifined symbolizer
			/// </summary>
			property IFeatureSymbolizer ^Symbolizer{IFeatureSymbolizer ^get(); void set(IFeatureSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the string name for this predefined symbolizer
			/// </summary>
			property String ^Name{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the string group for this predefined symbolizer
			/// </summary>
			property String ^Category{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the unique name for this predefined symbolizer.
			/// </summary>
			property String ^UniqueName{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets the symbolizer type of this predefined symbolizer
			/// </summary>
			property SymbolizerTypes SymbolType{SymbolizerTypes get();}

			#pragma endregion



		};
	}
}
