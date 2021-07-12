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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/4/2009 11:52:50 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using System.Collections.Generic;
using MapWindow.Main;
using MapWindow.Drawing;
using MapWindow.Geometries;

namespace MapWindow.Map
{


    /// <summary>
    /// GeoGroup
    /// </summary>
    public class MapGroup : Group, IMapGroup
    {
        #region Private Variables

        #endregion

        #region Constructors

        /// <summary>
        /// Creates a new instance of GeoGroup
        /// </summary>
        public MapGroup()
        {
            Configure();
        }

        /// <summary>
        /// Creates a group that sits in a layer list and uses the specified progress handler
        /// </summary>
        /// <param name="container">the layer list</param>
        /// <param name="frame"></param>
        /// <param name="progressHandler">the progress handler</param>
        public MapGroup(ICollection<ILayer> container, IMapFrame frame, IProgressHandler progressHandler)
            : base(container, frame, progressHandler)
        {
            Layers = new MapLayerCollection(MapFrame, this, progressHandler);
            Configure();
        }

        private void Configure()
        {
            
        }

        #endregion

        #region Methods


        /// <summary>
        /// This draws content from the specified geographic regions onto the specified graphics
        /// object specified by MapArgs.
        /// </summary>
        public void DrawRegions(MapArgs args, List<IEnvelope> regions)
        {
            if (Layers == null) return;
            foreach (IMapLayer layer in Layers)
            {
                if (!layer.IsVisible) continue;
                if (layer.UseDynamicVisibility)
                {
                    if (MapFrame.Extents.Width > layer.DynamicVisibilityWidth)
                    {
                        continue;  // skip the geoLayer if we are zoomed out too far.
                    }
                }
                layer.DrawRegions(args, regions);
            }
        }

        #endregion

        #region Properties

        /// <summary>
        /// Gets the collection of Geographic drawing layers.
        /// </summary>
        public new IMapLayerCollection Layers
        {
            get { return base.Layers as IMapLayerCollection; }
            set { base.Layers = value; }
        }

        /// <summary>
        /// Gets the MapFrame that this group ultimately belongs to.  This may not
        /// be the immediate parent of this group.
        /// </summary>
        public new IMapFrame MapFrame
        {
            get { return base.MapFrame as IMapFrame; }
            set { base.MapFrame = value; }
        }

        
     

        #endregion

        /// <summary>
        /// Overrides the base CreateGroup method to ensure that new groups are GeoGroups.
        /// </summary>
        protected override void OnCreateGroup()
        {
            MapGroup grp = new MapGroup(Layers, MapFrame, ProgressHandler);
            grp.LegendText = "New Group";
        }

        


    }
}
