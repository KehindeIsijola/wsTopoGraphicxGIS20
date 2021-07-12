// --------------------------------------------------------------------------------------------------------------------
// <copyright file="MenuKeys.cs" company="MapWindow OSS Team - www.mapwindow.org">
//   MapWindow OSS Team - 2015
// </copyright>
// <summary>
//   The menu keys.
// </summary>
// --------------------------------------------------------------------------------------------------------------------

namespace MW5.TopoGISPlugin.Menu
{
    using System.Runtime.InteropServices;

    /// <summary>
    /// The menu keys.
    /// </summary>
    public class MenuKeys
    {
        #region Constants

        /// <summary>
        /// The menu item key. Used to identify which toolbar button or menu item was clicked.
        /// baf1fc84-768d-414c-b1fd-5b0a3d1833c9
        /// </summary>
        public const string ShowTopoPluginWindow = "ShowPanel-baf1fc84-768d-414c-b1fd-5b0a3d1833c9";
        public const string OpenDataFile = "tp_OpenDataFile";
        public const string CreateShapefile = "tp_CreateShapefile";
        public const string SaveShapefileAs = "tp_SaveShapefileAs";
        public const string ManualDataInput = "tp_ManualDataInput";
        public const string TopoGISPluginHelp = "tp_TopoGISPluginHelp";

        #endregion
    }
}