#pragma once

#include "IMapLayer.h"
#include "MapFrame.h"
#include "IMapLayerCollection.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Map { ref class IMapLayerCollection; } }
//namespace TopoGraphicxGIS { namespace Map { ref class IMapFrame; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/4/2009 12:00:07 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
//using namespace TopoGraphicxGIS::Main;
//using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// IGeoGroup
		/// </summary>
		public interface class IMapGroup : IGroup, IMapLayer
		{


			#pragma region Properties
		public:
			/// <summary>
			/// Gets the GeoLayerCollection for members contained by this group.
			/// </summary>
			property IMapLayerCollection ^Layers{IMapLayerCollection ^get(); void set(IMapLayerCollection ^value);}

			/// <summary>
			/// Gets the map frame for this group.
			/// </summary>
			property IMapFrame ^MapFrame{IMapFrame ^get();}


			#pragma endregion



		};
	}
}
