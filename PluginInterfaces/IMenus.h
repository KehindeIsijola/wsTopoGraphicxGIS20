#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IMenuItem; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 1:44:15 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;

namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{


		/// <summary>
		/// Used for manipulation of the menu system for the application
		/// </summary>
		public interface class IMenus
		{
			/// <summary>
			/// Adds a menu with the specified name
			/// </summary>
			IMenuItem ^AddMenu(String ^Name);
			/// <summary>
			/// Adds a menu with the specified name and icon
			/// </summary>
			IMenuItem ^AddMenu(String ^Name, Image ^Picture);

			/// <summary>
			/// Adds a menu with the specified name, icon and text
			/// </summary>
			IMenuItem ^AddMenu(String ^Name, Image ^Picture, String ^Text);

			/// <summary>
			/// Adds a menu with the specified name to the menu indicated by ParentMenu
			/// </summary>
			IMenuItem ^AddMenu(String ^Name, String ^ParentMenu);

			/// <summary>
			/// Adds a menu with the specified name and icon to the menu indicated by ParentMenu
			/// </summary>
			IMenuItem ^AddMenu(String ^Name, String ^ParentMenu, Image ^Picture);
			/// <summary>
			/// Adds a menu with the specified name, icon and text to the specified ParentMenu
			/// </summary>
			IMenuItem ^AddMenu(String ^Name, String ^ParentMenu, Image ^Picture, String ^Text);

			/// <summary>
			/// Adds a menu with the specified name, icon and text to the specified ParentMenu and after the specifed item
			/// </summary>
			IMenuItem ^AddMenu(String ^Name, String ^ParentMenu, Image ^Picture, String ^Text, String ^After);

			/// <summary>
			/// Adds a menu with the specified name and text to the specified ParentMenu and before the specifed item
			/// </summary>
			IMenuItem ^AddMenu(String ^Name, String ^ParentMenu, String ^Text, String ^Before);

			/// <summary>
			/// Gets a MenuItem by its name
			/// </summary>
			property IMenuItem ^default[String^]{IMenuItem ^get(String ^MenuName);}

			/// <summary>
			/// Removes a MenuItem
			/// </summary>
			/// <param name="Name">Name of the item to remove</param>
			/// <returns>true on success, false otherwise</returns>
			bool Remove(String ^Name);
		};
	}
}
