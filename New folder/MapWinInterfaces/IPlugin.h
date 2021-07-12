#pragma once

#include "Interfaces.h"
#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }
namespace MapWindow { namespace Interfaces { class Layer; } }
namespace MapWindow { namespace Interfaces { class SelectInfo; } }


namespace MapWindow
{
	namespace Interfaces
	{
		/// <summary>
		/// The IPlugin interface is the interface that must be implemented to create a plugin.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [System.Runtime.InteropServices.Guid("CD0906F9-E87A-42DC-9365-E502DC993713")] public interface IPlugin
		class IPlugin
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
			/// Plugin serial number.  NO LONGER NEEDED; kept for backward compatibility.
			/// </summary>
			virtual std::wstring getSerialNumber() const = 0;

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
			/// This method is called by the MapWindow when a project is being loaded.
			/// </summary>
			/// <param name="projectFile">Filename of the project file.</param>
			/// <param name="settings">Settings string for this plugin from the project file.</param>
			virtual void ProjectLoading(const std::wstring &projectFile, const std::wstring &settings) = 0;

			/// <summary>
			/// This method is called by the MapWindow when a project is being saved.
			/// </summary>
			/// <param name="projectFile">Filename of the project file.</param>
			/// <param name="settings">Reference parameter.  Set this value in order to save your plugin's settings string in the project file.</param>
			virtual void ProjectSaving(const std::wstring &projectFile, std::wstring &settings) = 0;

			/// <summary>
			/// This method is called by the MapWindow when the plugin is loaded.
			/// </summary>
			/// <param name="mapWin">The <c>IMapWin</c> interface to use when interacting with the MapWindow.</param>
			/// <param name="parenthandle">The windows handle of the MapWindow form.  This can be used to make the MapWindow the parent of any forms in the plugin.</param>
			virtual void Initialize(IMapWin *mapWin, int parenthandle) = 0;

			/// <summary>
			/// This method is called by the MapWindow when the plugin is unloaded.
			/// </summary>
			virtual void Terminate() = 0;

			/// <summary>
			/// This method is called by the MapWindow when the user double-clicks on the legend.
			/// </summary>
			/// <param name="handle">handle of the layer or group that was double-clicked</param>
			/// <param name="location">Location that was clicked.  Either a layer or a group.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			virtual void LegendDoubleClick(int handle, ClickLocation location, bool &handled) = 0;

			/// <summary>
			/// This method is called by the MapWindow when the user presses a mouse button on the legend.
			/// </summary>
			/// <param name="handle">handle of the layer or group that was under the cursor.</param>
			/// <param name="button">The mouse button that was pressed.  You can use the <c>vb6buttons</c> enumeration to determine which button was pressed.</param>
			/// <param name="location">Location that was clicked.  Either a layer or a group</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			virtual void LegendMouseDown(int handle, int button, ClickLocation location, bool &handled) = 0;

			/// <summary>
			/// This method is called by the MapWindow when the user releases a mouse button on the legend.
			/// </summary>
			/// <param name="handle">handle of the layer or group that was under the cursor.</param>
			/// <param name="button">The mouse button that was released.  You can use the <c>vb6buttons</c> enumeration to determine which button it was.</param>
			/// <param name="location">Location that was clicked.  Either a layer or a group</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			virtual void LegendMouseUp(int handle, int button, ClickLocation location, bool &handled) = 0;

			/// <summary>
			/// This method is called by the MapWindow when the extents of the map have changed.
			/// </summary>
			virtual void MapExtentsChanged() = 0;

			/// <summary>
			/// This method is called by the MapWindow when the user presses a mouse button over the map.
			/// </summary>
			/// <param name="button">The button that was pressed.  These values can be compared to the <c>vb6Butttons</c> enumerations.</param>
			/// <param name="shift">This value represents the state of the <c>ctrl</c>, <c>alt</c> and <c>shift</c> keyboard buttons.  The values use VB6 values.</param>
			/// <param name="x">The x coordinate in pixels.</param>
			/// <param name="y">The y coordinate in pixels.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			virtual void MapMouseDown(int button, int shift, int x, int y, bool &handled) = 0;

			/// <summary>
			/// This method is called by the MapWindow when the user moves the mouse over the map display.
			/// </summary>
			/// <param name="screenX">The x coordinate in pixels.</param>
			/// <param name="screenY">The y coordinate in pixels.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			virtual void MapMouseMove(int screenX, int screenY, bool &handled) = 0;

			/// <summary>
			/// This method is called by the MapWindow when the user releases a mouse button over the map.
			/// </summary>
			/// <param name="button">The button that was released.  These values can be compared to the <c>vb6Butttons</c> enumerations.</param>
			/// <param name="shift">This value represents the state of the <c>ctrl</c>, <c>alt</c> and <c>shift</c> keyboard buttons.  The values use VB6 values.</param>
			/// <param name="x">The x coordinate in pixels.</param>
			/// <param name="y">The y coordinate in pixels.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			virtual void MapMouseUp(int button, int shift, int x, int y, bool &handled) = 0;

			/// <summary>
			/// This method is called by the MapWindow when the user completes a dragging operation on the map.
			/// </summary>
			/// <param name="bounds">The rectangle that was selected, in pixel coordinates.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			virtual void MapDragFinished(System::Drawing::Rectangle bounds, bool &handled) = 0;

			/// <summary>
			/// This method is called by the MapWindow when one or more layer(s) is/are added.
			/// </summary>
			/// <param name="layers">An array of <c>Layer</c> objects that were added.</param>
			virtual void LayersAdded(std::vector<Layer*> &layers) = 0;

			/// <summary>
			/// This method is called by the MapWindow when a layer is removed from the map.
			/// </summary>
			/// <param name="handle">handle of the layer that was removed.</param>
			virtual void LayerRemoved(int handle) = 0;

			/// <summary>
			/// This method is called by the MapWindow when a layer is selected in code or by the legend.
			/// </summary>
			/// <param name="handle">handle of the newly selected layer.</param>
			virtual void LayerSelected(int handle) = 0;

			/// <summary>
			/// This method is called by the MapWindow when all layers are cleared from the map.
			/// </summary>
			virtual void LayersCleared() = 0;

			/// <summary>
			/// This method is called by the MapWindow when shapes are selected by the user.
			/// </summary>
			/// <param name="handle">handle of the shapefile layer that was selected on.</param>
			/// <param name="selectInfo">The <c>SelectInfo</c> object containing information about the selected shapes.</param>
			virtual void ShapesSelected(int handle, SelectInfo *selectInfo) = 0;

			/// <summary>
			/// This method is called by the MapWindow when a toolbar or menu item is clicked.
			/// </summary>
			/// <param name="itemName">Name of the item that was clicked.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			virtual void ItemClicked(const std::wstring &itemName, bool &handled) = 0;

			/// <summary>
			/// This message is relayed by the MapWindow when another plugin broadcasts a message.  Messages can be used to send messages between plugins.
			/// </summary>
			/// <param name="msg">The message being relayed.</param>
			/// <param name="handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			virtual void Message(const std::wstring &msg, bool &handled) = 0;
		};
	}
}
