#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/21/2009 4:30:25 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
// 9/22/09: Chris Wilson--changed order of buttons and removed hotkeys to conform to Windows standards
//          Automatically sets AcceptButton and CancelButton properties of owner form
//********************************************************************************************************


using namespace System;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// DialogButtons
		/// </summary>
		[DefaultEvent("OkClicked")]
		public ref class DialogButtons : UserControl
		{

			#pragma region Events

			/// <summary>
			/// The OK button was clicked
			/// </summary>
		public:
			event EventHandler ^OkClicked;
			/// <summary>
			/// The Apply button was clicked
			/// </summary>
			event EventHandler ^ApplyClicked;
			/// <summary>
			/// The Cancel button was clicked
			/// </summary>
			event EventHandler ^CancelClicked;

			#pragma endregion
		private:
			Button ^btnOK;
			Button ^btnCancel;
			HelpProvider ^helpProvider1;
			Button ^btnApply;
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DialogButtons
			/// </summary>
		public:
			DialogButtons();

			#pragma endregion

		private:
			void InitializeComponent();

			void btnOK_Click(Object ^sender, System::EventArgs ^e);

			void btnCancel_Click(Object ^sender, EventArgs ^e);

			void btnApply_Click(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Fires the ok clicked event
			/// </summary>
		protected:
			virtual void OnOKClicked();

			/// <summary>
			/// Fires the Cancel Clicked event
			/// </summary>
			virtual void OnCancelClicked();

			/// <summary>
			/// Fires the Apply Clicked event
			/// </summary>
			virtual void OnApplyClicked();





		};
	}
}
