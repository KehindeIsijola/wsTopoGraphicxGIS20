#pragma once

#include "IMapLayerCollection.h"
#include "MapFrame.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class ClipArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapFrame; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapGroup; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapLayer; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapFeatureLayer; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapRasterLayer; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapImageLayer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/19/2008 10:26:54 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::IO;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace System;
using namespace System::Drawing;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// GeoLayerCollection
		/// </summary>
		public ref class MapLayerCollection : LayerCollection, IMapLayerCollection
		{

			#pragma region Events


			/// <summary>
			/// Occurs when the stencil for one of the layers has been updated in a specific region.
			/// </summary>
		public:
			virtual event EventHandler<ClipArgs^> ^BufferChanged;

			#pragma endregion


			#pragma region Private Variables




		private:
			IProgressHandler ^_progressHandler;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new blank instance of a MapLayer collection.  This is especially useful
			/// for tracking layers that can draw themselves.  This does not concern itself with
			/// view extents like a dataframe, but rather is a grouping of layers that is itself
			/// also an IMapLayer.
			/// </summary>
		public:
			MapLayerCollection(IMapFrame ^containerFrame, IProgressHandler ^progressHandler);

			/// <summary>
			/// Creates the Collection in the situation where the map frame is not the immediate parent,
			/// but rather the group is the immediate parent, while frame is the ultimate map frame that
			/// contains this geo layer collection.
			/// </summary>
			/// <param name="frame"></param>
			/// <param name="group"></param>
			/// <param name="progressHandler"></param>
			MapLayerCollection(IMapFrame ^frame, IMapGroup ^group, IProgressHandler ^progressHandler);

			/// <summary>
			/// Creates a new blank instance of a MapLayer collection.  This is especially useful
			/// for tracking layers that can draw themselves.  This does not concern itself with
			/// view extents like a dataframe, but rather is a grouping of layers that is itself
			/// also an IMapLayer.
			/// </summary>
			MapLayerCollection(IMapFrame ^containerFrame);

			/// <summary>
			/// Creates a new layer collection that is free-floating.  This will not be contained in a map frame.
			/// </summary>
			MapLayerCollection();

			/// <summary>
			/// Gets the map frame of this layer collection
			/// </summary>
			property IMapFrame ^MapFrame
			{
				virtual IMapFrame ^get() sealed new;
				// not sure I want to try to implement set.  That would force me to change the _mapFrame property on all the layers?
				// Maybe layers don't acces
			}



			#pragma endregion

			#pragma region Methods

			#pragma region Add



			/// <summary>
			/// This overload automatically constructs a new MapLayer from the specified
			/// feature layer with the default drawing characteristics and returns a valid
			/// IMapLayer which can be further cast into a PointLayer, MapLineLayer or
			/// a PolygonLayer, depending on the data that is passed in.
			/// </summary>
			/// <param name="layer">A pre-exsiting FeatureLayer that has already been created from a featureSet</param>
			virtual void Add(IMapLayer ^layer) sealed;

			/// <summary>
			/// Adds the elements of the specified collection to the end of the System.Collections.Generic.List&lt;T&gt;
			/// </summary>
			/// <param name="collection">collection: The collection whose elements should be added to the end of the
			/// System.Collections.Generic.List&lt;T&gt;. The collection itself cannot be null, but it can contain elements that are null, 
			/// if type T is a reference type.</param>
			/// <exception cref="System.ApplicationException">Unable to add while the ReadOnly property is set to true.</exception>
			void AddRange(IEnumerable<IMapLayer^> ^collection);


			/// <summary>
			/// This overload automatically constructs a new MapLayer from the specified
			/// feature layer with the default drawing characteristics and returns a valid
			/// IMapLayer which can be further cast into a PointLayer, MapLineLayer or
			/// a PolygonLayer, depending on the data that is passed in.
			/// </summary>
			/// <param name="featureSet">Any valid IFeatureSet that does not yet have drawing characteristics</param>
			/// <returns>A newly created valid implementation of FeatureLayer which at least gives a few more common
			/// drawing related methods and can also be cast into the appropriate Point, Line or Polygon layer.</returns>
			virtual IMapFeatureLayer ^Add(IFeatureSet ^featureSet);

			/// <summary>
			/// Adds the raster to layer collection
			/// </summary>
			/// <param name="raster"></param>
			/// <returns></returns>
			virtual IMapRasterLayer ^Add(IRaster ^raster);

			/// <summary>
			/// Adds the specified image data as a new layer to the map.
			/// </summary>
			/// <param name="image">The image to add as a layer</param>
			/// <returns>the IMapImageLayer interface for the layer that was added to the map.</returns>
			virtual IMapImageLayer ^Add(IImageData ^image) sealed;


			#pragma endregion

			/// <summary>
			/// This copies the members of this collection to the specified array index, but
			/// only if they match the IGeoLayer interface.  (Other kinds of layers can be 
			/// added to this collection by casting it to a LayerCollection)
			/// </summary>
			/// <param name="inArray">The array of IGeoLayer interfaces to copy values to</param>
			/// <param name="arrayIndex">The zero-based integer index in the output array to start copying values to</param>
			virtual void CopyTo(array<IMapLayer^> ^inArray, int arrayIndex) sealed;

			/// <summary>
			/// Tests to see if the specified IGeoLayer exists in the current collection
			/// </summary>
			/// <param name="item"></param>
			/// <returns></returns>
			virtual bool Contains(IMapLayer ^item) sealed;

			/// <summary>
			/// Gets the zero-based integer index of the specified IGeoLayer in this collection
			/// </summary>
			/// <param name="item"></param>
			/// <returns></returns>
			virtual int IndexOf(IMapLayer ^item) sealed;

			/// <summary>
			/// Inserts an element into the System.Collections.Generic.List&lt;T&gt; at the specified index.
			/// </summary>
			/// <param name="index">The zero-based index at which item should be inserted.</param>
			/// <param name="item">The object to insert. The value can be null for reference types.</param>
			/// <exception cref="System.ArgumentOutOfRangeException">index is less than 0.-or-index is greater than System.Collections.Generic.List&lt;T&gt;.Count.</exception>
			/// <exception cref="System.ApplicationException">Unable to insert while the ReadOnly property is set to true.</exception>
			virtual void Insert(int index, IMapLayer ^item) sealed;

			/// <summary>
			/// Inserts the elements of a collection into the EventList&lt;T&gt; at the specified index.
			/// </summary>
			/// <param name="index">The zero-based index at which the new elements should be inserted.</param>
			/// <param name="collection">The collection whose elements should be inserted into the EventList&lt;T&gt;. The collection itself cannot be null, but it can contain elements that are null, if type T is a reference type.</param>
			/// <exception cref="System.ArgumentOutOfRangeException">index is less than 0.-or-index is greater than EventList&lt;T&gt;.Count.</exception>
			/// <exception cref="System.ArgumentNullException">collection is null.</exception>
			/// <exception cref="System.ApplicationException">Unable to insert while the ReadOnly property is set to true.</exception>
			void InsertRange(int index, IEnumerable<IMapLayer^> ^collection);

			/// <summary>
			/// Removes the first occurrence of a specific object from the System.Collections.Generic.List&lt;T&gt;.
			/// </summary>
			/// <param name="item">The object to remove from the System.Collections.Generic.List&lt;T&gt;. The value can be null for reference types.</param>
			/// <returns>true if item is successfully removed; otherwise, false. This method also returns false if item was not
			/// found in the System.Collections.Generic.List&lt;T&gt;.</returns>
			/// <exception cref="System.ApplicationException">Unable to remove while the ReadOnly property is set to true.</exception>
			virtual bool Remove(IMapLayer ^item) sealed;




			/// <summary>
			/// The default, indexed value of type T
			/// </summary>
			/// <param name="index">The numeric index</param>
			/// <returns>An object of type T corresponding to the index value specified</returns>
			property IMapLayer ^default[int]
			{
				IMapLayer ^get(int index) new;
				void set(int index, IMapLayer ^value) new;
			}



			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets the progress handler to report progress for time consuming actions.
			/// </summary>
			property IProgressHandler ^ProgressHandler
			{
				virtual IProgressHandler ^get() sealed;
				virtual void set(IProgressHandler ^value) sealed;

			}



			#pragma endregion



			#pragma region IEnumerable Members

			/// <summary>
			/// An IEnumerator
			/// </summary>
			/// <returns></returns>
			virtual IEnumerator<IMapLayer^> ^GetEnumerator() new sealed;


			#pragma endregion

			#pragma region Protected Methods

			///// <summary>
			///// Occurs when wiring events
			///// </summary>
			///// <param name="item"></param>
			//protected override void OnInclude(ILayer item)
			//{
			//    IMapLayer gl = item as IMapLayer;
			//    if (gl != null)
			//    {
			//        gl.BufferChanged += new System.EventHandler<ClipArgs>(gl_BufferChanged);
			//    }
			//    base.OnInclude(item);
			//}

			///// <summary>
			///// Occurs when unwiring events
			///// </summary>
			///// <param name="item"></param>
			//protected override void OnExclude(ILayer item)
			//{
			//    IMapLayer gl = item as IMapLayer;
			//    if (gl != null)
			//    {
			//        gl.BufferChanged -= new System.EventHandler<ClipArgs>(gl_BufferChanged);
			//    }

			//    base.OnExclude(item);
			//}

			//void gl_BufferChanged(object sender, ClipArgs e)
			//{
			//    OnBufferChanged(sender, e);
			//}

			/// <summary>
			/// This simply forwards the call from a layer to the container 
			/// of this collection (like a MapFrame).
			/// </summary>
			/// <param name="sender">The layer that actually changed</param>
			/// <param name="e"></param>
		protected:
			virtual void OnBufferChanged(Object ^sender, ClipArgs ^e);

			#pragma endregion




		};
	}
}
