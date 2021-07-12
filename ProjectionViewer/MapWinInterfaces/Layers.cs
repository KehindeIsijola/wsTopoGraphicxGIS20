// --------------------------------------------------------------------------------------------------------------------
// <copyright company="MapWindow GIS" file="Layers.cs">
//   MapWindow GIS community
// </copyright>
// <summary>
//   A Layer management class for interacting with the legend in code
// </summary>
// 
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License");
// you may not use this file except in compliance with the License. You may obtain a copy of the License at
// http://www.mozilla.org/MPL/
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF
// ANY KIND, either express or implied. See the License for the specificlanguage governing rights and
// limitations under the License.
//
// The Original Code is MapWindow Open Source.
//
// The Initial Developer of this version of the Original Code is Daniel P. Ames using portions created by
// Utah State University and the Idaho National Engineering and Environmental Lab that were released as
// public domain in March 2004.
//
// Contributor(s): (Open source contributors should list themselves and their modifications here).
// 18 Jan. 2012: Made the file StyleCop compliant
// --------------------------------------------------------------------------------------------------------------------

namespace LegendControl
{
    /// <summary>
    /// A Layer management class for interacting with the legend in code
    /// </summary>
    public class Layers
    {
        #region Constants and Fields

        /// <summary>
        /// The legend.
        /// </summary>
        private readonly Legend legend;

        #endregion

        #region Constructors and Destructors

        /// <summary>
        /// Initializes a new instance of the <see cref="Layers"/> class.
        /// </summary>
        /// <param name="leg">
        /// The legend
        /// </param>
        public Layers(Legend leg)
        {
            // The next line MUST GO FIRST in the constructor
            this.legend = leg;

            // The previous line MUST GO FIRST in the constructor
        }

        #endregion

        #region Public Properties

        /// <summary>
        ///   Gets the count of all layers
        /// </summary>
        public int Count
        {
            get
            {
                if (this.legend == null)
                {
                    return 0;
                }

                return this.legend.m_Map == null ? 0 : this.legend.m_Map.NumLayers;
            }
        }

        #endregion

        #region Public Indexers

        /// <summary>
        ///   Iterates through the list of all layers by position
        /// </summary>
        /// <param name = "position">The 0-Based index into the list of all layers</param>
        /// <returns>The layer</returns>
        public Layer this[int position]
        {
            get
            {
                if (position >= 0 && position < this.Count)
                {
                    var handle = this.legend.m_Map.get_LayerHandle(position);
                    return this.legend.FindLayerByHandle(handle);
                }

                globals.LastError = "Invalid Layer Position";
                return null;
            }
        }

        #endregion

        #region Public Methods and Operators

        /// <summary>
        /// Adds a layer to the topmost group
        /// </summary>
        /// <param name="newLayer">
        /// The object to add (must be a supported Layer type)
        /// </param>
        /// <param name="visible">
        /// Whether or not the layer is visible upon adding it
        /// </param>
        /// <returns>
        /// Handle of the newly added layer, -1 on failure
        /// </returns>
        public int Add(object newLayer, bool visible)
        {
            return this.legend.AddLayer(newLayer, visible);
        }

        /// <summary>
        /// Adds a layer to the map, optionally placing it above the currently selected layer (otherwise at top of layer list).
        /// </summary>
        /// <param name="newLayer">
        /// The object to add (must be a supported Layer type)
        /// </param>
        /// <param name="visible">
        /// Whether or not the layer is visible upon adding it
        /// </param>
        /// <param name="placeAboveCurrentlySelected">
        /// Whether the layer should be placed above currently selected layer, or at top of layer list.
        /// </param>
        /// <returns>
        /// Handle of the newly added layer, -1 on failure
        /// </returns>
        public int Add(object newLayer, bool visible, bool placeAboveCurrentlySelected)
        {
            return this.legend.AddLayer(newLayer, visible, placeAboveCurrentlySelected);
        }

        /// <summary>
        /// Adds a layer to the topmost group
        /// </summary>
        /// <param name="newLayer">
        /// The object to add (must be a supported Layer type)
        /// </param>
        /// <param name="visible">
        /// Whether or not the layer is visible upon adding it
        /// </param>
        /// <param name="targetGroupHandle">
        /// Handle of the group into which the layer should be added
        /// </param>
        /// <returns>
        /// Handle of the newly added layer, -1 on failure
        /// </returns>
        public int Add(object newLayer, bool visible, int targetGroupHandle)
        {
            return this.legend.AddLayer(newLayer, visible, targetGroupHandle);
        }

        /// <summary>
        /// Adds a layer to the topmost group
        /// </summary>
        /// <param name="legendVisible">
        /// Whether or not the layer is visible in the legend.
        /// </param>
        /// <param name="newLayer">
        /// The object to add (must be a supported Layer type)
        /// </param>
        /// <param name="mapVisible">
        /// Whether or not the layer is visible in the map upon adding it.
        /// </param>
        /// <returns>
        /// Handle of the newly added layer, -1 on failure
        /// </returns>
        public int Add(bool legendVisible, object newLayer, bool mapVisible)
        {
            return this.legend.AddLayer(newLayer, mapVisible, -1, legendVisible);
        }

