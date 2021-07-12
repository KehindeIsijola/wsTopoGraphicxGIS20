#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IToolbarButton; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IComboBoxItem; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 1:54:30 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{

		/// <summary>
		/// Used to add/remove Toolbars, buttons, combo boxes, etc. to/from the application
		/// </summary>
		public interface class IToolbar
		{
			/// <summary>
			/// Adds a Toolbar group to the Main Toolbar
			/// </summary>
			/// <param name="Name">The name to give to the Toolbar item</param>
			/// <returns>true on success, false on failure</returns>
			bool AddToolbar(String ^Name);

			/// <summary>
			/// Adds a button to a specified to the default Toolbar
			/// </summary>
			/// <param name="Name">The name to give to the new ToolbarButton</param>
			IToolbarButton ^AddButton(String ^Name);

			/// <summary>
			/// Adds a button to a specified to the default Toolbar
			/// </summary>
			/// <param name="Name">The name to give to the new ToolbarButton</param>
			/// <param name="IsDropDown">Should this button support drop-down items?</param>
			IToolbarButton ^AddButton(String ^Name, bool IsDropDown);

			/// <summary>
			/// Adds a button to a specified to the default Toolbar
			/// </summary>
			/// <param name="Name">The name to give to the new ToolbarButton</param>
			/// /// <param name="Toolbar">The name of the Toolbar to which this ToolbarButton should belong (if null or empty, then the default Toolbar will be used</param>
			/// <param name="IsDropDown">Should this button support drop-down items?</param>
			IToolbarButton ^AddButton(String ^Name, String ^Toolbar, bool IsDropDown);

			/// <summary>
			/// Adds a separator to a toolstrip dropdown button.
			/// </summary>
			/// <param name="Name">The name to give to the new separator.</param>
			/// <param name="ParentButton">The name of the ToolbarButton to which this new separator should be added as a subitem</param>
			/// <param name="Toolbar">The name of the Toolbar to which this separator should belong (if null or empty, then the default Toolbar will be used</param>
			void AddButtonDropDownSeparator(String ^Name, String ^Toolbar, String ^ParentButton);

			/// <summary>
			/// Adds a button to a specified to the default Toolbar
			/// </summary>
			/// <param name="Name">The name to give to the new ToolbarButton</param>
			/// <param name="Picture">The Icon/Bitmap to use as a picture on the ToolbarButton face</param>
			IToolbarButton ^AddButton(String ^Name, Object ^Picture);

			/// <summary>
			/// Adds a button to a specified to the default Toolbar
			/// </summary>
			/// <param name="Name">The name to give to the new ToolbarButton</param>
			/// <param name="Picture">The Icon/Bitmap to use as a picture on the ToolbarButton face</param>
			/// <param name="Text">The text name for the ToolbarButton.  This is the text the user will see if customizing the Toolbar</param>
			IToolbarButton ^AddButton(String ^Name, Object ^Picture, String ^Text);

			/// <summary>
			/// Adds a button to a specified to the specified Toolbar
			/// </summary>
			/// <param name="Name">The name to give to the new ToolbarButton</param>
			/// <param name="After">The name of the ToolbarButton after which this new ToolbarButton should be added</param>
			/// <param name="ParentButton">The name of the ToolbarButton to which this new ToolbarButton should be added as a subitem</param>
			/// <param name="Toolbar">The name of the Toolbar to which this ToolbarButton should belong (if null or empty, then the default Toolbar will be used</param>
			IToolbarButton ^AddButton(String ^Name, String ^Toolbar, String ^ParentButton, String ^After);

			/// <summary>
			/// Adds a ComboBoxItem to a specified to the default Toolbar
			/// </summary>
			/// <param name="Name">The name to give to the new ComboBoxItem</param>
			/// <param name="After">The name of the ToolbarButton/ComboBoxItem afterwhich this new item should be added</param>
			/// <param name="Toolbar">The name of the Toolbar to which this ToolbarButton should belong</param>
			IComboBoxItem ^AddComboBox(String ^Name, String ^Toolbar, String ^After);

			/// <summary>
			/// returns the specified ToolbarButton (null on failure)
			/// </summary>
			/// <param name="Name">The name of the ToolbarButton to retrieve</param>
			IToolbarButton ^ButtonItem(String ^Name);

			/// <summary>
			/// returns the specified ComboBoxItem
			/// </summary>
			/// <param name="Name">Name of the item to retrieve</param>
			IComboBoxItem ^ComboBoxItem(String ^Name);

			/// <summary>
			/// Returns the number of buttons on the specified toolbar, or 0 if the toolbar can't be found.
			/// </summary>
			/// <param name="ToolbarName">The name of the toolbar.</param>
			/// <returns>The number of buttons on the toolbar.</returns>
			int NumToolbarButtons(String ^ToolbarName);

			/// <summary>
			/// Presses the specified ToolBar button (if it's enabled) as if a user
			/// had pressed it.
			/// </summary>
			/// <param name="Name">The name of the toolbar button to press.</param>
			/// <returns>true on success, false on failure (i.e. bad toolbar button name)</returns>
			bool PressToolbarButton(String ^Name);

			/// <summary>
			/// Removes the specified Toolbar and any ToolbarButton/ComboBoxItems contained within the control
			/// </summary>
			/// <param name="Name">The name of the Toolbar to be removed</param>
			/// <returns>true on success, false on failure</returns>
			bool RemoveToolbar(String ^Name);
			/// <summary>
			/// Removes the specified ToolbarButton item
			/// </summary>
			/// <param name="Name">The name of the ToolbarButton to be removed</param>
			/// <returns>true on success, false on failure</returns>
			bool RemoveButton(String ^Name);

			/// <summary>
			/// Removes the specified ComboBoxItem
			/// </summary>
			/// <param name="Name">The name of the ComboBoxItem to be removed</param>
			/// <returns>true on success, false on failure</returns>
			bool RemoveComboBox(String ^Name);




		};
	}
}
