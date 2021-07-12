#pragma once

#include <string>
#include <any>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class Toolbar; } }
namespace MapWindow { namespace Interfaces { class StatusBar; } }
namespace MapWindow { namespace Interfaces { class Menus; } }
namespace MapWindow { namespace Interfaces { class UIPanel; } }
namespace MapWindow { namespace PluginInterfaces { class PluginTracker; } }
namespace MapWindow { namespace Interfaces { class Project; } }


namespace MapWindow
{
	namespace PluginInterfaces
	{
		/// <summary>
		/// Provides details such as Author and Description for a plug-in. Required for any
		/// plug-in that's loaded by MapWindow 5. (MapWindow 4 will also load plugins
		/// implementing IPlugin).
		/// NOTE: GUID is 55e3f056-1f5f-11dc-8314-0800200c9a66
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [System.Runtime.InteropServices.Guid("55e3f056-1f5f-11dc-8314-0800200c9a66")] public interface IBasePlugin
		class IBasePlugin
		{
			/// <summary>
			/// Author of the plugin. 
			/// </summary>
		public:
			virtual std::wstring getAuthor() const = 0;

			/// <summary>
			/// Short description of the plugin.
			/// </summary>
			virtual std::wstring getDescription() const = 0;

			/// <summary>
			/// Name of the plugin. 
			/// </summary>
			virtual std::wstring getName() const = 0;

			/// <summary>
			/// Build date. 
			/// </summary>
			virtual std::wstring getBuildDate() const = 0;

			/// <summary>
			/// Plugin version.
			/// </summary>
			virtual std::wstring getVersion() const = 0;

			/// <summary>
			/// This method is called by the MapWindow when the plugin is loaded.
			/// </summary>
			virtual void Initialize() = 0;

			/// <summary>
			/// This method is called by the MapWindow when the plugin is unloaded.
			/// </summary>
			virtual void Terminate() = 0;
		};

		/// <summary>
		/// Provides the ability to add menus, toolbar icons and dockable panels, and alter the status bar (using the Statusbar argument).
		/// NOTE: GUID is 334b9e9e-1f5f-11dc-8314-0800200c9a66
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [System.Runtime.InteropServices.Guid("334b9e9e-1f5f-11dc-8314-0800200c9a66")] public interface IMapWinGUI
		class IMapWinGUI
		{
			/// <summary>
			/// This method is called by the MapWindow when the plugin is loaded.
			/// </summary>
		public:
			virtual void Initialize(MapWindow::Interfaces::Menus *Menus, MapWindow::Interfaces::Toolbar *Toolbar, MapWindow::Interfaces::StatusBar *StatusBar, MapWindow::Interfaces::UIPanel *DockableToolbars, int MapWindowFormHandle) = 0;

			/// <summary>
			/// This method is called by the MapWindow when the plugin is unloaded.
			/// </summary>
			virtual void Terminate() = 0;

			/// <summary>
			/// This method is called by the MapWindow when a toolbar or menu item is clicked.
			/// </summary>
			/// <param name="ItemName">Name of the item that was clicked.</param>
			/// <param name="Handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			virtual void ItemClicked(const std::wstring &ItemName, bool &Handled) = 0;
		};

		/// <summary>
		/// Allows a plug-in to interact with other plug-ins (send/receive messages; turn on/off; list)
		/// NOTE: GUID is 334b9ea2-1f5f-11dc-8314-0800200c9a66
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [System.Runtime.InteropServices.Guid("334b9ea2-1f5f-11dc-8314-0800200c9a66")] public interface IPluginInteraction
		class IPluginInteraction
		{
			/// <summary>
			/// This method is called by the MapWindow when the plugin is loaded.
			/// </summary>
		public:
			virtual void Initialize(PluginTracker *Plugins) = 0;

			/// <summary>
			/// This method is called by the MapWindow when the plugin is unloaded.
			/// </summary>
			virtual void Terminate() = 0;

			/// <summary>
			/// This message is relayed by the MapWindow when another plugin broadcasts a message.  Messages can be used to send messages between plugins.
			/// </summary>
			/// <param name="msg">The message being relayed.</param>
			/// <param name="Handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			virtual void Message(const std::wstring &msg, bool &Handled) = 0;
		};

