//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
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
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using System;
using System.Collections.Generic;
using MapWindow.Main;
namespace MapWindow.Drawing
{
    /// <summary>
    /// Constructor
    /// </summary>
    public interface ILayerEventList<T> : IChangeEventList<T> where T : ILayer 
    {
        #region Events

        

        /// <summary>
        /// Occurs when a layer is added to this item.
        /// </summary>
        event EventHandler<LayerEventArgs> LayerAdded;


        /// <summary>
        /// Occurs when one of the layers in this collection changes visibility.
        /// </summary>
        event EventHandler LayerVisibleChanged;

        /// <summary>
        /// Zooms to a layer
        /// </summary>
        event EventHandler<EnvelopeArgs> ZoomToLayer;

        /// <summary>
        /// Occurs immediately after the layer is selected.
        /// </summary>
        event EventHandler<LayerEventArgs> LayerSelected;

        /// <summary>
        /// Occurs when the selection on a feature layer changes.
        /// </summary>
 //       event EventHandler<FeatureLayerSelectionEventArgs> SelectionChanging;

        /// <summary>
        /// Occurs after the selection has been updated for all the layers.
        /// </summary>
        event EventHandler SelectionChanged;

        #endregion

        #region Methods

       
       

        /// <summary>
        /// Gets the number of members in this collection
        /// </summary>
        new int Count
        {
            get;
        }

        /// <summary>
        /// This simply tells the collection that the implicit this implementation should be the Layer version
        /// </summary>
        /// <param name="index"></param>
        /// <returns></returns>
        new T this[int index]
        {
            get;
            set;
        }
        

        /// <summary>
        /// When you get an enumerator you get a layer enumerator implicitly
        /// </summary>
        /// <returns>An IEnumerator of the type T</returns>
        new IEnumerator<T> GetEnumerator();


        /// <summary>
        /// Selects the layer to use for tools or operations that act on a single layer.
        /// </summary>
        /// <param name="index">The integer index indicating the layer to select in this collection.</param>
        void SelectLayer(int index);
      

        #endregion 

     


    }
}
