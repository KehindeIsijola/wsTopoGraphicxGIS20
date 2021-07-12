// --------------------------------------------------------------------------------------------------------------------
// <copyright file="MenuGenerator.cs" company="MapWindow OSS Team - www.mapwindow.org">
//   MapWindow OSS Team - 2015
// </copyright>
// <summary>
//   The menu generator.
// </summary>
// --------------------------------------------------------------------------------------------------------------------
using MW5.Plugins.Enums;

namespace MW5.TopoGISPlugin.Menu
{
    #region

    using MW5.Plugins;
    using MW5.Plugins.Concrete;
    using MW5.Plugins.Interfaces;

    #endregion

    /// <summary>
    /// The menu generator.
    /// </summary>
    public class MenuGenerator
    {
        #region Fields

        /// <summary>
        /// The menu commands.
        /// </summary>
        private readonly MenuCommands _commands;

        #endregion

        #region Constructors and Destructors

        /// <summary>
        /// Initializes a new instance of the <see cref="MenuGenerator"/> class.
        /// </summary>
        /// <param name="context">
        /// The application context.
        /// </param>
        /// <param name="plugin">
        /// The plugin.
        /// </param>
        public MenuGenerator(IAppContext context, InitPlugin plugin)
        {
            _commands = new MenuCommands(plugin.Identity);

            // Create the toolbar:
            InitToolbar(context, plugin.Identity);

            // Create new top-level menu:
            InitMenu(context, plugin.Identity);
        }
        #endregion

        #region Methods

        /// <summary>
        /// Initialize the new menu.
        /// </summary>
        /// <param name="context">
        /// The application context.
        /// </param>
        /// <param name="identity">
        /// The plug-in identity.
        /// </param>
        private void InitMenu(IAppContext context, PluginIdentity identity)
        {
            var menu = context.Menu.Items.AddDropDown("TopoGISPlugin", "MenuTop-baf1fc84-768d-414c-b1fd-5b0a3d1833c9", identity);
            menu.SubItems.AddButton("Show Dialog", MenuKeys.ShowTopoPluginWindow, identity);
            menu.SubItems.AddButton("Open Data Source", MenuKeys.OpenDataFile, identity);
       //     menu.SubItems.AddButton("Create Shapefile", MenuKeys.CreateShapefile, identity);
      //      menu.SubItems.AddButton("Save Shapefile As", MenuKeys.SaveShapefileAs, identity);
       //     menu.SubItems.AddButton("Edit Data Input", MenuKeys.ManualDataInput, identity);
       //     menu.SubItems.AddButton("Help", MenuKeys.TopoGISPluginHelp, identity);
        }

        /// <summary>
        /// Initialize the toolbar.
        /// </summary>
        /// <param name="context">
        /// The application context.
        /// </param>
        /// <param name="identity">
        /// The plug-in identity.
        /// </param>
        private void InitToolbar(IAppContext context, PluginIdentity identity)
        {
            // Create a new toolbar
            var bar = context.Toolbars.Add("Toolbar-baf1fc84-768d-414c-b1fd-5b0a3d1833c9", identity);
            bar.DockState = ToolbarDockState.Top;

            // Add toolbar buttons, use MenuKeys to identify the buttons and add the command in MenuCommands:
        //    _commands.AddToMenu(bar.Items, MenuKeys.ShowDockableWindow);
            bar.Items.AddButton(_commands[MenuKeys.ShowTopoPluginWindow]);
        }

        #endregion
    }
}