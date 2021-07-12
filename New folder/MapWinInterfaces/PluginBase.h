#pragma once

#include "IPlugin.h"
#include "Interfaces.h"
#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }
namespace MapWindow { namespace Interfaces { class Layer; } }
namespace MapWindow { namespace Interfaces { class SelectInfo; } }

// --------------------------------------------------------------------------------------------------------------------
// <copyright file="PluginBase.cs" company="MapWindow Team">
//   Mozilla Public License Version 1.1
// </copyright>
// <summary>
//   A class that providers a simpler way for creating MapWindow Plugins.
// </summary>
// --------------------------------------------------------------------------------------------------------------------

namespace MapWindow
{
	namespace Interfaces
	{

		/// <summary>
		/// A class that providers a simpler way for creating MapWindow Plugins.
		/// </summary>
		class PluginBase : public IPlugin
		{
		private:
			IMapWin *privateApp;
			int privateParentHandle = 0;

	//		#region Constants and Fields

			FileVersionInfo *_file = nullptr;

	//		#endregion

	//		#region Public Properties

			/// <summary>
			/// Author of the plugin.
			/// </summary>
		public:
			virtual ~PluginBase()
			{
				delete _file;
			}

			std::wstring getAuthor() const override;

			/// <summary>
			/// Build date.
			/// </summary>
			std::wstring getBuildDate() const override;

			/// <summary>
			/// Short description of the plugin.
			/// </summary>
			std::wstring getDescription() const override;

			/// <summary>
			/// Name of the plugin.
			/// </summary>
			std::wstring getName() const override;

			/// <summary>
			/// Plugin serial number.  NO LONGER NEEDED; kept for backward compatibility.
			/// </summary>
			std::wstring getSerialNumber() const override;

			/// <summary>
			/// Plugin version.
			/// </summary>
			std::wstring getVersion() const override;

	//		#endregion

	//		#region Properties

			protected:
				IMapWin *getApp() const;
				void setApp(IMapWin *value);

				int getParentHandle() const;
				void setParentHandle(int value);

		private:
			Assembly *getReferenceAssembly() const;

			FileVersionInfo *getReferenceFile() const;

	//		#endregion

	//		#region Public Methods

			/// <summary>
			/// Initializes the specified app.
			/// </summary>
			/// <param name="app">The app.</param>
			/// <param name="parentHandle">The parent handle.</param>
		public:
			void Initialize(IMapWin *app, int parentHandle) override;

			/// <summary>
			/// Initializes this instance.
			/// </summary>
			virtual void Initialize() = 0;

			/// <summary>
			/// This method is called by the MapWindow when a toolbar or menu item is clicked.
			/// </summary>
			/// <param name="itemName">Name of the item that was clicked.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void ItemClicked(const std::wstring &itemName, bool &handled) override;

			/// <summary>
			/// This method is called by the MapWindow when a layer is removed from the map.
			/// </summary>
			/// <param name="handle">Handle of the layer that was removed.</param>
			void LayerRemoved(int handle) override;

			/// <summary>
			/// This method is called by the MapWindow when a layer is selected in code or by the legend.
			/// </summary>
			/// <param name="handle">Handle of the newly selected layer.</param>
			void LayerSelected(int handle) override;

			/// <summary>
			/// This method is called by the MapWindow when one or more layer(s) is/are added.
			/// </summary>
			/// <param name="layers">An array of <c>Layer</c> objects that were added.</param>
			void LayersAdded(std::vector<Layer*> &layers) override;

			/// <summary>
			/// This method is called by the MapWindow when all layers are cleared from the map.
			/// </summary>
			void LayersCleared() override;

			/// <summary>
			/// This method is called by the MapWindow when the user double-clicks on the legend.
			/// </summary>
			/// <param name="handle">Handle of the layer or group that was double-clicked</param>
			/// <param name="location">Location that was clicked.  Either a layer or a group.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void LegendDoubleClick(int handle, ClickLocation location, bool &handled) override;

