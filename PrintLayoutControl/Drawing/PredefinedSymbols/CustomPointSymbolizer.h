#pragma once

#include "CustomSymbolizer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class PointSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointSymbolizer; } }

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
		/// CustomPointSymbolizer
		/// </summary>
		[Serializable]
		public ref class CustomPointSymbolizer : CustomSymbolizer
		{

			/// <summary>
			/// Creates a new CustomSymbolizer for symbolizing Points
			/// </summary>
		public:
			CustomPointSymbolizer();

			/// <summary>
			/// Creates a new Custom Point symbolizer with the specified properties
			/// </summary>
			/// <param name="uniqueName">the unique name</param>
			/// <param name="name">the name of the custom symbolizer</param>
			/// <param name="category">the map category of the custom symbolizer</param>
			/// <param name="symbolizer">the associated Point symbolizer</param>
			CustomPointSymbolizer(String ^uniqueName, String ^name, String ^category, PointSymbolizer ^symbolizer);

			/// <summary>
			/// Gets or sets the Point symbolizer
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Content), Editor(PointSymbolizerEditor::typeid, UITypeEditor::typeid)]
			property IPointSymbolizer ^Symbolizer
			{
				IPointSymbolizer ^get() new;
				void set(IPointSymbolizer ^value) new;
			}



		};
	}
}
