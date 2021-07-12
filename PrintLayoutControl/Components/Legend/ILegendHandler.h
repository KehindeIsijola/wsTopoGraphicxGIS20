#pragma once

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
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::Security::Permissions;
using namespace System::Security;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// The extended and complete set of events associated with the Legend.
		/// Implementing this avoids having to manually add handlers for every event.
		/// </summary>
		public interface class ILegendHandler
		{
			#pragma region Control Events

			/// <summary>
			/// Occurs when a drag-and-drop operation is completed.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.DragEventArgs with the drag parameters</param>
			void Legend_DragDrop(Object ^sender, System::Windows::Forms::DragEventArgs ^e);


			/// <summary>
			/// Occurs when the control is clicked by the mouse.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.MouseEventArgs with any parameters</param>
			void Legend_MouseClick(Object ^sender, System::Windows::Forms::MouseEventArgs ^e);


			/// <summary>
			/// Occurs when the control is double clicked by the mouse.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.MouseEventArgs with any parameters</param>
			void Legend_MouseDoubleClick(Object ^sender, System::Windows::Forms::MouseEventArgs ^e);


			/// <summary>
			/// Occurs when the mouse pointer is over the control and a mouse button is pressed.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.MouseEventArgs with any parameters</param>
			void Legend_MouseDown(Object ^sender, System::Windows::Forms::MouseEventArgs ^e);


			/// <summary>
			/// Occurs when the mouse pointer is moved over the control.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.MouseEventArgs with any parameters</param>
			void Legend_MouseMove(Object ^sender, System::Windows::Forms::MouseEventArgs ^e);


			/// <summary>
			/// Occurs when the mouse pointer is over the control and a mouse button is released.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.MouseEventArgs with any parameters</param>
			void Legend_MouseUp(Object ^sender, System::Windows::Forms::MouseEventArgs ^e);


			/// <summary>
			/// Occurs when the control is redrawn.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.PaintEventArgs with any parameters</param>
			void Legend_Paint(Object ^sender, System::Windows::Forms::PaintEventArgs ^e);


			/// <summary>
			/// Occurs when one or more legend items is added to the list of LegendItems
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.PaintEventArgs with any parameters</param>
			void LegendItemAdded(Object ^sender, System::EventHandler ^e);

			/// <summary>
			/// Occurs when all the legend items are cleared.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.PaintEventArgs with any parameters</param>
			void LegendItemsCleared(Object ^sender, System::EventHandler ^e);

			/// <summary>
			/// Occurs when one of the legend items in the list of LegendItems is removed
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.PaintEventArgs with any parameters</param>
			void LegendItemRemoved(Object ^sender, System::EventHandler ^e);

			/// <summary>
			/// Occurs when one of the legend items in the list of LegendItems is selected
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.PaintEventArgs with any parameters</param>
			void LegendItemSelected(Object ^sender, System::EventHandler ^e);

			#pragma endregion

		};
	}
}
