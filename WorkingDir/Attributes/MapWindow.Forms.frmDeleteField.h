#pragma once

#include <string>
#include <vector>
#include <any>

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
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
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Kandasamy Prasanna. Created in 09/15/09.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//  Name               Date                Comments
// ---------------------------------------------------------------------------------------------
// Ted Dunsford     |  9/19/2009    |  Added some xml comments
//********************************************************************************************************

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// This will load to user select field to remove.
		/// </summary>
		class frmDeleteField : public System::Windows::Forms::Form
		{
	//		#region Private Variables

		private:
			const std::vector<std::wstring> _fields = std::vector<std::wstring>();
			std::vector<std::wstring> _fieldSelected;

	//		#endregion

	//		#region Constructor
			/// <summary>
			/// Creates a new instance of the form for deleting a field
			/// </summary>
		public:
			virtual ~frmDeleteField()
			{
				this->Dispose(true);

				delete components;
				delete lblHeading;
				delete clb;
				delete btnCancel;
				delete btnOK;
			}

			frmDeleteField();

			/// <summary>
			/// Creates a new instance of the form for deleting a field while passing in a new field.
			/// </summary>
			/// <param name="fields"></param>
			frmDeleteField(std::vector<std::wstring> &fields);
	//		#endregion

	//		#region Properties
			/// <summary>
			/// get or set the list of selected Fields
			/// </summary>
			std::vector<std::wstring> getSelectedFieldIdList() const;
			void setSelectedFieldIdList(const std::vector<std::wstring> &value);
	//		#endregion

		private:
			void btnCancel_Click(std::any sender, EventArgs *e);

			void btnOK_Click(std::any sender, EventArgs *e);

			void frmDeleteField_Load(std::any sender, EventArgs *e);


			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer *components = nullptr;

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void Dispose(bool disposing);

	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			/// <summary>
			/// This event will fire when user select the item.
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			void clb_SelectedIndexChanged(std::any sender, System::EventArgs *e);

	//		#endregion

			System::Windows::Forms::Label *lblHeading;
			System::Windows::Forms::CheckedListBox *clb;
			System::Windows::Forms::Button *btnCancel;
			System::Windows::Forms::Button *btnOK;
		};
	}
}
