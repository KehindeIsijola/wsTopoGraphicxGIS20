#pragma once
#include "/TopoGraphicxGIS20/Components/CategoryControls/TabColorControl.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core assembly for the TopoGraphicxGIS 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/12/2009 12:02:12 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// TabColorDialog
		/// </summary>
		public ref class TabColorDialog : System::Windows::Forms::Form
		{
			#pragma region Events

			/// <summary>
			/// Occurs whenever the apply changes button is clicked, or else when the ok button is clicked.
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			#pragma endregion

		private:
			Panel ^panel1;
			Button ^btnApply;
			Button ^btnCancel;
			Button ^cmdOk;
			TabColorControl ^tabColorControl1;

			#pragma region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;



			#pragma endregion


			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~TabColorDialog()
			{
				this->DisposeObject(true);
			}

		private protected:
			!TabColorDialog()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CollectionPropertyGrid
			/// </summary>
		public:
			TabColorDialog();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the start color for this control
			/// </summary>
			property Color StartColor
			{
				Color get();
				void set(Color value);
			}

			/// <summary>
			/// Gets or sets the end color for this control.
			/// </summary>
			property Color EndColor
			{
				Color get();
				void set(Color value);
			}

			#pragma endregion

			#pragma region Events

			#pragma endregion

			#pragma region Event Handlers

		private:
			void btnApply_Click(Object ^sender, EventArgs ^e);

			void btnCancel_Click(Object ^sender, EventArgs ^e);


			void cmdOk_Click(Object ^sender, EventArgs ^e);



			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
		protected:
			virtual void OnApplyChanges();

			#pragma endregion







		};
	}
}
