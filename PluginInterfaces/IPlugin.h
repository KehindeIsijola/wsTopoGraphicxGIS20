#pragma once

using namespace System;

#include "ClickLocations.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IMapWin; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class ILayerOld; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class ISelectInfo; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{
		/// <summary>
		/// During the Initialize method, the 
		/// </summary>
		public interface class IPlugin
		{
			#pragma region Methods

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when the plugin is loaded.
			/// </summary>
			/// <param name="MapWin">The <c>IMapWin</c> interface to use when interacting with the TopoGraphicxGIS.</param>
			/// <param name="ParentHandle">The windows handle of the TopoGraphicxGIS form.  This can be used to make the TopoGraphicxGIS the parent of any forms in the plugin.</param>
			void Initialize(IMapWin ^MapWin, int ParentHandle);

			///// <summary>
			///// Occurs when the plugin manager is being intialized.
			///// </summary>
			///// <param name="sender">The object reference of the caller</param>
			///// <param name="e">Any EventArgs that are necessary</param>
			//void Initialize(object sender, PluginInitializeEventArgs e);

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when a toolbar or menu item is clicked.
			/// </summary>
			/// <param name="ItemName">Name of the item that was clicked.</param>
			/// <param name="Handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void ItemClicked(String ^ItemName, bool %Handled);


			/// <summary>
			/// This method is called by the TopoGraphicxGIS when one or more layer(s) is/are added.
			/// </summary>
			/// <param name="Layers">An array of <c>Layer</c> objects that were added.</param>
			void LayersAdded(array<ILayerOld^> ^Layers);

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when all layers are cleared from the map.
			/// </summary>
			void LayersCleared();

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when a layer is removed from the map.
			/// </summary>
			/// <param name="Handle">Handle of the layer that was removed.</param>
			void LayerRemoved(int Handle);

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when a layer is selected in code or by the legend.
			/// </summary>
			/// <param name="Handle">Handle of the newly selected layer.</param>
			void LayerSelected(int Handle);



			/// <summary>
			/// This method is called by the TopoGraphicxGIS when the user double-clicks on the legend.
			/// </summary>
			/// <param name="Handle">Handle of the layer or group that was double-clicked</param>
			/// <param name="Location">Location that was clicked.  Either a layer or a group.</param>
			/// <param name="Handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void LegendDoubleClick(int Handle, ClickLocations Location, bool %Handled);

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when the user presses a mouse button on the legend.
			/// </summary>
			/// <param name="Handle">Handle of the layer or group that was under the cursor.</param>
			/// <param name="Button">The mouse button that was pressed.  You can use the <c>vb6Buttons</c> enumeration to determine which button was pressed.</param>
			/// <param name="Location">Location that was clicked.  Either a layer or a group</param>
			/// <param name="Handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void LegendMouseDown(int Handle, int Button, ClickLocations Location, bool %Handled);

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when the user releases a mouse button on the legend.
			/// </summary>
			/// <param name="Handle">Handle of the layer or group that was under the cursor.</param>
			/// <param name="Button">The mouse button that was released.  You can use the <c>vb6Buttons</c> enumeration to determine which button it was.</param>
			/// <param name="Location">Location that was clicked.  Either a layer or a group</param>
			/// <param name="Handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void LegendMouseUp(int Handle, int Button, ClickLocations Location, bool %Handled);

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when the extents of the map have changed.
			/// </summary>
			void MapExtentsChanged();

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when the user presses a mouse button over the map.
			/// </summary>
			/// <param name="Button">The button that was pressed.  These values can be compared to the <c>vb6Butttons</c> enumerations.</param>
			/// <param name="Shift">This value represents the state of the <c>ctrl</c>, <c>alt</c> and <c>shift</c> keyboard buttons.  The values use VB6 values.</param>
			/// <param name="x">The x coordinate in pixels.</param>
			/// <param name="y">The y coordinate in pixels.</param>
			/// <param name="Handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void MapMouseDown(int Button, int Shift, int x, int y, bool %Handled);

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when the user moves the mouse over the map display.
			/// </summary>
			/// <param name="ScreenX">The x coordinate in pixels.</param>
			/// <param name="ScreenY">The y coordinate in pixels.</param>
			/// <param name="Handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void MapMouseMove(int ScreenX, int ScreenY, bool %Handled);

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when the user releases a mouse button over the map.
			/// </summary>
			/// <param name="Button">The button that was released.  These values can be compared to the <c>vb6Butttons</c> enumerations.</param>
			/// <param name="Shift">This value represents the state of the <c>ctrl</c>, <c>alt</c> and <c>shift</c> keyboard buttons.  The values use VB6 values.</param>
			/// <param name="x">The x coordinate in pixels.</param>
			/// <param name="y">The y coordinate in pixels.</param>
			/// <param name="Handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void MapMouseUp(int Button, int Shift, int x, int y, bool %Handled);

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when the user completes a dragging operation on the map.
			/// </summary>
			/// <param name="Bounds">The rectangle that was selected, in pixel coordinates.</param>
			/// <param name="Handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void MapDragFinished(System::Drawing::Rectangle Bounds, bool %Handled);



			/// <summary>
			/// This method is called by the TopoGraphicxGIS when a project is being loaded.
			/// </summary>
			/// <param name="ProjectFile">Filename of the project file.</param>
			/// <param name="SettingsString">Settings string for this plugin from the project file.</param>
			void ProjectLoading(String ^ProjectFile, String ^SettingsString);

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when a project is being saved.
			/// </summary>
			/// <param name="ProjectFile">Filename of the project file.</param>
			/// <param name="SettingsString">Reference parameter.  Set this value in order to save your plugin's settings string in the project file.</param>
			void ProjectSaving(String ^ProjectFile, String ^%SettingsString);



			/// <summary>
			/// This method is called by the TopoGraphicxGIS when the plugin is unloaded.
			/// </summary>
			void Terminate();

			/// <summary>
			/// This method is called by the TopoGraphicxGIS when shapes are selected by the user.
			/// </summary>
			/// <param name="Handle">Handle of the shapefile layer that was selected on.</param>
			/// <param name="SelectInfo">The <c>SelectInfo</c> object containing information about the selected shapes.</param>
			void ShapesSelected(int Handle, ISelectInfo ^SelectInfo);


			/// <summary>
			/// This message is relayed by the TopoGraphicxGIS when another plugin broadcasts a message.  Messages can be used to send messages between plugins.
			/// </summary>
			/// <param name="msg">The message being relayed.</param>
			/// <param name="Handled">Set this parameter to true if your plugin handles this so that no other plugins recieve this message.</param>
			void Message(String ^msg, bool %Handled);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Author of the plugin.
			/// </summary>
			property String ^Author{String ^get();}

			/// <summary>
			/// Short description of the plugin.
			/// </summary>
			property String ^Description{String ^get();}

			/// <summary>
			/// Plugin serial number.  NO LONGER NEEDED; kept for backward compatibility.
			/// </summary>
			property String ^SerialNumber{String ^get();}

			/// <summary>
			/// Name of the plugin.
			/// </summary>
			property String ^Name{String ^get();}

			/// <summary>
			/// Build date.
			/// </summary>
			property String ^BuildDate{String ^get();}

			/// <summary>
			/// Plugin version.
			/// </summary>
			property String ^Version{String ^get();}






			#pragma endregion

		};
	}
}
