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
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Kandasamy Prasanna. Created in 09/15/09.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//  Name               Date                Comments
// ---------------------------------------------------------------------------------------------
// Ted Dunsford     |  9/19/2009    |  Added some xml comments
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// This will load to user select field to remove.
		/// </summary>
		public ref class frmDeleteField : System::Windows::Forms::Form
		{
			#pragma region Private Variables

		private:
			initonly List<String^> ^_fields = gcnew List<String^>();
			List<String^> ^_fieldSelected = gcnew List<String^>();

			#pragma endregion

			#pragma region Constructor
			/// <summary>
			/// Creates a new instance of the form for deleting a field
			/// </summary>
		public:
			virtual ~frmDeleteField()
			{
				this->DisposeObject(true);
			}

		private protected:
			!frmDeleteField()
			{
				this->DisposeObject(false);
			}

		public:
			frmDeleteField();

			/// <summary>
			/// Creates a new instance of the form for deleting a field while passing in a new field.
			/// </summary>
			/// <param name="fields"></param>
			frmDeleteField(List<String^> ^fields);
			#pragma endregion

			#pragma region Properties
			/// <summary>
			/// get or set the list of selected Fields
			/// </summary>
			property List<String^> ^SelectedFieldIdList
			{
				List<String^> ^get();
				void set(List<String^> ^value);
			}
			#pragma endregion

		private:
			void btnCancel_Click(Object ^sender, EventArgs ^e);

			void btnOK_Click(Object ^sender, EventArgs ^e);

			void frmDeleteField_Load(Object ^sender, EventArgs ^e);


			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			#pragma region Windows Form Designer generated code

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
			void clb_SelectedIndexChanged(Object ^sender, System::EventArgs ^e);

			#pragma endregion

			System::Windows::Forms::Label ^lblHeading;
			System::Windows::Forms::CheckedListBox ^clb;
			System::Windows::Forms::Button ^btnCancel;
			System::Windows::Forms::Button ^btnOK;
		};
	}
}
