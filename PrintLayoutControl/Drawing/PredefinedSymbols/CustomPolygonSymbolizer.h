#pragma once

#include "CustomSymbolizer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class PolygonSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPolygonSymbolizer; } }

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
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/22/2009 2:49:57 PM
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
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace System::Drawing::Design;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// CustomPolygonSymbolizer
		/// </summary>
		[Serializable]
		public ref class CustomPolygonSymbolizer : CustomSymbolizer
		{

			/// <summary>
			/// Creates a new CustomSymbolizer for symbolizing Polygons
			/// </summary>
		public:
			CustomPolygonSymbolizer();

			/// <summary>
			/// Creates a new Custom Polygon symbolizer with the specified properties
			/// </summary>
			/// <param name="uniqueName">the unique name</param>
			/// <param name="name">the name of the custom symbolizer</param>
			/// <param name="category">the map category of the custom symbolizer</param>
			/// <param name="symbolizer">the associated Polygon symbolizer</param>
			CustomPolygonSymbolizer(String ^uniqueName, String ^name, String ^category, PolygonSymbolizer ^symbolizer);

			/// <summary>
			/// Gets or sets the Polygon symbolizer
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Content), Editor(PolygonSymbolizerEditor::typeid, UITypeEditor::typeid)]
			property IPolygonSymbolizer ^Symbolizer
			{
				IPolygonSymbolizer ^get() new;
				void set(IPolygonSymbolizer ^value) new;
			}



		};
	}
}
