#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IdentifiedShapes; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 2:01:30 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{


		/// <summary>
		/// IdentifiedLayers is used to access the list of layers that contained any 
		/// information gathered during an Identify function call.
		/// </summary>
		public interface class IIdentifiedLayers
		{
			/// <summary>
			/// Returns the number of layers that had information from the Identify function call.
			/// </summary>
			property int Count{int get();}

			/// <summary>
			/// Returns an <c>IdentifiedShapes</c> object containing inforamtion about shapes that were 
			/// identified during the Identify function call.
			/// </summary>
			property IdentifiedShapes ^default[int]{IdentifiedShapes ^get(int LayerHandle);}
		};
	}
}