        /// <summary>
        /// Clears all layers from the legend (from all groups)
        /// </summary>
        public void Clear()
        {
            this.legend.ClearLayers();
        }

        /// <summary>
        /// Collapse all layers
        /// </summary>
        public void CollapseAll()
        {
            this.legend.Lock();
            int i;

            var count = this.Count;
            for (i = 0; i < count; i++)
            {
                this[i].Expanded = false;
            }

            this.legend.Unlock();
        }

        /// <summary>
        /// Expand all layers
        /// </summary>
        public void ExpandAll()
        {
            this.legend.Lock();
            int i;

            var count = this.Count;
            for (i = 0; i < count; i++)
            {
                this[i].Expanded = true;
            }

            this.legend.Unlock();
        }

        /// <summary>
        /// Gets the handle of the group containing the specified layer
        /// </summary>
        /// <param name="layerHandle">
        /// Handle of the layer
        /// </param>
        /// <returns>
        /// Group Handle of the group that contains the layer, -1 on failure
        /// </returns>
        public int GroupOf(int layerHandle)
        {
            int layerIndex, groupIndex;
            var lyr = this.legend.FindLayerByHandle(layerHandle, out groupIndex, out layerIndex);

            if (lyr != null)
            {
                var grp = (Group)this.legend.m_AllGroups[groupIndex];
                return grp.Handle;
            }

            globals.LastError = "Invalid Layer Handle";
            return -1;
        }

        /// <summary>
        /// Tells you if the group represented by the specified handle still exists in the list of groups
        /// </summary>
        /// <param name="handle">
        /// Group Handle
        /// </param>
        /// <returns>
        /// True if the group exists, False otherwise
        /// </returns>
        public bool IsValidHandle(int handle)
        {
            return this.legend.m_Map.get_LayerPosition(handle) >= 0;
        }

        /// <summary>
        /// Get a Layer by the handle to the layer (without knowing what group the layer is in)
        /// </summary>
        /// <param name="handle">
        /// The handle to the layer
        /// </param>
        /// <returns>
        /// Layer class item, null (nothing) on success
        /// </returns>
        public Layer ItemByHandle(int handle)
        {
            return this.legend.FindLayerByHandle(handle);
        }

        /// <summary>
        /// Move a layer to a specified location within a specified group
        /// </summary>
        /// <param name="layerHandle">
        /// Handle to the layer to move
        /// </param>
        /// <param name="targetGroupHandle">
        /// Handle of the group into which to move the layer
        /// </param>
        /// <param name="positionInGroup">
        /// 0-Based index into the list of layers within the Target Group
        /// </param>
        /// <returns>
        /// True on success, False otherwise
        /// </returns>
        public bool MoveLayer(int layerHandle, int targetGroupHandle, int positionInGroup)
        {
            return this.legend.MoveLayer(targetGroupHandle, layerHandle, positionInGroup);
        }

        /// <summary>
        /// Move a layer to a new position within a group
        /// </summary>
        /// <param name="lyrHandle">
        /// Handle to the layer to move
        /// </param>
        /// <param name="newPosition">
        /// 0-based index of the desired position
        /// </param>
        /// <returns>
        /// True on Success, False otherwise
        /// </returns>
        public bool MoveLayerWithinGroup(int lyrHandle, int newPosition)
        {
            int groupIndex, layerIndex;

            if (this.legend.FindLayerByHandle(lyrHandle, out groupIndex, out layerIndex) != null)
            {
                var grp = (Group)this.legend.m_AllGroups[groupIndex];
                return this.legend.MoveLayer(grp.Handle, lyrHandle, newPosition);
            }

            globals.LastError = "Invalid Layer Handle";
            return false;
        }

        /// <summary>
        /// Gets the position (index) of the specified layer within the group
        /// </summary>
        /// <param name="layerHandle">
        /// Handle of the layer
        /// </param>
        /// <returns>
        /// 0-Based Index into list of layers within group, -1 on failure
        /// </returns>
        public int PositionInGroup(int layerHandle)
        {
            int layerIndex, groupIndex;
            var lyr = this.legend.FindLayerByHandle(layerHandle, out groupIndex, out layerIndex);

            if (lyr != null)
            {
                return layerIndex;
            }

            globals.LastError = "Invalid Layer Handle";
            return -1;
        }

        /// <summary>
        /// Removes a layer
        /// </summary>
        /// <param name="layerHandle">
        /// Handle of the layer to be removed
        /// </param>
        /// <returns>
        /// True on success, False otherwise
        /// </returns>
        public bool Remove(int layerHandle)
        {
            return this.legend.RemoveLayer(layerHandle);
        }

        #endregion
    }
}