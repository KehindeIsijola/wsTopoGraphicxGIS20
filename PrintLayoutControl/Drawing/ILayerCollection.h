#pragma once

using namespace System;

#include "ILayerEventList.h"
#include "Ilayer.h"
//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }
//namespace TopoGraphicxGIS { namespace Drawing { ref class IFrame; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/22/2008 10:22:19 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
//using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ILayerCollection2
		/// </summary>
		public interface class ILayerCollection : ILayerEventList<ILayer^>
		{

			/// <summary>
			/// Gets or sets the ParentGroup for this layer collection, even if that parent group
			/// is not actually a map frame.
			/// </summary>
			property IGroup ^ParentGroup{IGroup ^get();}

			/// <summary>
			/// Gets or sets the MapFrame for this layer collection. 
			/// </summary>
			property IFrame ^MapFrame{IFrame ^get();}

			/// <summary>
			/// Gets the count of the layers in this collection.
			/// </summary>
			/// <remarks>This is new to prevent ambiguous lookup between ILayer and ILegendItem</remarks>
			property int Count{int get();}


			/// <summary>
			/// Gets a Layer enumerator by default.  It is possible to obtain a list of legend items 
			/// via explicit casting.
			/// </summary>
			/// <returns></returns>
			Generic::IEnumerator<ILayer^> ^GetEnumerator();
			/// <summary>
			/// 
			/// </summary>
			/// <param name="Index"></param>
			/// <returns></returns>
			property ILayer ^default[int]{ILayer ^get(int Index); void set(int Index, ILayer ^value);}

			/// <summary>
			/// Gets or sets the currently active layer.  
			/// </summary>
		public:
			property ILayer ^SelectedLayer {ILayer ^get(); void set(ILayer ^value); }

			/// <summary>
			/// Given a base name, this increments a number for appending
			/// if the name already exists in the collection.
			/// </summary>
			/// <param name="baseName">The string base name to start with</param>
			/// <returns>The base name modified by a number making it unique in the collection</returns>
			String ^UnusedName(String ^baseName);



		};


	}
}