			/// <summary>
			/// This method is called by the MapWindow when the user presses a mouse button on the legend.
			/// </summary>
			/// <param name="handle">Handle of the layer or group that was under the cursor.</param>
			/// <param name="button">The mouse button that was pressed.  You can use the <c>vb6Buttons</c> enumeration to determine which button was pressed.</param>
			/// <param name="location">Location that was clicked.  Either a layer or a group</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void LegendMouseDown(int handle, int button, ClickLocation location, bool &handled) override;

			/// <summary>
			/// This method is called by the MapWindow when the user releases a mouse button on the legend.
			/// </summary>
			/// <param name="handle">Handle of the layer or group that was under the cursor.</param>
			/// <param name="button">The mouse button that was released.  You can use the <c>vb6Buttons</c> enumeration to determine which button it was.</param>
			/// <param name="location">Location that was clicked.  Either a layer or a group</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void LegendMouseUp(int handle, int button, ClickLocation location, bool &handled) override;

			/// <summary>
			/// This method is called by the MapWindow when the user completes a dragging operation on the map.
			/// </summary>
			/// <param name="bounds">The rectangle that was selected, in pixel coordinates.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void MapDragFinished(Rectangle bounds, bool &handled) override;

			/// <summary>
			/// This method is called by the MapWindow when the extents of the map have changed.
			/// </summary>
			void MapExtentsChanged() override;

			/// <summary>
			/// This method is called by the MapWindow when the user presses a mouse button over the map.
			/// </summary>
			/// <param name="button">The button that was pressed.  These values can be compared to the <c>vb6Butttons</c> enumerations.</param>
			/// <param name="shift">This value represents the state of the <c>ctrl</c>, <c>alt</c> and <c>shift</c> keyboard buttons.  The values use VB6 values.</param>
			/// <param name="x">The x coordinate in pixels.</param>
			/// <param name="y">The y coordinate in pixels.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void MapMouseDown(int button, int shift, int x, int y, bool &handled) override;

			/// <summary>
			/// This method is called by the MapWindow when the user moves the mouse over the map display.
			/// </summary>
			/// <param name="screenX">The x coordinate in pixels.</param>
			/// <param name="screenY">The y coordinate in pixels.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void MapMouseMove(int screenX, int screenY, bool &handled) override;

			/// <summary>
			/// This method is called by the MapWindow when the user releases a mouse button over the map.
			/// </summary>
			/// <param name="button">The button that was released.  These values can be compared to the <c>vb6Butttons</c> enumerations.</param>
			/// <param name="shift">This value represents the state of the <c>ctrl</c>, <c>alt</c> and <c>shift</c> keyboard buttons.  The values use VB6 values.</param>
			/// <param name="x">The x coordinate in pixels.</param>
			/// <param name="y">The y coordinate in pixels.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void MapMouseUp(int button, int shift, int x, int y, bool &handled) override;

			/// <summary>
			/// This message is relayed by the MapWindow when another plugin broadcasts a message.  Messages can be used to send messages between plugins.
			/// </summary>
			/// <param name="msg">The message being relayed.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void Message(const std::wstring &msg, bool &handled) override;

			/// <summary>
			/// This method is called by the MapWindow when a project is being loaded.
			/// </summary>
			/// <param name="projectFile">Filename of the project file.</param>
			/// <param name="settings">Settings string for this plugin from the project file.</param>
			void ProjectLoading(const std::wstring &projectFile, const std::wstring &settings) override;

			/// <summary>
			/// This method is called by the MapWindow when a project is being saved.
			/// </summary>
			/// <param name="projectFile">Filename of the project file.</param>
			/// <param name="settings">Reference parameter.  Set this value in order to save your plugin's settings string in the project file.</param>
			void ProjectSaving(const std::wstring &projectFile, std::wstring &settings) override;

			/// <summary>
			/// This method is called by the MapWindow when shapes are selected by the user.
			/// </summary>
			/// <param name="handle">Handle of the shapefile layer that was selected on.</param>
			/// <param name="selectInfo">The <c>SelectInfo</c> object containing information about the selected shapes.</param>
			void ShapesSelected(int handle, SelectInfo *selectInfo) override;

			/// <summary>
			/// This method is called by the MapWindow when the plugin is unloaded.
			/// </summary>
			virtual void Terminate() = 0;

	//		#endregion
		};
	}
}
