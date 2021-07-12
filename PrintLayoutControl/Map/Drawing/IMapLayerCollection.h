#pragma once

#include "MapFrame.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class IMapLayer; } }
namespace TopoGraphicxGIS { namespace Map { ref class ClipArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapFeatureLayer; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapRasterLayer; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapImageLayer; } }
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/19/2008 10:26:38 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace System;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// IGeoLayerCollection
		/// </summary>
		public interface class IMapLayerCollection : ILayerCollection, IList<IMapLayer^>
		{
		public:
			#pragma region Events

			/// <summary>
			/// Occurs when a rectangular region of the buffer for any of the layers in this collection
			/// should be updated.
			/// </summary>
			event EventHandler<ClipArgs^> ^BufferChanged;

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// This overload automatically constructs a new MapLayer from the specified
			/// feature layer with the default drawing characteristics and returns a valid
			/// IMapLayer which can be further cast into a PointLayer, MapLineLayer or
			/// a PolygonLayer, depending on the data that is passed in.
			/// </summary>
			/// <param name="featureSet">Any valid IFeatureSet that does not yet have drawing characteristics</param>
			/// <returns>A newly created valid implementation of FeatureLayer which at least gives a few more common
			/// drawing related methods and can also be cast into the appropriate Point, Line or Polygon layer.</returns>
			IMapFeatureLayer ^Add(IFeatureSet ^featureSet);


			/// <summary>
			/// Adds the specified raster as a new layer
			/// </summary>
			/// <param name="raster">The raster to add as a layer</param>
			/// <returns>the MapRasterLayer interface</returns>
			IMapRasterLayer ^Add(IRaster ^raster);


			/// <summary>
			/// Adds the specified ImageData class to the map as a new layer and returns the newly created layer.
			/// </summary>
			/// <param name="image">The image being created</param>
			/// <returns>An interface to the newly created MapImageLayer</returns>
			IMapImageLayer ^Add(IImageData ^image);

			/// <summary>
			/// Gets the number of members in this collection
			/// </summary>
			/// <remarks>Prevents Ambiguity</remarks>
			property int Count{int get();}

			/// <summary>
			/// This simply tells the collection that the implicit this implementation should be the Layer version
			/// </summary>
			/// <param name="index"></param>
			/// <returns></returns>
			/// <remarks>Prevents Ambiguity</remarks>
			property IMapLayer ^default[int]{IMapLayer ^get(int index); void set(int index, IMapLayer ^value);}


			/// <summary>
			/// When you get an enumerator you get a layer enumerator implicitly
			/// </summary>
			/// <returns>An IEnumerator of the type ILayer</returns>
			/// <remarks>Prevents Ambiguity</remarks>
		public:
			IEnumerator<IMapLayer^> ^GetEnumerator(); //new




			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets the map frame that this belongs to.  These are designed to only work with one map frame at a time.
			/// </summary>
			property IMapFrame ^MapFrame{IMapFrame ^get();}


			/// <summary>
			/// Gets or sets the progress handler that this layer collection should use for time consuming tasks
			/// </summary>
			property IProgressHandler ^ProgressHandler{IProgressHandler ^get(); void set(IProgressHandler ^value);}

			#pragma endregion



		};
	}
}
