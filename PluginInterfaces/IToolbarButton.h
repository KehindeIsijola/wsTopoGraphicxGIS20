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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 1:55:19 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{


		/// <summary>
		/// Object given back when a button is added to a Toolbar.  This 
		/// object can then be used to manipulate (change properties) for the button.
		/// </summary>
		public interface class IToolbarButton
		{

			#pragma region Properties

			/// <summary>
			/// Gets/Sets a flag indicating that this item starts a new group by drawing a seperator line if necessary
			/// </summary>
			property bool BeginsGroup{bool get(); void set(bool value);}

			/// <summary>
			/// Gets/Sets the Category for this ToolbarButton item (used when user is customizing the Toolbar)
			/// </summary>
			property String ^Category{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets the Cursor for this control
			/// </summary>
			property Cursor ^Cursor{Cursor ^get(); void set(Cursor ^value);}

			/// <summary>
			/// Gets/Sets the description for the control (used when the user customizes the Toolbar)
			/// </summary>
			property String ^Description{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets a flag marking whether or not this ToolbarButton is displayed
			/// </summary>
			property bool Displayed{bool get(); void set(bool value);}

			/// <summary>
			/// Gets/Sets the enabled state
			/// </summary>
			property bool Enabled{bool get(); void set(bool value);}

			/// <summary>
			/// Gets the name of the ToolbarButton item
			/// </summary>
			property String ^Name{String ^get();}

			/// <summary>
			/// Gets the number of subitems
			/// </summary>
			property int NumSubItems{int get();}


			/// <summary>
			/// Gets/Sets the picture for the ToolbarButton
			/// </summary>
			property Object ^Picture{Object ^get(); void set(Object ^value);}

			/// <summary>
			/// Gets/Sets the pressed state of the ToolbarButton
			/// </summary>
			property bool Pressed{bool get(); void set(bool value);}

			/// <summary>
			/// Returns the Subitem with the specified zero-based index (null if out of range)
			/// </summary>
			IToolbarButton ^SubItem(int Index);

			/// <summary>
			/// returns the Subitem with the specified name (null if it doesn't exist)
			/// </summary>
			IToolbarButton ^SubItem(String ^Name);

			/// <summary>
			/// Gets/Sets the Text/Caption of the ToolbarButton
			/// </summary>
			property String ^Text{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets the tooltip text for the control
			/// </summary>
			property String ^Tooltip{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets the visibility of the ToolbarButton
			/// </summary>
			property bool Visible{bool get(); void set(bool value);}










			#pragma endregion
		};
	}
}
