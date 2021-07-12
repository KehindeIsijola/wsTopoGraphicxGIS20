#pragma once

#include <vector>
#include <any>

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core assembly for the MapWindow 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/2/2009 3:14:23 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// DropDownDialog
		/// </summary>
		class ListBoxDialog : public System::Windows::Forms::Form
		{
		private:
			Button *btnCancel;
			Button *btnOk;
			ListBox *lstItems;

	//		#region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer *components = nullptr;



	//		#endregion


	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~ListBoxDialog()
			{
				this->Dispose(true);

				delete btnCancel;
				delete btnOk;
				delete lstItems;
				delete components;
			}

		private:
			void InitializeComponent();

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of DropDownDialog
			/// </summary>
		public:
			ListBoxDialog();

	//		#endregion

	//		#region Methods

			/// <summary>
			/// Clears the items from the dialog box
			/// </summary>
			void Clear();

			/// <summary>
			/// Adds the array of objects to the dialog box
			/// </summary>
			/// <param name="items">The items to add</param>
			void Add(std::vector<std::any> &items);

	//		#endregion

	//		#region Properties

			/// <summary>
			/// Gets the currently selected item in this list dialog box
			/// </summary>
			std::any getSelectedItem() const;

	//		#endregion

	//		#region Protected Methods

			//protected override void OnClosing(CancelEventArgs e)
			//{
			//    e.Cancel = true;
			//    this.Hide();
			//}

	//		#endregion

	//		#region Events

	//		#endregion

	//		#region Event Handlers

	//		#endregion

	//		#region Private Functions

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void Dispose(bool disposing);

	//		#endregion
		};
	}
}
