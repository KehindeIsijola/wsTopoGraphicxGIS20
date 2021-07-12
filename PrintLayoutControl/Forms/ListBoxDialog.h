#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/2/2009 3:14:23 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// DropDownDialog
		/// </summary>
		public ref class ListBoxDialog : System::Windows::Forms::Form
		{
		private:
			Button ^btnCancel;
			Button ^btnOk;
			ListBox ^lstItems;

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
			virtual ~ListBoxDialog()
			{
				this->DisposeObject(true);
			}

		private protected:
			!ListBoxDialog()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DropDownDialog
			/// </summary>
		public:
			ListBoxDialog();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Clears the items from the dialog box
			/// </summary>
			void Clear();

			/// <summary>
			/// Adds the array of objects to the dialog box
			/// </summary>
			/// <param name="items">The items to add</param>
			void Add(array<Object^> ^items);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the currently selected item in this list dialog box
			/// </summary>
			property Object ^SelectedItem
			{
				Object ^get();
			}

			#pragma endregion

			#pragma region Protected Methods

			//protected override void OnClosing(CancelEventArgs e)
			//{
			//    e.Cancel = true;
			//    this.Hide();
			//}

			#pragma endregion

			#pragma region Events

			#pragma endregion

			#pragma region Event Handlers

			#pragma endregion

			#pragma region Private Functions

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			#pragma endregion
		};
	}
}
