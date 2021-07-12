#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 1:44:58 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{


		/// <summary>
		/// An object that represents a menu item within the Main Menu
		/// </summary>
		public interface class IMenuItem
		{
			/// <summary>
			/// Gets/Sets the Text shown for the MenuItem
			/// </summary>
			property String ^Text{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets the icon for the menu item
			/// </summary>
			property Image ^Picture{Image ^get(); void set(Image ^value);}

			/// <summary>
			/// Gets/Sets the category for this item (used when the user customizes the menu)
			/// </summary>
			property String ^Category{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets the checked state of the item
			/// </summary>
			property bool Checked{bool get(); void set(bool value);}

			/// <summary>
			/// Gets/Sets the tool tip text that will pop up for the item when a mouse over event occurs
			/// </summary>
			property String ^Tooltip{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets whether or not this item should draw a dividing line between itself and any
			/// items before this item
			/// </summary>
			property bool BeginsGroup{bool get(); void set(bool value);}

			/// <summary>
			/// Gets/Sets the cursor used when the mouse is over this control
			/// </summary>
			property Cursor ^Cursor{Cursor ^get(); void set(Cursor ^value);}

			/// <summary>
			/// Gets/Sets the description of this menu item, used in customization of menu by the user
			/// </summary>
			property String ^Description{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets the Displayed state of this item
			/// </summary>
			property bool Displayed{bool get(); void set(bool value);}

			/// <summary>
			///	Gets/Sets the enabled state of this item
			/// </summary>
			property bool Enabled{bool get(); void set(bool value);}

			/// <summary>
			/// Gets the Name of this item
			/// </summary>
			property String ^Name{String ^get();}

			/// <summary>
			/// Gets/Sets the visibility state of this item
			/// </summary>
			property bool Visible{bool get(); void set(bool value);}

			/// <summary>
			/// Gets the count of the submenu items contained within this item
			/// </summary>
			property int NumSubItems{int get();}

			/// <summary>
			/// Gets a submenu item by its 0-based index
			/// </summary>
			IMenuItem ^SubItem(int Index);

			/// <summary>
			/// Gets a submenu item by its string name
			/// </summary>
			IMenuItem ^SubItem(String ^Name);

			/// <summary>
			/// Returns whether this menu item is the first visible submenu item.
			/// This is only valid in submenus, i.e. menus which have a parent.
			/// </summary>
			property bool IsFirstVisibleSubmenuItem{bool get();}
		};
	}
}
