#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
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
using namespace System::Security;
using namespace System::Security::Permissions;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		private interface class IHandlerExt
		{
			#pragma region Control Events

			/// <summary>
			/// Occurs when the value of the System.Windows.Forms.Control.BackColor property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void BackColorChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the value of the System.Windows.Forms.Control.BackgroundImage property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void BackgroundImageChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.BackgroundImageLayout property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void BackgroundImageLayoutChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the value of the System.Windows.Forms.BindingContext property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void BindingContextChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the value of the System.Windows.Forms.Control.CausesValidation property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void CausesValidationChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the focus or keyboard user interface (UI) cues change.
			/// </summary>
			event System::Windows::Forms::UICuesEventHandler ^ChangeUICues;

			/// <summary>
			/// event System.EventHandler Click
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void Clicked(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the value of the System.Windows.Forms.Control.ClientSize property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void ClientSizeChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the value of the System.Windows.Forms.Control.ContextMenu property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void ContextMenuChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the value of the System.Windows.Forms.Control.ContextMenuStrip property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void ContextMenuStripChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when a new control is added to the System.Windows.Forms.Control.ControlCollection.
			/// </summary>
			event System::Windows::Forms::ControlEventHandler ^ControlAdded;

			/// <summary>
			/// Occurs when a control is removed from the System.Windows.Forms.Control.ControlCollection.
			/// </summary>
			event System::Windows::Forms::ControlEventHandler ^ControlRemoved;

			/// <summary>
			/// Occurs when the value of the System.Windows.Forms.Control.Cursor property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void CursorChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the value of the System.Windows.Forms.Control.Dock property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void DockChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the control is double-clicked.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void DoubleClick(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when a drag-and-drop operation is completed.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.DragEventArgs with the drag parameters</param>
			void DragDrop(Object ^sender, System::Windows::Forms::DragEventArgs ^e);


			/// <summary>
			/// Occurs when an object is dragged into the control's bounds.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.DragEventArgs with the drag parameters</param>
			void DragEnter(Object ^sender, System::Windows::Forms::DragEventArgs ^e);

			/// <summary>
			/// Occurs when an object is dragged out of the control's bounds.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void DragLeave(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when an object is dragged over the control's bounds.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.DragEventArgs with the drag parameters</param>
			void DragOver(Object ^sender, System::Windows::Forms::DragEventArgs ^e);


			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.Enabled property value has changed.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void EnabledChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the control is entered.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void Enter(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.Font property value changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void FontChanged(Object ^sender, System::EventArgs ^e);



			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.ForeColor property value changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void ForeColorChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs during a drag operation.
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.GiveFeedbackEventArgs with any parameters</param>
			/// </summary>
			void GiveFeedback(Object ^sender, System::Windows::Forms::GiveFeedbackEventArgs ^e);


			/// <summary>
			/// Occurs when the control receives focus.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void GotFocus(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when a handle is created for the control.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void HandleCreated(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the control's handle is in the process of being destroyed.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void HandleDestroyed(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the user requests help for a control.
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="hlpevent">A System.Windows.Forms.HelpEventArgs with any parameters </param>
			/// </summary>
			void HelpRequested(Object ^sender, System::Windows::Forms::HelpEventArgs ^hlpevent);


			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.ImeMode property has changed.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void ImeModeChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when a control's display requires redrawing.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void Invalidated(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when a key is pressed while the control has focus.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.KeyEventArgs with any parameters</param>
			void KeyDown(Object ^sender, System::Windows::Forms::KeyEventArgs ^e);

			/// <summary>
			/// Occurs when a key is pressed while the control has focus.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.KeyPressEventArgs with any parameters</param>
			void KeyPress(Object ^sender, System::Windows::Forms::KeyPressEventArgs ^e);

			/// <summary>
			/// Occurs when a key is released while the control has focus.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.KeyEventArgs with any parameters</param>
			void KeyUP(Object ^sender, System::Windows::Forms::KeyEventArgs ^e);


			/// <summary>
			/// Occurs when a control should reposition its child controls.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.LayoutEventArgs with any parameters</param>
			void Layout(Object ^sender, System::Windows::Forms::LayoutEventArgs ^e);


			/// <summary>
			/// Occurs when the input focus leaves the control.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void Leave(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.Location property value has changed.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void LocationChanged(Object ^sender, System::EventArgs ^e);



			/// <summary>
			/// Occurs when the control loses focus.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void LostFocus(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the control's margin changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void MarginChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the control loses mouse capture.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void MouseCaptureChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the control is clicked by the mouse.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.MouseEventArgs with any parameters</param>
			void bob_MouseClick(Object ^sender, System::Windows::Forms::MouseEventArgs ^e);


			/// <summary>
			/// Occurs when the control is double clicked by the mouse.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.MouseEventArgs with any parameters</param>
			void MouseDoubleClick(Object ^sender, System::Windows::Forms::MouseEventArgs ^e);


			/// <summary>
			/// Occurs when the mouse pointer is over the control and a mouse button is pressed.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.MouseEventArgs with any parameters</param>
			void MouseDown(Object ^sender, System::Windows::Forms::MouseEventArgs ^e);



			/// <summary>
			/// Occurs when the mouse pointer enters the control.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void MouseEnter(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the mouse pointer rests on the control.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void MouseHover(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the mouse pointer leaves the control.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void MouseLeave(Object ^sender, System::EventArgs ^e);



			/// <summary>
			/// Occurs when the mouse pointer is moved over the control.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.MouseEventArgs with any parameters</param>
			void MouseMove(Object ^sender, System::Windows::Forms::MouseEventArgs ^e);


			/// <summary>
			/// Occurs when the mouse pointer is over the control and a mouse button is released.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.MouseEventArgs with any parameters</param>
			void MouseUp(Object ^sender, System::Windows::Forms::MouseEventArgs ^e);


			/// <summary>
			/// Occurs when the mouse wheel moves while the control has focus.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.MouseEventArgs with any parameters</param>
			void MouseWheel(Object ^sender, System::Windows::Forms::MouseEventArgs ^e);


			/// <summary>
			/// Occurs when the control is moved.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void Move(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the control's padding changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void PaddingChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the control is redrawn.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.PaintEventArgs with any parameters</param>
			void bob_Paint(Object ^sender, System::Windows::Forms::PaintEventArgs ^e);


			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.Parent property value changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void ParentChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs before the System.Windows.Forms.Control.KeyDown event when a key is pressed while focus is on this control.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.PreviewKeyDownEventArgs with any parameters</param>
			[SecurityPermissionAttribute(SecurityAction::LinkDemand, Unrestricted = true)]
			void PreviewKeyDown(Object ^sender, System::Windows::Forms::PreviewKeyDownEventArgs ^e);


			/// <summary>
			/// Occurs when System.Windows.Forms.AccessibleObject is providing help to accessibility applications.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.QueryAccessibilityHelpEventArgs with any parameters</param>
			void QueryAccessibilityHelp(Object ^sender, System::Windows::Forms::QueryAccessibilityHelpEventArgs ^e);


			/// <summary>
			/// Occurs during a drag-and-drop operation and enables the drag source to determine whether the drag-and-drop operation should be canceled.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.Windows.Forms.QueryContinueDragEventArgs with any parameters</param>
			void QueryContinueDrag(Object ^sender, System::Windows::Forms::QueryContinueDragEventArgs ^e);

			/// <summary>
			/// Occurs when the value of the System.Windows.Forms.Control.Region property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void RegionChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the control is resized.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void Resize(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.RightToLeft property value changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void RightToLeftChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.Size property value changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void SizeChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the control style changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void StyleChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the system colors change.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void SystemColorsChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.TabIndex property value changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void TabIndexChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.TabStop property value changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void TabStopChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.Text property value changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void TextChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the control is finished validating.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void Validated(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Occurs when the control is validating.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.ComponentModel.CancelEventArgs with any parameters</param>
			void bob_Validating(Object ^sender, System::ComponentModel::CancelEventArgs ^e);

			/// <summary>
			/// Occurs when the System.Windows.Forms.Control.Visible property value changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void VisibleChangedChanged(Object ^sender, System::EventArgs ^e);


			#pragma endregion

			#pragma region UserControl Events

			/// <summary>
			/// Occurs when the AutoSize changes
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void AutoSizeChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs when the System.Windows.Forms.UserControl.AutoValidate property changes.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void AutoValidateChanged(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Occurs before the control becomes visible for the first time.
			/// </summary>
			/// <param name="sender">An instance of the calling object</param>
			/// <param name="e">A System.EventArgs with any parameters</param>
			void Load(Object ^sender, System::EventArgs ^e);

			#pragma endregion
		};
	}
}
