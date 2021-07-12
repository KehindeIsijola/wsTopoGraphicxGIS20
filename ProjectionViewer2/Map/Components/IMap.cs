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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/25/2008 9:37:01 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using System;
using System.Collections.Generic;
using System.ComponentModel;
using MapWindow.Components;
using MapWindow.Main;
using System.Windows.Forms;
using System.Drawing;

namespace MapWindow.Map
{
    /// <summary>
    /// This map draws geographic cordinates directly to pixel coordinates
    /// </summary>
    public partial interface IMap : IBasicMap
    {

        #region Events

        /// <summary>
        /// Occurs after the map is refreshed
        /// </summary>
        event EventHandler FinishedRefresh;

        /// <summary>
        /// Occurs after the map is resized
        /// </summary>
        event EventHandler Resized;

        ///// <summary>
        ///// Occurs when an individual zone has finished drawing
        ///// </summary>
        //event EventHandler<ZoneEventArgs> FinishedDrawingZone;

        #endregion

    

        #region Methods

        /// <summary>
        /// This can be called any time, and is currently being used to capture
        /// the end of a resize event when the actual data should be updated.
        /// </summary>
        void ResetBuffer();

        /// <summary>
        /// 
        /// </summary>
        void SaveLayer();

        /// <summary>
        /// Zooms in one notch, so that the scale becomes larger and the features become larger.
        /// </summary>
        void ZoomIn();
        

        /// <summary>
        /// Zooms out one notch so that the scale becomes smaller and the features become smaller.
        /// </summary>
        void ZoomOut();
      


        #endregion

        #region Properties

        /// <summary>
        /// 
        /// </summary>
        bool CollectAfterDraw
        {
            get;
            set;
        }

        /// <summary>
        /// Gets or sets the Cursor.  This will be changed as the cursor mode changes.
        /// </summary>
        Cursor Cursor
        {
            get;
            set;
        }


        /// <summary>
        /// Gets or sets the dictionary of tools built into this project
        /// </summary>
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        Dictionary<string, IMapFunction> MapTools
        {
            get;
            set;
        }

      
      

        /// <summary>
        /// If this is true, then point layers in the map will only draw points that are 
        /// more than 50% revealed.  This should increase drawing speed for layers that have
        /// a large number of points.
        /// </summary>
        bool CollisionDetection
        {
            get;
            set;
        }



     
        /// <summary>
        /// Returns a MapFrame
        /// </summary>
        new IMapFrame MapFrame
        {
            get;
            set;
        }


        /// <summary>
        /// The layers for this map
        /// </summary>
        IMapLayerCollection Layers
        {
            get;
        }

       

        /// <summary>
        /// Gets or sets the progress handler for this component.
        /// </summary>
        IProgressHandler ProgressHandler
        {
            get;
            set;
        }


        #endregion

       





    }
}

