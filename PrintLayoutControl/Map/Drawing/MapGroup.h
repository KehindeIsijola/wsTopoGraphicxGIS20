#pragma once

using namespace System;

#include "IMapGroup.h"
#include "MapFrame.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Map { ref class IMapFrame; } }
namespace TopoGraphicxGIS { namespace Map { ref class MapArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapLayerCollection; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/4/2009 11:52:50 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
//using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// GeoGroup
		/// </summary>
		public ref class MapGroup : Group, IMapGroup
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeoGroup
			/// </summary>
		public:
			MapGroup();

			/// <summary>
			/// Creates a group that sits in a layer list and uses the specified progress handler
			/// </summary>
			/// <param name="container">the layer list</param>
			/// <param name="frame"></param>
			/// <param name="progressHandler">the progress handler</param>
			MapGroup(ICollection<ILayer^> ^container, IMapFrame ^frame, IProgressHandler ^progressHandler);

		private:
			void Configure();

			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// This draws content from the specified geographic regions onto the specified graphics
			/// object specified by MapArgs.
			/// </summary>
		public:
			virtual void DrawRegions(MapArgs ^args, List<IEnvelope^> ^regions) sealed;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the collection of Geographic drawing layers.
			/// </summary>
			property IMapLayerCollection ^Layers
			{
				virtual IMapLayerCollection ^get() sealed new;
				virtual void set(IMapLayerCollection ^value) sealed new;
			}

			/// <summary>
			/// Gets the MapFrame that this group ultimately belongs to.  This may not
			/// be the immediate parent of this group.
			/// </summary>
			property IMapFrame ^MapFrame
			{
				virtual IMapFrame ^get() sealed new;
				virtual void set(IMapFrame ^value) sealed new;
			}




			#pragma endregion

			/// <summary>
			/// Overrides the base CreateGroup method to ensure that new groups are GeoGroups.
			/// </summary>
		protected:
			virtual void OnCreateGroup() override;




		};
	}
}
