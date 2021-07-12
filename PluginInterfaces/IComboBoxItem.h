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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 3:51:03 PM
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
		/// Object given back when a ComboBox is added to the Toolbar. 
		/// </summary>
		public interface class IComboBoxItem
		{
			/// <summary>
			/// Gets/Sets the cursor
			/// </summary>
			property Cursor ^Cursor{Cursor ^get(); void set(Cursor ^value);}
			/// <summary>
			/// Gets/Sets the description for the control (used when the user customizes the Toolbar)
			/// </summary>
			property String ^Description{String ^get(); void set(String ^value);}
			/// <summary>
			/// Gets/Sets the style of the combo box
			/// </summary>
			property ComboBoxStyle DropDownStyle{ComboBoxStyle get(); void set(ComboBoxStyle value);}
			/// <summary>
			/// Gets/Sets the enabled state of the ComboBoxItem
			/// </summary>
			property bool Enabled{bool get(); void set(bool value);}

			/// <summary>
			/// Returns a collection of items
			/// </summary>
			ComboBox::ObjectCollection ^Items();

			/// <summary>
			/// Gets the name of the ComboBoxItem object
			/// </summary>
			property String ^Name{String ^get();}

			/// <summary>
			/// Gets/Sets the zero based index of the selected item
			/// </summary>
			property int SelectedIndex{int get(); void set(int value);}

			/// <summary>
			/// Gets/Sets the selected object
			/// </summary>
			property Object ^SelectedItem{Object ^get(); void set(Object ^value);}

			/// <summary>
			/// Gets/Sets the selected item text
			/// </summary>
			property String ^SelectedText{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets the length of the highlighted text
			/// </summary>
			property int SelectionLength{int get(); void set(int value);}

			/// <summary>
			/// Gets/Sets the start index of the highlighted text
			/// </summary>
			property int SelectionStart{int get(); void set(int value);}

			/// <summary>
			/// Gets/Sets the text for this object
			/// </summary>
			property String ^Text{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets the tooltip text for the control
			/// </summary>
			property String ^Tooltip{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets the width of the control
			/// </summary>
			property int Width{int get(); void set(int value);}
		};
	}
}
