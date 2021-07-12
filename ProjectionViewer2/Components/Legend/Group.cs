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

using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Windows.Forms;
using MapWindow.Drawing;

namespace MapWindow.Components
{


    /// <summary>
    /// Group
    /// </summary>
    public class Group: LegendItem
    {

       

        #region Private Variables

       
        private string _tag;
        ILayerCollection _layers;
        private Image _image;
        private int _handle;
        private bool _stateLocked;
        private ILegend _legend;
        private IGroup _parent;
        private List<IGroup> _children;


        #endregion

        #region Constructor

        /// <summary>
        /// Creates a new instance of the group class
        /// </summary>
        public Group()
        {
            base.LegendSymbolMode = SymbolModes.GroupSymbol;
            _layers = new LayerCollection();
            base.ContextMenuItems = new List<MenuItem>();
            _children = new List<IGroup>();
            IsDragable = true;
        }

        #endregion

        public override Size GetLegendSymbolSize()
        {
            return new Size(16, 16);
        }

        #region Methods

        /// <summary>
        /// Groups can contain either layers or groups, but not items like
        /// symbolizers or colorbreaks.
        /// </summary>
        /// <param name="item"></param>
        /// <returns></returns>
        public override bool CanReceiveItem(ILegendItem item)
        {
            // Groups can receive other groups or layers.
            ILayer lyr = item as ILayer;
            if (lyr != null) return true;
            IGroup grp = item as IGroup;
            if (grp != null) return true;
            return false;
        }

        /// <summary>
        /// Gets the layer handle of the specified layer
        /// </summary>
        /// <param name="PositionInGroup">0 based index into list of layers</param>
        /// <returns>Layer's handle on success, -1 on failure</returns>
        public int LayerHandle(int PositionInGroup)
        {
            // potentially obsolete
            return 0;
        }

        /// <summary>
        /// Handles what happens when this group is instructed to draw itself to the legend.
        /// </summary>
        /// <param name="g"></param>
        /// <param name="box"></param>
        public override void LegendSymbol_Painted(Graphics g, Rectangle box)
        {
            bool TO_DO_DRAW_GROUP_SYMBOLS_TO_LEGEND = true;
           
        }

      

        /// <summary>
        /// Returns a snapshot image of this group
        /// </summary>
        /// <param name="imgWidth">Width in pixels of the returned image (height is determined by the number of layers in the group)</param>
        /// <returns>Bitmap of the group and sublayers (expanded)</returns>
        public virtual Bitmap SnapShot(int imgWidth)
        {
            // TO DO: Draw Code
            bool TO_DO_DRAW_GROUP_LEGEND_SNAPSHOT;
            return new Bitmap(100, 100);
        }

        #endregion

        #region Properties

    
        /// <summary>
        /// Gets the integer handle for this group
        /// </summary>
        public virtual int Handle
        {
            get { return _handle; }
            protected set { _handle = value; }
        }

        /// <summary>
        /// Gets the integer count of layers.  This can also be accessed through Layers.Count.
        /// </summary>
        public int LayerCount
        {
            get { return _layers.Count; }
        }

        /// <summary>
        /// gets or sets the list of layers.
        /// </summary>
        public virtual ILayerCollection Layers
        {
            get { return _layers; }
            protected set { _layers = value; }
        }

        /// <summary>
        /// Gets or sets the visibility of the layers within this group.
        /// Note: When reading this property, it returns true if any layer is visible within
        /// this group
        /// </summary>
        public bool LayersVisible
        {
            get 
            {
                foreach (ILayer layer in _layers)
                {
                    if (layer.IsVisible) return true;
                }
                return false;
            }
            set
            {
                foreach (ILayer layer in _layers)
                {
                    layer.IsVisible = value;
                }
            }
        }

        /// <summary>
        /// Gets the legend that this group belongs to... regardless of how deep the item is.
        /// </summary>
        public virtual ILegend Legend
        {
            get { return _legend; }
            protected set { _legend = value; }
        }


        /// <summary>
        /// Gets or sets the icon
        /// </summary>
        public Image Icon
        {
            get { return _image; }
            set { _image = value; }
        }

    
 
        /// <summary>
        /// Gets the parent group of this group. 
        /// </summary>
        public virtual IGroup ParentGroup
        {
            get { return _parent; }
            protected set { _parent = value; }
        }

      
        /// <summary>
        /// gets or sets the locked property, which prevents the user from changing the visual state 
        /// except layer by layer
        /// </summary>
        public bool StateLocked
        {
            get { return _stateLocked; }
            set { _stateLocked = value; }
        }

        

        /// <summary>
        /// Gets or sets the tag for this group.
        /// </summary>
        public string Tag
        {
            get { return _tag; }
            set { _tag = value; }
        }

        #endregion

    



    }
}
