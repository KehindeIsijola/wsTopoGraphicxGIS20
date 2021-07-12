#pragma once

using namespace System;

#include "../IFeatureSymbolizerOld.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILineSymbolizer; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// An interface for a symbolizer specific to polygons.
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid)]
		public interface class IPolygonSymbolizerOld : IFeatureSymbolizerOld
		{


			/// <summary>
			/// Gets or sets the border symbolizer
			/// </summary>
			property ILineSymbolizer ^BorderSymbolizer{ILineSymbolizer ^get(); void set(ILineSymbolizer ^value);}

			/// <summary>
			/// Gets or sets a boolean that determines whether or not the polygon border should be drawn.
			/// </summary>
			property bool BorderIsVisible{bool get(); void set(bool value);}




		};
	}
}