		/// <summary>
		/// Interface for manipulating plugins which have a base IBasePlugin type.
		/// This differs from "Plugins" in that the Item ([]) property returns IBasePlugin
		/// instead of IPlugin. The original "Plugins" cannot be changed without breaking the
		/// backward compatibility of the interface.
		/// </summary>
		// (No GUID necessary - not directly a plugin type)
		class PluginTracker
		{
			/// <summary>
			/// clears all plugins from the list of available plugins, but doesn't unload loaded plugins
			/// </summary>
		public:
			virtual void Clear() = 0;
			/// <summary>
			/// Add a plugin from a file
			/// </summary>
			/// <param name="Path">path to the plugin</param>
			/// <returns>true on success, false on failure</returns>
			virtual bool AddFromFile(const std::wstring &Path) = 0;
			/// <summary>
			/// Adds any compatible plugins from a directory(recursive into subdirs)
			/// </summary>
			/// <param name="Path">path to the directory</param>
			/// <returns>true on success, false otherwise</returns>
			virtual bool AddFromDir(const std::wstring &Path) = 0;
			/// <summary>
			/// Loads a plugin from an instance of an object
			/// </summary>
			/// <param name="Plugin">the Plugin object to load</param>
			/// <param name="PluginKey">The Key by which this plugin can be identified at a later time</param>
			/// <param name="SettingsString">A string that contains any settings that should be passed to the plugin after it is loaded into the system</param>
			/// <returns>true on success, false otherwise</returns>
			virtual bool LoadFromObject(IBasePlugin *Plugin, const std::wstring &PluginKey, const std::wstring &SettingsString) = 0;
			/// <summary>
			/// Loads a plugin from an instance of an object
			/// </summary>
			/// <param name="Plugin">the Plugin object to load</param>
			/// <param name="PluginKey">The Key by which this plugin can be identified at a later time</param>
			/// <returns>true on success, false otherwise</returns>
			virtual bool LoadFromObject(IBasePlugin *Plugin, const std::wstring &PluginKey) = 0;
			/// <summary>
			/// Starts (loads) a specified plugin
			/// </summary>
			/// <param name="Key">Identifying key for the plugin to start</param>
			/// <returns>true on success, false otherwise</returns>
			virtual bool StartPlugin(const std::wstring &Key) = 0;
			/// <summary>
			/// Stops (unloads) a specified plugin
			/// </summary>
			/// <param name="Key">Identifying key for the plugin to stop</param>
			virtual void StopPlugin(const std::wstring &Key) = 0;
			/// <summary>
			/// number of available plugins
			/// </summary>
			virtual int getCount() const = 0;

			/// <summary>
			/// Gets an IPlugin object from the list of all loaded plugins
			/// <param name="Index">0-based index into the list of plugins</param>
			/// </summary>
			virtual IBasePlugin operator [](int) = 0;

			/// <summary>
			/// Removes a plugin from the list of available plugins and unloads the plugin if loaded
			/// </summary>
			/// <param name="IndexOrKey">0-based integer index or string key for the plugin to remove</param>
			virtual void Remove(std::any IndexOrKey) = 0;

			/// <summary>
			/// Gets or Sets the default folder where plugins are loaded from 
			/// </summary>
			virtual std::wstring getPluginFolder() const = 0;
			virtual void setPluginFolder(const std::wstring &value) = 0;

			/// <summary>
			/// Checks to see if a plugin is currently loaded (running)
			/// </summary>
			/// <param name="Key">Unique key identifying the plugin</param>
			/// <returns>true if loaded, false otherwise</returns>
			virtual bool PluginIsLoaded(const std::wstring &Key) = 0;

			/// <summary>
			/// Shows the dialog for loading/starting/stopping plugins
			/// </summary>
			virtual void ShowPluginDialog() = 0;

			/// <summary>
			/// Sends a broadcast message to all loaded plugins
			/// </summary>
			/// <param name="Message">The message that should be sent</param>
			virtual void BroadcastMessage(const std::wstring &Message) = 0;

			/// <summary>
			/// Returns the key belonging to a plugin with the given name. An empty string is returned if the name is not found.
			/// </summary>
			/// <param name="PluginName">The name of the plugin</param>
			virtual std::wstring GetPluginKey(const std::wstring &PluginName) = 0;
		};

		/// <summary>
		/// Represents the currently loaded project.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [System.Runtime.InteropServices.Guid("334b9ea4-1f5f-11dc-8314-0800200c9a66")] public interface IProject
		class IProject
		{
			/// <summary>
			/// This method is called by the MapWindow when the plugin is loaded.
			/// </summary>
		public:
			virtual void Initialize(MapWindow::Interfaces::Project *Project) = 0;

			/// <summary>
			/// This method is called by the MapWindow when the plugin is unloaded.
			/// </summary>
			virtual void Terminate() = 0;
		};

		/// <summary>
		/// Represents events that occur on/with project files.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [System.Runtime.InteropServices.Guid("334b9eaa-1f5f-11dc-8314-0800200c9a66")] public interface IProjectEvents
		class IProjectEvents
		{
			/// <summary>
			/// This method is called by the MapWindow when the plugin is loaded.
			/// </summary>
		public:
			virtual void Initialize() = 0;

			/// <summary>
			/// This method is called by the MapWindow when the plugin is unloaded.
			/// </summary>
			virtual void Terminate() = 0;

			/// <summary>
			/// This method is called by the MapWindow when a project is being loaded.
			/// </summary>
			/// <param name="ProjectFile">Filename of the project file.</param>
			/// <param name="SettingsString">Settings string for this plugin from the project file.</param>
			virtual void ProjectLoading(const std::wstring &ProjectFile, const std::wstring &SettingsString) = 0;

			/// <summary>
			/// This method is called by the MapWindow when a project is being saved.
			/// </summary>
			/// <param name="ProjectFile">Filename of the project file.</param>
			/// <param name="SettingsString">Reference parameter.  Set this value in order to save your plugin's settings string in the project file.</param>
			virtual void ProjectSaving(const std::wstring &ProjectFile, std::wstring &SettingsString) = 0;
		};
	}
}
