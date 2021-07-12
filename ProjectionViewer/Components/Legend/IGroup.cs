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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 2:18:42 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using System.Drawing;
using MapWindow.Drawing;
using MapWindow.Components;
namespace MapWindow.Drawing
{


    /// <summary>
    /// Group
    /// </summary>
    public interface IGroup: ILayer, ISelectable
    {

       

        #region Methods

       

        /// <summary>
        /// Returns a snapshot image of this group
        /// </summary>
        /// <param name="imgWidth">Width in pixels of the returned image (height is determined by the number of layers in the group)</param>
        /// <returns>Bitmap of the group and sublayers (expanded)</returns>
        Bitmap Legend_SnapShot(int imgWidth);
      


        #endregion

        #region Properties


        /// <summary>
        /// Gets the integer handle for this group
        /// </summary>
        int Handle
        {
            get;
        }

        /// <summary>
        /// Gets or sets the icon
        /// </summary>
        Image Icon
        {
            get;
            set;
        }

       

        /// <summary>
		/// Gets the layer handle of the specified layer
		/// </summary>
		/// <param name="PositionInGroup">0 based index into list of layers</param>
		/// <returns>Layer's handle on success, -1 on failure</returns>
        int LayerHandle(int PositionInGroup);
        


        /// <summary>
        /// gets or sets the list of layers.
        /// </summary>
        ILayerCollection Layers
        {
            get;
        }

        /// <summary>
        /// Gets the integer count of layers.  This can also be accessed through Layers.Count.
        /// </summary>
        int LayerCount
        {
            get;
        }

        /// <summary>
        /// Gets or sets the visibility of the layers within this group.
        /// Note: When reading this property, it returns true if any layer is visible within
        /// this group
        /// </summary>
        bool LayersVisible
        {
            get ;
            
            set;
          
        }

        /// <summary>
        /// Gets the legend that this group belongs to... regardless of how deep the item is.
        /// </summary>
        ILegend Legend
        {
            get;
        }


        /// <summary>
        /// Gets the parent group of this group. 
        /// </summary>
        IGroup ParentGroup
        {
            get;
        }
        

        /// <summary>
        /// gets or sets the locked property, which prevents the user from changing the visual state 
        /// except layer by layer
        /// </summary>
        bool StateLocked
        {
            get;
            set;
        }

        #endregion









    }
}
