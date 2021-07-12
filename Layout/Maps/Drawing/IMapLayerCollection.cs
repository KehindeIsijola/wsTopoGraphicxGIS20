//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/19/2008 10:26:38 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using System.Collections.Generic;
using MapWindow.Data;
using MapWindow.Drawing;
using MapWindow.Main;
using System;
namespace MapWindow.Map
{


    /// <summary>
    /// IGeoLayerCollection
    /// </summary>
    public interface IMapLayerCollection : ILayerCollection, IList<IMapLayer>
    {
        #region Events

        /// <summary>
        /// Occurs when a rectangular region of the buffer for any of the layers in this collection
        /// should be updated.
        /// </summary>
        event EventHandler<ClipArgs> BufferChanged;

        #endregion

        #region Methods

        /// <summary>
        /// This overload automatically constructs a new MapLayer from the specified
        /// feature layer with the default drawing characteristics and returns a valid
        /// IMapLayer which can be further cast into a PointLayer, MapLineLayer or
        /// a PolygonLayer, depending on the data that is passed in.
        /// </summary>
        /// <param name="featureSet">Any valid IFeatureSet that does not yet have drawing characteristics</param>
        /// <returns>A newly created valid implementation of FeatureLayer which at least gives a few more common
        /// drawing related methods and can also be cast into the appropriate Point, Line or Polygon layer.</returns>
        IMapFeatureLayer Add(IFeatureSet featureSet);


        /// <summary>
        /// Adds the specified raster as a new layer
        /// </summary>
        /// <param name="raster">The raster to add as a layer</param>
        /// <returns>the MapRasterLayer interface</returns>
        IMapRasterLayer Add(IRaster raster);


        /// <summary>
        /// Adds the specified ImageData class to the map as a new layer and returns the newly created layer.
        /// </summary>
        /// <param name="image">The image being created</param>
        /// <returns>An interface to the newly created MapImageLayer</returns>
        IMapImageLayer Add(IImageData image);
 
        /// <summary>
        /// Gets the number of members in this collection
        /// </summary>
        /// <remarks>Prevents Ambiguity</remarks>
        new int Count
        {
            get;
        }

        /// <summary>
        /// This simply tells the collection that the implicit this implementation should be the Layer version
        /// </summary>
        /// <param name="index"></param>
        /// <returns></returns>
        /// <remarks>Prevents Ambiguity</remarks>
        new IMapLayer this[int index]
        {
            get;
            set;
        }


        /// <summary>
        /// When you get an enumerator you get a layer enumerator implicitly
        /// </summary>
        /// <returns>An IEnumerator of the type ILayer</returns>
        /// <remarks>Prevents Ambiguity</remarks>
        new IEnumerator<IMapLayer> GetEnumerator();




        #endregion

        #region Properties


        /// <summary>
        /// Gets or sets the map frame that this belongs to.  These are designed to only work with one map frame at a time.
        /// </summary>
        new IMapFrame MapFrame
        {
            get;

        }


        /// <summary>
        /// Gets or sets the progress handler that this layer collection should use for time consuming tasks
        /// </summary>
        IProgressHandler ProgressHandler
        {
            get;
            set;
        }

        #endregion
      


    }
}
